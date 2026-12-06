// markers: roadmap M2, Marker detection on still images (D-50).
// Step 1: --sheet writes an A4 print sheet of AprilTag 36h11 tags as an SVG in
// millimetres. The cell pattern comes from the same OpenCV tag list the detector
// uses, so the printed tags and the detector cannot disagree.
// Exit codes: 0 done, 2 error (including a wrong argument, with the usage text).

#include <opencv2/core.hpp>
#include <opencv2/objdetect/aruco_dictionary.hpp>

#include <charconv>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

#include "build_info.h"

namespace {

constexpr int kExitOk = 0;
constexpr int kExitError = 2;

// AprilTag 36h11: 6 x 6 data cells inside a black border one cell wide, so the
// black square is 8 cells across. The tag size is the edge of that black square (D-50).
constexpr int kDataCells = 6;
constexpr int kBorderCells = 1;
constexpr int kSquareCells = kDataCells + 2 * kBorderCells;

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
    "          square <size> mm across, and a 100 mm scale bar; an existing file is not replaced\n";

// A wrong or missing command-line argument.
struct UsageError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

struct Request {
    std::filesystem::path sheetFile;
    std::vector<int> ids;
    double tag_mm = 0.0;  // edge of the black square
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

Request ParseArguments(int argc, char* argv[], int tagCount)
{
    Request request;
    for (int i = 1; i < argc; ++i) {
        const std::string name = argv[i];
        if (name != "--sheet" && name != "--ids" && name != "--tag-mm") {
            throw UsageError("unknown argument " + name);
        }
        if (i + 1 >= argc) {
            throw UsageError("missing value after " + name);
        }
        const std::string value = argv[++i];
        if (name == "--sheet") {
            request.sheetFile = value;
        } else if (name == "--ids") {
            request.ids = ParseIds(value, tagCount);
        } else {
            request.tag_mm = ParseTagSize(value);
        }
    }
    if (request.sheetFile.empty() || request.ids.empty() || request.tag_mm == 0.0) {
        throw UsageError("--sheet, --ids and --tag-mm are all needed");
    }
    if (std::filesystem::exists(request.sheetFile)) {
        throw UsageError(request.sheetFile.string() + " already exists: give every sheet its own file name");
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
        WriteSheet(request, dictionary);
        return kExitOk;
    } catch (const UsageError& error) {
        std::cerr << "error: " << error.what() << '\n' << kUsage;
        return kExitError;
    } catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << '\n';
        return kExitError;
    }
}
