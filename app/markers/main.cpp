// markers: roadmap M2, Marker detection on still images (D-50).
// --sheet: writes an A4 print sheet of AprilTag 36h11 tags as an SVG in
// millimetres. The cell pattern comes from the same OpenCV tag list the detector
// uses, so the printed tags and the detector cannot disagree.
// --raw: finds the tags in every frame of a recording made with capture --record
// (D-48 format) and reports, per expected ID, the frames it was found in, any wrong
// or repeated ID, the tag's size in pixels, the time per frame and each corner's
// jitter (D-50 part 4); --csv also saves every corner found.
// Exit codes: 0 done (with --raw: every frame found every expected tag once and no
// wrong ID), 2 error (including a wrong argument, with the usage text), 3 with
// --raw: the run finished, but a tag was missed or a wrong or repeated ID found.

#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect/aruco_detector.hpp>
#include <opencv2/objdetect/aruco_dictionary.hpp>

#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

#include "build_info.h"
#include "recording.h"

namespace {

constexpr int kExitOk = 0;
constexpr int kExitError = 2;
constexpr int kExitTagsMissed = 3;

// AprilTag 36h11: 6 x 6 data cells inside a black border one cell wide, so the
// black square is 8 cells across. The tag size is the edge of that black square (D-50).
constexpr int kDataCells = 6;
constexpr int kBorderCells = 1;
constexpr int kSquareCells = kDataCells + 2 * kBorderCells;

// Largest adaptive threshold window, px. OpenCV's default (23 px) missed blurred tags
// whose cells are wider than the window: at 600 mm with the lens focused at 700 mm
// (experiments/tag-detection-params/, D-57). Windows tried: 3, 13, ..., 53 px.
constexpr int kThresholdWindowMax_px = 53;

// Sheet layout in mm: A4 portrait, origin at the page's top-left corner, x to the
// right, y down. SVG places text by its baseline.
constexpr double kPageWidth_mm = 210.0;
constexpr double kPageHeight_mm = 297.0;
constexpr double kPageMargin_mm = 20.0;       // well clear of the printer's unprintable edge
constexpr double kTextSize_mm = 3.5;
constexpr double kLineSpacing_mm = 5.0;
constexpr double kHeaderHeight_mm = 25.0;     // three header lines, then white down to the first row of tags
constexpr std::size_t kTagsPerRow = 2;
constexpr double kTagGap_mm = 20.0;           // white between neighbouring tags, across and down
constexpr double kLabelGap_mm = 5.0;          // white between a black square and its label
constexpr double kScaleBarLength_mm = 100.0;  // a 1 % print error shows as 1 mm on the calipers
constexpr double kScaleBarThickness_mm = 2.0;

// The detector needs white all round a tag. The narrowest white here is the gap
// down to the tag's label, which must be at least one cell: 40 mm tags at most.
constexpr double kLargestTag_mm = kLabelGap_mm * kSquareCells;

constexpr const char* kUsage =
    "usage:\n"
    "  markers --sheet <file.svg> --ids <id,id,...> --tag-mm <size>\n"
    "          write an A4 print sheet of AprilTag 36h11 tags with these IDs, each black\n"
    "          square <size> mm across, and a 100 mm scale bar; an existing file is not replaced\n"
    "  markers --raw <file.raw> --ids <id,id,...> --refine none|subpix|contour|apriltag\n"
    "          [--picture <file.png>] [--csv <file.csv>]\n"
    "          find the tags in every frame of a recording made with capture --record and\n"
    "          report each expected ID, wrong or repeated IDs, the time per frame and each\n"
    "          corner's jitter; --picture also saves the first frame with the tags found\n"
    "          drawn on it, --csv every corner found\n";

// A wrong or missing command-line argument.
struct UsageError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

// What to do, from the command line: write a sheet, or find the tags in a recording.
struct Request {
    std::vector<int> ids;               // both: the tags on the sheet, or the tags expected in the recording
    std::filesystem::path sheetFile;    // sheet
    double tag_mm = 0.0;                // sheet: edge of the black square
    std::filesystem::path rawFile;      // detection: a .raw written by capture --record
    std::string refineName;             // detection: as given on the command line
    cv::aruco::CornerRefineMethod refineMethod = cv::aruco::CORNER_REFINE_NONE;  // detection
    std::filesystem::path pictureFile;  // detection, optional
    std::filesystem::path csvFile;      // detection, optional
};

// Whole numbers from 0 to tagCount - 1, separated by commas, none twice.
std::vector<int> ParseIds(const std::string& text, int tagCount)
{
    std::vector<int> ids;
    std::set<int> seen;
    std::size_t start = 0;
    while (true) {
        const std::size_t comma = text.find(',', start);
        const std::string piece = text.substr(start, comma == std::string::npos ? std::string::npos : comma - start);
        int id = -1;
        const char* const end = piece.data() + piece.size();
        const auto [stop, error] = std::from_chars(piece.data(), end, id);
        if (piece.empty() || error != std::errc() || stop != end || id < 0 || id >= tagCount) {
            throw UsageError(std::format("--ids takes whole numbers from 0 to {}, separated by commas, got '{}'",
                                         tagCount - 1, text));
        }
        if (!seen.insert(id).second) {
            throw UsageError(std::format("--ids lists ID {} twice", id));
        }
        ids.push_back(id);
        if (comma == std::string::npos) {
            return ids;
        }
        start = comma + 1;
    }
}

double ParseTagSize(const std::string& text)
{
    double size_mm = 0.0;
    const char* const end = text.data() + text.size();
    const auto [stop, error] = std::from_chars(text.data(), end, size_mm);
    if (error != std::errc() || stop != end || !std::isfinite(size_mm) || size_mm <= 0.0 || size_mm > kLargestTag_mm) {
        throw UsageError(std::format("--tag-mm takes a size above 0 and at most {:.0f} mm "
                                     "(the white round a tag must be at least one cell), got '{}'",
                                     kLargestTag_mm, text));
    }
    return size_mm;
}

// OpenCV's corner refinement methods, by the name used on the command line.
cv::aruco::CornerRefineMethod ParseRefine(const std::string& text)
{
    if (text == "none") {
        return cv::aruco::CORNER_REFINE_NONE;
    }
    if (text == "subpix") {
        return cv::aruco::CORNER_REFINE_SUBPIX;
    }
    if (text == "contour") {
        return cv::aruco::CORNER_REFINE_CONTOUR;
    }
    if (text == "apriltag") {
        return cv::aruco::CORNER_REFINE_APRILTAG;
    }
    throw UsageError("--refine is none, subpix, contour or apriltag, got '" + text + "'");
}

// An optional output file of --raw: the right extension, and not there already.
void CheckNewOutput(const std::filesystem::path& file, const char* option, const char* extension)
{
    if (file.extension() != extension) {
        throw UsageError(std::format("{} needs a file name ending in {}", option, extension));
    }
    if (std::filesystem::exists(file)) {
        throw UsageError(file.string() + " already exists: give every output its own file name");
    }
}

// --sheet and --raw are separate jobs; each refuses the other's arguments.
Request ParseArguments(int argc, char* argv[], int tagCount)
{
    Request request;
    for (int i = 1; i < argc; ++i) {
        const std::string name = argv[i];
        if (name != "--ids" && name != "--sheet" && name != "--tag-mm" && name != "--raw" && name != "--refine"
            && name != "--picture" && name != "--csv") {
            throw UsageError("unknown argument " + name);
        }
        if (i + 1 >= argc) {
            throw UsageError("missing value after " + name);
        }
        const std::string value = argv[++i];
        if (name == "--ids") {
            request.ids = ParseIds(value, tagCount);
        } else if (name == "--sheet") {
            request.sheetFile = value;
        } else if (name == "--tag-mm") {
            request.tag_mm = ParseTagSize(value);
        } else if (name == "--raw") {
            request.rawFile = value;
        } else if (name == "--refine") {
            request.refineMethod = ParseRefine(value);
            request.refineName = value;
        } else if (name == "--picture") {
            request.pictureFile = value;
        } else {
            request.csvFile = value;
        }
    }
    if (request.sheetFile.empty() == request.rawFile.empty()) {
        throw UsageError("give either --sheet or --raw");
    }
    if (request.ids.empty()) {
        throw UsageError("--ids is needed");
    }
    if (!request.sheetFile.empty()) {
        if (!request.refineName.empty() || !request.pictureFile.empty() || !request.csvFile.empty()) {
            throw UsageError("--refine, --picture and --csv go with --raw");
        }
        if (request.tag_mm == 0.0) {
            throw UsageError("--sheet needs --tag-mm");
        }
        if (std::filesystem::exists(request.sheetFile)) {
            throw UsageError(request.sheetFile.string() + " already exists: give every sheet its own file name");
        }
        return request;
    }
    if (request.tag_mm != 0.0) {
        throw UsageError("--tag-mm goes with --sheet");
    }
    if (request.refineName.empty()) {
        throw UsageError("--raw needs --refine, so every report names its corner method");
    }
    if (!request.pictureFile.empty()) {
        CheckNewOutput(request.pictureFile, "--picture", ".png");
    }
    if (!request.csvFile.empty()) {
        CheckNewOutput(request.csvFile, "--csv", ".csv");
    }
    if (!request.pictureFile.empty() && request.pictureFile == request.csvFile) {
        throw UsageError("--picture and --csv need different files");
    }
    return request;
}

// The tag's cells from OpenCV, one pixel per cell: 0 black, 255 white. Checked to be
// 8 x 8 with an all-black border, so a change in OpenCV cannot silently print something else.
cv::Mat TagCells(const cv::aruco::Dictionary& dictionary, int id)
{
    cv::Mat cells;
    dictionary.generateImageMarker(id, kSquareCells, cells, kBorderCells);
    if (cells.rows != kSquareCells || cells.cols != kSquareCells || cells.type() != CV_8UC1) {
        throw std::runtime_error(std::format("OpenCV gave ID {} as a {} x {} image of type {}, not {} x {} 8-bit",
                                             id, cells.cols, cells.rows, cells.type(), kSquareCells, kSquareCells));
    }
    for (int row = 0; row < kSquareCells; ++row) {
        for (int column = 0; column < kSquareCells; ++column) {
            const int value = cells.at<std::uint8_t>(row, column);
            const bool border = row < kBorderCells || column < kBorderCells || row >= kSquareCells - kBorderCells
                                || column >= kSquareCells - kBorderCells;
            if ((value != 0 && value != 255) || (border && value != 0)) {
                throw std::runtime_error(std::format("OpenCV's image of ID {} has value {} at cell row {}, column {}; "
                                                     "expected {}",
                                                     id, value, row, column, border ? "0 (black border)" : "0 or 255"));
            }
        }
    }
    return cells;
}

std::string Mm(double value_mm)
{
    return std::format("{:.3f}", value_mm);
}

void AppendText(std::string& svg, double x_mm, double baseline_mm, const std::string& text)
{
    svg += std::format("    <text x=\"{}\" y=\"{}\">{}</text>\n", Mm(x_mm), Mm(baseline_mm), text);
}

// One tag's black cells as rectangles. Neighbouring black cells in a row are joined
// into one rectangle, so no hairline seam can show between them in print.
void AppendTag(std::string& svg, const cv::Mat& cells, double left_mm, double top_mm, double cell_mm)
{
    for (int row = 0; row < kSquareCells; ++row) {
        int column = 0;
        while (column < kSquareCells) {
            if (cells.at<std::uint8_t>(row, column) != 0) {
                ++column;
                continue;
            }
            const int runStart = column;
            while (column < kSquareCells && cells.at<std::uint8_t>(row, column) == 0) {
                ++column;
            }
            svg += std::format("    <rect x=\"{}\" y=\"{}\" width=\"{}\" height=\"{}\"/>\n",
                               Mm(left_mm + runStart * cell_mm), Mm(top_mm + row * cell_mm),
                               Mm((column - runStart) * cell_mm), Mm(cell_mm));
        }
    }
}

std::string IdList(const std::vector<int>& ids)
{
    std::string list;
    for (const int id : ids) {
        list += (list.empty() ? "" : ", ") + std::to_string(id);
    }
    return list;
}

// Writes the sheet; any failure throws, naming the file.
void WriteSheet(const Request& request, const cv::aruco::Dictionary& dictionary)
{
    const double cell_mm = request.tag_mm / kSquareCells;
    const double pitch_mm = request.tag_mm + kTagGap_mm;
    const std::size_t rows = (request.ids.size() + kTagsPerRow - 1) / kTagsPerRow;
    const double tagsTop_mm = kPageMargin_mm + kHeaderHeight_mm;
    const double scaleBarTop_mm = tagsTop_mm + static_cast<double>(rows) * pitch_mm;
    const double lastBaseline_mm = scaleBarTop_mm + kScaleBarThickness_mm + kLabelGap_mm + kTextSize_mm;
    if (lastBaseline_mm > kPageHeight_mm - kPageMargin_mm) {
        throw UsageError(std::format("{} tags of {} mm do not fit on one A4 sheet", request.ids.size(), Mm(request.tag_mm)));
    }

    std::string svg;
    svg += "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    svg += std::format("<!-- markers, commit {}: AprilTag 36h11 print sheet. 1 unit = 1 mm, origin at the top-left corner. -->\n",
                       kGitCommit);
    svg += std::format("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"{0}mm\" height=\"{1}mm\" viewBox=\"0 0 {0} {1}\">\n",
                       Mm(kPageWidth_mm), Mm(kPageHeight_mm));
    svg += std::format("  <rect width=\"{}\" height=\"{}\" fill=\"white\"/>\n", Mm(kPageWidth_mm), Mm(kPageHeight_mm));

