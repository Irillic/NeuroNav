// capture: roadmap M2, Programs 1 to 3, Recording and Replay.
// Program 1: lists the Basler cameras that pylon can see, without opening them.
// Program 2: with --serial, --settings and --frames, opens one camera, loads its
// settings file, grabs that many frames and reports frame numbers, timestamps,
// frame rate and lost frames. Nothing is printed while grabbing.
// Program 3: with --view as well, shows the frames in a 960 x 540 window while
// still recording every frame; Esc in the window stops early.
// Recording: with --record and --lighting as well, saves every received frame
// with its D-34 fields in <folder>/<serial>.raw, the camera's settings in
// <serial>.pfs and the notes and report in <serial>.txt (recording.h).
// Replay: with --replay <file.raw> in place of the camera, feeds a recording
// through the same per-frame code (PassOn) at the recorded pace or as fast as
// possible; --view and --record work as with a camera.
// Exit codes: 0 done (every frame received or replayed, and saved if recording),
// 1 no camera found, 2 error, 3 frames were lost, failed or not saved.

#include <pylon/PylonIncludes.h>
#include <pylon/BaslerUniversalInstantCamera.h>
#include <pylon/FeaturePersistence.h>

#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

#include <algorithm>
#include <array>
#include <atomic>
#include <charconv>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <exception>
#include <filesystem>
#include <format>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <mutex>
#include <optional>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <stop_token>
#include <string>
#include <system_error>
#include <thread>
#include <utility>
#include <vector>

#include "build_info.h"
#include "recording.h"

namespace {

using recording::FrameRecord;
using recording::FrameView;

constexpr int kExitOk = 0;
constexpr int kExitNoCamera = 1;
constexpr int kExitError = 2;
constexpr int kExitFramesLost = 3;

// Longest wait for one frame. At 45 fps a frame is due every 22 ms, so a second
// without one means the camera or its connection has stopped.
constexpr unsigned int kRetrieveTimeoutMs = 1000;

// pylon marks a block ID it could not read with this value (GrabResultData.h).
constexpr std::uint64_t kInvalidBlockId = std::numeric_limits<std::uint64_t>::max();

// Live window size: a quarter of 3840 x 2160 each way, so two windows fit side by side.
constexpr int kViewWidth = 960;
constexpr int kViewHeight = 540;
constexpr int kEscKey = 27;

constexpr const char* kUsage =
    "usage:\n"
    "  capture                    list the cameras\n"
    "  capture --serial <serial> --settings <file.pfs> --frames <n> [--view]\n"
    "          [--record <folder> --lighting \"<text>\"]\n"
    "                             list the cameras, then grab n frames from one camera;\n"
    "                             --view also shows them live (Esc stops early);\n"
    "                             --record saves every frame in <folder>, noting the lighting\n"
    "  capture --replay <file.raw> [--pace recorded|fast] [--view] [--record <folder>]\n"
    "                             replay a recording through the same code, at the recorded\n"
    "                             pace (default) or as fast as possible\n";

// A wrong or missing command-line argument.
struct UsageError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

enum class Pace { Recorded, Fast };

const char* PaceText(Pace pace)
{
    return pace == Pace::Recorded ? "recorded" : "fast";
}

// What to do, from the command line: grab from a camera, or replay a recording.
struct Request {
    std::string serial;                  // camera
    std::string settingsFile;            // camera
    std::size_t frames = 0;              // camera
    std::filesystem::path replayFile;    // replay: a .raw written with --record
    Pace pace = Pace::Recorded;          // replay
    bool view = false;
    std::filesystem::path recordFolder;  // empty: no recording
    std::string lighting;                // camera recording (D-30); a replay copies it from the source notes

