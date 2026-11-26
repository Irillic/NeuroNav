# Basler live feed with C++ and pylon: session notes

Goal: a live camera feed from the Basler daA3840-45uc, written in C++ with Basler's pylon SDK, in this folder only.

How we work: the user writes the code. Claude explains each concept and API, says what the next piece must do, and reviews what the user wrote.

These notes are the detailed record for this folder: setup, decisions, commands, code explanations, issues and progress. The project's attempt log, `docs/poc-log.md`, has one short entry that points here.

## Context

- Track: spike. The whole proof of concept runs on the spike track (`docs/workflow.md`). Trying C++ and pylon here does not choose them for the product; that needs an ADR.
- Machine: Windows 11 Enterprise laptop, the project's stand-in. The reference machine is Ubuntu, so every frame-rate or timing number recorded here is labelled "Windows laptop, not reference".
- Camera: Basler daA3840-45uc. Colour, USB 3.0 (Micro-B connector), Sony IMX334 sensor, 3840 × 2160 pixels, up to 45 fps at 8 bit. Facts and sources in `docs/research/RN-004-camera-architecture-comparison.md`.

## Decisions

| Date | Decision | By | Why |
|---|---|---|---|
| 2026-11-26 | Install and run on the Windows laptop only. Ask IT for anything that needs administrator rights | User | Ubuntu PC not available yet |
| 2026-11-26 | The user writes the code; Claude guides and reviews | User | Learning is a goal of this work |
| 2026-11-26 | Code lives in `spikes/basler-pylon-live/` | Claude proposed, user did not object | Project rule: spike code lives in `spikes/`, and product code must not import from it |
| 2026-11-26 | One IT request for both installs (compiler and pylon) | Claude proposed | Both need administrator rights |
| 2026-11-26 | Build with CMake | Claude proposed | The same build description works on Windows and Ubuntu, and pylon supports CMake directly |

Open, decided when we reach it: how to show live frames. pylon's own image window is the simplest on Windows. On Ubuntu it is not available (Assumption: Basler's samples compile `DisplayImage` only on Windows builds; seen in a search summary only), so the Ubuntu version will need another library.

## Starting state (2026-11-26)

Checked with PowerShell on the laptop (`Get-Command`, `vswhere`, `Test-Path`, `Get-PnpDevice`, `whoami /groups`):

