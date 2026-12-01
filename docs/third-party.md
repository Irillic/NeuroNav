# Third-party software

All third-party software used in this repository, in one table (D-03). Add an entry before the software is first used. Entries marked "experiment only" are not used in `app/` until a row in `docs/decisions.md` allows it.

| Name | Version | Licence | Purpose | Used by | Experiment only | Added |
|---|---|---|---|---|---|---|
| Basler pylon Camera Software Suite for Windows | 26.10.1 (C++ SDK 12.5.2.1565, pylon Viewer 15.3.1, USB driver 11.4.0.1020), installed 2026-11-26. IT installed the full suite; it also brought CodeMeter Runtime 8.41a and a GigE Vision network driver, which the spike does not use | Basler pylon EULA. The free acquisition version may be used only to operate Basler hardware and needs no licence file; it includes some open-source software (RN-004 F13, source S7) | USB3 Vision camera driver, pylon Viewer, and the C++ API used to grab frames from the Basler daA3840-45uc | `experiments/basler-pylon-live/`; `app/` from M2 | No: demo stack, D-20 (2026-11-30) | 2026-11-26 |
| Microsoft Build Tools for Visual Studio, "Desktop development with C++" workload | Build Tools 2026, 18.12.1 (MSVC 19.52.37029, CMake 4.3.1-msvc1, Ninja 1.13.2), installed 2026-11-26 | Microsoft Visual Studio licence terms. IT to confirm that the company's licence covers the Build Tools | MSVC compiler and linker, Windows SDK, CMake; builds the pylon spike on Windows | `experiments/basler-pylon-live/`; `app/` from M2 | No: demo stack, D-20 (2026-11-30) | 2026-11-26 |
| Python (CPython) | 3.15.2, standard library only (`python --version`, 2026-12-01) | Python Software Foundation License Version 2 (`LICENSE.txt` in the install folder) | Small calculation scripts in experiments | `experiments/demo-pen-geometry/` | Yes | 2026-12-01 |