    bool Replay() const { return !replayFile.empty(); }
};

std::size_t ParseFrameCount(const std::string& text)
{
    std::size_t frames = 0;
    const char* const end = text.data() + text.size();
    const auto [stop, error] = std::from_chars(text.data(), end, frames);
    if (error != std::errc() || stop != end || frames < 2) {
        throw UsageError("--frames needs a whole number of at least 2, got '" + text + "'");
    }
    return frames;
}

// No arguments: list only. A camera run needs --serial, --settings and --frames;
// a replay needs --replay and takes the camera, settings and frames from the recording.
std::optional<Request> ParseArguments(int argc, char* argv[])
{
    if (argc == 1) {
        return std::nullopt;
    }
    Request request;
    bool paceGiven = false;
    for (int i = 1; i < argc; ++i) {
        const std::string name = argv[i];
        if (name == "--view") {
            request.view = true;
            continue;
        }
        if (name != "--serial" && name != "--settings" && name != "--frames" && name != "--record"
            && name != "--lighting" && name != "--replay" && name != "--pace") {
            throw UsageError("unknown argument " + name);
        }
        if (i + 1 >= argc) {
            throw UsageError("missing value after " + name);
        }
        const std::string value = argv[++i];
        if (name == "--serial") {
            request.serial = value;
        } else if (name == "--settings") {
            request.settingsFile = value;
        } else if (name == "--frames") {
            request.frames = ParseFrameCount(value);
        } else if (name == "--record") {
            request.recordFolder = value;
        } else if (name == "--lighting") {
            request.lighting = value;
        } else if (name == "--replay") {
            request.replayFile = value;
        } else {
            if (value == "recorded") {
                request.pace = Pace::Recorded;
            } else if (value == "fast") {
                request.pace = Pace::Fast;
            } else {
                throw UsageError("--pace is recorded or fast, got '" + value + "'");
            }
            paceGiven = true;
        }
    }
    if (request.Replay()) {
        if (!request.serial.empty() || !request.settingsFile.empty() || request.frames != 0) {
            throw UsageError("--replay takes the camera, settings and frames from the recording: "
                             "leave out --serial, --settings and --frames");
        }
        if (!request.lighting.empty()) {
            throw UsageError("--lighting is not used with --replay: the lighting is copied from the recording's notes");
        }
        return request;
    }
    if (paceGiven) {
        throw UsageError("--pace goes with --replay");
    }
    if (request.serial.empty() || request.settingsFile.empty() || request.frames == 0) {
        throw UsageError("--serial, --settings and --frames are all needed to grab");
    }
    if (request.recordFolder.empty() != request.lighting.empty()) {
        throw UsageError("--record and --lighting go together: every recording notes its lighting (D-30)");
    }
    return request;
}

// Whether another program, for example pylon Viewer, has the camera open.
const char* AccessText(Pylon::EDeviceAccessiblityInfo info)
{
    switch (info) {
    case Pylon::Accessibility_Ok:                return "free";
    case Pylon::Accessibility_Opened:            return "open in another program, read-only access possible";
    case Pylon::Accessibility_OpenedExclusively: return "open in another program";
    case Pylon::Accessibility_NotReachable:      return "not reachable";
    case Pylon::Accessibility_Unknown:           return "unknown";
    }
    return "unrecognised value from pylon";
}

// Program 1: prints every camera pylon can see and returns how many there are.
std::size_t ListCameras(Pylon::CTlFactory& factory)
{
    // USB only: on this laptop pylon's first Camera Link search takes about 65 s,
    // and both cameras are USB (log 2026-12-03).
    Pylon::DeviceInfoList_t usbOnly;
    usbOnly.push_back(Pylon::CDeviceInfo().SetDeviceClass(Pylon::BaslerUsbDeviceClass));
    Pylon::DeviceInfoList_t cameras;
    factory.EnumerateDevices(cameras, usbOnly);
    if (cameras.empty()) {
        return 0;
    }
    std::cout << "Cameras found: " << cameras.size() << '\n';
    for (std::size_t i = 0; i < cameras.size(); ++i) {
        const Pylon::CDeviceInfo& camera = cameras[i];
        Pylon::EDeviceAccessiblityInfo access = Pylon::Accessibility_Unknown;
        factory.IsDeviceAccessible(camera, Pylon::Control, &access);
        std::cout << "  [" << i << "] " << camera.GetModelName() << '\n'
                  << "  serial " << camera.GetSerialNumber() << '\n'
                  << "  name " << camera.GetUserDefinedName() << '\n'
                  << "  class " << camera.GetDeviceClass() << '\n'
                  << "  version " << camera.GetDeviceVersion() << '\n'
                  << "  access: " << AccessText(access) << '\n';
    }
    return cameras.size();
}

// Program, commit, pylon and OpenCV versions: the first line of the console and of a recording's notes.
std::string VersionLine()
{
    return std::string("capture | commit ") + kGitCommit + " | pylon " + Pylon::GetPylonVersionString()
           + " | OpenCV " + CV_VERSION;
}

// Prints the camera settings in effect, so every run records its conditions.
void PrintSettings(std::ostream& out, Pylon::CBaslerUniversalInstantCamera& camera)
{
    out << "Settings in effect:\n"
        << "  size " << camera.Width.GetValue() << " x " << camera.Height.GetValue()
        << ", pixel format " << camera.PixelFormat.ToString() << '\n'
        << "  exposure " << camera.ExposureTime.GetValue() << " us, gain "
        << camera.Gain.GetValue() << " dB\n"
        << "  frame-rate limit " << (camera.AcquisitionFrameRateEnable.GetValue() ? "on" : "off")
        << " (value " << camera.AcquisitionFrameRate.GetValue() << " fps)\n"
        << "  resulting frame rate ";
    // Both names apply to dart USB cameras in pylon's headers; print the one this camera has.
    if (camera.ResultingFrameRate.IsReadable()) {
        out << camera.ResultingFrameRate.GetValue() << " fps (ResultingFrameRate)\n";
    } else if (camera.BslResultingAcquisitionFrameRate.IsReadable()) {
        out << camera.BslResultingAcquisitionFrameRate.GetValue() << " fps (BslResultingAcquisitionFrameRate)\n";
    } else {
        out << "not reported by this camera\n";
    }
    out << "  throughput limit " << camera.DeviceLinkThroughputLimitMode.ToString() << '\n'
        << "  auto exposure " << camera.ExposureAuto.ToString()
        << ", auto gain " << camera.GainAuto.ToString()
        << ", auto white balance " << camera.BalanceWhiteAuto.ToString() << '\n'
        << "  grab buffers " << camera.MaxNumBuffer.GetValue() << '\n';
}

// The camera's own temperature reading, for the run's conditions: degrees Celsius
// at the location DeviceTemperatureSelector names (log 2026-12-04, camera B stops).
std::string TemperatureText(Pylon::CBaslerUniversalInstantCamera& camera)
{
    if (!camera.DeviceTemperature.IsReadable()) {
        return "not reported by this camera";
    }
    std::ostringstream text;
    text << std::fixed << std::setprecision(1) << camera.DeviceTemperature.GetValue() << " deg C";
    if (camera.DeviceTemperatureSelector.IsReadable()) {
        text << " (" << camera.DeviceTemperatureSelector.ToString() << ')';
    }
    return text.str();
}

std::int64_t Nanoseconds(std::chrono::steady_clock::duration d)
{
    return std::chrono::duration_cast<std::chrono::nanoseconds>(d).count();
}

// When a run started, on both clocks, for a recording's notes.
std::string StartedText()
{
    return std::format("{:%Y-%m-%dT%H:%M:%SZ} (UTC wall clock); {} ns (laptop steady clock)",
                       std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now()),
                       Nanoseconds(std::chrono::steady_clock::now().time_since_epoch()));
}

