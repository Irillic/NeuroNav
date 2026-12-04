// recording: the raw recording format (roadmap M2, Recording; format A, chosen by
// the user on 2026-12-04) and the writer that saves frames while grabbing.
// Byte layout, units and clocks: README.md, "Recording files".

#pragma once

#include <pylon/PylonIncludes.h>
#include <pylon/BaslerUniversalInstantCamera.h>

#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <filesystem>
#include <memory>
#include <mutex>
#include <stop_token>
#include <string>
#include <thread>
#include <type_traits>

namespace recording {

// Every block of a .raw file is a whole multiple of this many bytes and starts on
// such a boundary, so the file can be written unbuffered, as in the drive D test
// (experiments/recording-disk-write/).
inline constexpr std::size_t kAlignmentBytes = 4096;
inline constexpr std::size_t kFileHeaderBytes = 4096;
inline constexpr std::size_t kFrameHeaderBytes = 4096;
inline constexpr std::uint32_t kFormatVersion = 1;
inline constexpr char kMagic[8] = {'T', 'R', 'K', 'R', 'A', 'W', '\0', '\0'};

// How many frames the writer may fall behind by: 1 s at 45 fps, 373 MB at
// 3840 x 2160. The report prints the highest number in use.
inline constexpr std::size_t kSlots = 45;

// Start of a .raw file; the rest of its kFileHeaderBytes is zero. Little-endian.
struct FileHeader {
    char magic[8];                     // kMagic: "TRKRAW" and two zero bytes
    std::uint32_t format_version;      // kFormatVersion
    std::uint32_t width_px;
    std::uint32_t height_px;
    std::uint32_t frame_header_bytes;  // kFrameHeaderBytes
    std::uint64_t pixel_bytes;         // pixel data per frame, exactly as the camera sent it
    std::uint64_t record_bytes;        // frame header + pixel data, rounded up to kAlignmentBytes
    std::uint64_t frame_count;         // written when the recording ends; 0 means it did not end normally
    char pixel_format[32];             // the camera's PixelFormat, for example "BayerRG8", zero-padded
    char camera_serial[32];            // zero-padded
};
static_assert(sizeof(FileHeader) == 112 && std::is_trivially_copyable_v<FileHeader>);

// Start of each frame's record; the rest of its kFrameHeaderBytes is zero, then
// the pixel data follows. The fields are the D-34 clock convention.
struct FrameHeader {
    std::uint64_t frame_index;       // position in this file: 0, 1, 2, ...
    std::uint64_t block_id;          // frame sequence number from the camera (USB block ID)
    std::uint64_t t_ticks_camera;    // exposure start, camera clock, camera ticks (1 tick = 1 ns, README)
    std::int64_t t_ns_host_steady;   // arrival in capture, laptop steady clock, ns
};
static_assert(sizeof(FrameHeader) == 32 && std::is_trivially_copyable_v<FrameHeader>);

// One entry per grab result, kept in memory while grabbing (clock convention D-34).
struct FrameRecord {
    bool succeeded = false;
    std::uint64_t block_id = 0;         // frame sequence number from the camera (USB block ID)
    std::uint64_t t_ticks_camera = 0;   // exposure start, camera clock, camera ticks
    std::int64_t t_ns_host_steady = 0;  // arrival in this program, laptop steady clock, ns
};

// What the recorder measured, laptop steady clock.
struct RecordStats {
    std::uint64_t framesWritten = 0;
    std::uint64_t fileBytes = 0;
    std::size_t highestSlotsInUse = 0;
    std::int64_t writeTotal_ns = 0;    // all frame writes, summed
    std::int64_t writeLongest_ns = 0;  // the slowest single frame write
};

// Saves frames to a .raw file on its own thread. The grab loop copies each frame
// into one of kSlots slots and goes on; the writer thread writes the slots to disk
// in order. The grab loop waits only when every slot is full. Ownership: a slot
// belongs to the grab thread until Save() counts it as in use, then to the writer
// thread until the writer counts it as free; the counters are guarded by the mutex.
class Recorder {
public:
    // Checks that the disk has room for plannedFrames, reserves the slots, creates
    // rawFile (never overwrites one), writes the file header and starts the writer.
    Recorder(const std::filesystem::path& rawFile, const std::string& cameraSerial, std::uint32_t width_px,
             std::uint32_t height_px, const std::string& pixelFormat, std::size_t pixelBytes,
             std::size_t plannedFrames);
    Recorder(const Recorder&) = delete;
    Recorder& operator=(const Recorder&) = delete;

    std::uint64_t PlannedBytes() const { return plannedBytes_; }

    // Grab thread: copies one received frame into a free slot for the writer.
    // Returns without saving if the writer has failed; the caller checks Failed().
    void Save(const Pylon::CBaslerUniversalGrabResultPtr& frame, const FrameRecord& record);

    bool Failed() const { return failed_.load(); }

    // Grab thread, after grabbing: writes every frame still in the slots, stops the
    // writer, writes the frame count into the file header and closes the file.
    // Re-throws an error the writer thread hit.
    RecordStats Finish();

private:
    // Used only when a recording ends with an error, which is already being reported.
    struct CloseFile {
        void operator()(void* handle) const;
    };
    struct FreeMemory {
        void operator()(std::byte* memory) const;
    };

    void RunWriter(std::stop_token stop);
    std::byte* Slot(std::size_t index) const;

    const std::filesystem::path rawFile_;
    const std::size_t pixelBytes_;
    const std::size_t recordBytes_;
    const std::uint64_t plannedBytes_;
    std::unique_ptr<std::byte, FreeMemory> memory_;  // the file header block, then kSlots records
    std::unique_ptr<void, CloseFile> file_;
    std::uint64_t nextFrameIndex_ = 0;  // grab thread only
    std::mutex mutex_;
    std::condition_variable_any slotFilled_;
    std::condition_variable_any slotFreed_;
    std::size_t oldestSlot_ = 0;         // guarded by mutex_
    std::size_t slotsInUse_ = 0;         // guarded by mutex_
    std::size_t highestSlotsInUse_ = 0;  // guarded by mutex_
    std::atomic<bool> failed_{false};
    std::exception_ptr error_;  // written by the writer thread, read after join
    RecordStats stats_;         // written by the writer thread, read after join
    std::jthread thread_;       // last: started at the end of the constructor, stops first
};

}  // namespace recording
