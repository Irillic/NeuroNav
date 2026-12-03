# capture

Roadmap M2, Programs 1 to 3: list the Basler cameras, grab frames, live view. Now: Programs 1 and 2.

## Language and tools

C++20; MSVC 19.52 (Build Tools 2026); CMake 4.3.1 and Ninja 1.13.2, bundled with the Build Tools; pylon C++ SDK 12.5.2 (`docs/third-party.md`). Release or RelWithDebInfo only: pylon ships release libraries only.

## Before the first build

In a VS Code terminal, `echo $env:PYLON_DEV_DIR` must print `C:\Program Files\Basler\pylon\Development\`. If it is empty, sign out of Windows and back in. Without it, CMake stops with a message, and `capture.exe` cannot find pylon's DLLs.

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

## Interface

- Arguments: none, to list the cameras only; or all three of `--serial` (the camera's serial number), `--settings` (a pylon Viewer `.pfs` file saved from that camera) and `--frames` (how many grab results, at least 2).
- Output is text on the console. The first line gives the program, the git commit it was built from (`-dirty` if `app/` had uncommitted changes) and the pylon version. Then, for each camera, a line with its index and model, followed by one line each for: serial, the name stored in the camera, interface class, device version, and whether another program such as pylon Viewer has it open.
- With a grab, the output continues with the settings in effect after loading the file. Nothing is printed while grabbing. Then the results: grab results, frames received and failed grabs (with the first error); image size; block IDs (first, last, missing, out of order, invalid); frame rate on the laptop clock and on the camera clock; shortest and longest frame interval on the camera clock; the clock ratio; pylon's lost-frame counters; and the first and last three grab results.
- Per-frame values, with unit and clock (D-34):
  - block ID: the frame sequence number the camera sends with each frame (USB block ID); no unit
  - camera timestamp: start of exposure, in camera ticks, camera clock. 1 tick = 1 ns: confirmed for camera A on 2026-12-03 (clock ratio 1.000150 over 450 frames); camera B not yet checked
  - arrival time: when this program received the frame, in ns, laptop steady clock (`std::chrono::steady_clock`)
- Exit codes: 0 done (with a grab: every frame received); 1 no camera found; 2 error, including a wrong argument (with the usage text); 3 the grab finished, but frames were lost or failed.
- Only Basler USB cameras are listed and opened. Searching all of pylon's interfaces would wait about 65 s for its Camera Link search on this laptop (`docs/log.md`, Known pitfalls); both cameras are USB.
- Listing does not open a camera. A grab opens the named camera and loads its settings. No frame data leaves the program yet.

## Files

- `CMakeLists.txt`: the build description
- `build_info.cmake`: writes the git commit into `build/build_info.h` at every build
- `main.cpp`: the program