// What the window measured, laptop steady clock.
struct ViewStats {
    std::size_t shownFrames = 0;
    std::int64_t showTotal_ns = 0;       // convert + shrink + show, summed
    std::int64_t showLongest_ns = 0;     // the slowest single shown frame
    std::int64_t longestShowGap_ns = 0;  // longest time between two shown frames
    std::int64_t showSpan_ns = 0;        // first shown frame to last shown frame
    std::size_t copiedFrames = 0;        // frames copied into the window's buffers (every frame offered)
    std::int64_t copyTotal_ns = 0;       // the copies, summed, on the grab or replay thread
    std::int64_t copyLongest_ns = 0;
};

// What the replay loop measured, laptop steady clock.
struct ReplayStats {
    std::size_t handedOver = 0;        // frames passed on to PassOn
    std::int64_t firstHandover_ns = 0;
    std::int64_t lastHandover_ns = 0;
    std::int64_t readTotal_ns = 0;     // reading frames from the file, summed
    std::int64_t readLongest_ns = 0;
    std::int64_t lateTotal_ns = 0;     // recorded pace: hand-over after the frame's due time, summed
    std::int64_t lateLongest_ns = 0;
};

// What the run saw: the grab loop (with pylon's lost-frame counters for the
// camera's USB stream) or the replay loop, the window and the recorder.
struct RunSummary {
    std::string grabError;  // a pylon error that stopped the grab, with camera and grab-result number
    std::string temperatureStart;  // camera's reading after loading the settings (camera runs only)
    std::string temperatureEnd;    // camera's reading after the grab stopped
    std::size_t failedGrabs = 0;
    std::uint32_t firstFailureCode = 0;
    std::string firstFailureText;
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    std::size_t payloadBytes = 0;
    std::int64_t missedFrames = 0;
    std::int64_t failedBuffers = 0;
    std::int64_t resynchronizations = 0;
    std::int64_t outOfMemory = 0;
    std::int64_t totalBuffers = 0;
    bool viewRequested = false;
    bool stoppedEarly = false;
    ViewStats view;
    bool recordRequested = false;
    std::filesystem::path recordFile;  // the .raw file
    recording::RecordStats record;
    bool replay = false;
    Pace pace = Pace::Recorded;
    ReplayStats replayStats;
};

// Owns the live window: opens it, and closes it however the run ends.
struct ViewWindow {
    explicit ViewWindow(const std::string& title) : name(title) { cv::namedWindow(name, cv::WINDOW_AUTOSIZE); }
    ~ViewWindow() { cv::destroyWindow(name); }
    ViewWindow(const ViewWindow&) = delete;
    ViewWindow& operator=(const ViewWindow&) = delete;
    const std::string name;
};

// The live window on its own thread (D-46). The grab or replay loop offers each
// frame by copying it into one of the window's own buffers and never waits for
// the window, so moving or resizing the window cannot hold up capture (log
// 2026-12-03). Three buffers, each with one owner at a time: the producer fills
// buffers_[filling_]; under the mutex it swaps that index with newest_, and the
// window thread swaps newest_ with showing_ to take the frame. A newest frame the
// window has not taken yet is replaced. The window, its images and the shown-frame
// figures belong to the window thread until Finish() has joined it.
class LiveView {
public:
    // BayerRG8 only (checked by the caller): one byte per pixel.
    LiveView(std::string title, std::uint32_t width_px, std::uint32_t height_px)
        : title_(std::move(title))
        , width_px_(width_px)
        , height_px_(height_px)
        , pixelBytes_(static_cast<std::size_t>(width_px) * height_px)
    {
        for (std::vector<std::byte>& buffer : buffers_) {
            buffer.resize(pixelBytes_);  // once, before the first frame
        }
        thread_ = std::jthread([this](std::stop_token stop) { RunWindow(stop); });
    }

    // Grab or replay thread: copies the frame into the producer's buffer and makes it the newest.
    void Offer(const FrameView& frame)
    {
        if (frame.pixels == nullptr || frame.width_px != width_px_ || frame.height_px != height_px_
            || frame.pixelBytes != pixelBytes_) {
            throw std::runtime_error("the window expects " + std::to_string(width_px_) + " x "
                                     + std::to_string(height_px_) + " BayerRG8 frames; frame with block ID "
                                     + std::to_string(frame.record.block_id) + " differs");
        }
        const auto copyStart = std::chrono::steady_clock::now();
        std::memcpy(buffers_[filling_].data(), frame.pixels, pixelBytes_);
        const std::int64_t copy_ns = Nanoseconds(std::chrono::steady_clock::now() - copyStart);
        ++copiedFrames_;
        copyTotal_ns_ += copy_ns;
        copyLongest_ns_ = std::max(copyLongest_ns_, copy_ns);
        {
            std::lock_guard lock(mutex_);
            std::swap(filling_, newest_);
            newestReady_ = true;
        }
        frameReady_.notify_one();
    }

    bool EscPressed() const { return escPressed_.load(); }
    bool Failed() const { return failed_.load(); }

