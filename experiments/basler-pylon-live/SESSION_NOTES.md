# Basler live feed with C++ and pylon: session notes

> **Note (2026-11-30, project reset).** Kept as the record of the install and build checks. Out of date: the "Plan" table (Programs 1–3 now continue as `app/` work in M2, `docs/roadmap.md`), "Measurements" (the Week 1 results are in `Week_1_Progress.md`), and "the user writes the code" (now Claude writes it, D-19). Paths named `spikes/` are now `experiments/`; `docs/poc-log.md` is now `docs/log.md`. Summary in `README.md` in this folder.

Goal: a live camera feed from the Basler daA3840-45uc, written in C++ with Basler's pylon SDK, in this folder only.

How we work: the user writes the code. Claude explains each concept and API, says what the next piece must do, and reviews what the user wrote.

These notes are the detailed record for this folder: setup, decisions, commands, code explanations, issues and progress. The project's attempt log, `docs/poc-log.md`, has one short entry that points here.

## Context

- Track: spike. The whole proof of concept runs on the spike track (`docs/workflow.md`). Trying C++ and pylon here does not choose them for the product; that needs an ADR.
- Machine: Windows 11 Enterprise laptop, the only platform since 2026-11-28. Every frame-rate or timing number recorded here names this laptop and its power settings.
- Camera: Basler daA3840-45uc. Colour, USB 3.0 (Micro-B connector), Sony IMX334 sensor, 3840 × 2160 pixels, up to 45 fps at 8 bit. Facts and sources in `docs/research/RN-004-camera-architecture-comparison.md`.

## Decisions

| Date | Decision | By | Why |
|---|---|---|---|
| 2026-11-26 | Install and run on the Windows laptop only. Ask IT for anything that needs administrator rights | User | Ubuntu PC not available yet |
| 2026-11-26 | The user writes the code; Claude guides and reviews | User | Learning is a goal of this work |
| 2026-11-26 | Code lives in `spikes/basler-pylon-live/` | Claude proposed, user did not object | Project rule: spike code lives in `spikes/`, and product code must not import from it |
| 2026-11-26 | One IT request for both installs (compiler and pylon) | Claude proposed | Both need administrator rights |
| 2026-11-26 | Build with CMake | Claude proposed | The same build description works on Windows and Ubuntu, and pylon supports CMake directly |
| 2026-11-28 | The Windows laptop is the only platform; Ubuntu is out of scope | User; lead agreed for the proof-of-concept software | Replaces the earlier stand-in arrangement |

Open, decided when we reach it: how to show live frames. pylon's own image window is the simplest on Windows.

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
| 1 | Install the C++ compiler and CMake | Done 2026-11-26, checked (see "Install check") |
| 2 | Install pylon; see the camera in pylon Viewer | pylon installed and checked 2026-11-26. Camera in pylon Viewer: not yet checked (camera not connected) |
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

### Checks to run after IT has installed (results in "Install check" below)

