# Log

What was tried, with numbers, and why things failed: one entry per attempt or session, newest at the bottom. The entry format is in `docs/workflow.md` under "Recording progress". Write the entry in the same session, usually with `/wrap-up`. For a failure, say why, so it is not tried again blind. Entries before 2026-11-30 were written as the proof-of-concept log (`poc-log.md`).

## Known pitfalls

Read this before trying something. Mistakes with hardware, tools and set-up that cost time once, so they are not repeated. Coding mistakes become rules in `docs/coding-guide.md` instead, and mistakes in how Claude works become rules in `CLAUDE.md` (`docs/workflow.md`, "Learning from mistakes"). Add a row only with the user's OK; add a date to "Seen" each time it happens again.

| Pitfall | Do this | Seen |
|---|---|---|
| The Basler's factory throughput limit (160,000,000 bytes/s) silently caps full resolution at 18.7 fps | Set `DeviceLinkThroughputLimitMode` = Off before any frame-rate measurement | 2026-11-28 |
| pylon Viewer recording skips frames by default ("Record a frame every 40 ms") and saves TIFF as 25 MB RGB | Record "every 1 Frame(s)" and save as Raw (8.3 MB Bayer), which keeps up at 45 fps | 2026-11-30 |
| A camera settings file was a copy of the other camera's file | Check that each `.pfs` comes from the camera named in it (serial, save time, balance ratios) | 2026-11-30 |
| A printed target's black read 88–102 of 255 | Print at best quality; avoid glare from room lights; shade the lens from stray light | 2026-11-30 |
| Low free memory (Chrome, VS Code) risks dropped frames during acquisition tests | Close large programs first; record available memory with each test | 2026-11-30, 2026-12-03 |
| `find_package(pylon)` does not find pylon on Windows, despite Basler's guide | Set `pylon_DIR` = `$ENV{PYLON_DEV_DIR}/CMake/pylon`. Its package version is 12.x, not the suite's 26.x | 2026-11-26 |
| Programs opened before an install do not see new environment variables (`PYLON_DEV_DIR`, `PATH`) | Restart VS Code completely after an install | 2026-11-26 |
| The laptop account has no administrator rights | Ask IT for every admin install in one request | 2026-11-26 |
| `git mv` of a folder fails with "Permission denied" when another program holds it open | Close the program, or move the files one at a time | 2026-11-30 |
| The GitHub CLI (`gh`) is not installed on the laptop, so Claude cannot open or edit pull requests | Open the pull request from the link `git push` prints; Claude gives the description in chat | 2026-11-30 |
| `git pull --ff-only` on `main` failed with "Cannot fast-forward to multiple branches" (cause not found; upstream settings normal) | `git fetch origin`, then `git merge --ff-only origin/main` | 2026-11-30 |
| Edge `--dump-dom` read through `& msedge` in PowerShell gave no page text; `Get-Content` without `-Encoding UTF8` turns `°` into `Â°` | Write the dump to a file with `Start-Process -RedirectStandardOutput` and read it with `Get-Content -Raw -Encoding UTF8` | 2026-12-01 |
| Drive D (internal NVMe, same disk as C:) writes over 3 GB/s for about 69 GiB, then 76–103 MB/s; 16–30 GiB tests don't show it | Test a recording disk with the full recording size before trusting it; keep recordings on D under about 69 GiB | 2026-12-02 |
| pylon's Camera Link interface (part of the full suite IT installed) takes about 65 s on its first device search; any program that searches all interfaces waits that long | Search the USB interface only (device class `BaslerUsb`) | 2026-12-03 |
| A camera plugged in loosely came up at USB 2 speed on another port number with no driver; `capture` said only "No device is available" | Push the plugs fully in at both ends; before a run, check that both cameras show as "USB Composite Device" with status OK (`Get-PnpDevice`) | 2026-12-04 |
| Two `capture` processes started at the same moment: one process's camera listing can hold the other's camera just as it opens ("Device is exclusively opened by another client") | Start the second process about 5 s after the first | 2026-12-04 |
| A rerun of the same command replaced earlier reports without warning (`Start-Process -RedirectStandardOutput` overwrites) | Give every run its own file name | 2026-12-04 |
| Cameras on plastic mounts stop sending frames after 4–5 minutes at 45 fps once warm ("Grab timed out", no USB event) | A fan across both cameras for runs over 3 minutes; read the temperature line (HAZ-006) | 2026-12-04 |

## 2026-11-26: Basler live feed with C++ and pylon (in progress)
- Goal: live frames from the Basler daA3840-45uc in C++ with pylon, on the Windows laptop
- Tried: IT installed Build Tools 2026 (18.12.1) and pylon 26.10.1. A throwaway CMake project that prints the pylon version was built and run, no commit
- Result: compiler, CMake and pylon build and run together. `find_package(pylon)` failed until `pylon_DIR` pointed at `Development/CMake/pylon`. Camera not yet seen in pylon Viewer
- Outcome: in progress, installs working
- Why / lesson: ask IT for every admin install in one request. Basler's CMake file is not found automatically on Windows, despite the guide; set `pylon_DIR`. pylon's CMake version is 12.5.2, not 26.10
- Next: steps, decisions and detail in `experiments/basler-pylon-live/SESSION_NOTES.md`

## 2026-11-28: Both Basler cameras in pylon Viewer, frame rate (in progress)
- Goal: Week 1 milestone, each of two Basler daA3840-45uc cameras captures stable images on its own
- Tried: camera A (40314045) and camera B in pylon Viewer 15.3.1, one at a time, same cable and port. Camera A: factory settings loaded and saved to `experiments/basler-pylon-live/configs/camA_default.pfs`, then frame rate checked at 3840 × 2160, BayerRG8, exposure 15 ms. Laptop on mains, Balanced power plan
- Result: both cameras give a live picture over USB 3 (camera A Device Link Speed 4,000,000,000). Camera A ran at 18.7 fps, 155.3 MB/s with factory settings; with `DeviceLinkThroughputLimitMode` Off, 45.0 fps, 373 MB/s (pylon Viewer status bar, read by the user). No dropout test yet
- Outcome: in progress. Exposure, gain and white balance (step 3c) not done
- Why / lesson: the factory throughput limit (160,000,000 bytes/s) silently caps a full-resolution frame rate at 18.7 fps; check it before any frame-rate measurement. At 45 fps one camera uses about 373 MB/s, near the practical USB 3 limit (Assumption)
- Next: detail and pass-criteria questions in `experiments/basler-pylon-live/Week_1_Progress.md`