    // Grab or replay thread: stops the window thread, waits for it, and returns
    // what both sides measured. Re-throws an error the window thread hit.
    ViewStats Finish()
    {
        thread_.request_stop();
        thread_.join();
        if (error_) {
            std::rethrow_exception(error_);
        }
        ViewStats stats = stats_;
        stats.copiedFrames = copiedFrames_;
        stats.copyTotal_ns = copyTotal_ns_;
        stats.copyLongest_ns = copyLongest_ns_;
        return stats;
    }

private:
    void RunWindow(std::stop_token stop)
    {
        try {
            const ViewWindow window(title_);
            cv::Mat bgrFull;  // full-size colour, allocated on the first frame
            cv::Mat bgrView;  // 960 x 540 colour, what the window shows
            std::chrono::steady_clock::time_point firstShowStart{};
            std::chrono::steady_clock::time_point lastShowStart{};
            for (;;) {
                {
                    std::unique_lock lock(mutex_);
                    if (!frameReady_.wait(lock, stop, [this] { return newestReady_; })) {
                        break;  // stop requested and no frame waiting
                    }
                    std::swap(showing_, newest_);
                    newestReady_ = false;
                }
                const auto showStart = std::chrono::steady_clock::now();
                const cv::Mat bayer(static_cast<int>(height_px_), static_cast<int>(width_px_), CV_8UC1,
                                    buffers_[showing_].data());
                cv::cvtColor(bayer, bgrFull, cv::COLOR_BayerRGGB2BGR);
                cv::resize(bgrFull, bgrView, cv::Size(kViewWidth, kViewHeight), 0.0, 0.0, cv::INTER_AREA);
                cv::imshow(window.name, bgrView);
                const int key = cv::waitKey(1);
                const auto showEnd = std::chrono::steady_clock::now();

                const std::int64_t show_ns = Nanoseconds(showEnd - showStart);
                stats_.showTotal_ns += show_ns;
                stats_.showLongest_ns = std::max(stats_.showLongest_ns, show_ns);
                if (stats_.shownFrames == 0) {
                    firstShowStart = showStart;
                } else {
                    stats_.longestShowGap_ns =
                        std::max(stats_.longestShowGap_ns, Nanoseconds(showStart - lastShowStart));
                }
                lastShowStart = showStart;
                ++stats_.shownFrames;
                stats_.showSpan_ns = Nanoseconds(lastShowStart - firstShowStart);
                if (key == kEscKey) {
                    escPressed_.store(true);
                }
            }
        }
        catch (...) {
            error_ = std::current_exception();
            failed_.store(true);
        }
    }

    const std::string title_;
    const std::uint32_t width_px_;
    const std::uint32_t height_px_;
    const std::size_t pixelBytes_;
    std::array<std::vector<std::byte>, 3> buffers_;
    std::size_t filling_ = 0;        // producer thread only
    std::size_t showing_ = 1;        // window thread only
    std::size_t newest_ = 2;         // guarded by mutex_
    bool newestReady_ = false;       // guarded by mutex_
    std::mutex mutex_;
    std::condition_variable_any frameReady_;
    std::size_t copiedFrames_ = 0;   // producer thread only
    std::int64_t copyTotal_ns_ = 0;  // producer thread only
    std::int64_t copyLongest_ns_ = 0;  // producer thread only
    std::atomic<bool> escPressed_{false};
    std::atomic<bool> failed_{false};
    std::exception_ptr error_;  // written by the window thread, read after join
    ViewStats stats_;           // shown-frame figures, written by the window thread, read after join
    std::jthread thread_;       // last: started at the end of the constructor, stops first
};

void PrintRecord(std::ostream& out, std::size_t index, const FrameRecord& record)
{
    out << "    [" << index << "] " << (record.succeeded ? "ok    " : "failed")
        << "  block " << record.block_id
        << "  camera " << record.t_ticks_camera << " ticks"
        << "  laptop " << record.t_ns_host_steady << " ns\n";
}

