// tag_params: experiment for roadmap M2, "Tag detection and corner jitter" (D-28,
// D-30, D-54). Question: does another ArUco detector setting find the blurred tags
// that markers missed at 600 mm with OpenCV's defaults (before D-57; markers now uses
// threshold windows up to 53 px)? Reads capture's .raw recordings
// offline and runs every setting below on every frame. Throw-away code: README.md.
//
// Positions: corners in px in the camera's image, OpenCV's convention, as markers.

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect/aruco_detector.hpp>
#include <opencv2/objdetect/aruco_dictionary.hpp>

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <filesystem>
#include <format>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

#include "build_info.h"
#include "recording.h"

namespace {

struct Setting {
    std::string name;
    int winMax_px;       // adaptiveThreshWinSizeMax: largest threshold window (OpenCV default 23)
    double cellMargin;   // perspectiveRemoveIgnoredMarginPerCell: share of each cell's edge ignored when reading it (default 0.13)
};

// The first setting is OpenCV's default, as markers ran it before D-57; the others change one thing, then both.
const std::vector<Setting> kSettings = {
    {"default: window 3-23 px, cell margin 0.13", 23, 0.13},
    {"window 3-53 px", 53, 0.13},
    {"window 3-103 px", 103, 0.13},
    {"cell margin 0.30", 23, 0.30},
    {"window 3-103 px and cell margin 0.30", 103, 0.30},
};
const std::vector<int> kIds = {0, 1, 2, 3};  // the test sheet's tags (D-50)

// A rejected quad at least this long could be a whole tag, not one of its cells:
// a 20 mm tag is about 740 px around at 800 mm and 1,000 px at 600 mm.
constexpr double kWholeTagPerimeter_px = 400.0;

struct Tally {
    std::size_t framesPassed = 0;             // every expected ID once, no wrong ID
    std::map<int, std::size_t> found;         // expected ID -> frames it was found in once
    std::size_t wrongIds = 0;                 // detections with an ID not in kIds
    std::size_t repeated = 0;                 // an expected ID found twice in one frame
    std::size_t wholeTagRejected = 0;         // rejected quads of tag size, summed over frames
    double detect_ms = 0.0;                   // summed over frames, laptop steady clock
    std::vector<double> cornerShift_px;       // per tag found by this and the default setting: largest corner distance
};

double Perimeter(const std::vector<cv::Point2f>& quad)
{
    double length = 0.0;
    for (std::size_t i = 0; i < quad.size(); ++i) {
        length += cv::norm(quad[i] - quad[(i + 1) % quad.size()]);
    }
    return length;
}

double Percentile(std::vector<double> values, double q)
{
    std::sort(values.begin(), values.end());
    return values[static_cast<std::size_t>(q * static_cast<double>(values.size() - 1))];
}

void Analyse(const std::filesystem::path& rawFile, const std::vector<cv::aruco::ArucoDetector>& detectors)
{
    recording::Reader reader(rawFile);  // checks the file header and size; Read() checks each frame index
    if (reader.PixelFormat() != "BayerRG8") {
        throw std::runtime_error(rawFile.string() + " is " + reader.PixelFormat() + ", not BayerRG8");
    }
    const auto width_px = static_cast<int>(reader.Width());
    const auto height_px = static_cast<int>(reader.Height());
    if (reader.PixelBytes() != static_cast<std::size_t>(width_px) * static_cast<std::size_t>(height_px)) {
        throw std::runtime_error(rawFile.string() + ": not one byte per pixel");
    }
    const std::uint64_t frames = reader.FrameCount();
    std::cout << std::format("\n{}: {} frames, {} x {}\n", rawFile.string(), frames, width_px, height_px);

    std::vector<Tally> tallies(detectors.size());
    cv::Mat grey(height_px, width_px, CV_8UC1);
    std::vector<std::vector<cv::Point2f>> corners;
    std::vector<std::vector<cv::Point2f>> rejected;
    std::vector<int> ids;
    for (std::uint64_t k = 0; k < frames; ++k) {
        const recording::FrameView frame = reader.Read();
        const cv::Mat bayer(height_px, width_px, CV_8UC1, const_cast<std::byte*>(frame.pixels));
        cv::cvtColor(bayer, grey, cv::COLOR_BayerRGGB2GRAY);  // as markers

        std::map<int, std::vector<cv::Point2f>> defaultCorners;  // this frame, setting 0, IDs found once
        for (std::size_t s = 0; s < detectors.size(); ++s) {
            Tally& tally = tallies[s];
            const auto start = std::chrono::steady_clock::now();
            detectors[s].detectMarkers(grey, corners, ids, rejected);
            tally.detect_ms += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();

            std::map<int, std::size_t> count;
            std::size_t wrongInFrame = 0;
            for (const int id : ids) {
                if (std::find(kIds.begin(), kIds.end(), id) == kIds.end()) {
                    ++wrongInFrame;
                } else {
                    ++count[id];
                }
            }
            tally.wrongIds += wrongInFrame;
            bool passed = wrongInFrame == 0;
            for (const int id : kIds) {
                if (count[id] == 1) {
                    ++tally.found[id];
                } else {
                    passed = false;
                    if (count[id] > 1) {
                        ++tally.repeated;
                    }
                }
            }
            if (passed) {
                ++tally.framesPassed;
            }
            for (const auto& quad : rejected) {
                if (Perimeter(quad) >= kWholeTagPerimeter_px) {
                    ++tally.wholeTagRejected;
                }
            }
            for (std::size_t t = 0; t < ids.size(); ++t) {
                if (count[ids[t]] != 1) {
                    continue;
                }
                if (s == 0) {
                    defaultCorners[ids[t]] = corners[t];
                } else if (const auto it = defaultCorners.find(ids[t]); it != defaultCorners.end()) {
                    double largest = 0.0;
                    for (std::size_t c = 0; c < corners[t].size(); ++c) {
                        largest = std::max(largest, cv::norm(corners[t][c] - it->second[c]));
                    }
                    tally.cornerShift_px.push_back(largest);
                }
            }
        }
    }

    for (std::size_t s = 0; s < detectors.size(); ++s) {
        const Tally& tally = tallies[s];
        std::string found;
        for (const int id : kIds) {
            found += std::format("{}{}", found.empty() ? "" : "/", tally.found.contains(id) ? tally.found.at(id) : 0);
        }
        std::string shift = "n/a";
        if (!tally.cornerShift_px.empty()) {
            shift = std::format("median {:.3f}, largest {:.3f} px", Percentile(tally.cornerShift_px, 0.5),
                                Percentile(tally.cornerShift_px, 1.0));
        }
        std::cout << std::format("  {:<40} frames passed {:>3} of {} | IDs 0-3 found {} | wrong IDs {} | repeated {} | "
                                 "tag-sized rejected per frame {:.2f} | detection {:.1f} ms per frame | corners vs default: {}\n",
                                 kSettings[s].name, tally.framesPassed, frames, found, tally.wrongIds, tally.repeated,
                                 static_cast<double>(tally.wholeTagRejected) / static_cast<double>(frames),
                                 tally.detect_ms / static_cast<double>(frames), shift);
    }
}

}  // namespace

int main(int argc, char** argv)
{
    try {
        std::cout << "tag_params | commit " << kGitCommit << " | OpenCV " << CV_VERSION
                  << " | AprilTag 36h11, expected IDs 0-3, corner refinement subpix, laptop steady clock\n";
        if (argc < 2) {
            std::cerr << "usage: tag_params <file.raw> [<file.raw> ...]\n";
            return 2;
        }
        const cv::aruco::Dictionary dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_APRILTAG_36h11);
        std::vector<cv::aruco::ArucoDetector> detectors;
        for (const Setting& setting : kSettings) {
            cv::aruco::DetectorParameters parameters;
            parameters.cornerRefinementMethod = cv::aruco::CORNER_REFINE_SUBPIX;
            parameters.adaptiveThreshWinSizeMax = setting.winMax_px;
            parameters.perspectiveRemoveIgnoredMarginPerCell = setting.cellMargin;
            detectors.emplace_back(dictionary, parameters);
        }
        for (int a = 1; a < argc; ++a) {
            Analyse(argv[a], detectors);
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << '\n';
        return 2;
    }
}