    svg += std::format("  <g fill=\"black\" font-family=\"Arial, sans-serif\" font-size=\"{}\">\n", Mm(kTextSize_mm));
    const double headerBaseline_mm = kPageMargin_mm + kTextSize_mm;
    AppendText(svg, kPageMargin_mm, headerBaseline_mm,
               std::format("AprilTag 36h11, IDs {}. Black square {} mm across: {} cells of {} mm.",
                           IdList(request.ids), Mm(request.tag_mm), kSquareCells, Mm(cell_mm)));
    AppendText(svg, kPageMargin_mm, headerBaseline_mm + kLineSpacing_mm,
               "Print at 100 % (actual size, not fit to page). Measure the scale bar and a black square with calipers.");
    AppendText(svg, kPageMargin_mm, headerBaseline_mm + 2 * kLineSpacing_mm,
               std::format("markers, commit {}, OpenCV {}", kGitCommit, CV_VERSION));
    for (std::size_t i = 0; i < request.ids.size(); ++i) {
        const double left_mm = kPageMargin_mm + static_cast<double>(i % kTagsPerRow) * pitch_mm;
        const double top_mm = tagsTop_mm + static_cast<double>(i / kTagsPerRow) * pitch_mm;
        AppendText(svg, left_mm, top_mm + request.tag_mm + kLabelGap_mm + kTextSize_mm,
                   "ID " + std::to_string(request.ids[i]));
    }
    AppendText(svg, kPageMargin_mm, lastBaseline_mm, std::format("Scale bar {} mm", Mm(kScaleBarLength_mm)));
    svg += "  </g>\n";