// Prints what the run showed, to the console or a recording's notes. Returns 0
// if every frame arrived (and was saved, if recording), 3 if any was lost,
// failed or not saved. A replay reports the recording's saved fields, so its
// figures repeat the recording's own.
int Report(std::ostream& out, const std::vector<FrameRecord>& records, const RunSummary& summary)
{
    std::size_t received = 0;
    std::size_t invalidIds = 0;
    std::size_t outOfOrderIds = 0;
    std::size_t zeroTimestamps = 0;
    std::size_t nonIncreasingTimestamps = 0;
    std::uint64_t missingIds = 0;
    std::uint64_t shortestInterval = std::numeric_limits<std::uint64_t>::max();
    std::uint64_t longestInterval = 0;
    const FrameRecord* first = nullptr;
    const FrameRecord* previous = nullptr;

    for (const FrameRecord& record : records) {
        if (!record.succeeded) {
            continue;
        }
        ++received;
        if (record.block_id == kInvalidBlockId) {
            ++invalidIds;
        }
        if (record.t_ticks_camera == 0) {
            ++zeroTimestamps;
        }
        if (previous == nullptr) {
            first = &record;
        } else {
            if (record.block_id != kInvalidBlockId && previous->block_id != kInvalidBlockId) {
                if (record.block_id > previous->block_id) {
                    missingIds += record.block_id - previous->block_id - 1;
                } else {
                    ++outOfOrderIds;
                }
            }
            if (record.t_ticks_camera > previous->t_ticks_camera) {
                const std::uint64_t interval = record.t_ticks_camera - previous->t_ticks_camera;
                shortestInterval = std::min(shortestInterval, interval);
                longestInterval = std::max(longestInterval, interval);
            } else {
                ++nonIncreasingTimestamps;
            }
        }
        previous = &record;
    }

    out << std::fixed << std::setprecision(3)
        << "\nResults: " << records.size() << " grab results, " << received
        << " frames received, " << summary.failedGrabs << " failed grabs\n";
    if (!summary.grabError.empty()) {
        out << "  stopped by an error: " << summary.grabError << '\n';
    }
    if (summary.stoppedEarly) {
        out << "  stopped early with Esc\n";
    }
    if (summary.failedGrabs > 0) {
        out << "  first failure: code 0x" << std::hex << summary.firstFailureCode << std::dec
            << ", " << summary.firstFailureText << '\n';
    }
    if (received == 0) {
        out << "  no frame received\n";
    } else {
        const FrameRecord& last = *previous;
        out << "  image " << summary.width << " x " << summary.height << ", "
            << summary.payloadBytes << " bytes\n"
            << "  block IDs: first " << first->block_id << ", last " << last.block_id
            << ", missing " << missingIds << ", out of order " << outOfOrderIds
            << ", invalid " << invalidIds << '\n';
        if (received >= 2) {
            const double frameGaps = static_cast<double>(received - 1);
            const double hostSpan_ns =
                static_cast<double>(last.t_ns_host_steady - first->t_ns_host_steady);
            out << "  frame rate, laptop clock: " << frameGaps / (hostSpan_ns * 1e-9) << " fps\n";
            if (summary.viewRequested) {
                const ViewStats& shown = summary.view;
                out << "  live view: " << shown.shownFrames << " frames shown";
                if (shown.shownFrames >= 2) {
                    out << ", " << static_cast<double>(shown.shownFrames - 1)
                                       / (static_cast<double>(shown.showSpan_ns) * 1e-9)
                        << " fps (laptop clock)";
                }
                if (shown.shownFrames > 0) {
                    out << "; convert, shrink and show: average "
                        << static_cast<double>(shown.showTotal_ns) / static_cast<double>(shown.shownFrames) * 1e-6
                        << " ms, longest " << static_cast<double>(shown.showLongest_ns) * 1e-6
                        << " ms; longest gap between shown frames "
                        << static_cast<double>(shown.longestShowGap_ns) * 1e-6 << " ms";
                }
                if (shown.copiedFrames > 0) {
                    out << "; copy for the window: average "
                        << static_cast<double>(shown.copyTotal_ns) / static_cast<double>(shown.copiedFrames) * 1e-6
                        << " ms, longest " << static_cast<double>(shown.copyLongest_ns) * 1e-6 << " ms";
                }
                out << '\n';
            }
            if (zeroTimestamps > 0 || nonIncreasingTimestamps > 0) {
                out << "  camera timestamps: " << zeroTimestamps << " zero, "
                    << nonIncreasingTimestamps << " not increasing; camera-clock figures not computed\n";
            } else {
                const double cameraSpan_ticks =
                    static_cast<double>(last.t_ticks_camera - first->t_ticks_camera);
                out << "  frame rate, camera clock: " << frameGaps / (cameraSpan_ticks * 1e-9)
                    << " fps (if 1 tick = 1 ns)\n"
                    << "  frame interval, camera clock: shortest "
                    << static_cast<double>(shortestInterval) * 1e-6 << " ms, longest "
                    << static_cast<double>(longestInterval) * 1e-6 << " ms (if 1 tick = 1 ns)\n"
                    << std::setprecision(6)
                    << "  clock ratio (camera ticks per laptop ns): " << cameraSpan_ticks / hostSpan_ns << '\n'
                    << std::setprecision(3);
            }
        }
    }
    if (summary.replay) {
        out << "  pylon counters: not applicable (replay)\n";
        const ReplayStats& replay = summary.replayStats;
        out << "  replay: " << replay.handedOver << " frames handed over, pace " << PaceText(summary.pace);
        if (replay.handedOver >= 2) {
            out << ", " << static_cast<double>(replay.handedOver - 1)
                               / (static_cast<double>(replay.lastHandover_ns - replay.firstHandover_ns) * 1e-9)
                << " fps (laptop clock)";
        }
        if (replay.handedOver > 0) {
            out << "; read per frame average "
                << static_cast<double>(replay.readTotal_ns) / static_cast<double>(replay.handedOver) * 1e-6
                << " ms, longest " << static_cast<double>(replay.readLongest_ns) * 1e-6 << " ms";
            if (summary.pace == Pace::Recorded) {
                out << "; late against the recorded pace: average "
                    << static_cast<double>(replay.lateTotal_ns) / static_cast<double>(replay.handedOver) * 1e-6
                    << " ms, longest " << static_cast<double>(replay.lateLongest_ns) * 1e-6 << " ms";
            }
        }
        out << '\n';
    } else {
        out << "  pylon counters: missed frames " << summary.missedFrames
            << ", failed buffers " << summary.failedBuffers
            << ", resynchronizations " << summary.resynchronizations
            << ", out of memory " << summary.outOfMemory
            << ", total buffers " << summary.totalBuffers << '\n'
            << "  camera temperature: at the start " << summary.temperatureStart << ", at the end "
            << summary.temperatureEnd << '\n';
    }
    if (summary.recordRequested) {
        const recording::RecordStats& saved = summary.record;
        out << "  recording: " << saved.framesWritten << " frames written, " << saved.fileBytes << " bytes in "
            << summary.recordFile.string() << "; highest slot use " << saved.highestSlotsInUse << " of "
            << recording::kSlots;
        if (saved.framesWritten > 0) {
            out << "; write time per frame average "
                << static_cast<double>(saved.writeTotal_ns) / static_cast<double>(saved.framesWritten) * 1e-6
                << " ms, longest " << static_cast<double>(saved.writeLongest_ns) * 1e-6 << " ms (laptop clock)";
        }
        out << '\n';
    }

    const std::size_t shown = std::min<std::size_t>(3, records.size());
    out << "  first and last grab results:\n";
    for (std::size_t i = 0; i < shown; ++i) {
        PrintRecord(out, i, records[i]);
    }
    if (records.size() > 2 * shown) {
        out << "    ...\n";
    }
    for (std::size_t i = std::max(shown, records.size() - shown); i < records.size(); ++i) {
        PrintRecord(out, i, records[i]);
    }

    if (!summary.grabError.empty()) {
        out << "Grab stopped by an error (exit code 2)\n";
        return kExitError;
    }
    const bool notSaved = summary.recordRequested && summary.record.framesWritten != received;
    const bool lost = summary.failedGrabs > 0 || missingIds > 0 || outOfOrderIds > 0 || invalidIds > 0
                      || summary.missedFrames > 0 || summary.failedBuffers > 0
                      || summary.resynchronizations > 0 || summary.outOfMemory > 0 || notSaved;
    if (summary.replay) {
        out << (lost ? "Frames missing in the recording, or not saved (exit code 3)\n"
                     : summary.recordRequested ? "Every frame replayed and saved (exit code 0)\n"
                                               : "Every frame replayed (exit code 0)\n");
    } else if (summary.recordRequested) {
        out << (lost ? "Frames were lost, failed or not saved (exit code 3)\n"
                     : "Every frame received and saved (exit code 0)\n");
    } else {
        out << (lost ? "Frames were lost or failed (exit code 3)\n" : "Every frame received (exit code 0)\n");
    }
    return lost ? kExitFramesLost : kExitOk;
}

