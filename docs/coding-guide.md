# Coding guide

Rules for code in `app/`. Code in `experiments/` may be rougher, but the error and unit rules apply there too. The aim is demo quality: correct, readable and honest about errors, without product-level ceremony. The `code-reviewer` agent checks changes against this file.

## All languages

1. **Errors are visible.** Never catch and ignore an error. Never return empty or default data in place of one. Report it with context (what failed, which camera, which frame), then stop or show the failure state to the user.
2. **Units, frames and clocks.** Every position or timestamp that crosses a module boundary states its unit (mm, px, ns), coordinate frame (camera A, camera B, pen, world) and clock (camera timestamp, host steady clock). Put it in the name or type, for example `tip_mm_world` or `t_ns_camera`, and in the module README.
3. **Small and direct.** Write the least code that does the roadmap item. Add an abstraction only when a second user of it exists. No dead code and no commented-out blocks.
4. **One module, one job.** Each `app/<module>/` has one responsibility and a README with its language, how to build and run it, and its interface.
5. **Settings outside the code.** Values that change between runs or cameras (serial number, exposure, file paths) come from a config file or a command-line argument, not from constants in the code.
6. **Names say what; comments say why.**
7. **Performance where it counts.** In the per-frame path: no needless copies of full frames (8.3 MB raw, about 25 MB as RGB), no memory allocation per frame, no blocking file or console I/O on the grab thread. Measure before optimising anything else.
8. **Results are traceable.** A program that produces results prints the git commit it was built from, so a result can cite it.
9. **Tests.** Small unit tests for pure functions with maths (calibration, pose, triangulation, transforms) when cheap. Everything else is checked by running it and recording the numbers in the log. The test framework is chosen with the first test and recorded in `docs/decisions.md`.
10. **Third-party.** A row in `docs/third-party.md` before first use.

## C++

- C++20, MSVC from Build Tools 2026, built with CMake and Ninja. Build Release or RelWithDebInfo: pylon ships release libraries only.
- Point CMake at pylon with `pylon_DIR` = `$ENV{PYLON_DEV_DIR}/CMake/pylon`; `find_package(pylon)` does not find it otherwise (log, 2026-11-26).
- Build with `/W4`. Fix warnings rather than silencing them.
- Every resource is owned by an object that releases it (RAII): pylon initialisation (`PylonAutoInitTerm`), the camera (`CInstantCamera`), grab results (`CGrabResultPtr`), files and threads. No `new` or `delete`; use `std::unique_ptr` when ownership is needed.
- Check `GrabSucceeded()` on every grab result. A failed grab is logged with its error code and description, counted, and never used as a frame.
- Catch `Pylon::GenericException` at module boundaries and report `GetDescription()`. Do not catch it deep inside and continue.
- Do not keep a pointer to a grab buffer after its grab result is released. A `cv::Mat` that wraps the buffer without copying is valid only while the grab result lives; copy explicitly when the image must outlive it.
- Widen integer pixel values before arithmetic, then clamp; never let 8-bit values wrap around.
- Threads (from M2, D-46): each piece of data has one owner; hand frames over through a bounded queue; protect shared state with a mutex; never synchronise with `sleep`.

## Other languages

Each language gets its own section here the first time a module uses it (D-21).

## Rules from past mistakes

Added with the user's OK when a coding mistake happened, or could easily happen again (`docs/workflow.md`, "Learning from mistakes"). Each rule names the log entry it came from.

1. **Catch pylon errors while pylon is running.** Catch `Pylon::GenericException` inside the scope of `PylonAutoInitTerm`, never outside it. An error object from a pylon library must not outlive `PylonTerminate`. (Log 2026-12-03, Program 2: a caught "no device" error crashed `capture.exe` on exit with 0xC0000005.)
2. **Never show a window on the grab thread.** Moving or resizing a window blocks the thread that owns it, and frames are lost once pylon's buffers fill (about 0.2 s with 10 buffers). (Log 2026-12-03, Program 3: a moved window froze the grab loop for 0.95 s and the camera discarded a frame.)
3. **A grab error still gives the report.** A pylon error while waiting for a frame is caught in the grab loop: the run stops, the report for the frames so far is printed, and the error names the camera and grab-result number. (Log 2026-12-04, Replay: "Grab timed out" printed only pylon's text.)