    // crispEdges: edges are not blended with the white, so cell edges print sharp, not grey.
    svg += "  <g fill=\"black\" shape-rendering=\"crispEdges\">\n";
    for (std::size_t i = 0; i < request.ids.size(); ++i) {
        const double left_mm = kPageMargin_mm + static_cast<double>(i % kTagsPerRow) * pitch_mm;
        const double top_mm = tagsTop_mm + static_cast<double>(i / kTagsPerRow) * pitch_mm;
        AppendTag(svg, TagCells(dictionary, request.ids[i]), left_mm, top_mm, cell_mm);
    }
    svg += std::format("    <rect x=\"{}\" y=\"{}\" width=\"{}\" height=\"{}\"/>\n", Mm(kPageMargin_mm),
                       Mm(scaleBarTop_mm), Mm(kScaleBarLength_mm), Mm(kScaleBarThickness_mm));
    svg += "  </g>\n</svg>\n";

    std::ofstream out(request.sheetFile, std::ios::binary);
    if (!out) {
        throw std::runtime_error("cannot create " + request.sheetFile.string());
    }
    out.write(svg.data(), static_cast<std::streamsize>(svg.size()));
    out.close();
    if (!out) {
        throw std::runtime_error("writing " + request.sheetFile.string() + " failed");
    }