// The code every frame goes through, from a camera or from a recording.
struct FrameUsers {
    std::vector<FrameRecord> records;  // every grab result, for the report; reserved before the first frame
    std::optional<recording::Recorder> recorder;
    std::optional<LiveView> view;      // last: stops first
};

// Every frame goes through here, from the camera or from a recording ("the same
// code as the live feed", roadmap M2, Replay): it is listed for the report, saved
// if recording and offered to the window if viewing. A failed grab has no image
// and is only listed. Returns false when the run must stop: Esc, or the writer or
// the window failed.
bool PassOn(const FrameView& frame, FrameUsers& users, RunSummary& summary)
{
    users.records.push_back(frame.record);
    if (!frame.record.succeeded) {
        return true;
    }
    if (summary.payloadBytes == 0) {
        summary.width = frame.width_px;
        summary.height = frame.height_px;
        summary.payloadBytes = frame.pixelBytes;
    }
    if (users.recorder) {
        users.recorder->Save(frame);  // waits only if all slots are full
        if (users.recorder->Failed()) {
            return false;  // Finish() re-throws the writer's error
        }
    }
    if (users.view) {
        users.view->Offer(frame);
        if (users.view->EscPressed()) {
            summary.stoppedEarly = true;
            return false;
        }
        if (users.view->Failed()) {
            return false;  // Finish() re-throws the window thread's error
        }
    }
    return true;
}

// The three files of one camera's recording in its folder.
struct RecordingFiles {
    std::filesystem::path raw;       // frames
    std::filesystem::path settings;  // camera settings, .pfs
    std::filesystem::path notes;     // notes and report, .txt
};

// Creates the folder if needed, checks that none of the camera's three files is
// there already, and starts the recorder. The caller writes the .pfs and notes.
RecordingFiles StartRecording(FrameUsers& users, const std::filesystem::path& folder, const std::string& serial,
                              std::uint32_t width_px, std::uint32_t height_px, const std::string& pixelFormat,
                              std::size_t pixelBytes, std::size_t frames)
{
    std::filesystem::create_directories(folder);
    const RecordingFiles files{folder / (serial + ".raw"), folder / (serial + ".pfs"), folder / (serial + ".txt")};
    for (const std::filesystem::path& file : {files.raw, files.settings, files.notes}) {
        if (std::filesystem::exists(file)) {
            throw std::runtime_error(file.string() + " already exists; record into a new folder");
        }
    }
    users.recorder.emplace(files.raw, serial, width_px, height_px, pixelFormat, pixelBytes, frames);
    std::cout << "Recording " << frames << " frames (" << std::fixed << std::setprecision(1)
              << static_cast<double>(users.recorder->PlannedBytes()) / (1024.0 * 1024.0 * 1024.0) << " GiB) to "
              << folder.string() << '\n';
    return files;
}

// <serial>.txt: the heading the caller wrote (what a recording needs besides its
// frames), then the same report as the console.
void WriteNotes(const std::filesystem::path& notesFile, const std::string& heading,
                const std::vector<FrameRecord>& records, const RunSummary& summary)
{
    std::ofstream notes(notesFile);
    if (!notes) {
        throw std::runtime_error("cannot create " + notesFile.string());
    }
    notes << heading;
    Report(notes, records, summary);
    notes.close();
    if (!notes) {
        throw std::runtime_error("writing " + notesFile.string() + " failed");
    }
}

// The lighting a recording's notes give, for the notes of its replay (D-30).
std::string LightingFromNotes(const std::filesystem::path& notesFile)
{
    std::ifstream notes(notesFile);
    if (!notes) {
        throw std::runtime_error("cannot open " + notesFile.string() + ", the recording's notes, to copy its lighting");
    }
    const std::string prefix = "lighting: ";
    for (std::string line; std::getline(notes, line);) {
        if (line.starts_with(prefix)) {
            return line.substr(prefix.size());
        }
    }
    throw std::runtime_error(notesFile.string() + " has no 'lighting: ' line to copy");
}