| Item | Result |
|---|---|
| C++ compiler (`cl`, `g++`) | Not found |
| CMake, Ninja | Not found |
| Visual Studio (any edition) | Not installed (no `vswhere.exe`) |
| pylon | Not installed (`C:\Program Files\Basler` does not exist, `PYLON_DEV_DIR` empty) |
| Basler camera | Not plugged in (no USB device with Basler's vendor ID 2676) |
| Administrator rights | No. The account is not in the local Administrators group |
| Git, winget | Installed |

## Plan

| Step | What | Status |
|---|---|---|
| 1 | Install the C++ compiler and CMake | Waiting for IT |
| 2 | Install pylon; see the camera in pylon Viewer | Waiting for IT |
| 3 | Program 1: list the connected cameras (first CMake build, pylon's core objects) | Not started |
| 4 | Program 2: grab 100 frames; print size, camera timestamps, frame rate | Not started |
| 5 | Program 3: live display (includes how a colour sensor's raw image becomes RGB) | Not started |
| 6 | Measure the real frame rate and dropped frames; record them below | Not started |

## Steps 1 and 2: what IT installs

### Request to IT

> Please install the following on my laptop. Both need administrator rights.
>
> 1. **Build Tools for Visual Studio** (Microsoft), version 2022 or 2026, whichever is our standard. Workload "Desktop development with C++" with its recommended components. That includes the MSVC x64/x86 compiler, the Windows 11 SDK and "C++ CMake tools for Windows". Command line for the bootstrapper:
>    `vs_buildtools.exe --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended --passive --wait`
>    Please confirm that our Visual Studio licence covers the Build Tools.
> 2. **Basler pylon Camera Software Suite for Windows**, the newest version on Basler's website (26.10 when checked on 2026-11-26). In the installer, choose the **Developer** profile and the **USB** camera interface, so that the USB3 Vision camera driver and the C++ development files are installed. The pylon licence is free for operating Basler cameras.

Why each part:

- **MSVC compiler and linker**: turn `.cpp` files into an `.exe`. pylon's Windows libraries are built with Microsoft's compiler, so a different compiler such as MinGW would probably not link against them (Assumption).
- **Windows SDK**: headers and libraries for Windows itself, which every Windows program needs.
- **C++ CMake tools**: CMake, which reads `CMakeLists.txt` and generates the actual build.
- **pylon Developer profile**: the pylon headers (`.h`), import libraries (`.lib`) and DLLs that our code builds and runs against, plus pylon Viewer.
- **USB interface**: the USB3 Vision driver that lets Windows talk to the camera.

### Checks after IT has installed (to run, not yet run)

1. Open **Developer PowerShell for VS** from the Start menu. A normal PowerShell does not know where the compiler is; this one sets `PATH`, `INCLUDE` and `LIB` first.
   - `cl` should print "Microsoft (R) C/C++ Optimizing Compiler" and a version.
   - `cmake --version` should print a version of 3.14 or newer (pylon's CMake support needs at least 3.14).
2. `echo $env:PYLON_DEV_DIR` should print pylon's development folder. The Programmer's Guide builds against `$(PYLON_DEV_DIR)`; the exact folder is to be confirmed after install.
3. Plug the camera into a **USB 3** port (often marked "SS" or with a blue insert). At full resolution it sends about 3 Gbit/s, which USB 2 cannot carry (RN-004 D5).
4. Start **pylon Viewer**. The camera should appear in the device list under USB. Open it and start a continuous shot; a live picture should appear. This proves the driver, cable and port before any of our code exists.

Record here: the exact pylon version installed, the Visual Studio version, the `PYLON_DEV_DIR` value, and what pylon Viewer showed.

## Concepts

Filled in as each step is reached.

## Issues and lessons

| Date | Issue | Cause | What we did |
|---|---|---|---|
| 2026-11-26 | Cannot install the compiler or pylon | Account has no administrator rights on the laptop | Prepared one IT request for both |
| 2026-11-26 | Sources disagree on the latest pylon version (26.10 or 26.09) | A search summary may be out of date; the Basler page read directly lists 26.10 | Ask IT for the newest version; record the exact one installed |

## Measurements

None yet. Each entry needs: what was measured, the numbers with units, camera settings, the commit, and the label "Windows laptop, not reference".

## Sources

| Source | Used for | Read |
|---|---|---|
| Basler, pylon Software Suite: https://docs.baslerweb.com/pylon-software-suite | Latest version 26.10; Windows 10/11 64 bit and Ubuntu 20.04 or newer; 4 GB RAM, 2 GB disk | 2026-11-26, page version 139 |
| Basler, Software Installation (Windows): https://docs.baslerweb.com/software-installation-(windows) | Installer steps; interfaces chosen during install. The page does not say whether administrator rights are needed | 2026-11-26 |
| Basler, Software Installation (Linux): https://docs.baslerweb.com/software-installation-(linux) | For the later Ubuntu move: `.deb` packages, details in a separate INSTALL file | 2026-11-26 |
| Basler, pylon C++ Programmer's Guide: https://docs.baslerweb.com/pylonapi/cpp/pylon_programmingguide | CMake (`find_package(pylon)`, `pylon::pylon`, CMake 3.14 or newer), grab loop, `PylonAutoInitTerm`, `GenericException` | 2026-11-26 |
| Microsoft, Build Tools workload and component IDs: https://learn.microsoft.com/en-us/visualstudio/install/workload-component-id-vs-build-tools | `VCTools` workload; CMake tools are a recommended component | 2026-11-26 |
| Microsoft, command-line install parameters: https://learn.microsoft.com/en-us/visualstudio/install/use-command-line-parameters-to-install-visual-studio | `--add`, `--includeRecommended`, `--passive`, `--wait` | 2026-11-26 |
| Microsoft, C++ binary compatibility 2015–2026: https://learn.microsoft.com/en-us/cpp/porting/binary-compat-2015-2017 | Libraries built with Visual Studio 2015 to 2026 link together, so either Build Tools version works with pylon | 2026-11-26 |
| Basler, pylon 26.07 release notes: https://docs.baslerweb.com/pylon-software-suite-26-07-release-notes | Basler builds some pylon parts with Visual Studio 2022 (search summary only) | 2026-11-26 |