    std::cout << "Sheet written: " << request.sheetFile.string() << '\n'
              << "  AprilTag 36h11, IDs " << IdList(request.ids) << '\n'
              << std::format("  black square {} mm across, {} cells of {} mm\n", Mm(request.tag_mm), kSquareCells, Mm(cell_mm))
              << std::format("  scale bar {} mm\n", Mm(kScaleBarLength_mm))
              << "  Print at 100 % (actual size, not fit to page); measure the scale bar and a black square with calipers.\n";
}

std::int64_t Nanoseconds(std::chrono::steady_clock::duration d)
{
    return std::chrono::duration_cast<std::chrono::nanoseconds>(d).count();
}

// Time per frame for one stage, laptop steady clock.
struct Timing {
    std::int64_t total_ns = 0;
    std::int64_t longest_ns = 0;

    void Add(std::int64_t ns)
    {
        total_ns += ns;
        longest_ns = std::max(longest_ns, ns);
    }
};

// A frame of the recording: its position in the file, the camera's frame number and
// its exposure start (camera clock, ticks; 1 tick = 1 ns, app/capture/README.md).
struct FrameRef {
    std::uint64_t index = 0;
    std::uint64_t blockId = 0;
    std::uint64_t t_ticks_camera = 0;
};

std::string FrameText(const FrameRef& frame)
{
    return std::format("frame {} (block ID {})", frame.index, frame.blockId);
}