// Program 2: opens one camera, loads its settings, grabs the frames, then reports.
int GrabAndReport(Pylon::CTlFactory& factory, const Request& request)
{
    Pylon::CDeviceInfo wanted;
    wanted.SetDeviceClass(Pylon::BaslerUsbDeviceClass).SetSerialNumber(request.serial.c_str());
    // Throws if no camera has this serial number.
    Pylon::CBaslerUniversalInstantCamera camera(factory.CreateFirstDevice(wanted));
    camera.Open();  // throws if another program, for example pylon Viewer, has the camera
    std::cout << "\nOpened camera serial " << camera.GetDeviceInfo().GetSerialNumber()
              << ", name " << camera.GetDeviceInfo().GetUserDefinedName() << '\n';

    Pylon::CFeaturePersistence::Load(request.settingsFile.c_str(), &camera.GetNodeMap(), true);
    std::cout << "Settings loaded and validated from " << request.settingsFile << '\n';
    // Read once, now that the camera answers: the recording's notes reuse this text after the grab,
    // when a camera stopped by an error may no longer answer and the notes would otherwise be lost.
    std::ostringstream settingsText;
    PrintSettings(settingsText, camera);
    std::cout << settingsText.str();

    const std::string pixelFormat = camera.PixelFormat.ToString().c_str();
    if (request.view && pixelFormat != "BayerRG8") {
        throw std::runtime_error("--view converts BayerRG8 frames only, but the camera is set to " + pixelFormat);
    }
    const auto width_px = static_cast<std::uint32_t>(camera.Width.GetValue());
    const auto height_px = static_cast<std::uint32_t>(camera.Height.GetValue());

    RunSummary summary;
    summary.viewRequested = request.view;
    summary.recordRequested = !request.recordFolder.empty();
    summary.temperatureStart = TemperatureText(camera);
    FrameUsers users;
    users.records.reserve(request.frames);  // sized before grabbing: no memory is allocated per frame

    // Recording: <serial>.raw (frames), <serial>.pfs (settings as run) and <serial>.txt (notes and report).
    RecordingFiles files;
    if (summary.recordRequested) {
        files = StartRecording(users, request.recordFolder, request.serial, width_px, height_px, pixelFormat,
                               static_cast<std::size_t>(camera.PayloadSize.GetValue()), request.frames);
        summary.recordFile = files.raw;
        Pylon::CFeaturePersistence::Save(files.settings.string().c_str(), &camera.GetNodeMap());
    }

    // Program 3: the live window, on its own thread (D-46).
    if (request.view) {
        users.view.emplace("camera " + request.serial, width_px, height_px);
    }

    std::cout << "Grabbing " << request.frames << " frames; nothing is printed until the end.\n"
              << std::flush;
    const std::string started = StartedText();
    Pylon::CBaslerUniversalGrabResultPtr result;
    camera.StartGrabbing(Pylon::GrabStrategy_OneByOne);
    for (std::size_t i = 0; i < request.frames; ++i) {
        try {
            camera.RetrieveResult(kRetrieveTimeoutMs, result, Pylon::TimeoutHandling_ThrowException);
        }
        catch (const Pylon::GenericException& e) {
            // The grab stops here, but what arrived is still reported, shown and saved
            // (coding guide: report which camera and which frame; log 2026-12-04).
            summary.grabError = "camera " + request.serial + ", after " + std::to_string(i) + " grab results: "
                                + e.GetDescription();
            break;
        }
        FrameView frame;
        frame.record.t_ns_host_steady = Nanoseconds(std::chrono::steady_clock::now().time_since_epoch());
        frame.record.succeeded = result->GrabSucceeded();
        if (frame.record.succeeded) {
            frame.record.block_id = result->GetBlockID();
            frame.record.t_ticks_camera = result->GetTimeStamp();
            frame.width_px = result->GetWidth();
            frame.height_px = result->GetHeight();
            frame.pixels = static_cast<const std::byte*>(result->GetBuffer());  // lent while `result` holds it
            frame.pixelBytes = result->GetPayloadSize();
        } else {
            ++summary.failedGrabs;
            if (summary.failedGrabs == 1) {
                summary.firstFailureCode = result->GetErrorCode();
                summary.firstFailureText = result->GetErrorDescription().c_str();
            }
        }
        if (!PassOn(frame, users, summary)) {
            break;
        }
    }
    result.Release();  // hand the last buffer back before stopping
    if (users.view) {
        summary.view = users.view->Finish();
    }

    // pylon's counters, read while the stream is still open.
    auto& stream = camera.GetStreamGrabberParams();
    summary.missedFrames = stream.Statistic_Missed_Frame_Count.GetValue();
    summary.failedBuffers = stream.Statistic_Failed_Buffer_Count.GetValue();
    summary.resynchronizations = stream.Statistic_Resynchronization_Count.GetValue();
    summary.outOfMemory = stream.Statistic_Out_Of_Memory_Error_Count.GetValue();
    summary.totalBuffers = stream.Statistic_Total_Buffer_Count.GetValue();
    camera.StopGrabbing();
    try {
        summary.temperatureEnd = TemperatureText(camera);
    }
    catch (const Pylon::GenericException& e) {
        // After a stop by an error the camera may not answer; say so in the report rather than lose it.
        summary.temperatureEnd = std::string("could not be read: ") + e.GetDescription();
    }
    if (users.recorder) {
        // After the stop, so writing the last slots does not add to pylon's buffer count.
        summary.record = users.recorder->Finish();
        const Pylon::CDeviceInfo& info = camera.GetDeviceInfo();
        std::ostringstream heading;
        heading << VersionLine() << '\n'
                << "recording folder: " << request.recordFolder.string() << '\n'
                << "camera: " << info.GetModelName() << ", serial " << info.GetSerialNumber()
                << ", name " << info.GetUserDefinedName() << ", device version " << info.GetDeviceVersion() << '\n'
                << "settings file given: " << request.settingsFile
                << "; settings saved from the camera after loading: " << request.serial << ".pfs\n"
                << "lighting: " << request.lighting << '\n'
                << "started: " << started << '\n'
                << "frames: " << request.serial << ".raw, recording format version " << recording::kFormatVersion
                << " (layout in app/capture/README.md)\n\n";
        heading << settingsText.str();
        WriteNotes(files.notes, heading.str(), users.records, summary);
    }

    const int exitCode = Report(std::cout, users.records, summary);
    if (!summary.grabError.empty()) {
        std::cerr << "pylon error: " << summary.grabError << '\n';
    }
    return exitCode;
}

