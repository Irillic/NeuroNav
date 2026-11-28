# Proof-of-concept log

One entry per attempt, working or failed, newest at the bottom. The format and rules are in `docs/workflow.md` under "Proof of concept". Write the entry in the same session as the attempt. For a failure, say why, so it is not tried again blind.

## 2026-11-26: Basler live feed with C++ and pylon (in progress)
- Goal: live frames from the Basler daA3840-45uc in C++ with pylon, on the Windows laptop
- Tried: IT installed Build Tools 2026 (18.12.1) and pylon 26.10.1. A throwaway CMake project that prints the pylon version was built and run, no commit
- Result: compiler, CMake and pylon build and run together. `find_package(pylon)` failed until `pylon_DIR` pointed at `Development/CMake/pylon`. Camera not yet seen in pylon Viewer
- Outcome: in progress, installs working
- Why / lesson: ask IT for every admin install in one request. Basler's CMake file is not found automatically on Windows, despite the guide; set `pylon_DIR`. pylon's CMake version is 12.5.2, not 26.10
- Next: steps, decisions and detail in `spikes/basler-pylon-live/SESSION_NOTES.md`