// One expected ID over the recording.
struct IdTally {
    std::size_t framesFound = 0;
    double edgeSum_px = 0.0;           // sum of the tag's average edge length over the frames it was found in
    std::size_t framesMissed = 0;
    FrameRef firstMissed;              // valid when framesMissed > 0
};

// A wrong ID (not in --ids), or an expected ID found more than once in one frame.
struct Occurrences {
    std::size_t count = 0;
    FrameRef first;
};

// Average of a tag's four edge lengths, px, in the camera image.
double AverageEdge_px(const std::vector<cv::Point2f>& corners)
{
    double sum_px = 0.0;
    for (std::size_t i = 0; i < corners.size(); ++i) {
        const cv::Point2f edge = corners[(i + 1) % corners.size()] - corners[i];
        sum_px += std::hypot(edge.x, edge.y);
    }
    return sum_px / static_cast<double>(corners.size());
}

// The frame in colour with each found tag's outline, corner 0 (the tag's top-left as
// printed) and ID drawn on it by OpenCV, at full size, so the corners can be checked
// by zooming in.
void WritePicture(const std::filesystem::path& file, const cv::Mat& bayer,
                  const std::vector<std::vector<cv::Point2f>>& corners, const std::vector<int>& ids)
{
    cv::Mat picture;
    cv::cvtColor(bayer, picture, cv::COLOR_BayerRGGB2BGR);
    cv::aruco::drawDetectedMarkers(picture, corners, ids);
    if (!cv::imwrite(file.string(), picture)) {
        throw std::runtime_error("writing the picture " + file.string() + " failed");
    }
}

// A tag has four corners, in OpenCV's order: corner 0 is the tag's top-left as
// printed, then clockwise.
constexpr std::size_t kCorners = 4;

// One row of the CSV: a tag found in a frame, with its four corners in px.
void WriteCsvRow(std::ofstream& csv, const FrameRef& frame, int id, const char* status,
                 const std::vector<cv::Point2f>& corners)
{
    csv << std::format("{},{},{},{},{}", frame.index, frame.blockId, frame.t_ticks_camera, id, status);
    for (const cv::Point2f& corner : corners) {
        csv << std::format(",{:.4f},{:.4f}", corner.x, corner.y);
    }
    csv << '\n';
}

// How much one corner's position spreads over the frames its tag was found in, px,
// in this camera's image (D-50 part 4).
struct CornerJitter {
    std::size_t frames = 0;
    double averageX_px = 0.0;
    double averageY_px = 0.0;
    double sdX_px = 0.0;        // sample standard deviation (n - 1)
    double sdY_px = 0.0;
    double larger_px = 0.0;     // the larger of sdX_px and sdY_px
    double combined_px = 0.0;   // sqrt(sdX_px^2 + sdY_px^2)
    double jumpX_px = 0.0;      // the largest |x - average x| of one frame
    double jumpY_px = 0.0;      // the largest |y - average y| of one frame
};

