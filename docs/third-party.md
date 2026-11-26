# Third-party software

All third-party software used in this repository, in one table (decided 2026-11-24). Add an entry before the software is first used. Entries marked "spike only" must not reach product code without an ADR.

| Name | Version | Licence | Purpose | Used by | Spike only | Added |
|---|---|---|---|---|---|---|
| Basler pylon Camera Software Suite for Windows | 26.10, the latest listed by Basler on 2026-11-26. Confirm from the installer actually used | Basler pylon EULA. The free acquisition version may be used only to operate Basler hardware and needs no licence file; it includes some open-source software (RN-004 F13, source S7) | USB3 Vision camera driver, pylon Viewer, and the C++ API used to grab frames from the Basler daA3840-45uc | `spikes/basler-pylon-live/` | Yes | 2026-11-26 |
| Microsoft Build Tools for Visual Studio, "Desktop development with C++" workload | 2022 or 2026, as installed by IT. Record the exact version | Microsoft Visual Studio licence terms. IT to confirm that the company's licence covers the Build Tools | MSVC compiler and linker, Windows SDK, CMake; builds the pylon spike on Windows | `spikes/basler-pylon-live/` | Yes | 2026-11-26 |
