# capture

Roadmap M2, Programs 1 to 3, Recording and Replay: list the Basler cameras, grab frames, live view, save every frame, replay a recording through the same code.

## Language and tools

C++20; MSVC 19.52 (Build Tools 2026); CMake 4.3.1 and Ninja 1.13.2, bundled with the Build Tools; pylon C++ SDK 12.5.2; OpenCV 5.1.0 (`opencv_world510`) (`docs/third-party.md`). Release or RelWithDebInfo only: pylon ships release libraries only.

## Before the first build

In a PowerShell, `echo $env:PYLON_DEV_DIR` must print `C:\Program Files\Basler\pylon\Development\`, and `echo $env:OpenCV_DIR` must print `C:\Users\ashish.baruah\tools\opencv\build`. If either is empty, sign out of Windows and back in. Without them, CMake stops with a message, and `capture.exe` cannot find the pylon and OpenCV DLLs.

## Build

From the repository root, in PowerShell:

```
cmd /c '"C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat" && cmake -S app/capture -B app/capture/build -G Ninja -DCMAKE_BUILD_TYPE=Release && cmake --build app/capture/build'
```

`vcvars64.bat` sets up the compiler for that one command. The output goes to `app/capture/build/`, which git ignores.

## Run

List the cameras:

```
app\capture\build\capture.exe
$LASTEXITCODE
```

Grab frames from one camera. Close pylon Viewer first: while it has the camera open, the program cannot open it.

```
app\capture\build\capture.exe --serial 40314045 --settings experiments\basler-pylon-live\configs\camA_working.pfs --frames 450
$LASTEXITCODE
```

Loading the settings file changes the camera's current settings until it is powered off; nothing is saved in the camera.

Grab and show the frames live, in a 960 × 540 window; Esc in the window stops early:

```
app\capture\build\capture.exe --serial 40314045 --settings experiments\basler-pylon-live\configs\camA_working.pfs --frames 450 --view
$LASTEXITCODE
```

Record every frame into a new folder, noting the lighting (D-30); `--view` may be added:

```
app\capture\build\capture.exe --serial 40314045 --settings experiments\basler-pylon-live\configs\camA_working.pfs --frames 450 --record D:\recordings\2026-12-04_camA_450 --lighting "room (office) lights, no lamp"
$LASTEXITCODE
```

Recordings stay outside the repository. Drive D is the only recording disk (D-55) and keeps full speed for about 69 GiB per recording (D-42); there is no SSD. One frame is 8.3 MB, so 1,000 frames from one camera are 7.7 GiB. A recording's `.raw` is deleted once its result is in the log; the other files stay (D-56).

Replay a recording at the pace it was recorded (the default), with the window; Esc stops early:

```
app\capture\build\capture.exe --replay D:\recordings\2026-12-04_camA_450\40314045.raw --view
$LASTEXITCODE
```

Replay as fast as possible and save what comes through into a new folder, then compare the two files; the same SHA-256 means every pixel and every D-34 field came through unchanged and in order (M2-PC-7):

```
app\capture\build\capture.exe --replay D:\recordings\2026-12-04_camA_450\40314045.raw --pace fast --record D:\recordings\2026-12-04_camA_450_replay_fast
(Get-FileHash D:\recordings\2026-12-04_camA_450\40314045.raw).Hash -eq (Get-FileHash D:\recordings\2026-12-04_camA_450_replay_fast\40314045.raw).Hash
```

## Interface

- Arguments: none, to list the cameras only. From a camera: all three of `--serial` (the camera's serial number), `--settings` (a pylon Viewer `.pfs` file saved from that camera) and `--frames` (how many grab results, at least 2), plus `--view` (optional) to show the frames live, and `--record <folder>` with `--lighting "<text>"` (optional, always together) to save every frame. From a recording: `--replay <file.raw>` and `--pace recorded` (default) or `--pace fast`, plus `--view` and `--record <folder>` (both optional); a replay plays the whole recording and takes the camera, settings and lighting from it, so `--serial`, `--settings`, `--frames` and `--lighting` are refused. Every wrong combination stops with a message and the usage text.
- Every frame, from the camera or from a recording, goes through one function (`PassOn`): it is listed for the report, saved if recording, and offered to the window if viewing. The frame is lent for that one call (`FrameView` in `recording.h`): its pixels stay in pylon's buffer or the reader's buffer, and anything that keeps them copies them.
- With `--view`, the window runs on its own thread (D-46). Each frame is copied into one of the window's three buffers of its own; the window takes the newest and never holds up the grab or replay loop, so it can be moved or resized during a run without affecting capture, and every frame is still recorded. Each shown frame is converted from BayerRG8 to colour at full size (OpenCV `COLOR_BayerRGGB2BGR`), shrunk to 960 × 540 and shown. `--view` needs BayerRG8.
- With `--replay`, the file is read in order, unbuffered (so a repeat replay is not served from Windows' memory cache). Before the first frame the program checks the marker, format version, header sizes, frame count (0 means the recording did not end normally) and file size; while reading, each frame's index. Any mismatch stops it with exit code 2; no frame is skipped. At `--pace recorded`, frame k is handed over at its saved arrival time counted from the first frame's, on the laptop steady clock; at `--pace fast`, as soon as it is read. The report is built from the saved fields, so its figures repeat the recording's; pylon's counters show "not applicable (replay)", and a replay line gives the frames handed over, the replay rate, the read time per frame and, at recorded pace, how late frames were handed over (average and longest), all on the laptop clock.
- Output is text on the console. The first line gives the program, the git commit it was built from (`-dirty` if `app/` had uncommitted changes), the pylon version and the OpenCV version. Then, for each camera, a line with its index and model, followed by one line each for: serial, the name stored in the camera, interface class, device version, and whether another program such as pylon Viewer has it open.
- With a grab, the output continues with the settings in effect after loading the file. Nothing is printed while grabbing. Then the results: grab results, frames received and failed grabs (with the first error); image size; block IDs (first, last, missing, out of order, invalid); frame rate on the laptop clock and on the camera clock; with `--view`, frames shown, the shown frame rate ((shown − 1) ÷ time from the first to the last shown frame), the time to convert, shrink and show a frame (average and longest), the longest gap between shown frames and the time to copy a frame for the window (average and longest), all on the laptop clock; shortest and longest frame interval on the camera clock; the clock ratio; pylon's lost-frame counters; the camera's own temperature reading after loading the settings and after the grab (degrees Celsius, at the location its `DeviceTemperatureSelector` names); and the first and last three grab results. "Stopped early with Esc" is printed if Esc ended the grab.
- Per-frame values, with unit and clock (D-34):
  - block ID: the frame sequence number the camera sends with each frame (USB block ID); no unit
  - camera timestamp: start of exposure, in camera ticks, camera clock. 1 tick = 1 ns: confirmed for camera A (clock ratio 1.000028) and camera B (1.000021) on 2026-12-03 over 8,200 frames
  - arrival time: when this program received the frame, in ns, laptop steady clock (`std::chrono::steady_clock`)
- With `--record`, the recorder runs on its own thread: the grab loop copies each received frame into one of 45 slots (1 s at 45 fps, 373 MB) and goes on; the writer thread writes the slots to the `.raw` file in order, unbuffered and write-through, as in the drive D test. The grab loop waits only if all 45 slots are full; then any loss shows as missing block IDs and in pylon's counters. Failed grabs have no image and are not saved; they are counted in the report. The report adds frames written, file size, the highest number of slots in use and the write time per frame (laptop clock).
- Exit codes: 0 done (every frame received or replayed, and saved if recording); 1 no camera found; 2 error, including a wrong argument (with the usage text) or a recording that fails its checks; 3 the run finished, but frames were lost, failed, missing in the recording or (when recording) not all saved.
- A pylon error while waiting for a frame (for example no frame for 1 s, "Grab timed out") stops the grab, but the frames that arrived are still reported, shown and saved: the report has the line "stopped by an error: camera <serial>, after <n> grab results: <pylon's text>", ends "Grab stopped by an error (exit code 2)", and the error is also printed on the error output. A recording made so far is closed normally, with its frame count.
- Only Basler USB cameras are listed and opened. Searching all of pylon's interfaces would wait about 65 s for its Camera Link search on this laptop (`docs/log.md`, Known pitfalls); both cameras are USB.
- Listing does not open a camera. A grab opens the named camera and loads its settings. Frame data leaves the program only with `--record`.

## Recording files

A recording of one camera is three files in the `--record` folder, named after the camera's serial number. Both cameras given the same folder make one two-camera recording. The program stops with an error if any of the three already exists, or if the disk has less free space than the whole planned recording.

- `<serial>.raw`: the frames (format version 1, below)
- `<serial>.pfs`: the camera's settings as they were during the recording, saved from the camera after loading the `--settings` file; pylon Viewer can load it
- `<serial>.txt`: version line, folder, camera, settings file given, lighting, start time (UTC wall clock and laptop steady clock), then the settings and the full report, the same text as the console

A replay saved with `--record` makes the same three files: the `.raw` from the frames that came through, the `.pfs` copied from the source recording, and notes naming the source file and pace, with the lighting line copied from the source's notes. The program refuses a `--record` folder that already holds the camera's files, so a replay cannot overwrite its own source.

`<serial>.raw` layout, little-endian. Every block is a multiple of 4,096 bytes. At 3840 × 2160 BayerRG8 a frame record is 8,298,496 bytes, and a file of N frames is exactly 4,096 + N × 8,298,496 bytes.

| Offset (bytes) | Size | Field | Unit, clock |
|---|---|---|---|
| **File header**, 4,096 bytes from offset 0; unused bytes are zero | | | |
| 0 | 8 | marker `TRKRAW` and two zero bytes | |
| 8 | 4 | format version: 1 | |
| 12 | 4 | width | px |
| 16 | 4 | height | px |
| 20 | 4 | frame header size: 4,096 | bytes |
| 24 | 8 | pixel data per frame, exactly as the camera sent it (8,294,400) | bytes |
| 32 | 8 | record size: frame header + pixel data, rounded up to 4,096 (8,298,496) | bytes |
| 40 | 8 | frame count; written when the recording ends, so 0 means it did not end normally | frames |
| 48 | 32 | pixel format, for example `BayerRG8`, zero-padded | |
| 80 | 32 | camera serial number, zero-padded | |
| **Frame record** k (k = 0, 1, …), from offset 4,096 + k × record size | | | |
| +0 | 8 | frame index: k | |
| +8 | 8 | block ID: the frame sequence number from the camera (USB block ID) | |
| +16 | 8 | camera timestamp: start of exposure | camera ticks (1 tick = 1 ns), that camera's clock |
| +24 | 8 (signed) | arrival time in `capture` | ns, laptop steady clock |
| +4,096 | pixel data size | pixel data, row by row from the top left, one byte per pixel for BayerRG8 | |

Only frames that arrived are saved, in the order they arrived; a lost frame shows as a gap in the block IDs.

## Files

- `CMakeLists.txt`: the build description
- `build_info.cmake`: writes the git commit into `build/build_info.h` at every build
- `main.cpp`: the program
- `recording.h`, `recording.cpp`: the recording format, the lent frame (`FrameView`), the writer thread and the reader