// Replay: feeds a recording through PassOn, the same code as the camera's frames,
// at the recorded pace or as fast as possible, then reports.
int ReplayAndReport(const Request& request)
{
    recording::Reader reader(request.replayFile);  // checks the file header and size
    const std::string serial = reader.CameraSerial();
    const std::string pixelFormat = reader.PixelFormat();
    const auto frames = static_cast<std::size_t>(reader.FrameCount());
    std::cout << "\nReplaying " << request.replayFile.string() << ": " << frames << " frames from camera " << serial
              << ", " << reader.Width() << " x " << reader.Height() << ' ' << pixelFormat << ", pace "
              << PaceText(request.pace) << '\n';
    if (request.view && pixelFormat != "BayerRG8") {
        throw std::runtime_error("--view converts BayerRG8 frames only, but the recording is " + pixelFormat);
    }

    RunSummary summary;
    summary.viewRequested = request.view;
    summary.recordRequested = !request.recordFolder.empty();
    summary.replay = true;
    summary.pace = request.pace;
    FrameUsers users;
    users.records.reserve(frames);

    // Recording a replay: the settings file and the lighting come from the source recording.
    const std::filesystem::path sourceSettings = std::filesystem::path(request.replayFile).replace_extension(".pfs");
    const std::filesystem::path sourceNotes = std::filesystem::path(request.replayFile).replace_extension(".txt");
    RecordingFiles files;
    std::string lighting;
    if (summary.recordRequested) {
        lighting = LightingFromNotes(sourceNotes);
        files = StartRecording(users, request.recordFolder, serial, reader.Width(), reader.Height(), pixelFormat,
                               reader.PixelBytes(), frames);
        summary.recordFile = files.raw;
        std::filesystem::copy_file(sourceSettings, files.settings);  // never overwrites; throws if the source has none
    }
    if (request.view) {
        users.view.emplace("replay " + serial, reader.Width(), reader.Height());
    }

    std::cout << "Replaying; nothing is printed until the end.\n" << std::flush;
    const std::string started = StartedText();
    ReplayStats& replay = summary.replayStats;
    std::chrono::steady_clock::time_point replayStart{};
    std::int64_t firstArrival_ns = 0;
    for (std::size_t k = 0; k < frames; ++k) {
        const auto readStart = std::chrono::steady_clock::now();
        const FrameView frame = reader.Read();  // checks the frame index; pixels valid until the next Read()
        const auto readEnd = std::chrono::steady_clock::now();
        const std::int64_t read_ns = Nanoseconds(readEnd - readStart);
        replay.readTotal_ns += read_ns;
        replay.readLongest_ns = std::max(replay.readLongest_ns, read_ns);

        if (request.pace == Pace::Recorded) {
            // Frame k is due at its saved arrival time, counted from the first frame's,
            // on the laptop steady clock. This waits for a clock, not for another thread.
            if (k == 0) {
                replayStart = readEnd;
                firstArrival_ns = frame.record.t_ns_host_steady;
            }
            const auto due = replayStart + std::chrono::nanoseconds(frame.record.t_ns_host_steady - firstArrival_ns);
            std::this_thread::sleep_until(due);
            const std::int64_t late_ns = Nanoseconds(std::chrono::steady_clock::now() - due);
            replay.lateTotal_ns += late_ns;
            replay.lateLongest_ns = std::max(replay.lateLongest_ns, late_ns);
        }
        const std::int64_t handover_ns = Nanoseconds(std::chrono::steady_clock::now().time_since_epoch());
        if (replay.handedOver == 0) {
            replay.firstHandover_ns = handover_ns;
        }
        replay.lastHandover_ns = handover_ns;
        ++replay.handedOver;
        if (!PassOn(frame, users, summary)) {
            break;
        }
    }
    if (users.view) {
        summary.view = users.view->Finish();
    }
    if (users.recorder) {
        summary.record = users.recorder->Finish();
        std::ostringstream heading;
        heading << VersionLine() << '\n'
                << "recording folder: " << request.recordFolder.string() << '\n'
                << "replay of: " << request.replayFile.string() << ", pace " << PaceText(request.pace) << '\n'
                << "camera: serial " << serial << '\n'
                << "settings and lighting: copied from " << sourceSettings.filename().string() << " and "
                << sourceNotes.filename().string() << " of the source recording\n"
                << "lighting: " << lighting << '\n'
                << "started: " << started << '\n'
                << "frames: " << serial << ".raw, recording format version " << recording::kFormatVersion
                << " (layout in app/capture/README.md)\n";
        WriteNotes(files.notes, heading.str(), users.records, summary);
    }

    return Report(std::cout, users.records, summary);
}

// Lists the cameras and grabs, or replays. Catches pylon errors here, while pylon
// is still running: an error object from a pylon library must be gone before
// pylon shuts down, or the program crashes on exit (log 2026-12-03).
int Run(const std::optional<Request>& request)
{
    try {
        std::cout << VersionLine() << '\n';
        if (request && request->Replay()) {
            return ReplayAndReport(*request);  // no camera needed
        }

        Pylon::CTlFactory& factory = Pylon::CTlFactory::GetInstance();
        if (ListCameras(factory) == 0) {
            std::cerr << "No camera found. Check that each camera is on a USB 3 port with its cable "
                         "seated, and that pylon Viewer sees it.\n";
            return kExitNoCamera;
        }
        if (!request) {
            return kExitOk;
        }
        return GrabAndReport(factory, *request);
    }
    catch (const Pylon::GenericException& e) {
        std::cerr << "pylon error: " << e.GetDescription() << '\n';
        return kExitError;
    }
}

}  // namespace

int main(int argc, char* argv[])
{
    try {
        const std::optional<Request> request = ParseArguments(argc, argv);
        Pylon::PylonAutoInitTerm pylonRuntime;  // starts pylon here; stops it when main returns
        return Run(request);
    }
    catch (const UsageError& e) {
        std::cerr << "error: " << e.what() << "\n\n" << kUsage;
        return kExitError;
    }
    catch (const Pylon::GenericException& e) {
        std::cerr << "pylon error: " << e.GetDescription() << '\n';
        return kExitError;
    }
    catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return kExitError;
    }
}
