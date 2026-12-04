// capture: roadmap M2, Programs 1 to 3.
// Program 1: lists the Basler cameras that pylon can see, without opening them.
// Program 2: with --serial, --settings and --frames, opens one camera, loads its
// settings file, grabs that many frames and reports frame numbers, timestamps,
// frame rate and lost frames. Nothing is printed while grabbing.
// Program 3: with --view as well, shows the frames in a 960 x 540 window while
// still recording every frame; Esc in the window stops early.
// Recording: with --record and --lighting as well, saves every received frame
// with its D-34 fields in <folder>/<serial>.raw, the camera's settings in
// <serial>.pfs and the notes and report in <serial>.txt (recording.h).
// Exit codes: 0 done (with a grab: every frame received, and saved if recording),
// 1 no camera found, 2 error, 3 grab finished but frames were lost, failed or not saved.

#include <pylon/PylonIncludes.h>
#include <pylon/BaslerUniversalInstantCamera.h>
#include <pylon/FeaturePersistence.h>

#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

#include <algorithm>
#include <atomic>
#include <charconv>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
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
    "                             --record saves every frame in <folder>, noting the lighting\n";

// A wrong or missing command-line argument.
struct UsageError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

// What to grab, from the command line.
struct GrabRequest {
    std::string serial;
    std::string settingsFile;
    std::size_t frames = 0;
    bool view = false;
    std::filesystem::path recordFolder;  // empty: no recording
    std::string lighting;                // required with recordFolder (D-30)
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

// No arguments: list only. Otherwise all three grab arguments must be given.
std::optional<GrabRequest> ParseArguments(int argc, char* argv[])
{
    if (argc == 1) {
        return std::nullopt;
    }
    GrabRequest request;
    for (int i = 1; i < argc; ++i) {
        const std::string name = argv[i];
        if (name == "--view") {
            request.view = true;
            continue;
        }
        if (name != "--serial" && name != "--settings" && name != "--frames" && name != "--record"
            && name != "--lighting") {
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
        } else {
            request.lighting = value;
        }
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

using recording::FrameRecord;

// What the window thread measured, laptop steady clock.
struct ViewStats {
    std::size_t shownFrames = 0;
    std::int64_t showTotal_ns = 0;       // convert + shrink + show, summed
    std::int64_t showLongest_ns = 0;     // the slowest single shown frame
    std::int64_t longestShowGap_ns = 0;  // longest time between two shown frames
    std::int64_t showSpan_ns = 0;        // first shown frame to last shown frame
};

std::int64_t Nanoseconds(std::chrono::steady_clock::duration d)
{
    return std::chrono::duration_cast<std::chrono::nanoseconds>(d).count();
}

// What the grab loop saw, plus pylon's lost-frame counters for the camera's USB stream.
struct GrabSummary {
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
};

// Owns the live window: opens it, and closes it however the grab ends.
struct ViewWindow {
    explicit ViewWindow(const std::string& title) : name(title) { cv::namedWindow(name, cv::WINDOW_AUTOSIZE); }
    ~ViewWindow() { cv::destroyWindow(name); }
    ViewWindow(const ViewWindow&) = delete;
    ViewWindow& operator=(const ViewWindow&) = delete;
    const std::string name;
};

// The live window on its own thread (D-46). The grab loop offers each new frame
// through a one-place slot and never waits for the window, so moving or resizing
// the window cannot hold up capture (log 2026-12-03). Ownership: the slot is
// shared and guarded by the mutex; the window, its images and the statistics
// belong to the window thread until Finish() has joined it.
class LiveView {
public:
    explicit LiveView(std::string title)
        : title_(std::move(title)), thread_([this](std::stop_token stop) { RunWindow(stop); })
    {
    }

    // Grab thread: hands over the newest frame. A frame the window has not taken
    // yet is replaced, and its buffer goes back to pylon.
    void Offer(const Pylon::CBaslerUniversalGrabResultPtr& frame)
    {
        {
            std::lock_guard lock(mutex_);
            slot_ = frame;
        }
        frameReady_.notify_one();
    }

    bool EscPressed() const { return escPressed_.load(); }
    bool Failed() const { return failed_.load(); }

    // Grab thread: stops the window thread, waits for it, and returns what it
    // measured. Re-throws an error the window thread hit.
    ViewStats Finish()
    {
        thread_.request_stop();
        thread_.join();
        slot_.Release();
        if (error_) {
            std::rethrow_exception(error_);
        }
        return stats_;
    }

private:
    void RunWindow(std::stop_token stop)
    {
        try {
            const ViewWindow window(title_);
            cv::Mat bgrFull;  // 3840 x 2160 colour, allocated on the first frame
            cv::Mat bgrView;  // 960 x 540 colour, what the window shows
            std::chrono::steady_clock::time_point firstShowStart{};
            std::chrono::steady_clock::time_point lastShowStart{};
            for (;;) {
                Pylon::CBaslerUniversalGrabResultPtr frame;
                {
                    std::unique_lock lock(mutex_);
                    if (!frameReady_.wait(lock, stop, [this] { return slot_.IsValid(); })) {
                        break;  // stop requested and no frame waiting
                    }
                    frame = slot_;
                    slot_.Release();
                }
                const auto showStart = std::chrono::steady_clock::now();
                // Wraps pylon's buffer without copying: valid only while `frame` holds it.
                const cv::Mat bayer(static_cast<int>(frame->GetHeight()), static_cast<int>(frame->GetWidth()),
                                    CV_8UC1, frame->GetBuffer());
                cv::cvtColor(bayer, bgrFull, cv::COLOR_BayerRGGB2BGR);
                frame.Release();  // the pixels are in bgrFull now: hand the buffer back to pylon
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
    std::mutex mutex_;
    std::condition_variable_any frameReady_;
    Pylon::CBaslerUniversalGrabResultPtr slot_;  // guarded by mutex_
    std::atomic<bool> escPressed_{false};
    std::atomic<bool> failed_{false};
    std::exception_ptr error_;  // written by the window thread, read after join
    ViewStats stats_;           // written by the window thread, read after join
    std::jthread thread_;       // last: starts after everything above exists, stops first
};

void PrintRecord(std::ostream& out, std::size_t index, const FrameRecord& record)
{
    out << "    [" << index << "] " << (record.succeeded ? "ok    " : "failed")
        << "  block " << record.block_id
        << "  camera " << record.t_ticks_camera << " ticks"
        << "  laptop " << record.t_ns_host_steady << " ns\n";
}

// Prints what the grab showed, to the console or a recording's notes. Returns 0
// if every frame arrived (and was saved, if recording), 3 if any was lost,
// failed or not saved.
int Report(std::ostream& out, const std::vector<FrameRecord>& records, const GrabSummary& summary)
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
    out << "  pylon counters: missed frames " << summary.missedFrames
        << ", failed buffers " << summary.failedBuffers
        << ", resynchronizations " << summary.resynchronizations
        << ", out of memory " << summary.outOfMemory
        << ", total buffers " << summary.totalBuffers << '\n';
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

    const bool notSaved = summary.recordRequested && summary.record.framesWritten != received;
    const bool lost = summary.failedGrabs > 0 || missingIds > 0 || outOfOrderIds > 0 || invalidIds > 0
                      || summary.missedFrames > 0 || summary.failedBuffers > 0
                      || summary.resynchronizations > 0 || summary.outOfMemory > 0 || notSaved;
    if (summary.recordRequested) {
        out << (lost ? "Frames were lost, failed or not saved (exit code 3)\n"
                     : "Every frame received and saved (exit code 0)\n");
    } else {
        out << (lost ? "Frames were lost or failed (exit code 3)\n" : "Every frame received (exit code 0)\n");
    }
    return lost ? kExitFramesLost : kExitOk;
}

// <serial>.txt: what a recording needs besides its frames and settings, then the
// same settings and report as the console.
void WriteNotes(const std::filesystem::path& notesFile, const GrabRequest& request,
                Pylon::CBaslerUniversalInstantCamera& camera, const std::string& started,
                const std::vector<FrameRecord>& records, const GrabSummary& summary)
{
    std::ofstream notes(notesFile);
    if (!notes) {
        throw std::runtime_error("cannot create " + notesFile.string());
    }
    const Pylon::CDeviceInfo& info = camera.GetDeviceInfo();
    notes << VersionLine() << '\n'
          << "recording folder: " << request.recordFolder.string() << '\n'
          << "camera: " << info.GetModelName() << ", serial " << info.GetSerialNumber()
          << ", name " << info.GetUserDefinedName() << ", device version " << info.GetDeviceVersion() << '\n'
          << "settings file given: " << request.settingsFile << "; settings saved from the camera after loading: "
          << request.serial << ".pfs\n"
          << "lighting: " << request.lighting << '\n'
          << "started: " << started << '\n'
          << "frames: " << request.serial << ".raw, recording format version " << recording::kFormatVersion
          << " (layout in app/capture/README.md)\n\n";
    PrintSettings(notes, camera);
    Report(notes, records, summary);
    notes.close();
    if (!notes) {
        throw std::runtime_error("writing " + notesFile.string() + " failed");
    }
}

// Program 2: opens one camera, loads its settings, grabs the frames, then reports.
int GrabAndReport(Pylon::CTlFactory& factory, const GrabRequest& request)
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
    PrintSettings(std::cout, camera);

    if (request.view && camera.PixelFormat.ToString() != "BayerRG8") {
        throw std::runtime_error("--view converts BayerRG8 frames only, but the camera is set to "
                                 + std::string(camera.PixelFormat.ToString().c_str()));
    }

    std::vector<FrameRecord> records;
    records.reserve(request.frames);  // sized before grabbing: no memory is allocated per frame
    GrabSummary summary;
    summary.viewRequested = request.view;
    summary.recordRequested = !request.recordFolder.empty();

    // Recording: <serial>.raw (frames), <serial>.pfs (settings as run) and
    // <serial>.txt (notes and report) in the folder; none may exist already.
    std::optional<recording::Recorder> recorder;
    std::filesystem::path notesFile;
    if (summary.recordRequested) {
        std::filesystem::create_directories(request.recordFolder);
        summary.recordFile = request.recordFolder / (request.serial + ".raw");
        const std::filesystem::path settingsCopy = request.recordFolder / (request.serial + ".pfs");
        notesFile = request.recordFolder / (request.serial + ".txt");
        for (const std::filesystem::path& file : {summary.recordFile, settingsCopy, notesFile}) {
            if (std::filesystem::exists(file)) {
                throw std::runtime_error(file.string() + " already exists; record into a new folder");
            }
        }
        recorder.emplace(summary.recordFile, request.serial, static_cast<std::uint32_t>(camera.Width.GetValue()),
                         static_cast<std::uint32_t>(camera.Height.GetValue()),
                         std::string(camera.PixelFormat.ToString().c_str()),
                         static_cast<std::size_t>(camera.PayloadSize.GetValue()), request.frames);
        Pylon::CFeaturePersistence::Save(settingsCopy.string().c_str(), &camera.GetNodeMap());
        std::cout << "Recording " << request.frames << " frames (" << std::fixed << std::setprecision(1)
                  << static_cast<double>(recorder->PlannedBytes()) / (1024.0 * 1024.0 * 1024.0) << " GiB) to "
                  << request.recordFolder.string() << '\n';
    }

    // Program 3: the live window, on its own thread (D-46).
    std::optional<LiveView> view;
    if (request.view) {
        view.emplace("camera " + request.serial);
    }

    std::cout << "Grabbing " << request.frames << " frames; nothing is printed until the end.\n"
              << std::flush;
    // When the grab started, on both clocks, for the recording's notes.
    const std::string started = std::format(
        "{:%Y-%m-%dT%H:%M:%SZ} (UTC wall clock); {} ns (laptop steady clock)",
        std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now()),
        Nanoseconds(std::chrono::steady_clock::now().time_since_epoch()));
    Pylon::CBaslerUniversalGrabResultPtr result;
    camera.StartGrabbing(Pylon::GrabStrategy_OneByOne);
    for (std::size_t i = 0; i < request.frames; ++i) {
        camera.RetrieveResult(kRetrieveTimeoutMs, result, Pylon::TimeoutHandling_ThrowException);
        FrameRecord record;
        record.t_ns_host_steady = std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count();
        record.succeeded = result->GrabSucceeded();
        if (record.succeeded) {
            record.block_id = result->GetBlockID();
            record.t_ticks_camera = result->GetTimeStamp();
            if (summary.payloadBytes == 0) {
                summary.width = result->GetWidth();
                summary.height = result->GetHeight();
                summary.payloadBytes = result->GetPayloadSize();
            }
        } else {
            ++summary.failedGrabs;
            if (summary.failedGrabs == 1) {
                summary.firstFailureCode = result->GetErrorCode();
                summary.firstFailureText = result->GetErrorDescription().c_str();
            }
        }
        records.push_back(record);

        if (recorder && record.succeeded) {
            recorder->Save(result, record);  // waits only if all slots are full
            if (recorder->Failed()) {
                break;  // Finish() below re-throws the writer's error
            }
        }
        if (view) {
            if (record.succeeded) {
                view->Offer(result);
            }
            if (view->EscPressed()) {
                summary.stoppedEarly = true;
                break;
            }
            if (view->Failed()) {
                break;  // Finish() below re-throws the window thread's error
            }
        }
    }
    result.Release();  // hand the last buffer back before stopping
    if (view) {
        summary.view = view->Finish();  // window thread stopped, every frame handed back
    }

    // pylon's counters, read while the stream is still open.
    auto& stream = camera.GetStreamGrabberParams();
    summary.missedFrames = stream.Statistic_Missed_Frame_Count.GetValue();
    summary.failedBuffers = stream.Statistic_Failed_Buffer_Count.GetValue();
    summary.resynchronizations = stream.Statistic_Resynchronization_Count.GetValue();
    summary.outOfMemory = stream.Statistic_Out_Of_Memory_Error_Count.GetValue();
    summary.totalBuffers = stream.Statistic_Total_Buffer_Count.GetValue();
    camera.StopGrabbing();
    if (recorder) {
        // After the stop, so writing the last slots does not add to pylon's buffer count.
        summary.record = recorder->Finish();
        WriteNotes(notesFile, request, camera, started, records, summary);
    }

    return Report(std::cout, records, summary);
}

// Lists the cameras and, if asked, grabs. Catches pylon errors here, while pylon
// is still running: an error object from a pylon library must be gone before
// pylon shuts down, or the program crashes on exit (log 2026-12-03).
int Run(const std::optional<GrabRequest>& request)
{
    try {
        std::cout << VersionLine() << '\n';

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
        const std::optional<GrabRequest> request = ParseArguments(argc, argv);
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