// The average first, then the spread around it, in double precision, so a spread
// of hundredths of a pixel around positions in the thousands stays accurate.
CornerJitter Jitter(const std::vector<cv::Point2f>& positions)
{
    if (positions.size() < 2) {
        throw std::invalid_argument("jitter needs a corner in at least 2 frames");
    }
    CornerJitter jitter;
    jitter.frames = positions.size();
    const auto n = static_cast<double>(positions.size());
    for (const cv::Point2f& position : positions) {
        jitter.averageX_px += position.x;
        jitter.averageY_px += position.y;
    }
    jitter.averageX_px /= n;
    jitter.averageY_px /= n;
    double sumSquaresX = 0.0;
    double sumSquaresY = 0.0;
    for (const cv::Point2f& position : positions) {
        const double dx = position.x - jitter.averageX_px;
        const double dy = position.y - jitter.averageY_px;
        sumSquaresX += dx * dx;
        sumSquaresY += dy * dy;
        jitter.jumpX_px = std::max(jitter.jumpX_px, std::abs(dx));
        jitter.jumpY_px = std::max(jitter.jumpY_px, std::abs(dy));
    }
    jitter.sdX_px = std::sqrt(sumSquaresX / (n - 1.0));
    jitter.sdY_px = std::sqrt(sumSquaresY / (n - 1.0));
    jitter.larger_px = std::max(jitter.sdX_px, jitter.sdY_px);
    jitter.combined_px = std::sqrt(jitter.sdX_px * jitter.sdX_px + jitter.sdY_px * jitter.sdY_px);
    return jitter;
}

// The jitter table, one row per corner of each expected ID, then for each measure
// the largest across all corners and where it is.
void PrintJitter(const std::vector<int>& expectedIds,
                 const std::map<int, std::array<std::vector<cv::Point2f>, kCorners>>& positions)
{
    constexpr std::size_t kMeasures = 6;
    constexpr std::array<const char*, kMeasures> kNames{"sd x", "sd y", "larger", "combined", "jump x", "jump y"};
    struct Largest {
        double value_px = -1.0;
        int id = 0;
        std::size_t corner = 0;
    };
    std::array<Largest, kMeasures> largest{};

    std::cout << "\nCorner jitter, px in this camera's image, over the frames each tag was found in\n"
              << "(sd: sample standard deviation, n - 1; larger: the larger of sd x and sd y;\n"
              << " combined: sqrt(sd x^2 + sd y^2); jump: the largest distance of one frame from the average):\n"
              << "  tag corner frames   average x   average y    sd x    sd y  larger combined  jump x  jump y\n";
    for (const int id : expectedIds) {
        for (std::size_t corner = 0; corner < kCorners; ++corner) {
            const std::vector<cv::Point2f>& cornerPositions = positions.at(id)[corner];
            if (cornerPositions.size() < 2) {
                std::cout << std::format("  {:>3} {:>6} {:>6}   too few frames for jitter\n", id, corner, cornerPositions.size());
                continue;
            }
            const CornerJitter jitter = Jitter(cornerPositions);
            const std::array<double, kMeasures> values{jitter.sdX_px,      jitter.sdY_px,    jitter.larger_px,
                                                       jitter.combined_px, jitter.jumpX_px, jitter.jumpY_px};
            std::cout << std::format("  {:>3} {:>6} {:>6} {:>11.4f} {:>11.4f} {:>7.4f} {:>7.4f} {:>7.4f} {:>8.4f} {:>7.4f} {:>7.4f}\n",
                                     id, corner, jitter.frames, jitter.averageX_px, jitter.averageY_px, values[0],
                                     values[1], values[2], values[3], values[4], values[5]);
            for (std::size_t m = 0; m < kMeasures; ++m) {
                if (values[m] > largest[m].value_px) {
                    largest[m] = Largest{values[m], id, corner};
                }
            }
        }
    }
    std::cout << "  largest across all corners:";
    if (largest[0].value_px < 0.0) {
        std::cout << " none (no corner in 2 frames or more)\n";
        return;
    }
    std::cout << '\n';
    for (std::size_t m = 0; m < kMeasures; ++m) {
        std::cout << std::format("    {:<9} {:.4f} px (tag {}, corner {})\n", kNames[m], largest[m].value_px,
                                 largest[m].id, largest[m].corner);
    }
}

std::string MsText(const Timing& timing, std::size_t frames)
{
    return std::format("average {:.1f} ms, longest {:.1f} ms",
                       static_cast<double>(timing.total_ns) / static_cast<double>(frames) / 1e6,
                       static_cast<double>(timing.longest_ns) / 1e6);
}

void PrintOccurrences(const char* heading, const std::map<int, Occurrences>& occurrences)
{
    std::cout << "  " << heading << ':';
    if (occurrences.empty()) {
        std::cout << " none\n";
        return;
    }
    std::cout << '\n';
    for (const auto& [id, seen] : occurrences) {
        std::cout << std::format("    ID {}: {} times, first in {}\n", id, seen.count, FrameText(seen.first));
    }
}

