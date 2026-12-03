// capture: roadmap M2, Programs 1 and 2.
// Program 1: lists the Basler cameras that pylon can see, without opening them.
// Program 2: with --serial, --settings and --frames, opens one camera, loads its
// settings file, grabs that many frames and reports frame numbers, timestamps,
// frame rate and lost frames. Nothing is printed while grabbing.
// Exit codes: 0 done (with a grab: every frame received), 1 no camera found,
// 2 error, 3 grab finished but frames were lost or failed.

#include <pylon/PylonIncludes.h>
#include <pylon/BaslerUniversalInstantCamera.h>
#include <pylon/FeaturePersistence.h>

#include <algorithm>
#include <charconv>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

#include "build_info.h"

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

constexpr const char* kUsage =
    "usage:\n"
    "  capture                    list the cameras\n"
    "  capture --serial <serial> --settings <file.pfs> --frames <n>\n"
    "                             list the cameras, then grab n frames from one camera\n";

// A wrong or missing command-line argument.
struct UsageError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

// What to grab, from the command line.
struct GrabRequest {
    std::string serial;
    std::string settingsFile;
    std::size_t frames = 0;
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
    for (int i = 1; i < argc; i += 2) {
        const std::string name = argv[i];
        if (i + 1 >= argc) {
            throw UsageError("missing value after " + name);
        }
        const std::string value = argv[i + 1];
        if (name == "--serial") {
            request.serial = value;
        } else if (name == "--settings") {
            request.settingsFile = value;
        } else if (name == "--frames") {
            request.frames = ParseFrameCount(value);
        } else {
            throw UsageError("unknown argument " + name);
        }
    }
    if (request.serial.empty() || request.settingsFile.empty() || request.frames == 0) {
        throw UsageError("--serial, --settings and --frames are all needed to grab");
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

// Prints the camera settings in effect, so every run records its conditions.
void PrintSettings(Pylon::CBaslerUniversalInstantCamera& camera)
{
    std::cout << "Settings in effect:\n"
              << "  size " << camera.Width.GetValue() << " x " << camera.Height.GetValue()
              << ", pixel format " << camera.PixelFormat.ToString() << '\n'
              << "  exposure " << camera.ExposureTime.GetValue() << " us, gain "
              << camera.Gain.GetValue() << " dB\n"
              << "  frame-rate limit " << (camera.AcquisitionFrameRateEnable.GetValue() ? "on" : "off")
              << " (value " << camera.AcquisitionFrameRate.GetValue() << " fps)\n"
              << "  resulting frame rate ";
    // Both names apply to dart USB cameras in pylon's headers; print the one this camera has.
    if (camera.ResultingFrameRate.IsReadable()) {
        std::cout << camera.ResultingFrameRate.GetValue() << " fps (ResultingFrameRate)\n";
    } else if (camera.BslResultingAcquisitionFrameRate.IsReadable()) {
        std::cout << camera.BslResultingAcquisitionFrameRate.GetValue()
                  << " fps (BslResultingAcquisitionFrameRate)\n";
    } else {
        std::cout << "not reported by this camera\n";
    }
    std::cout << "  throughput limit " << camera.DeviceLinkThroughputLimitMode.ToString() << '\n'
              << "  auto exposure " << camera.ExposureAuto.ToString()
              << ", auto gain " << camera.GainAuto.ToString()
              << ", auto white balance " << camera.BalanceWhiteAuto.ToString() << '\n'
              << "  grab buffers " << camera.MaxNumBuffer.GetValue() << '\n';
}

// One entry per grab result, kept in memory while grabbing (clock convention D-34).
struct FrameRecord {
    bool succeeded = false;
    std::uint64_t block_id = 0;         // frame sequence number from the camera (USB block ID)
    std::uint64_t t_ticks_camera = 0;   // exposure start, camera clock, camera ticks
    std::int64_t t_ns_host_steady = 0;  // arrival in this program, laptop steady clock, ns
};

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
};

void PrintRecord(std::size_t index, const FrameRecord& record)
{
    std::cout << "    [" << index << "] " << (record.succeeded ? "ok    " : "failed")
              << "  block " << record.block_id
              << "  camera " << record.t_ticks_camera << " ticks"
              << "  laptop " << record.t_ns_host_steady << " ns\n";
}

// Prints what the grab showed. Returns 0 if every frame arrived, 3 if any was
// lost or failed.
int Report(const std::vector<FrameRecord>& records, const GrabSummary& summary)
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

