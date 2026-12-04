// recording: writes and reads the raw recording format declared in recording.h.

#include "recording.h"

#include <windows.h>

#include <algorithm>
#include <chrono>
#include <cstring>
#include <stdexcept>
#include <system_error>

namespace recording {
namespace {

// Windows error code with its text, for example "The file exists."
[[noreturn]] void ThrowWindowsError(DWORD code, const std::string& what)
{
    throw std::system_error(static_cast<int>(code), std::system_category(), what);
}

// Frame header + pixel data, rounded up so every record starts on a 4096-byte boundary.
std::size_t RecordBytes(std::size_t pixelBytes)
{
    return kFrameHeaderBytes + (pixelBytes + kAlignmentBytes - 1) / kAlignmentBytes * kAlignmentBytes;
}

// Zeroed, page-aligned (4096-byte) memory, as unbuffered reads and writes need.
std::unique_ptr<std::byte, FreeMemory> ReserveMemory(std::size_t bytes, const std::string& what)
{
    void* const memory = VirtualAlloc(nullptr, bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (memory == nullptr) {
        const DWORD code = GetLastError();
        ThrowWindowsError(code, "reserving " + std::to_string(bytes) + " bytes for " + what);
    }
    return std::unique_ptr<std::byte, FreeMemory>(static_cast<std::byte*>(memory));
}

// Writes one block at the file's current position, in one request, as in the
// drive D test. With unbuffered writes the address and size are multiples of 4096.
void WriteAll(HANDLE file, const std::byte* data, std::size_t bytes, const std::filesystem::path& path)
{
    DWORD written = 0;
    if (!WriteFile(file, data, static_cast<DWORD>(bytes), &written, nullptr)) {
        const DWORD code = GetLastError();
        ThrowWindowsError(code, "writing " + path.string());
    }
    if (written != bytes) {
        throw std::runtime_error("writing " + path.string() + ": " + std::to_string(written) + " of "
                                 + std::to_string(bytes) + " bytes written");
    }
}

// Reads one block from the file's current position, in one request.
void ReadAll(HANDLE file, std::byte* data, std::size_t bytes, const std::filesystem::path& path)
{
    DWORD read = 0;
    if (!ReadFile(file, data, static_cast<DWORD>(bytes), &read, nullptr)) {
        const DWORD code = GetLastError();
        ThrowWindowsError(code, "reading " + path.string());
    }
    if (read != bytes) {
        throw std::runtime_error("reading " + path.string() + ": the file ended early (" + std::to_string(read)
                                 + " of " + std::to_string(bytes) + " bytes)");
    }
}

// Copies text into a zero-padded header field; refuses text that does not fit.
void CopyText(char (&field)[32], const std::string& text, const char* name)
{
    if (text.size() >= sizeof field) {
        throw std::runtime_error(std::string(name) + " '" + text + "' is longer than the recording header allows ("
                                 + std::to_string(sizeof field - 1) + " characters)");
    }
    std::memcpy(field, text.data(), text.size());
}

// The text in a zero-padded header field.
std::string FieldText(const char (&field)[32])
{
    const auto end = std::find(std::begin(field), std::end(field), '\0');
    return std::string(std::begin(field), end);
}

std::int64_t Nanoseconds(std::chrono::steady_clock::duration d)
{
    return std::chrono::duration_cast<std::chrono::nanoseconds>(d).count();
}

}  // namespace

void CloseFile::operator()(void* handle) const
{
    CloseHandle(handle);
}

void FreeMemory::operator()(std::byte* memory) const
{
    VirtualFree(memory, 0, MEM_RELEASE);
}

Recorder::Recorder(const std::filesystem::path& rawFile, const std::string& cameraSerial, std::uint32_t width_px,
                   std::uint32_t height_px, const std::string& pixelFormat, std::size_t pixelBytes,
                   std::size_t plannedFrames)
    : rawFile_(rawFile)
    , pixelBytes_(pixelBytes)
    , recordBytes_(RecordBytes(pixelBytes))
    , plannedBytes_(kFileHeaderBytes + static_cast<std::uint64_t>(plannedFrames) * recordBytes_)
{
    if (recordBytes_ > MAXDWORD) {
        throw std::runtime_error("a frame of " + std::to_string(pixelBytes_)
                                 + " bytes is too large to write in one request");
    }

    // Checked first, so a full disk stops the run before it starts, not part-way through.
    const std::filesystem::space_info disk = std::filesystem::space(rawFile_.parent_path());
    if (disk.available < plannedBytes_) {
        throw std::runtime_error("not enough free space for the recording: " + std::to_string(plannedBytes_)
                                 + " bytes needed, " + std::to_string(disk.available) + " available in "
                                 + rawFile_.parent_path().string());
    }

    // Reserved before the file is created, so a failure here leaves no file behind.
    memory_ = ReserveMemory(kFileHeaderBytes + kSlots * recordBytes_, "the recording slots");

    // CREATE_NEW fails if the file exists: a recording is never overwritten.
    HANDLE const handle = CreateFileW(rawFile_.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                                      FILE_FLAG_NO_BUFFERING | FILE_FLAG_WRITE_THROUGH, nullptr);
    if (handle == INVALID_HANDLE_VALUE) {
        const DWORD code = GetLastError();
        ThrowWindowsError(code, "creating " + rawFile_.string());
    }
    file_.reset(handle);

    FileHeader header{};
    std::memcpy(header.magic, kMagic, sizeof header.magic);
    header.format_version = kFormatVersion;
    header.width_px = width_px;
    header.height_px = height_px;
    header.frame_header_bytes = static_cast<std::uint32_t>(kFrameHeaderBytes);
    header.pixel_bytes = pixelBytes_;
    header.record_bytes = recordBytes_;
    header.frame_count = 0;  // written by Finish()
    CopyText(header.pixel_format, pixelFormat, "pixel format");
    CopyText(header.camera_serial, cameraSerial, "camera serial");
    std::memcpy(memory_.get(), &header, sizeof header);
    WriteAll(file_.get(), memory_.get(), kFileHeaderBytes, rawFile_);

    thread_ = std::jthread([this](std::stop_token stop) { RunWriter(stop); });
}

std::byte* Recorder::Slot(std::size_t index) const
{
    return memory_.get() + kFileHeaderBytes + index * recordBytes_;
}

void Recorder::Save(const FrameView& frame)
{
    if (frame.pixels == nullptr || frame.pixelBytes != pixelBytes_) {
        throw std::runtime_error("frame with block ID " + std::to_string(frame.record.block_id) + " has "
                                 + std::to_string(frame.pixelBytes) + " bytes of pixels; the recording expects "
                                 + std::to_string(pixelBytes_));
    }

    std::size_t slot = 0;
    {
        std::unique_lock lock(mutex_);
        slotFreed_.wait(lock, [this] { return slotsInUse_ < kSlots || failed_.load(); });
        if (failed_.load()) {
            return;  // the caller sees Failed(); Finish() re-throws the writer's error
        }
        slot = (oldestSlot_ + slotsInUse_) % kSlots;
    }

    // The slot is this thread's until it is counted as in use below. Only the first
    // bytes of the frame header are written; the rest stays zero from VirtualAlloc.
    const FrameHeader header{nextFrameIndex_, frame.record.block_id, frame.record.t_ticks_camera,
                             frame.record.t_ns_host_steady};
    std::byte* const target = Slot(slot);
    std::memcpy(target, &header, sizeof header);
    std::memcpy(target + kFrameHeaderBytes, frame.pixels, pixelBytes_);
    ++nextFrameIndex_;

    {
        std::lock_guard lock(mutex_);
        ++slotsInUse_;
        highestSlotsInUse_ = std::max(highestSlotsInUse_, slotsInUse_);
    }
    slotFilled_.notify_one();
}

void Recorder::RunWriter(std::stop_token stop)
{
    try {
        for (;;) {
            std::size_t slot = 0;
            {
                std::unique_lock lock(mutex_);
                // Once a stop is requested this no longer waits: it returns false
                // only when every slot has been written.
                if (!slotFilled_.wait(lock, stop, [this] { return slotsInUse_ > 0; })) {
                    break;
                }
                slot = oldestSlot_;
            }

            const auto writeStart = std::chrono::steady_clock::now();
            WriteAll(file_.get(), Slot(slot), recordBytes_, rawFile_);
            const std::int64_t write_ns = Nanoseconds(std::chrono::steady_clock::now() - writeStart);
            ++stats_.framesWritten;
            stats_.writeTotal_ns += write_ns;
            stats_.writeLongest_ns = std::max(stats_.writeLongest_ns, write_ns);

            {
                std::lock_guard lock(mutex_);
                oldestSlot_ = (oldestSlot_ + 1) % kSlots;
                --slotsInUse_;
            }
            slotFreed_.notify_one();
        }
    }
    catch (...) {
        {
            std::lock_guard lock(mutex_);
            error_ = std::current_exception();
            failed_.store(true);
        }
        slotFreed_.notify_all();  // a thread waiting for a slot must not wait forever
    }
}

RecordStats Recorder::Finish()
{
    thread_.request_stop();
    thread_.join();  // the writer has written every saved frame, or stopped on an error
    if (error_) {
        std::rethrow_exception(error_);
    }

    // The frame count goes in last, so a file without it did not end normally.
    FileHeader header{};
    std::memcpy(&header, memory_.get(), sizeof header);
    header.frame_count = stats_.framesWritten;
    std::memcpy(memory_.get(), &header, sizeof header);
    if (!SetFilePointerEx(file_.get(), LARGE_INTEGER{}, nullptr, FILE_BEGIN)) {
        const DWORD code = GetLastError();
        ThrowWindowsError(code, "returning to the start of " + rawFile_.string());
    }
    WriteAll(file_.get(), memory_.get(), kFileHeaderBytes, rawFile_);
    if (!CloseHandle(file_.release())) {
        const DWORD code = GetLastError();
        ThrowWindowsError(code, "closing " + rawFile_.string());
    }

    stats_.highestSlotsInUse = highestSlotsInUse_;  // no other thread is running now
    stats_.fileBytes = kFileHeaderBytes + stats_.framesWritten * recordBytes_;
    return stats_;
}

Reader::Reader(const std::filesystem::path& rawFile)
    : rawFile_(rawFile)
{
    HANDLE const handle = CreateFileW(rawFile_.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                                      FILE_FLAG_NO_BUFFERING | FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (handle == INVALID_HANDLE_VALUE) {
        const DWORD code = GetLastError();
        ThrowWindowsError(code, "opening " + rawFile_.string());
    }
    file_.reset(handle);

    LARGE_INTEGER size{};
    if (!GetFileSizeEx(file_.get(), &size)) {
        const DWORD code = GetLastError();
        ThrowWindowsError(code, "reading the size of " + rawFile_.string());
    }
    const auto fileBytes = static_cast<std::uint64_t>(size.QuadPart);

    const std::unique_ptr<std::byte, FreeMemory> headerBlock = ReserveMemory(kFileHeaderBytes, "the file header");
    ReadAll(file_.get(), headerBlock.get(), kFileHeaderBytes, rawFile_);
    std::memcpy(&header_, headerBlock.get(), sizeof header_);

    const std::string name = rawFile_.string();
    if (std::memcmp(header_.magic, kMagic, sizeof kMagic) != 0) {
        throw std::runtime_error(name + " is not a capture recording (no TRKRAW marker)");
    }
    if (header_.format_version != kFormatVersion) {
        throw std::runtime_error(name + " has recording format version " + std::to_string(header_.format_version)
                                 + "; this program reads version " + std::to_string(kFormatVersion));
    }
    if (header_.frame_header_bytes != kFrameHeaderBytes || header_.pixel_bytes == 0
        || header_.record_bytes != RecordBytes(static_cast<std::size_t>(header_.pixel_bytes))
        || header_.record_bytes > MAXDWORD) {
        throw std::runtime_error(name + " has inconsistent sizes in its file header (frame header "
                                 + std::to_string(header_.frame_header_bytes) + ", pixel data "
                                 + std::to_string(header_.pixel_bytes) + ", record "
                                 + std::to_string(header_.record_bytes) + " bytes)");
    }
    if (header_.frame_count == 0) {
        throw std::runtime_error(name + " has frame count 0: the recording did not end normally");
    }
    const std::uint64_t expectedBytes = kFileHeaderBytes + header_.frame_count * header_.record_bytes;
    if (fileBytes != expectedBytes) {
        throw std::runtime_error(name + " is " + std::to_string(fileBytes) + " bytes, but its header ("
                                 + std::to_string(header_.frame_count) + " frames) needs "
                                 + std::to_string(expectedBytes));
    }

    record_ = ReserveMemory(static_cast<std::size_t>(header_.record_bytes), "one frame record");
}

std::string Reader::CameraSerial() const
{
    return FieldText(header_.camera_serial);
}

std::string Reader::PixelFormat() const
{
    return FieldText(header_.pixel_format);
}

FrameView Reader::Read()
{
    if (nextFrameIndex_ >= header_.frame_count) {
        throw std::logic_error("read past the last frame of " + rawFile_.string());
    }
    ReadAll(file_.get(), record_.get(), static_cast<std::size_t>(header_.record_bytes), rawFile_);
    FrameHeader header{};
    std::memcpy(&header, record_.get(), sizeof header);
    if (header.frame_index != nextFrameIndex_) {
        throw std::runtime_error("frame " + std::to_string(nextFrameIndex_) + " of " + rawFile_.string()
                                 + " has frame index " + std::to_string(header.frame_index));
    }
    ++nextFrameIndex_;

    FrameView frame;
    frame.record.succeeded = true;
    frame.record.block_id = header.block_id;
    frame.record.t_ticks_camera = header.t_ticks_camera;
    frame.record.t_ns_host_steady = header.t_ns_host_steady;
    frame.width_px = header_.width_px;
    frame.height_px = header_.height_px;
    frame.pixels = record_.get() + kFrameHeaderBytes;
    frame.pixelBytes = static_cast<std::size_t>(header_.pixel_bytes);
    return frame;
}

}  // namespace recording