// Finds the tags in every frame of the recording, in order, and reports them.
// Corners are in px in this camera's image: (0, 0) is the centre of the top-left
// pixel, x to the right, y down. Times are on the laptop steady clock.
int DetectAndReport(const Request& request, const cv::aruco::Dictionary& dictionary)
{
    recording::Reader reader(request.rawFile);  // checks the file header and size
    const std::string pixelFormat = reader.PixelFormat();
    const auto frames = static_cast<std::size_t>(reader.FrameCount());
    const auto width_px = static_cast<int>(reader.Width());
    const auto height_px = static_cast<int>(reader.Height());
    std::cout << "\nRecording " << request.rawFile.string() << ": " << frames << " frames from camera "
              << reader.CameraSerial() << ", " << width_px << " x " << height_px << ' ' << pixelFormat << '\n'
              << "Detector: OpenCV ArUco, AprilTag 36h11, corner refinement " << request.refineName
              << ", threshold windows 3-" << kThresholdWindowMax_px << " px, other settings OpenCV's defaults\n"
              << "Expected IDs: " << IdList(request.ids) << '\n';
    if (pixelFormat != "BayerRG8") {
        throw std::runtime_error(request.rawFile.string() + " is " + pixelFormat + "; markers reads BayerRG8 recordings only");
    }
    if (reader.PixelBytes() != static_cast<std::size_t>(width_px) * static_cast<std::size_t>(height_px)) {
        throw std::runtime_error(std::format("{} holds {} bytes per frame, not one byte per pixel of {} x {} BayerRG8",
                                             request.rawFile.string(), reader.PixelBytes(), width_px, height_px));
    }

    cv::aruco::DetectorParameters parameters;
    parameters.cornerRefinementMethod = request.refineMethod;
    parameters.adaptiveThreshWinSizeMax = kThresholdWindowMax_px;
    const cv::aruco::ArucoDetector detector(dictionary, parameters);

    std::ofstream csv;
    if (!request.csvFile.empty()) {
        csv.open(request.csvFile, std::ios::binary);
        if (!csv) {
            throw std::runtime_error("cannot create " + request.csvFile.string());
        }
        csv << "frame_index,block_id,t_ticks_camera,tag_id,status,x0_px,y0_px,x1_px,y1_px,x2_px,y2_px,x3_px,y3_px\n";
    }

    std::map<int, IdTally> tallies;
    std::map<int, std::array<std::vector<cv::Point2f>, kCorners>> positions;  // per expected ID and corner, one per frame found
    for (const int id : request.ids) {
        tallies[id] = IdTally{};
        for (std::vector<cv::Point2f>& cornerPositions : positions[id]) {
            cornerPositions.reserve(frames);
        }
    }
    std::map<int, Occurrences> wrongIds;
    std::map<int, Occurrences> repeatedIds;
    std::size_t framesPassed = 0;
    Timing greyTime;
    Timing detectTime;

    cv::Mat grey(height_px, width_px, CV_8UC1);  // reused for every frame: no allocation per frame
    std::vector<std::vector<cv::Point2f>> corners;
    std::vector<int> ids;
    std::set<int> foundInFrame;
    for (std::size_t k = 0; k < frames; ++k) {
        const recording::FrameView frame = reader.Read();  // checks the frame index; pixels valid until the next Read()
        const FrameRef ref{k, frame.record.block_id, frame.record.t_ticks_camera};
        // Wraps the reader's buffer without copying; it is only read from.
        const cv::Mat bayer(height_px, width_px, CV_8UC1, const_cast<std::byte*>(frame.pixels));

        const auto greyStart = std::chrono::steady_clock::now();
        cv::cvtColor(bayer, grey, cv::COLOR_BayerRGGB2GRAY);
        const auto detectStart = std::chrono::steady_clock::now();
        detector.detectMarkers(grey, corners, ids);
        const auto detectEnd = std::chrono::steady_clock::now();
        greyTime.Add(Nanoseconds(detectStart - greyStart));
        detectTime.Add(Nanoseconds(detectEnd - detectStart));

        if (k == 0 && !request.pictureFile.empty()) {
            WritePicture(request.pictureFile, bayer, corners, ids);
        }

        bool passed = true;
        foundInFrame.clear();
        for (std::size_t t = 0; t < ids.size(); ++t) {
            const int id = ids[t];
            if (corners[t].size() != kCorners) {
                throw std::runtime_error(std::format("OpenCV returned tag {} in {} with {} corners, not {}", id,
                                                     FrameText(ref), corners[t].size(), kCorners));
            }
            const auto tally = tallies.find(id);
            const char* status = "expected";
            if (tally == tallies.end()) {
                status = "wrong";
                Occurrences& wrong = wrongIds[id];
                if (wrong.count++ == 0) {
                    wrong.first = ref;
                }
                passed = false;
            } else if (!foundInFrame.insert(id).second) {
                status = "repeated";
                Occurrences& repeated = repeatedIds[id];
                if (repeated.count++ == 0) {
                    repeated.first = ref;
                }
                passed = false;
            } else {
                ++tally->second.framesFound;
                tally->second.edgeSum_px += AverageEdge_px(corners[t]);
                std::array<std::vector<cv::Point2f>, kCorners>& idPositions = positions.at(id);
                for (std::size_t corner = 0; corner < kCorners; ++corner) {
                    idPositions[corner].push_back(corners[t][corner]);
                }
            }
            if (csv.is_open()) {
                WriteCsvRow(csv, ref, id, status, corners[t]);
            }
        }
        for (auto& [id, tally] : tallies) {
            if (!foundInFrame.contains(id)) {
                if (tally.framesMissed++ == 0) {
                    tally.firstMissed = ref;
                }
                passed = false;
            }
        }
        if (passed) {
            ++framesPassed;
        }
    }
    if (csv.is_open()) {
        csv.close();
        if (!csv) {
            throw std::runtime_error("writing " + request.csvFile.string() + " failed");
        }
    }

    std::cout << "\nResults: " << frames << " frames\n";
    for (const int id : request.ids) {
        const IdTally& tally = tallies.at(id);
        std::cout << std::format("  ID {}: found in {} of {} frames", id, tally.framesFound, frames);
        if (tally.framesFound > 0) {
            std::cout << std::format(", edge {:.1f} px on average", tally.edgeSum_px / static_cast<double>(tally.framesFound));
        }
        if (tally.framesMissed > 0) {
            std::cout << ", first missed in " << FrameText(tally.firstMissed);
        }
        std::cout << '\n';
    }
    PrintOccurrences("wrong IDs (not in --ids)", wrongIds);
    PrintOccurrences("expected IDs found twice in one frame", repeatedIds);
    std::cout << "  frames with every expected tag found once and no wrong ID: " << framesPassed << " of " << frames << '\n'
              << "  Bayer to grey per frame: " << MsText(greyTime, frames) << " (laptop clock)\n"
              << "  detection per frame: " << MsText(detectTime, frames) << " (laptop clock)\n";
    if (!request.pictureFile.empty()) {
        std::cout << "  check picture: " << request.pictureFile.string() << " (frame 0)\n";
    }
    if (!request.csvFile.empty()) {
        std::cout << "  corners: " << request.csvFile.string() << " (one row per tag found per frame)\n";
    }
    PrintJitter(request.ids, positions);
    std::cout << '\n';
    if (framesPassed == frames) {
        std::cout << "Every frame: every expected tag found once with the right ID, no wrong ID (exit code 0)\n";
        return kExitOk;
    }
    std::cout << "Not every frame found every expected tag once with no wrong ID (exit code 3)\n";
    return kExitTagsMissed;
}

}  // namespace

int main(int argc, char* argv[])
{
    std::cout << "markers | commit " << kGitCommit << " | OpenCV " << CV_VERSION << '\n';
    try {
        const cv::aruco::Dictionary dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_APRILTAG_36h11);
        if (dictionary.markerSize != kDataCells) {
            throw std::runtime_error(std::format("OpenCV's AprilTag 36h11 list has {} x {} data cells, not {} x {}",
                                                 dictionary.markerSize, dictionary.markerSize, kDataCells, kDataCells));
        }
        const Request request = ParseArguments(argc, argv, dictionary.bytesList.rows);
        if (!request.sheetFile.empty()) {
            WriteSheet(request, dictionary);
            return kExitOk;
        }
        return DetectAndReport(request, dictionary);
    } catch (const UsageError& error) {
        std::cerr << "error: " << error.what() << '\n' << kUsage;
        return kExitError;
    } catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << '\n';
        return kExitError;
    }
}