1. Open **Developer PowerShell for VS** from the Start menu. A normal PowerShell does not know where the compiler is; this one sets `PATH`, `INCLUDE` and `LIB` first.
   - `cl` should print "Microsoft (R) C/C++ Optimizing Compiler" and a version.
   - `cmake --version` should print a version of 3.14 or newer (pylon's CMake support needs at least 3.14).
2. `echo $env:PYLON_DEV_DIR` should print pylon's development folder. The Programmer's Guide builds against `$(PYLON_DEV_DIR)`; the exact folder is to be confirmed after install.
3. Plug the camera into a **USB 3** port (often marked "SS" or with a blue insert). At full resolution it sends about 3 Gbit/s, which USB 2 cannot carry (RN-004 D5).
4. Start **pylon Viewer**. The camera should appear in the device list under USB. Open it and start a continuous shot; a live picture should appear. This proves the driver, cable and port before any of our code exists.

Record here: the exact pylon version installed, the Visual Studio version, the `PYLON_DEV_DIR` value, and what pylon Viewer showed.

### Install check (2026-11-26, run by Claude)

What IT installed, read from `vswhere.exe`, the Windows uninstall registry, and the tools' own version output:

| Item | Result |
|---|---|
| Build Tools | Visual Studio Build Tools 2026, version 18.12.1, in `C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools` |
| Components | `VCTools` workload, MSVC x64/x86, C++ CMake tools, Windows 11 SDK 26100 and Windows 10 SDK: all installed |
| Compiler | `cl` prints "Microsoft (R) C/C++ Optimizing Compiler Version 19.52.37029 for x64" (run after `vcvars64.bat`) |
| CMake, Ninja | CMake 4.3.1-msvc1 and Ninja 1.13.2, both bundled with the Build Tools |
| pylon | "Basler pylon 26.10.1", installed 2026-11-26. C++ SDK 12.5.2.1565, pylon Viewer 15.3.1 |
| USB camera driver | "Windows Driver Package - Basler (plnu3v) PylonUSB", 11.4.0.1020 |
| `PYLON_DEV_DIR` | `C:\Program Files\Basler\pylon\Development\`, set for the whole machine |
| pylon DLLs on `PATH` | `C:\Program Files\Basler\pylon\Runtime\x64\` is on the machine `PATH` |
| Development files | Headers (`include\pylon\PylonIncludes.h`, `PylonGUIIncludes.h`), import libraries in `lib\x64`, samples in `Samples`, CMake files in `CMake\pylon` |
| USB 3 ports | The laptop has AMD USB 3.10 xHCI controllers and USB4 |
| Camera | Seen by Windows once, with the pylon driver ("Basler USB3 Vision Camera", serial 40314045). Not connected during the check |

Build test: a throwaway project in Claude's temporary folder (not in this folder), whose program only prints the pylon version. Run from a Developer environment (`vcvars64.bat`), generator Ninja, Release:

| Attempt | Command (shortened) | Result |
|---|---|---|
| A | `cmake -S . -B build -G Ninja` with `find_package(pylon REQUIRED)` | Failed: "Could not find a package configuration file provided by "pylon"" |
| B | Same, plus `-DCMAKE_PREFIX_PATH=C:/Program Files/Basler/pylon/Development` | Failed: same error |
| C | Same, plus `-Dpylon_DIR=C:/Program Files/Basler/pylon/Development/CMake/pylon` | Configured ("pylon package version 12.5.2.1565"), compiled, linked, and the program printed `pylon version: 12.5.2.1565` |

What the build test proves: the compiler, CMake, pylon headers, pylon import libraries and pylon DLLs work together, and Visual Studio 2026's compiler links against pylon libraries built with the Visual Studio 2019 toolset (`GenApi_MD_VC142...lib`). It does not prove that the camera works; that is the pylon Viewer check.

Still to do: plug in the camera and see a live picture in pylon Viewer (check 4 above).

## Concepts

Filled in as each step is reached.

## Issues and lessons

| Date | Issue | Cause | What we did |
|---|---|---|---|
| 2026-11-26 | Cannot install the compiler or pylon | Account has no administrator rights on the laptop | Prepared one IT request for both |
| 2026-11-26 | Sources disagree on the latest pylon version (26.10 or 26.09) | A search summary may be out of date; the Basler page read directly lists 26.10 | Asked IT for the newest. Installed: 26.10.1 |
| 2026-11-26 | `find_package(pylon)` fails, even with `CMAKE_PREFIX_PATH` set to the Development folder. Basler's guide says the file "will be found automatically" | pylon puts `pylon-config.cmake` in `Development\CMake\pylon`, which is not one of the subfolders CMake searches under a prefix, and the installer registers nothing with CMake | Point CMake at the folder directly: `pylon_DIR` = `$ENV{PYLON_DEV_DIR}/CMake/pylon`. Worked (build test C) |
| 2026-11-26 | pylon's CMake package version is 12.5.2, not 26.10 | The suite (26.10.1) and the C++ SDK inside it (12.5.2) have separate version numbers | Write `find_package(pylon 12 REQUIRED)` or no version; `find_package(pylon 26 ...)` would fail |
| 2026-11-26 | `PYLON_DEV_DIR` and pylon's `PATH` entry are missing in programs that were open before the install (VS Code, its terminals, Claude's shell) | Windows gives each program the environment it had when it started | Close VS Code completely and reopen it (or sign out and back in) |
| 2026-11-26 | IT installed the whole pylon suite, not only the Developer profile with USB | Not known; perhaps the installer's default | Extra parts not used by this spike: GigE Vision network driver (bound to the Ethernet and Wi-Fi adapters), frame grabber and CoaXPress support, CodeMeter Runtime 8.41a (a service running at start-up; licensing for pylon vTools), vTool Creator SDK, .NET package, pypylon samples. Left as installed; ask IT if any of it causes trouble |
| 2026-11-26 | pylon's CMake files define Release targets only (`pylon-targets-release.cmake`, no Debug file) | Basler ships release DLLs only | Build this spike as Release or RelWithDebInfo. Whether a Debug build works against the release DLLs is not tested (Assumption: avoid it for now) |

## Measurements

None yet. Each entry needs: what was measured, the numbers with units, camera settings, the commit, and the laptop's power settings.

## Sources

| Source | Used for | Read |
|---|---|---|
| Basler, pylon Software Suite: https://docs.baslerweb.com/pylon-software-suite | Latest version 26.10; Windows 10/11 64 bit and Ubuntu 20.04 or newer; 4 GB RAM, 2 GB disk | 2026-11-26, page version 139 |
| Basler, Software Installation (Windows): https://docs.baslerweb.com/software-installation-(windows) | Installer steps; interfaces chosen during install. The page does not say whether administrator rights are needed | 2026-11-26 |
| Basler, pylon C++ Programmer's Guide: https://docs.baslerweb.com/pylonapi/cpp/pylon_programmingguide | CMake (`find_package(pylon)`, `pylon::pylon`, CMake 3.14 or newer), grab loop, `PylonAutoInitTerm`, `GenericException` | 2026-11-26 |
| Microsoft, Build Tools workload and component IDs: https://learn.microsoft.com/en-us/visualstudio/install/workload-component-id-vs-build-tools | `VCTools` workload; CMake tools are a recommended component | 2026-11-26 |
| Microsoft, command-line install parameters: https://learn.microsoft.com/en-us/visualstudio/install/use-command-line-parameters-to-install-visual-studio | `--add`, `--includeRecommended`, `--passive`, `--wait` | 2026-11-26 |
| Microsoft, C++ binary compatibility 2015–2026: https://learn.microsoft.com/en-us/cpp/porting/binary-compat-2015-2017 | Libraries built with Visual Studio 2015 to 2026 link together, so either Build Tools version works with pylon | 2026-11-26 |
| Basler, pylon 26.07 release notes: https://docs.baslerweb.com/pylon-software-suite-26-07-release-notes | Basler builds some pylon parts with Visual Studio 2022 (search summary only) | 2026-11-26 |
