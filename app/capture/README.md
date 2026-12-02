# capture

Roadmap M2, Programs 1 to 3: list the Basler cameras, grab frames, live view. Now: Program 1, the camera list.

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

```
app\capture\build\capture.exe
$LASTEXITCODE
```

## Interface

- Output is text on the console. The first line gives the program, the git commit it was built from (`-dirty` if `app/` had uncommitted changes) and the pylon version. Then, for each camera, a line with its index and model, followed by one line each for: serial, the name stored in the camera, interface class, device version, and whether another program such as pylon Viewer has it open.
- Exit codes: 0 cameras listed; 1 no camera found; 2 error, with the description on the error output.
- The program does not open or change a camera. No positions or timestamps leave this module yet.

## Files

- `CMakeLists.txt`: the build description
- `build_info.cmake`: writes the git commit into `build/build_info.h` at every build
- `main.cpp`: the program