    std::cout << std::fixed << std::setprecision(3)
              << "\nResults: " << records.size() << " grab results, " << received
              << " frames received, " << summary.failedGrabs << " failed grabs\n";
    if (summary.failedGrabs > 0) {
        std::cout << "  first failure: code 0x" << std::hex << summary.firstFailureCode << std::dec
                  << ", " << summary.firstFailureText << '\n';
    }
    if (received == 0) {
        std::cout << "  no frame received\n";
    } else {
        const FrameRecord& last = *previous;
        std::cout << "  image " << summary.width << " x " << summary.height << ", "
                  << summary.payloadBytes << " bytes\n"
                  << "  block IDs: first " << first->block_id << ", last " << last.block_id
                  << ", missing " << missingIds << ", out of order " << outOfOrderIds
                  << ", invalid " << invalidIds << '\n';
        if (received >= 2) {
            const double frameGaps = static_cast<double>(received - 1);
            const double hostSpan_ns =
                static_cast<double>(last.t_ns_host_steady - first->t_ns_host_steady);
            std::cout << "  frame rate, laptop clock: " << frameGaps / (hostSpan_ns * 1e-9) << " fps\n";
            if (zeroTimestamps > 0 || nonIncreasingTimestamps > 0) {
                std::cout << "  camera timestamps: " << zeroTimestamps << " zero, "
                          << nonIncreasingTimestamps << " not increasing; camera-clock figures not computed\n";
            } else {
                const double cameraSpan_ticks =
                    static_cast<double>(last.t_ticks_camera - first->t_ticks_camera);
                std::cout << "  frame rate, camera clock: " << frameGaps / (cameraSpan_ticks * 1e-9)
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
    std::cout << "  pylon counters: missed frames " << summary.missedFrames
              << ", failed buffers " << summary.failedBuffers
              << ", resynchronizations " << summary.resynchronizations
              << ", out of memory " << summary.outOfMemory
              << ", total buffers " << summary.totalBuffers << '\n';

    const std::size_t shown = std::min<std::size_t>(3, records.size());
    std::cout << "  first and last grab results:\n";
    for (std::size_t i = 0; i < shown; ++i) {
        PrintRecord(i, records[i]);
    }
    if (records.size() > 2 * shown) {
        std::cout << "    ...\n";
    }
    for (std::size_t i = std::max(shown, records.size() - shown); i < records.size(); ++i) {
        PrintRecord(i, records[i]);
    }

    const bool lost = summary.failedGrabs > 0 || missingIds > 0 || outOfOrderIds > 0 || invalidIds > 0
                      || summary.missedFrames > 0 || summary.failedBuffers > 0
                      || summary.resynchronizations > 0 || summary.outOfMemory > 0;
    std::cout << (lost ? "Frames were lost or failed (exit code 3)\n"
                       : "Every frame received (exit code 0)\n");
    return lost ? kExitFramesLost : kExitOk;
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
    PrintSettings(camera);

    std::vector<FrameRecord> records;
    records.reserve(request.frames);  // sized before grabbing: no memory is allocated per frame
    GrabSummary summary;

    std::cout << "Grabbing " << request.frames << " frames; nothing is printed until the end.\n"
              << std::flush;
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
    }
    result.Release();  // hand the last buffer back before stopping

    // pylon's counters, read while the stream is still open.
    auto& stream = camera.GetStreamGrabberParams();
    summary.missedFrames = stream.Statistic_Missed_Frame_Count.GetValue();
    summary.failedBuffers = stream.Statistic_Failed_Buffer_Count.GetValue();
    summary.resynchronizations = stream.Statistic_Resynchronization_Count.GetValue();
    summary.outOfMemory = stream.Statistic_Out_Of_Memory_Error_Count.GetValue();
    summary.totalBuffers = stream.Statistic_Total_Buffer_Count.GetValue();
    camera.StopGrabbing();

    return Report(records, summary);
}

// Lists the cameras and, if asked, grabs. Catches pylon errors here, while pylon
// is still running: an error object from a pylon library must be gone before
// pylon shuts down, or the program crashes on exit (log 2026-12-03).
int Run(const std::optional<GrabRequest>& request)
{
    try {
        std::cout << "capture | commit " << kGitCommit
                  << " | pylon " << Pylon::GetPylonVersionString() << '\n';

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