## 2026-11-30: Week 1 milestone, image quality, saving and 5-minute acquisition (done, by the user's decision)
- Goal: each Basler daA3840-45uc gives clear images, saves about 1,000 frames, and runs continuously for 5 minutes without drops (pass criteria PC-1 to PC-4 set by the user)
- Tried: printed A4 target (`experiments/basler-pylon-live/targets/`); exposure 20,148 µs, gain 0 dB, white balance fixed, focus by hand; pylon Viewer recording as raw still images; pylon Viewer Continuous Shot for 5 minutes, counting with the stream statistics. Laptop on mains, Balanced plan, Chrome closed for the continuous test
- Result: camera A saved 1,000 of 1,000 raw frames (8,294,400 bytes each) at 44.99 fps, no index gaps; continuous run 14,933 frames in 332 s, 44.98 fps, Missed Frame Count 0, Failed 0, no USB disconnect in the Windows log. Camera B: settings recorded and 45 fps; its saving and continuous runs reported by the user, not measured. Repository at `1f21b23` during the tests
- Outcome: done (user, 2026-11-30); camera B's tasks 5 and 6 left as reported at the user's decision
- Why / lesson: the printed black first read 88–102 of 255 from greyish toner, glare and stray light; reprint at best quality, side lighting and a paper lens hood fixed it. pylon Viewer saves TIFF as RGB (25 MB per frame) but Raw as the 8.3 MB Bayer frame, and Raw kept up at 45 fps. Its "Record a frame every 40 ms" default skips frames; use "every 1 Frame(s)". Check that settings files really come from the camera named in them (one was a copy of the other camera's file)
- Next: open items in `experiments/basler-pylon-live/Week_1_Progress.md` under "Pending"

## 2026-11-30: project reset [setup]
- Goal: a simpler structure and workflow for the demo, with one home for each kind of information (decisions D-16 to D-24)
- Did: audited the repo, the vault and Git history; moved the roadmap into the repo (`docs/roadmap.md`, all 148 vault checklist items carried over); added `docs/decisions.md`, `README.md`, `docs/coding-guide.md`; rewrote `docs/STATUS.md`, `docs/workflow.md`, `CLAUDE.md`; archived the product process and full environment design in `docs/archive/`; renamed `spikes/` to `experiments/` (README per experiment) and `poc-log.md` to `log.md`; added the `code-reviewer` agent and `/wrap-up` skill; archived the `requirement` skill; deleted 3 merged branches; tagged `m1-done` at `6588a54`. Branch `docs/project-reset`
- Result: STATUS 53 → 27 lines, environment.md 288 → 74; three "next" lists → one roadmap. Hook tests: `node --test .claude/hooks/protect-records.test.mjs`, 25 of 25 pass. RN-005 figures script still runs from its new path
- Outcome: done, pending the user's review and merge
- Why / lesson: most of the confusion came from two rule sets on top of each other (the product process and "PoC mode"); the fix was to archive one, not to add a third. `git mv` of a folder failed on Windows with "Permission denied" because another program held the folder open; moving the files one at a time worked
- Next: merge the reset; start M2 (OpenCV, Program 1)

## 2026-11-30: project reset merged; learning from mistakes added [setup]
- Goal: finish the reset (entry above) and make repeated mistakes visible
- Did: added "Known pitfalls" (this file), "Rules from past mistakes" (`docs/coding-guide.md`) and a repeat check in `/wrap-up` (D-25). PR #4 merged into `main` (`cb55961`); branch `docs/project-reset` deleted locally and on GitHub
- Result: `main` matches GitHub at `cb55961`; no uncommitted work. `/wrap-up` used for the first time in this session; `code-reviewer` not yet run (no code to review)
- Outcome: done
- Why / lesson: `gh` is not installed, so the pull request was opened by the user from the push link. `git pull --ff-only` failed with "Cannot fast-forward to multiple branches"; `git merge --ff-only origin/main` worked (both now in Known pitfalls). Two slips by Claude, both corrected in the session: a README described the pen model before the file was read, and line counts were quoted before they were counted. Both break existing `CLAUDE.md` evidence rules; first occurrence, so no new rule
- Next: M2 on a new branch `milestone/m2-<purpose>`: OpenCV without administrator rights, then Program 1

## 2026-12-01: keep milestone branches [setup]
- Goal: decide what happens to branches after they are merged
- Did: D-26 replaces D-23: `milestone/` branches are kept after merging, locally and on GitHub; `docs/`, `fix/` and `setup/` branches are deleted. Restored the M1 branch `spike/basler-pylon-live` at `a36243c` (merged via PR #3), locally and on GitHub. PR #5 merged (`4632199`) and its branch deleted. Branch `docs/keep-milestone-branches`, commit `3f9c117`
- Result: `main` updated with `git merge --ff-only origin/main` (Known pitfalls) without error
- Outcome: done
- Why / lesson: deleting a merged branch loses no commits, but the user wants each milestone's branch kept to look back at
- Next: merge the pull request for `docs/keep-milestone-branches`; then start M2

## 2026-12-01: demo pen design and occlusion model [M2, experiment]
- Goal: settle the pen for the final demo (roadmap M2, hardware "test pen")
- Did: read "Physical Design Specification v0.1" (PoC draft, kept outside the repo). Wrote a first-order geometry model in `experiments/demo-pen-geometry/`: two Python scripts and an interactive page with lines of sight, both camera views and a lean map. The user chose rule B, set the aperture as fixed, and let Claude assume the open sizes and the meaning of "60–70 cm". Recorded D-27 to D-29 and HAZ-005, and updated project context and roadmap. Branch `docs/demo-pen-design`
- Result (model only, Assumptions, nothing measured): the spec layout as drawn (example sizes) hides both lower tags from both cameras when upright; rule B can track in 0 of 36 lean directions up to 9°, and in all 36 only from 21° to 48°. The assumed pen (D-27) tracks in all 36 from 0° to 48°, and in 26–34 of 36 at 51–60°, where the upper level leaves the short side of the image. Worst blur at fixed F1.6: 3.9–5.9 px for 0–50 mm of pen travel with the upper level at 650 mm; 8.8–15.2 px if 60–70 cm were the range the pen moves through
- Outcome: done; the design is recorded with assumed sizes, the pen is not built
- Why / lesson: from about 65 cm above, lines of sight drift only 0–17 mm between levels 80 mm apart, so a larger upper plate lined up over the lower tags hides them; leaning slides the upper level sideways by spacing × sin(lean). A shaft end assumed 30 mm above the upper plate clipped upper tags at 6–24° lean in the model; values the spec leaves open became sliders that start at the plain case. Edge `--dump-dom` captured with `& msedge` in PowerShell returned no page text (cause not confirmed); writing it to a file with `Start-Process -RedirectStandardOutput` and reading with `Get-Content -Encoding UTF8` worked (without `-Encoding UTF8`, `°` reads as `Â°`)
- Next: merge `docs/demo-pen-design`; decide who builds the pen; start the M2 build

## 2026-12-01: open questions resolved before M2 [M2, decisions]
- Goal: work through every open question that affects the final demo, one at a time, and record each as decided, pending or deferred before M2 code starts (roadmap, "Open questions")
- Did: reviewed the roadmap, decisions, project context, RN-001 to RN-005, HAZ-001 to HAZ-005 and spec v0.1 (pasted in the session, kept outside the repo). Recorded D-30 to D-40; updated the roadmap (new M2, M3, M5, M6 items; open-questions table), project context, `docs/third-party.md` (OpenCV) and, facts only, RN-002, RN-004, RN-005, HAZ-001, HAZ-002, HAZ-005 and the camera B lens in `Week_1_Progress.md`. Two local diagrams (pivot divot, reference plate) were drawn in the session scratchpad and not kept. Branch `docs/resolve-open-questions`
- Result: decided: lamp over the work area allowed (D-30); adjustable rail, 60–80 cm (D-31); mechanical team builds pen, rail, divot and clamp before M3 (D-32); ChArUco A4 board, divot rule, clamp, tip = pivot point (D-33); clock convention (D-34); final demo before 10 January 2027 for an R&D panel (D-35); the user proposes targets and the lead approves them before M5 (D-36); Arducam comparison closed (D-37); paddle = spec plates (D-38); purchasing and a 3.3 V Arduino Nano 33 IoT (D-39); two-camera test plan (D-40). Deferred: ground truth (M5), recovery numbers, display layout and working surface (M6), No-Mount camera and pen electronics (product). Checked on the laptop: OpenCV 5.1.0 in `%USERPROFILE%\tools\opencv`, Apache 2.0, FFmpeg plug-in LGPL 2.1, `DICT_APRILTAG_36h11` and `charuco_detector.hpp` present. Calculated, Assumptions: worst defocus blur 2.6–6.8 px over the 60–80 cm rig range; 20 ms exposure smears about 9 px at 50 mm/s. Nothing measured
- Outcome: done; hardware, orders and the lead's answers pending
- Why / lesson: another session merged PRs #6 and #7 while this one ran, so Claude's first analysis used files from `cb55961` and re-asked the lean range, which D-27 had already settled; the user pointed out the change. "No other team within the timeline" conflicted with P1, N3 and N4 until asked; answer: the mechanical team builds the pen, rail, divot and clamp, nothing more. Basler's I/O page was read only as a summary (inputs 0–3.4 V, absolute maximum 4.2 V, not verified), so a 3.3 V board was chosen to stay safe either way
- Next: merge this branch; send the lead's two questions and the mechanical team's brief; order the D-39 items; start M2 on `milestone/m2-<purpose>` with pass criteria

## 2026-12-02: drive D sustained write test [M2, experiment]
- Goal: check whether drive D can take the 3-minute two-camera saving run (746 MB/s for 125.1 GiB) before the two-camera test, so a disk problem is not mistaken for a USB problem (user's request; D-43)
- Did: `experiments/recording-disk-write/drive_write_test.py` wrote 125 GiB of random data to D in 8 MiB blocks, one request at a time, Windows cache off. Laptop on mains, battery 100 %, Balanced plan; 1.1 of 15.2 GiB memory free. Branch `milestone/m2-capture-recording`
- Result: GiB 1–69 at 3,110–3,616 MB/s; GiB 70 at 326 MB/s; GiB 71–125 at 76–103 MB/s. 125 GiB in 697.5 s, average 192 MB/s; slowest 1 GiB 76 MB/s (GiB 100); 56 GiB at or below 746 MB/s. Test file deleted, D back to 191.9 GiB free
- Outcome: failed: drive D cannot take the 3-minute saving run
- Why / lesson: Assumption: a fast write cache of about 69 GiB, then about 90 MB/s. The user's 16 GiB and 30 GiB tests stayed inside it, so a test shorter than the recording cannot show the limit (Known pitfalls)
- Next: drive D for recordings up to about 69 GiB; the 3-minute saving run waits for the SSD from the lead, expected by 7 December, which gets the same test first (D-42, D-43)

## 2026-12-02: Program 1, list the connected cameras [M2, build]
- Goal: first code in `app/`: list the cameras pylon sees, and prove that compiler, CMake, pylon and driver work together in the project (roadmap M2, Program 1)
- Did: `app/capture/` (CMakeLists.txt, build_info.cmake, main.cpp, README.md); `.gitignore` block for `app/*/build/`. CMake 4.3.1, Ninja, MSVC 19.52, Release, /W4. Branch `milestone/m2-capture-recording`
- Result: build exit 0, no warnings. Camera A listed: daA3840-45uc, serial 40314045, name MEAF0027, class BaslerUsb, version 108273-05; "open in another program" while pylon Viewer ran. Free camera, both cameras and no camera (exit 1) run by the user: as expected, output not recorded
- Outcome: worked
- Why / lesson: CMake's minimum of 3.14 kept a default /W3 that clashed with /W4 (warning D9025); 3.15 fixes it, but only after `cmake --fresh`, because the old cache kept /W3. This VS Code session lacked PYLON_DEV_DIR, OpenCV_DIR and pylon's PATH entry although Windows has them stored, so Claude's builds passed the stored values per command
- Next: Program 2, grab frames

## 2026-12-03: Program 2, grab frames from one camera [M2, build]
- Goal: grab frames from one camera and report size, frame number (block ID), camera timestamp, frame rate and lost frames (roadmap M2, Program 2; D-34)
- Did: `app/capture/main.cpp`: `--serial`, `--settings` (.pfs loaded with validation), `--frames`; per frame, block ID, camera timestamp and laptop steady-clock arrival kept in a list sized before grabbing; report after grabbing, with pylon's stream counters. Branch `milestone/m2-capture-recording`
- Result: camera A, `camA_working.pfs`, 450 frames, run by the user: settings 3840 × 2160 BayerRG8, exposure 20,148 µs, gain 0 dB, frame-rate limit off, resulting 44.9883 fps, throughput limit off, autos off, 10 buffers. 450 of 450 received, 0 failed; block IDs 0–449, 0 missing; 44.987 fps camera clock, 44.994 fps laptop clock; every frame interval 22.229 ms; clock ratio 1.000150, so camera ticks are ns (camera A); pylon counters 0. With pylon Viewer holding the camera: "Device is exclusively opened by another client", no crash. 8,100 frames: as expected (user; output not shared). Listing 0.07 s; wrong serial exits with 2 in 0.20 s. Power: mains, Balanced, checked at 12:57 after the runs
- Outcome: worked
- Why / lesson: three faults fixed before the camera runs. (1) windows.h (via pylon) min/max macros broke std::min and numeric_limits::max: NOMINMAX. (2) The camera list took 65 s: pylon's first Camera Link search took 64.6 s (USB 0.007 s, GigE 0.25 s; timed per interface in a scratchpad program); search USB only (Known pitfalls). (3) A pylon error caught after PylonTerminate crashed the program on exit (0xC0000005); errors are now caught while pylon is running (coding guide, rule 1)
- Next: decide on the chunk experiment; D-43 live-only test with both cameras; Program 3

## 2026-12-03: both cameras at once, live only (D-43) [M2, experiment]
- Goal: show that the laptop carries both cameras at full rate together for 3 minutes without dropping frames (D-43; M2-PC-1 to M2-PC-3)
- Did: Program 2 (`app/capture/`) run twice at once, one process per camera, each with its own `.pfs`; output in `D:\m2_tests\` (outside the repository). Run 1 (binary stamped `4f6feed-dirty`, source as `6f5cdf9`): 8,100 frames each, started by hand in two windows. Run 2 (commit `6f5cdf9`): 8,200 frames each, started from one PowerShell. Both cameras on one USB controller (AMD USB 3.10 eXtensible Host Controller, root hub 1, ports 7 and 6)
- Result: run 2: both cameras 8,200 of 8,200 frames, block IDs 0–8199, 0 missing, 0 failed grabs, pylon counters 0, exit 0; 44.987 fps camera clock, 44.988 fps laptop clock (M2-PC-2 band 44.538–45.438 fps); every interval 22.229 ms; clock ratio A 1.000028, B 1.000021; the grabs overlapped for 182.150 s. Run 1: the same per camera (ratios 1.000033 and 1.000026), but camera B started 58.7 s later, so the overlap was 121.3 s, short of 3 minutes. Conditions: room (office) lights, no lamp; Chrome and other work programs open (user); checked after each run (13:19, 13:27): mains, battery 100 %, Balanced; free memory 1.8 and 1.3 of 15.2 GiB
- Outcome: worked; M2-PC-1, M2-PC-2 and M2-PC-3 met by run 2, with one deviation from M2-PC-10: Chrome and other programs were open, where M2-PC-10 asks for no heavy programs
- Why / lesson: two programs started by hand were 58.7 s apart; the laptop timestamps showed it. Start both from one command, and run slightly longer than the required overlap. A program built before a commit prints the old commit, so rebuild after committing. Camera B's ticks are ns too (D-44 holds). One controller carries both cameras' 746 MB/s with 0 drops, so the first D-43 fallback is not needed for live grabbing
- Next: the saving run when the SSD arrives (D-42, D-43); Program 3

## 2026-12-03: Program 3, live view [M2, build]
- Goal: show the frames live, converted from Bayer to colour, while capture keeps every frame (roadmap M2, Program 3; M2-PC-6)
- Did: `--view` in `app/capture/`: each shown frame is wrapped without copying, converted with OpenCV `COLOR_BayerRGGB2BGR`, shrunk to 960 × 540 and shown. First on the grab thread; after run 1, on its own thread with a one-place slot (D-46). Camera A, `camA_working.pfs`, 450 frames, run by the user; binary `e525032-dirty`
- Result: colours right (red and blue pushpins shown red and blue; user screenshot). Grab-thread version, run 1, window moved: 449 of 450, 1 failed grab (0xE2000212, payload discarded, bandwidth insufficient), one show call 949.7 ms, camera-clock gap 778 ms. Run 2, window not touched: 450 of 450, all 450 shown, average 10.0 ms per shown frame, longest 31.9 ms. Thread version, window dragged on purpose: 450 of 450, 0 missing, counters 0, exit 0; 289 shown at 28.9 fps, with a 3.2 s pause during the drag
- Outcome: worked; the two-camera run for M2-PC-6 is next
- Why / lesson: moving a window blocks the thread that owns it; with the window on the grab thread, pylon's 10 buffers (about 0.2 s) filled and the camera discarded a frame. The window now has its own thread (D-46; coding guide rule 2). The first shown-rate formula read 0.2 % high; it is now (shown − 1) ÷ the shown span. pylon's total buffer count can be one above the frames fetched, because a frame completes while the window thread stops
- Next: commit, rebuild, two-camera run with --view

## 2026-12-03: both cameras with live view (M2-PC-6) [M2, experiment]
- Goal: show at least 30 fps in the live view with both cameras running while capture keeps every frame (M2-PC-6); recheck M2-PC-3 with the display running
- Did: `capture.exe --view` (commit `f6b7196`), one process per camera with its own `.pfs`, 8,200 frames each, both started from one PowerShell; windows not moved; output in `D:\m2_tests\view_cam*.txt`; both cameras on one USB controller as in D-43
- Result: each camera 8,200 of 8,200 frames, block IDs 0–8199, 0 missing, 0 failed grabs, pylon counters 0, exit 0; 44.988 fps laptop clock, 44.987 fps camera clock; all 8,200 frames shown per camera at 44.988 fps; convert, shrink and show: A average 7.223 ms, longest 16.625 ms, longest gap 27.330 ms; B 7.765, 31.237 and 31.241 ms; clock ratio A 1.000030, B 1.000031; overlap 182.106 s. Conditions: run 17:10–17:14; room (office) lights, no lamp; Chrome open (user), VS Code open; checked after the run: mains, battery 100 %, Balanced; available memory 0.33 of 15.2 GiB, committed 32.2 of 35.2 GiB (Chrome 1.3 GiB, Explorer 1.4 GiB, VS Code)
- Outcome: worked; M2-PC-6 met on both cameras; M2-PC-3 met again with the display running; Program 3 done. One deviation from M2-PC-10, as in D-45: Chrome was open, where M2-PC-10 asks for no heavy programs; accepted by the user (D-47)
- Why / lesson: one conversion and show takes about a third of the 22.2 ms frame interval, so the window thread keeps up with every frame. Camera A's own listing showed it "open in another program": both processes probably checked it at the same moment, and pylon's check opens the device (Assumption; `DeviceFactory.h:45`), so the access line is a snapshot. Available memory was low after the run
- Next: Recording; restart the laptop before the saving run (Recommendation)

## 2026-12-04: Recording, step 1: one camera to drive D [M2, build]
- Goal: save every frame losslessly with the D-34 fields, the camera settings and the lighting (roadmap M2, Recording; format A, own 45 slots with one copy each, chosen by the user 2026-12-04)
- Did: `--record` and `--lighting` in `app/capture/` (`recording.h`, `recording.cpp`): one `.raw` per camera with a 4 KiB file header and a 4 KiB header per frame, written unbuffered and write-through by a writer thread; `<serial>.pfs` saved from the camera; `<serial>.txt` with notes and report. Camera A, `camA_working.pfs`, 450 frames to `D:\recordings\2026-12-04_camA_450`; binary `7c6282c-dirty` (the source in this commit), run by the user. Checked with a throw-away Python script that reads every frame header (not kept)
- Result: 450 of 450 received and saved, block IDs 0–449, 0 missing, pylon counters 0, exit 0; 44.988 fps laptop clock; `.raw` 3,734,327,296 bytes = 4,096 + 450 × 8,298,496; header frame count 450; every frame header read back: indices 0–449, block IDs and timestamps as in the report, all increasing; frames 0 and 449 pixel values min 40–43, max 229, mean 158–159. Highest slot use 1 of 45; write time per frame average 3.550 ms, longest 9.267 ms. Saved `.pfs` identical line for line to `camA_working.pfs` (no serial number in it; the file name and `.txt` give it). Conditions: room (office) lights, no lamp; laptop not restarted (up since 23 Nov); checked after the run: Chrome running, mains, battery 100 %, Balanced, available memory 1.15 GiB
- Outcome: worked; pixel identity is checked at Replay (M2-PC-7)
- Why / lesson: one 8.3 MB unbuffered write takes about 3.6 ms on drive D, a sixth of the 22.2 ms frame interval, so one slot sufficed; the 45 slots cover disk pauses
- Next: step 2, both cameras, 3,600 frames each (80 s, 55.6 GiB) to drive D

## 2026-12-04: Recording, step 2: both cameras to drive D [M2, experiment]
- Goal: rehearse the two-camera saving run (M2-PC-4) on drive D, inside its fast first 69 GiB (D-42), before the SSD arrives; not M2-PC-4 itself
- Did: `capture.exe --record` (commit `0d1f8ad`), one process per camera with its own `.pfs`, 3,600 frames each, both started from one PowerShell, no live view, into `D:\recordings\2026-12-04_both_3600` (55.6 GiB); both cameras on one USB controller as in D-43. Checked with the throw-away Python script (every frame header) and sampled pixel values
- Result: each camera 3,600 of 3,600 received and saved, block IDs 0–3599, 0 missing, 0 failed grabs, pylon counters 0, exit 0; 44.988 fps laptop clock, 44.987 fps camera clock; each `.raw` 29,874,589,696 bytes = 4,096 + 3,600 × 8,298,496, header frame count 3,600, every frame header in order and as in the report; highest slot use 1 of 45 on both; write time per frame A average 3.702 ms, longest 10.979 ms; B 2.866 ms, 13.877 ms; clock ratio A 1.000028, B 1.000023; overlap 79.825 s. Saved `.pfs` identical line for line to `camA_working.pfs` and `camB_working.pfs`. Pixel means A 86–87 (158–159 in step 1: camera A's lens had been rotated and the camera is not at its working distance, because the work station has moved temporarily; to be reverted (user)), B 113. Conditions: room (office) lights, no lamp; Chrome closed (user), 10 Chrome processes running when checked after the run; laptop not restarted (up since 23 Nov); checked after the run: mains, battery 100 %, Balanced, available memory 2.23 GiB
- Outcome: worked; both cameras recorded at full rate for 80 s with no frame lost or unsaved. M2-PC-4 still needs the 3-minute run on the SSD
- Why / lesson: the longest write (13.9 ms) stayed under one frame interval (22.2 ms), so the writer never fell more than one frame behind
- Next: Replay

## 2026-12-04: Replay, and the window with buffers of its own [M2, build]
- Goal: feed a recording through the same per-frame code as the live feed, at the recorded pace and as fast as possible, identical to the saved data (roadmap M2, Replay; M2-PC-7). Choices by the user 2026-12-04: frames lent for one call, the window copying them (1A); replay inside `capture` (2A); identity shown by replaying into the recorder and comparing SHA-256 (3A)
- Did: `capture --replay <file.raw> [--pace recorded|fast]` (commit `3fcced2`): every frame, from the camera or a file, goes through one function (`PassOn`) as a `FrameView` lent for one call; the window copies each frame into three buffers of its own; a reader in `recording.cpp` checks the file header, size and each frame index. Identity: replay with `--record`, then `Get-FileHash` (SHA-256) of the original and the replayed `.raw`. Test files in the scratchpad (not kept); real recordings on drive D. Checks 2 and 3 run by Claude, checks 1 and 5 by the user
- Result:
  - Test files: wrong arguments, frame count 0, wrong marker, cut-off file and wrong frame index each exit 2 naming the file and reason; a block-ID gap is replayed and exits 3 ("missing 2"); both paces re-recorded with identical SHA-256; a replay told to record into its own source folder is refused and the folder is unchanged
  - Check 2, `2026-12-04_camA_450`, fast: 450 of 450 replayed and saved; report figures identical to the recording's (44.988 fps, 22.229 ms, clock ratio 1.000033); 171.7 fps, read 4.746 ms per frame, highest slot use 44 of 45; SHA-256 identical (`DEAD6940…C417`), `.pfs` identical
  - Check 3, `2026-12-04_both_3600`, both cameras at once, fast: 3,600 of 3,600 each, report figures identical; 81.5 fps each (two reads and two writes on drive D), highest slot use 45 of 45; SHA-256 identical, A `8BBFA6B3…1C3E`, B `EDB2C516…154D`; `.pfs` identical
  - Check 1, `2026-12-04_camA_450`, recorded pace, `--view`, `--record`: 450 of 450 replayed and saved at 44.984 fps (recording 44.988), late 1.552 ms average, 4.032 ms longest; SHA-256 identical; window 286 frames shown at 28.8 fps with one 3.6 s update, copy for the window 0.736 ms average
  - Check 5, both cameras live with `--view`, 8,200 frames (as the M2-PC-6 run): A 8,200 of 8,200, counters 0, exit 0, 8,139 shown at 44.655 fps, copy for the window 1.103 ms average, 15.601 ms longest, one 1.29 s window update. B stopped with pylon's "Grab timed out" (no frame for 1 s) about 138 s into the grab (grab started 14:50:35, error file written 14:52:53), exit 2; the program printed only pylon's text, so B's frame count and counters at the stop are unknown. No event in the Windows System or Kernel-PnP Configuration logs 14:50–14:56; both cameras present afterwards. The USB map changed since D-43: camera A now on port 6, camera B on port 7 of the same AMD controller (were 7 and 6); the cables were unplugged and plugged back when the work station moved (user)
  - Conditions: Chrome closed (user); windows not moved or clicked, one on the external monitor and one on the laptop (user); lighting not stated
- Outcome: M2-PC-7 met: replay identical to the saved data in both paces. Check 5 failed for camera B; cause not found. The window's 1.3–3.6 s updates without being moved are not explained; capture, saving and the replay pace were unaffected
- Why / lesson: a pylon error while waiting for a frame printed only pylon's text, without camera, grab-result number or report, against coding guide rule 1 (errors with which camera and which frame). The grab now stops with the full report for the frames that arrived and the error naming camera and grab-result number (this commit)
- Next: check the error path with a settings file that has the frame trigger on; repeat check 5 (second run, M2-PC-10); if camera B fails again, D-43's first fallback (another port or controller), or swap its cable

## 2026-12-04: cameras stop in two-camera runs; camera temperature [M2, experiment]
- Goal: find why camera B stops with "Grab timed out" in two-camera runs with the window (check 5 above), and get a clean two-camera run on the new code so Replay can be ticked
- Did: tested the error path; ran check 5 again; ran B alone; added each camera's temperature reading (`DeviceTemperature`, at the place `DeviceTemperatureSelector` names) at the start and end of a grab to the report (commit `7514271`; the runs used build `cc06461-dirty`, the same code before the commit); washers under the corner screws so the plastic mount no longer touches the board's parts, on both cameras (user; washers and mounts plastic); both cameras unplugged and plugged back at both ends; two two-camera runs with the window, back to back. Reports in `D:\m2_tests`
- Result:
  - Error path (`cc06461`): camera A with `camA_trigger_on_test.pfs` (frame trigger on), 10 frames: full report, "stopped by an error: camera 40314045, after 0 grab results: Grab timed out…", exit 2
  - 15:01, check 5 again on `3fcced2` (`view2_*`; replaced the 14:50 files of the entry above; found from the file times, not reported in the session): A 8,200 of 8,200, exit 0; B "Grab timed out" at 15:04:33, about 172 s after it started; old code, so B's frame count is unknown
  - 15:09, check 5 again on `cc06461` (`view3_*`): A 8,200 of 8,200, exit 0; B stopped after 7,613 grab results (about 169 s): block IDs 0–7612, none missing, pylon counters 0, every frame shown, then no frame for 1 s; exit 2. No event in the Windows System or Kernel-PnP Configuration logs at the 14:50 or 15:09 stop
  - 15:17, B alone, no window, 8,200 frames (`solo_camB.txt`): 8,200 of 8,200, counters 0, exit 0; FpgaCore 78.3 → 99.5 °C
  - Basler documentation (docs.baslerweb.com, read through a fetch tool's summary; pages marked draft): daA3840-45uc device temperature 0–75 °C bare board (hottest point on the board), 0–50 °C S- and CS-mount (camera front); overheating "may cause burns or lead to a camera shutdown"; heat leaves through the corner mounting holes into a metal part; no limit given for the FpgaCore reading
  - 16:31, B plugged back after cooling: Windows put it on port 2 with no driver (problem code 28, `STATUS_PNP_NO_COMPAT_DRIVERS`); B reported USB class EF/05 instead of a composite device, so pylon's driver did not attach (Assumption: USB 2 speed, plug not fully in). `view4` (16:39): B not found ("No device is available…"), exit 2; A 8,200 of 8,200, 65.6 → 92.5 °C
  - 17:35, both cameras plugged back at both ends: B on port 6, A on port 7 (as on 3 December), both "USB Composite Device" with pylon's driver
  - `view6` (17:37) and `view7` (17:40, straight after), both cameras with the window, 8,200 frames each: all four 8,200 of 8,200 received and shown, block IDs 0–8199, counters 0, error files empty, exit 0; 44.988 fps laptop clock; convert, shrink and show 6.9–7.6 ms average; longest gap between shown frames 24.1–26.3 ms; clock ratio A 1.000031 and 1.000035, B 1.000020 and 1.000023
  - FpgaCore temperatures, start → end: `view6` A 67.9 → 94.0 °C, B 59.6 → 88.6 °C; `view7` A 92.0 → 98.6 °C, B 86.9 → 95.7 °C
  - `view8_10min` (17:55, commit `7514271`), both cameras with the window, 27,000 frames planned, both started warm: B stopped after 10,203 grab results (227 s), A after 13,596 (302 s; A's first stop); none missing, counters 0, every frame shown, then "Grab timed out", exit 2 for both. FpgaCore A 79.1 → 97.6 °C, B 79.7 → 97.6 °C (end read after the stop). Both cameras still connected on ports 7 and 6 afterwards; no Windows USB or Kernel-PnP event; checked after the run: mains, battery 100 %, Balanced, available memory 2.21 GiB, 10 Chrome processes running
  - Fan test, a desk fan at the side blowing across both cameras (user), cameras unplugged to cool first, then plugged back at 18:08 on the same ports (A 7, B 6, same controller):
    - `view9_fan` (18:09), both processes started at the same moment: A failed to open, "Device is exclusively opened by another client", nothing grabbed, exit 2 (Assumption: B's process was checking A's access in its camera list at that instant; in all six earlier two-camera runs, A's own process listed A as "open in another program" before opening it). B, alone: 27,000 of 27,000 over 600 s, none missing, counters 0, exit 0; FpgaCore 50.8 → 92.2 °C; window 26,990 shown, longest gap 132 ms. Checked after the run: mains, battery 100 %, Balanced, available memory 2.60 GiB, 10 Chrome processes running
    - `view10_fan` (18:21), B's process started 5 s after A's: both 27,000 of 27,000 over 600 s, none missing, counters 0, error files empty, exit 0; 44.988 fps laptop clock; clock ratio A 1.000031, B 1.000025. FpgaCore A 64.6 → 94.0 °C, B 77.0 → 93.9 °C. Window: A 26,909 shown (44.837 fps), B 26,898 (44.818 fps); one update took 2.04 s (A) and 2.31 s (B); copy for the window 0.70 ms and 1.00 ms average. Chrome closed (user); laptop state not recorded after the run
  - Conditions: room lighting (user, 14:50–15:20 runs); Chrome closed (user, 15:09, 15:17 and `view10_fan` runs); for `view4` to `view9_fan` not stated, 11 Chrome processes running when checked after `view7`; checked after `view7`: mains, battery 100 %, Balanced, available memory 2.54 GiB; laptop not restarted (up since 23 November)
- Outcome: two clean two-camera runs with the window on the new code (`view6`, `view7`); Replay ticked. In the 10-minute run, both cameras stopped after 4–5 minutes, starting warm. With a fan, both ran the full 10 minutes in the same set-up (same ports, code and settings; B started at 77.0 °C, against 79.7 °C in `view8_10min`) and ended at 94 °C. Heat is the most likely cause of the stops (Assumption, well supported; one run with the fan). Not explained: earlier fanless runs ended at up to 99.5 °C without stopping, and A, which reads 3–5 °C hotter, ran longer than B in `view8_10min`. Also changed during the day: the washers, every cable plugged back at both ends, and the port map (B on port 7 at the first three stops, port 6 in `view8_10min`). The window's 2 s updates in `view10_fan` are not explained; capture was unaffected
- Why / lesson: a camera plugged in loosely came up on another port number at USB 2 speed with no driver, and the program only said "No device is available"; checking that both cameras show as "USB Composite Device" before a run catches it. Fixed output file names let a rerun replace earlier reports without notice (the 14:50 files). Both cameras reach 88–100 °C (FpgaCore) within 3–6 minutes on plastic mounts
- Next: cooling goes into the demo set-up: HAZ-006 (camera heat) opened; the user asks the mechanical team for a metal camera mount (D-32) and Basler support for the FpgaCore limit; until then, test runs over 3 minutes use the fan. Start two `capture` processes about 5 s apart (Known pitfalls)

## 2026-12-06: Marker detection on still images, steps 1–3 [M2, build]
- Goal: find the pen's AprilTag 36h11 tags offline in recordings made with `capture --record` (roadmap M2, Marker detection on still images; D-50)
- Did: `app/markers/`: step 1, a print sheet of the test tags (`0d4314e`); step 2, the tags in every frame of a recording (`7f91352`); step 3, each corner's jitter and a CSV of the corners (`bec907d`). Sheet written to `D:\m2_tests\tags_36h11_ids0-3_20mm.svg` (16:20). Two camera A recordings with `capture --record` (commit `7514271`, `camA_working.pfs`: exposure 20,148 µs, gain 0 dB) in `D:\m2_tests\stills\`: `2026-12-06_camA_650_test` (17:52, 45 frames) and `2026-12-06_camA_home_450` (18:16, 450 frames). The last build of `markers.exe` is `7f91352-dirty`, at 18:19 (`app/markers/build/build_info.h`); `bec907d` was committed at 21:28 and not built after. No wrap-up followed this session; written on 2026-12-07 from the commits and the files on drive D
- Result:
  - Recordings: 45 of 45 and 450 of 450 frames received and saved, block IDs complete, pylon counters 0, exit 0; FpgaCore 84.9 → 86.0 °C and 83.5 → 87.7 °C
  - Markers: not run on these recordings (user, 2026-12-07); neither folder has a picture or a CSV. Whether every tag is found, any wrong ID and the jitter are not known
  - Not recorded: whether the sheet was printed and its scale bar and squares measured; the distance and set-up ("650" in the first folder's name may be 650 mm, Assumption)
  - Lighting: `650_test` "room lights, no lamps" (saved as `<room lights, no lamps>`); `home_450` not recorded, its notes say `lighting: <lighting>`, the command's placeholder
  - Conditions, saved next to each report: mains, battery 100 %, Balanced, available memory 3.36 and 3.65 GiB, 10 Chrome processes
- Outcome: partly: the program exists in three steps; no detection or jitter result is recorded, and step 3 was not built or run as committed (not verified). M2-PC-8 and M2-PC-9 not started
- Why / lesson: `markers` reports only on the console, and its run command in `app/markers/README.md` does not save it to a file. The lighting placeholder was run unchanged although `CLAUDE.md` asks for the lighting before every run: repeat of 2026-12-04 (Replay, "lighting not stated")
- Next: build the current commit and run it on both recordings, with the console output, picture and CSV saved to files

## 2026-12-06: camera mount in front of the pen (D-51) [M2, decisions]
- Goal: record the user's set-up for the demo cameras
- Did: D-51 added; D-28 and D-31 marked as superseded in their last column; the set-up carried into `docs/project-context.md`, the roadmap's Conditions and Hardware, HAZ-006 (rail → mount) and STATUS. Committed with the 2026-12-07 wrap-up
- Result: no measurement; the set-up is in D-51
- Outcome: decided by the user
- Why / lesson: the cameras now look across at tags that face up (D-27), so they may see them almost edge-on (Assumption); how the tag plates tilt towards the cameras is open
- Next: ask the mechanical team about the plate tilt and check it with the geometry model. M2-PC-8 still names 650 and 730 mm from D-31; which distances the stills use is for the user to settle

## 2026-12-07: progress, architecture and roadmap deck for the lead [M2, docs]
- Goal: a deck for the lead, possibly shown to upper management, on work done, the demo architecture, decisions and metrics, stereo and markers, competitors, challenges and the roadmap (lead's request). Staged: review, plan, questions, content, build, each approved by the user. Not a roadmap item
- Did: reviewed the records (roadmap, decisions, log, RN-001 to RN-007, HAZ notes, app READMEs, experiments), both earlier decks and the untracked `docs/architecture/Software-Architecture-and-Technology-Assessment.pdf` (2 Dec, 53 pages). The PDF was read through Word over COM, because the laptop has no PDF tool. Plan approved. The user's answers:
  - no answer from the lead on RN-007 yet
  - present the PDF as the product direction: D-53, added
  - roadmap in target weeks only; a new neutral style
  - mechanical hardware not delivered
  - competitors Medtronic, Stryker, Brainlab, HRS, Globus and Augmedics, with NDI as a component reference
  - no "what changed since the first review" note

  Competitor facts come from vendor pages and two FDA 510(k) summaries (K171651, K190929), whose PDFs were read in full through Word. Content in `docs/presentations/progress-review/content.md`, approved by the user. Deck built over PowerPoint COM by `make_deck.ps1` with `lib.ps1`, `slides_a.ps1` and `slides_b.ps1`; all local (D-09)
- Result: `docs/presentations/Phase1-progress-architecture-roadmap.pptx`:
  - 29 slides (27 main + 2 backup), 13.33 × 7.5 in; speaker notes on the 27 main slides
  - 2 native charts: drive D write speed from `run1_drive_d.csv`, and depth error (calculated)
  - the script's check found no text overflow or footer collision
  - all 29 slides exported as images and inspected after the first build; the changed slides inspected again after the fixes
- Outcome: done; waiting for the user's review before it goes to the lead
- Why / lesson:
  - The records disagreed in three places; the deck follows the newer record and flags the older one:
    - STATUS summarised RN-007 with older criteria than the RN-007 file
    - the pen visibility result (48° lean, `experiments/demo-pen-geometry/`) assumed cameras above the pen (D-28), which D-51 replaced, so it is not current
    - the local instrument drawing rev 0.1 (25 Nov) shows a pen that D-27 replaced
  - First build: one slide's `$steps` overwrote the header list `$STEPS`, because PowerShell names ignore case, so every later header was wrong. There were also COM type casts and an expression parsed as command arguments. The overflow check and the slide images caught them before delivery
  - A fact box first called an FDA summary's "lower than 3mm" sentence an acceptance criterion, written from a cut-off excerpt. Reading the full sentence showed it states a result. Corrected before the user saw it. Repeat of 2026-11-30 (a description written before the source was read in full); rule added to `CLAUDE.md`, Evidence (user)
  - Another session changed `docs/environment.md` and `docs/third-party.md` during this one (powerpoint-toolkit plugin, python-pptx). `git status` before editing `docs/decisions.md` showed it
- Next: the user reviews the deck; run `markers` on the recordings, then rebuild the deck so slides 9 and 20 show the numbers
