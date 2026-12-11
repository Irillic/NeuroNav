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
| Low free memory (Chrome, VS Code) risks dropped frames during acquisition tests | Close large programs first; record available memory with each test | 2026-11-30, 2026-12-03, 2026-12-11 |
| `find_package(pylon)` does not find pylon on Windows, despite Basler's guide | Set `pylon_DIR` = `$ENV{PYLON_DEV_DIR}/CMake/pylon`. Its package version is 12.x, not the suite's 26.x | 2026-11-26 |
| Programs opened before an install do not see new environment variables (`PYLON_DEV_DIR`, `PATH`) | Restart VS Code completely after an install | 2026-11-26 |
| The laptop account has no administrator rights | Ask IT for every admin install in one request | 2026-11-26 |
| `git mv` of a folder fails with "Permission denied" when another program holds it open | Close the program, or move the files one at a time | 2026-11-30 |
| The GitHub CLI (`gh`) is not installed on the laptop, so Claude cannot open or edit pull requests | Open the pull request from the link `git push` prints; Claude gives the description in chat | 2026-11-30 |
| `git pull --ff-only` on `main` failed with "Cannot fast-forward to multiple branches" (cause not found; upstream settings normal) | `git fetch origin`, then `git merge --ff-only origin/main` | 2026-11-30 |
| Edge `--dump-dom` read through `& msedge` in PowerShell gave no page text; `Get-Content` without `-Encoding UTF8` turns `°` into `Â°` | Write the dump to a file with `Start-Process -RedirectStandardOutput` and read it with `Get-Content -Raw -Encoding UTF8` | 2026-12-01 |
| Drive D (internal NVMe, same disk as C:) writes over 3 GB/s for about 69 GiB, then 76–103 MB/s; 16–30 GiB tests don't show it | Test a recording disk with the full recording size before trusting it; keep recordings on D under about 69 GiB | 2026-12-02 |
| pylon's Camera Link interface (part of the full suite IT installed) takes about 65 s on its first device search; any program that searches all interfaces waits that long | Search the USB interface only (device class `BaslerUsb`) | 2026-12-03 |
| A camera plugged in loosely came up at USB 2 speed on another port number with no driver; `capture` said only "No device is available" | Push the plugs fully in at both ends; before a run, check that both cameras show as "USB Composite Device" with status OK (`Get-PnpDevice`) | 2026-12-04, 2026-12-10 |
| Two `capture` processes started at the same moment: one process's camera listing can hold the other's camera just as it opens ("Device is exclusively opened by another client") | Start the second process about 5 s after the first | 2026-12-04 |
| A rerun of the same command replaced earlier reports without warning (`Start-Process -RedirectStandardOutput` overwrites) | Give every run its own file name | 2026-12-04 |
| Cameras on plastic mounts stop sending frames after 4–5 minutes at 45 fps once warm ("Grab timed out", no USB event) | A fan across both cameras for runs over 3 minutes and whenever the live picture is used between recordings; read the temperature line (HAZ-006) | 2026-12-04, 2026-12-11 (95.7 °C with the live picture, no fan; no stop) |
| Prints come out scaled: Edge's default scaling gave 89–90 %; the Epson gave 97.0–97.5 % even at Edge's Scale 100; the 89 % tag sheet was then used for three days | Print from an A4 PDF at true size (`experiments/m2-test-runs/make_print_pages.py`) at Actual size; measure every print across and down with calipers before use; mark or discard wrong prints | 2026-12-08, 2026-12-10, 2026-12-11 |
| Values typed into run-script prompts were taken as measured: the tag sheet was recorded as 100 / 20 mm in every run while the 88 % print was in use; example answers were saved as answers | Check typed facts against the recording (tag size in px against distance) after the first still; prompts without example answers | 2026-12-04, 2026-12-06, 2026-12-09, 2026-12-11 |
| Focusing by eye missed 700 mm | After any focus change, run the three-distance focus check (`experiments/m2-test-runs/record_pc8_pc9.ps1 -FocusCheck`) with the sheet in the middle of that camera's picture; 700 mm must come out sharpest | 2026-12-08, 2026-12-10, 2026-12-11 |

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

## 2026-12-08: `markers` on the 2026-12-06 recordings; D-54 to D-56 [M2, test]
- Goal: the detection numbers for the two 2026-12-06 test recordings (entry of 2026-12-06, Next); settle M2-PC-4 and M2-PC-8 for what is available now (no SSD; camera A away)
- Did: `markers` at `9cec62b`, `--refine subpix`, on both recordings in `D:\m2_tests\stills\` at 15:30, output saved next to each (`markers_2026-12-08_subpix.*`). With the user: D-54 (PC-8 at 600 and 800 mm; 20,148 µs with 0 dB and 5,000 µs with 12 dB; F1.6 focused at 700 mm; camera B first), D-55 (no SSD; PC-4 is 80 s to drive D), D-56 (a recording's `.raw` is deleted once its result is in the log). Under D-56 the user chose to delete only the replay copies for now: four `.raw` files in `D:\recordings\2026-12-04_*_replay_*` (62.6 GiB); the originals `2026-12-04_both_3600` and `2026-12-04_camA_450` are kept. Committed in `03c6dd5`
- Result:
  - `2026-12-06_camA_650_test`: 45 of 45 frames passed, 0 wrong IDs, tag edge about 155 px; detection 27.2 ms average, 52.1 ms longest (laptop clock)
  - `2026-12-06_camA_home_450`: 443 of 450 passed (11 tags missed in 7 frames), 0 wrong IDs, about 162 px; 32.1 ms average, 58.0 ms longest
  - In both, the sheet moved during the recording: tag 0's corner 0 wandered about 130 × 175 px, about 3.5 px per frame, so the largest corner sd (33.8 and 49.9 px) measures that motion, not detection noise
  - Conditions: mains, Balanced, available memory 0.53 and 0.45 GiB, 27 and 24 Chrome processes
- Outcome: partly: `markers` steps 2 and 3 run end to end on real recordings; neither recording counts for M2-PC-8 or M2-PC-9 (sheet moving; distance and print not measured)
- Why / lesson: a recording for PC-8 or PC-9 needs the distance and the printed sheet measured first, and a sheet that does not move during the recording
- Next: new recordings on camera B (entries below)

## 2026-12-09: tag detection settings for blurred tags (D-57) [M2, experiment]
- Goal: find why `markers` with OpenCV's default settings found no tag at 600 mm with the lens focused at 700 mm (focus checks, entry below) while it found them at 700 and 800 mm, and whether another setting finds them without wrong IDs (roadmap M2, experiment "Tag detection and corner jitter")
- Did: `experiments/tag-detection-params/` (`16f80c9`): five detector settings on every frame of 7 recordings, in two runs (13:12 and 13:20). Then, with the user's OK, `markers` uses adaptive threshold windows up to 53 px (D-57, `bb5c5b5`), built clean at 13:27
- Result (detail in the experiment's README):
  - OpenCV's default windows go up to 23 px; a tag cell at 600 mm is about 31 px. With windows up to 53 px: the 600 mm focus check went from 0 to 45 of 45 frames; the 5 ms / 12 dB jitter runs from 416 and 444 to 450 of 450; a recording with the lens 200 mm out of focus from 12 to 430 of 450. The cell margin setting changed nothing
  - 0 wrong IDs in 1,530 frames at every setting. Detection takes 1.5–1.6 times as long: 33–67 ms per frame, against 22.2 ms between frames at 45 fps (laptop clock)
  - On blurred tags the corner found moves by up to about 10 px between settings; which position is nearer the truth is not measured
  - The first recordings made after the change (`2026-12-09_camB_600mm_1711`, entry below): 1,260 of 1,260 frames passed, 0 wrong IDs. Also not used to choose the setting: `2026-12-08_camB_600mm_1731`, with misses where the sheet was at about 500–530 mm or drifting (entry below)
- Outcome: answered for the M2 conditions (D-54)
- Why / lesson: the missed tags never became candidates (0 tag-sized rejected candidates per frame), which pointed at the threshold step, not at reading the bits
- Next: for M3: detection time, and corner accuracy on blurred tags

## 2026-12-08 to 2026-12-09: M2-PC-8 stills and M2-PC-9 jitter on camera B [M2, test]
- Goal: camera B's half of M2-PC-8 and the M2-PC-9 jitter numbers, at 600 and 800 mm (D-50, D-54). Camera A was with the hardware team (user)
- Did:
  - Tag sheet: `D:\m2_tests\tags_36h11_ids0-3_20mm.svg` (header "commit 49d687f-dirty"). The first print came out at 89–90 % (scale bar 89 mm, black squares 18 mm by calipers; Edge's default scaling); reprinted at 100 %: 100 mm and 20 mm (user). Pinned with push pins to a fabric cubicle partition
  - Camera B (40556966) with a 16 mm IR-cut "Mega" M12 lens (user, told after the runs on 2026-12-09), not the 12 mm Evetar M12B1216W that `docs/project-context.md` and D-28 gave for camera B; fixed aperture, about F1.9 (entrance pupil 8.13 mm by calipers, user, 2026-12-10; D-58); the script's "lens at F1.6" was a statement, not a question. The tag sizes fit a focal length of about 15 mm: 14.7–15.6 mm from 245 px at a taped 600 mm, 186–188 px at 800 mm and 217 px at 700 mm (pinhole, 2.0 µm pixels, centre of projection 0–20 mm behind the lens front); a 12 mm lens would give about 197, 148 and 169 px. `camB_working.pfs` (20,148 µs, 0 dB) and `camB_5ms_12dB.pfs` (5,000 µs, 12 dB; `03c6dd5`); `capture` at `7514271`. Mount: an articulated arm on a magnetic base, cable tied to the arm; for the last run (`1711`), the mechanical team's T-mount on the same arm, cameras 300 mm apart, fan on (user)
  - A run script in Claude's scratchpad (not in the repository): checks that camera B shows as "USB Composite Device" and is free; asks for the focus, the lighting, the measured distance (tape, lens front to sheet) and the sheet's caliper readings; records 4 stills of 45 frames per setting, prompting to re-pin the sheet before each, then one 450-frame jitter run per setting; saves `report.txt`, `error.txt` and `conditions.txt` next to each recording in `D:\m2_tests\pc8_pc9\`
  - `markers` at `9cec62b` (`markers_subpix.*`) and, after D-57, at `bb5c5b5` (`markers_w53_subpix.*`), `--refine subpix`; sheet movement and drift worked out from the CSVs (Python, scratchpad)
- Result: every recording received and saved every frame (block IDs complete, pylon counters 0, exit 0). The runs:

  | Run in `D:\m2_tests\pc8_pc9\` | D-50 or D-54 condition not met | Frames passed | Valid run (Claude's reading) |
  |---|---|---|---|
  | `2026-12-08_camB_600mm\failed_1557_*` | camera held by pylon Viewer ("Device is exclusively opened by another client"); nothing recorded | none | No |
  | `2026-12-08_camB_600mm` (16:07–16:22), `2026-12-08_camB_800mm_attempt1` (16:27) | lens focused at 600 mm, not 700 (user, `CORRECTION.txt`); sheet not moved between stills | 600 mm: all; 800 mm: 0–2 of 45 per still, 12 and 0 of 450 (`9cec62b`) | No |
  | `2026-12-08_camB_focus` (16:56–17:02), refocused at 700 mm | none | 700 and 800 mm 45 of 45, 600 mm 0 (`9cec62b`); edge width 10–90 % 5.0 px at 700, 7.4 px at 800, 10–14 px at 600 mm | Focus check |
  | `2026-12-08_camB_800mm_1702` | stills not moved (within 2 px and 0.5°) | stills 44–45 of 45; jitter 450 and 444 (`9cec62b`), 450 and 450 (`bb5c5b5`) | PC-9 only |
  | `2026-12-08_camB_600mm_1706` | tags 229 px, about 650 mm by size; the picture crept about 8.5 px per 10 s; stills not moved | 20 ms 45 of 45; 5 ms 41–43 of 45; jitter 450 and 416 (`9cec62b`) | No |
  | `2026-12-08_camB_600mm_1731` (17:31–17:35), not reported in the session; found on drive D on 2026-12-09 | in two 5 ms stills the tags measure 275–292 px (sheet about 500–530 mm from the lens); the picture drifted 5.5 and 4.6 px in 10 s | 20 ms stills 45 of 45, sheet moved; 5 ms stills 0, 11, 45 and 45 of 45; jitter 450 and 343 (`bb5c5b5`) | No (closest to valid) |
  | `2026-12-09_camB_600mm_1151` (11:52–12:02) | tags 266 px, about 570 mm by size, at the frame's top edge (`NOTE.txt`) | 0 in every recording (`9cec62b`) | No |
  | `2026-12-09_camB_800mm_1207` (12:07–12:16) | none | 8 stills 45 of 45, with `9cec62b` and `bb5c5b5`; sheet moved (tag 0 at x 1274–2164, y 712–1577 px, −2.8° to 7.5°) | PC-8 at 800 mm |
  | `2026-12-09_camB_focus` (12:59–13:05) | none | 700 and 800 mm 45 of 45, 600 mm 0 (`9cec62b`); edge width 5.25, 10.25 and 12.5 px; tags 218, 184 and 247 px | Focus check |
  | `2026-12-09_camB_600mm_1711` (17:12–17:22), T-mount | none | 8 stills 45 of 45, jitter 450 and 450 (`bb5c5b5`); sheet moved (x 1163–1639, y 392–1133 px, 0.5° to 10.2°); tags 244–245 px | PC-8 and PC-9 at 600 mm |

  - M2-PC-9, camera B, `bb5c5b5` (corner sd: the larger of sd x and sd y, over 450 frames; mm on the sheet's plane from the tag size, not 3D tip error):

    | Recording | Corner sd min / median / max | Largest combined | Largest jump | Median in mm | Detection per frame |
    |---|---|---|---|---|---|
    | 800 mm, 20 ms, 0 dB (`1702`, arm) | 0.37 / 0.51 / 1.50 px | 1.95 px | 5.77 px | 0.055 | 37.9 ms |
    | 800 mm, 5 ms, 12 dB (`1702`, arm) | 0.79 / 1.20 / 2.22 px | 2.78 px | 7.65 px | 0.13 | 66.6 ms |
    | 600 mm, 20 ms, 0 dB (`1711`, T-mount) | 0.90 / 1.94 / 2.70 px | 3.26 px | 8.14 px | 0.16 | 31.3 ms |
    | 600 mm, 5 ms, 12 dB (`1711`, T-mount) | 1.70 / 2.39 / 2.84 px | 3.90 px | 8.94 px | 0.20 | 67.2 ms |

  - Where the 600 mm jitter comes from (each corner's movement split into the part shared by all 16 corners, the part shared by one tag's 4 corners, and the rest; 20 ms, 0 dB): the shared part drifted −1.1 and −0.6 px over 10 s on the T-mount (`1711`), against −8.5 px on the arm at about 650 mm (`1706`); the per-tag part is no larger than averaged corner noise would give, so the paper did not move locally; each corner on its own: median 1.83 px at 600 mm (`1711`), 0.74 px at about 650 mm (`1706`), 0.44 px at 800 mm (`1702`). Assumption: on the near side of the 700 mm focus the edges blur more, and the subpix corner refinement gets noisy on wide blurred edges
  - The 800 mm edge width differs between the two focus checks (7.4 px on 2026-12-08, 10.25 px on 2026-12-09); not explained
  - Conditions: mains, Balanced and room lights in every run; available memory 1.9–4.5 GiB; Chrome running in every run although the user was asked to close it (10–24 processes on 2026-12-08, 1 in `1731`; 20 and 16 on 2026-12-09); FpgaCore 70.5–84.8 °C; fan on for `1711` (user), not recorded for the others; USB: `Port_#0007.Hub_#0001` on 2026-12-08, ports 4, 2 and 1 of `Hub_#0005` on 2026-12-09 (which controller not recorded). In `1711` the camera mount was saved as the prompt's example text ("articulated arm on magnetic base, cable tied to the arm"); the camera was on the T-mount (user)
- Outcome: camera B, with its 16 mm lens: all stills passed at 800 mm (`1207`) and 600 mm (`1711`) with `bb5c5b5`, and PC-9 is measured at both distances. On 2026-12-10 the user kept this lens on camera B for the demo, tested at its fixed aperture (D-58), counted `1207` and `1711` as camera B's PC-8 runs and accepted Chrome running for now (D-59): camera B's half of M2-PC-8 is met. PC-8 as a whole waits for camera A
- Why / lesson:
  - The sheet was not moved between stills in three runs on 2026-12-08: the user moved the camera to change the distance and kept the sheet fixed; the prompts did not make clear that the sheet moves between stills. The prompt now says "MOVE THE SHEET", with a re-pin pattern for a sheet pinned to a partition; on 2026-12-09 the stills moved. A check in the script (tag 0 moved at least 20 px or turned at least 2°) was proposed; it waits for the user's numbers
  - The script wrote "focused at 700 mm" without asking; the lens was at 600 mm. It now asks
  - The arm crept after being moved (about 8.5 px per 10 s at 600 mm); on the T-mount the picture held within about 1 px over 10 s
  - The tape and the tag size disagreed twice (about 650 and 570 mm for a planned 600 mm); the tag size in the first still shows it
  - A run made between messages (`1731`) went unreported until the run folders were listed for this entry: list them before writing the log
  - A prompt's example text was saved as the answer (`1711` mount), the same kind of slip as the lighting placeholder (2026-12-04, 2026-12-06). Proposed: prompts without an example answer
  - Chrome keeps running after its window is closed (Assumption): repeat of the Known pitfall on low free memory (2026-11-30, 2026-12-03); no frame lost, available memory at least 1.9 GiB
  - Edge printed the sheet at 89–90 % with its default scaling: a new Known pitfalls row is proposed; the grey print (black about 90–95 of 255, white about 170) repeats the printed-black row. Both wait for the user's OK
- Next:
  - Done 2026-12-10: lenses decided (D-58), runs counted and Chrome accepted (D-59)
  - Camera A's half of PC-8: camera A is back (user, 2026-12-09); its Evetar is F1.6, focus it at 700 mm (D-54). Camera B's lens was taken off for the caliper measurement and refocused by eye (user, 2026-12-10): a focus check at 700 mm before its next marker run
  - Done 2026-12-10 (D-56, approved by the user): 90 `.raw` files in `D:\m2_tests` deleted (65.7 GiB), after checking that every folder keeps its results, notes, settings and conditions files; drive D 117.5 GiB free. Kept: the four jitter `.raw` files of `1702` and `1711` (13.9 GiB)
  - The cameras are 300 mm apart on the T-mount and D-51 starts at 200 mm: settle before the stereo calibration (M3)
  - Proposed: try the other corner refinement methods offline on the `1702` and `1711` jitter recordings (corner noise at 600 mm with the focus at 700 mm; M3); keep those four `.raw` files until the user decides
  - Done 2026-12-11: camera B's lens identified from the vendor's listing (Mouser, screenshot from the user): Basler 2000035184, "Evetar S-mount lens with a fixed focal length of 16 mm and a fixed F-stop of F1.8. With IR-cut filter"; F1.8 is at the low end of the F1.8–2.0 estimate. Noted in D-58, `docs/project-context.md` and the M2-PC-8 row. Image format and closest focus not given: the picture corners are checked in the M3 calibration
  - Found 2026-12-11: these runs used the first, 88 % print of the tag sheet (user; scale bar about 88 mm, black square 17.5 mm), not the 100 % reprint, although every `conditions.txt` says 100 and 20 mm. So M2-PC-8's 20 mm tags (D-27) were not met, and D-59's count of `1207` and `1711` rests on a wrong sheet (the user decides). The pixel figures stand; the "Median in mm" column of the PC-9 table assumed 20 mm tags (multiply by 0.875), and so did the focal-length estimate of about 15 mm (about 17 mm with 17.5 mm tags; the vendor's listing gives 16 mm)

## 2026-12-10: M2-PC-4, both cameras saving to drive D [M2, test]
- Goal: M2-PC-4, both cameras saving at 45 fps for 80 s to drive D with 0 dropped frames and 0 errors (D-55; roadmap M2, experiment "Both cameras at once")
- Did: a run script in Claude's scratchpad (not in the repository) checks for Chrome, that both cameras are listed and free, and each camera's USB location; asks for the lighting, the mount and that the fan is on; starts camera A's `capture --record` and camera B's 5 s later (Known pitfalls), 3,870 frames each (86 s, so that both record together for about 81 s); saves `report_<serial>.txt`, `error_<serial>.txt` and `conditions.txt` next to the recording in `D:\m2_tests\pc4\2026-12-10_1312_both_3870`. `capture` at `7514271`; `camA_working.pfs` and `camB_working.pfs` (20,148 µs, 0 dB). Camera A with the 12 mm Evetar, camera B with the 16 mm lens (D-58); the T-mount on the articulated arm with a magnetic base, cameras 300 mm apart, fan on (user). Run by the user, started 13:12:12 (A) and 13:12:17 (B)
- Result:
  - Each camera: 3,870 of 3,870 frames received and saved; block IDs 0–3869, missing, out of order and invalid 0; failed grabs 0; pylon counters 0; error files empty; exit 0. Each `.raw` 32,115,183,616 bytes = 4,096 + 3,870 × 8,298,496
  - 44.988 fps laptop clock, 44.987 fps camera clock, on both; clock ratio A 1.000025, B 1.000020. Both cameras recording together for 81.18 s (A's last frame minus B's first, laptop clock)
  - Highest slot use 2 of 45 on both; write time per frame A average 2.838 ms, longest 23.163 ms; B 3.670 ms, 26.682 ms (laptop clock)
  - FpgaCore A 75.5 → 90.1 °C, B 74.9 → 89.6 °C
  - Conditions (`conditions.txt`, 13:13): mains, battery 100 %, Balanced, available memory 3.69 GiB; 1 Chrome process before and after the run (Chrome's crash reporter, left after the user closed Chrome; the user chose to run); drive D 57.6 GiB free after the run; room lighting (user); USB A `Port_#0007.Hub_#0001`, B `Port_#0006.Hub_#0001` (which controller not checked in this run). Camera B's listing showed A as "open in another program", so A was already open when B started
- Outcome: M2-PC-4 met in the first run: 80 s at 45 fps to drive D, 0 dropped frames, 0 errors (3,870 frames per camera, 81.2 s together). The experiment "Both cameras at once" is answered
- Why / lesson: the longest write (23–27 ms) was longer than one frame interval (22.2 ms), against at most 13.9 ms on 2026-12-04; the 45 slots absorbed it (highest use 2). Starting B 5 s after A avoided the "exclusively opened" failure of `view9_fan`
- Next: the M3 cooling and the metal mount stay open (HAZ-006). Done 2026-12-10 (D-56, approved by the user): the two `.raw` files deleted (59.8 GiB); the reports, settings and conditions files kept; drive D 117.5 GiB free

## 2026-12-10 to 2026-12-11: M2-PC-8 and M2-PC-9 on camera A [M2, test]
- Goal: camera A's half of M2-PC-8, and its M2-PC-9 jitter numbers, at 600 and 800 mm with the lens at F1.6 focused at 700 mm (D-54, D-58)
- Did:
  - `experiments/basler-pylon-live/configs/camA_5ms_12dB.pfs`: a copy of `camA_working.pfs` with exposure 5,000 µs and gain 12 dB, the only two lines changed (camera B's pair differs in the same two lines)
  - The run script (Claude's scratchpad, now `record_pc8_pc9.ps1`) takes `-Camera A` or `-Camera B`; for camera A it asks the user to confirm F1.6; its prompts no longer contain example answers
  - Camera A first showed on port 2 with no driver (problem code 28, status `0xC0000490`, USB class EF/05), as camera B on 2026-12-04 (repeat of 2026-12-04; the run script's check stopped it before recording); the user plugged it back at both ends and it came up on `Port_#0007.Hub_#0001`
  - Four 45-frame focus checks at 20,148 µs, 0 dB in `D:\m2_tests\pc8_pc9\2026-12-10_camA_focus`, lens at F1.6 focused by eye at 700 mm, distances by tape, T-mount on the articulated arm, room lighting (user). `markers` at `bb5c5b5`, `--refine subpix` (`markers_w53_subpix.*`); edge width with the scratchpad script `edge_width.py` (10–90 % rise across the tags' outer edges, frames 0–9)
- Result:

  | Recording | Frames passed | Tag edge | 10–90 % edge width, median | Largest corner sd |
  |---|---|---|---|---|
  | `focus_700mm_154359` | 0 of 45 (tags not in the middle of the frame, user; repeated) | – | – | – |
  | `focus_700mm_155113` | 45 of 45 | 155 px | 4.25 px | 0.23 px |
  | `focus_600mm_155528` | 45 of 45 | 175–177 px | 9.0 px | 3.24 px |
  | `focus_800mm_160012` | 45 of 45 | 135 px | 3.75 px | 0.22 px |

  - 0 wrong and 0 repeated IDs. Every recording 45 of 45 frames, block IDs complete, pylon counters 0, exit 0; FpgaCore 51.6–68.0 °C
  - Conditions (`conditions.txt`): mains, battery 100 %, Balanced, available memory 2.73–3.69 GiB, 1 Chrome process
  - The tag sizes fit a focal length of about 10.7–11.0 mm (pinhole, 2.0 µm pixels, centre of projection 10 mm behind the lens front, distances as typed), against 12 mm marked; camera B's gave about 15 mm against 16. Corrected 2026-12-11: that assumed 20 mm tags; the sheet was the 88 % print (below), and with 17.5 mm tags the sizes fit about 12.1–12.8 mm (centre of projection 0–20 mm behind the lens front)
  - 2026-12-11, after refocusing at 700 mm (user), `D:\m2_tests\pc8_pc9\2026-12-11_camA_focus`, same method; one start stopped before recording because pylon Viewer still held the camera:

    | Recording | Frames passed | Tag edge | 10–90 % edge width, median | Largest corner sd |
    |---|---|---|---|---|
    | `focus_700mm_151313` | 45 of 45 | 155 px | 4.00 px | 0.20 px |
    | `focus_600mm_151737` | 45 of 45 | 189 px | 6.75 px | 15.6 px |
    | `focus_800mm_152101` | 45 of 45 | 133–134 px | 7.50 px | 0.44 px |

    - 0 wrong and 0 repeated IDs; block IDs complete, pylon counters 0, exit 0; FpgaCore 55.1–59.1 °C. Conditions: mains, Balanced, available memory 2.82–2.94 GiB, 13 Chrome processes
    - In `focus_600mm_151737` the whole picture moved during the second: all 16 corners together, about 15 px from first to last frame, 2.4 px per frame (median; largest 4.8 px), so its edge width includes motion blur. Its tags measure 189 px against 176 px at 600 mm on 2026-12-10: about 560 mm by size (Assumption: size inversely proportional to the distance from a point 10 mm behind the lens front)
  - The tag sheet, measured by the user after these checks (2026-12-11): scale bar about 88 mm, black square 17.5 × 17.5 mm. So camera A's focus checks used the first print (89–90 %, entry of 2026-12-08 to 2026-12-09), not the 100 % reprint that M2-PC-8 needs (20 mm, D-27), although their conditions files say 100 and 20 mm. Every conditions file in `D:\m2_tests\pc8_pc9`, camera A and camera B, says "scale bar 100 mm, black square 20 mm". The focus comparison between distances does not depend on the sheet (same sheet at all three)
  - New prints, 2026-12-11 (from A4 PDFs made from the same SVG files, `D:\m2_tests\*_A4_*.pdf`, drawing scale checked in the PDF): tag sheet scale bar 100 mm and black square 20 × 20 mm; board 100 mm over 4 squares, one direction (user, calipers)
  - The PC-8 runs, 2026-12-11, with the new 20 mm sheet, the lens and focus as after the refocus, `record_pc8_pc9.ps1 -Camera A`: `D:\m2_tests\pc8_pc9\2026-12-11_camA_800mm_1624` and `2026-12-11_camA_600mm_1641`, 8 stills of 45 frames and 2 jitter runs of 450 frames each; distances by tape 800 and 600 mm; T-mount on the articulated arm; room lighting; settings checked in each report (20,148 µs / 0 dB and 5,000 µs / 12 dB)
  - Stills: all 16 passed, 45 of 45 frames each (every tag found once with the right ID), 0 wrong IDs. The sheet moved between stills: tag 0 at x 1475–1607, y 465–1109 px, −5.4° to 8.3° at 800 mm; x 784–2008, y 894–1453 px, −10.9° to 7.2° at 600 mm. Tags 149–152 px at 800 mm and 197–204 px at 600 mm (predicted about 153 and 203 from the focus checks)
  - Every recording: block IDs complete, pylon counters 0, exit 0; FpgaCore 53.2–60.4 °C. Conditions (`conditions.txt`): mains, battery 100 %, Balanced, available memory 3.44–3.64 GiB, 1 Chrome process; USB `Port_#0007.Hub_#0001`
  - M2-PC-9, camera A, `bb5c5b5` (corner sd: the larger of sd x and sd y over 450 frames; mm on the sheet's plane from the tag size, not 3D tip error):

    | Recording | Frames passed | Corner sd min / median / max | Largest combined | Largest jump | Median in mm | Detection per frame |
    |---|---|---|---|---|---|---|
    | 800 mm, 20 ms, 0 dB | 450 | 0.21 / 0.27 / 0.36 px | 0.48 px | 1.74 px | 0.036 | 33.9 ms |
    | 800 mm, 5 ms, 12 dB | 450 | 0.38 / 0.66 / 0.78 px | 1.03 px | 4.44 px | 0.088 | 66.3 ms |
    | 600 mm, 20 ms, 0 dB | 450 | 0.11 / 0.16 / 2.19 px | 2.60 px | 4.62 px | 0.016 | 52.1 ms |
    | 600 mm, 5 ms, 12 dB | 449 | 2.12 / 2.63 / 3.96 px | 4.59 px | 46.8 px | 0.26 | 79.0 ms |

    - 600 mm, 5 ms: the whole picture shook in frames 381–403 (all 16 corners together, up to 47 px at frame 382, dying away over about 0.5 s); tags 0 and 1 were not found in frame 382. Assumption: a knock on the desk, wall or arm. With the shared movement removed, each corner on its own: median 0.68 px
    - 600 mm, both settings: tag 2's corner 3 is noisy (sd 2.19 px at 20 ms against 0.11–0.20 px for the other 15 corners); it lies 112 px from the picture's bottom edge. Assumption: blur and shade at the edge of the picture; the "ID 2" label is 6 mm below the tag, outside the corner search
- Outcome: on 2026-12-10 the lens was not focused at 700 mm (800 mm sharper than 700; Assumption: about 750–800 mm). After the refocus, 700 mm is the sharpest of the three (4.00 px against 6.75 and 7.50). Assumption, from a simple blur model fitted to the three widths: the sharpest distance is now about 650–690 mm; the distance that blurs 600 and 800 mm equally is 686 mm (2 / (1/600 + 1/800)). Camera A's half of M2-PC-8 met: 16 of 16 stills passed with the 20 mm sheet. M2-PC-9 measured on camera A at both distances
- Why / lesson:
  - Focus set by eye missed 700 mm (repeat of 2026-12-08, camera B focused at 600 mm; again on camera B on 2026-12-11); the focus check caught it before the stills. A sheet that is not clamped moves during a 1 s recording and spoils the edge width
  - The sheet's caliper readings were typed as the printed values in every run (camera A and B), so the 88 % sheet went unnoticed for three days; the tag size in pixels against the distance shows it. Proposed: check the tag size after the first still of each run (waits for the user's OK)
- Next: camera B used the 88 % sheet for its runs (user, 2026-12-11; entry of 2026-12-08 to 2026-12-09), so its half of M2-PC-8 is open again (the user decides on D-59); camera B also needs a focus check after its refocus by eye on 2026-12-10

## 2026-12-11: M2-PC-8 on camera B again, with the 20 mm sheet (in progress) [M2, test]
- Goal: camera B's half of M2-PC-8 with the 20 mm sheet (D-27), lens at its fixed F1.8 focused at 700 mm (D-54, D-58); first a focus check, since the lens was taken off and refocused by eye on 2026-12-10
- Did: three 45-frame focus checks, `record_pc8_pc9.ps1 -Camera B -FocusCheck`, `D:\m2_tests\pc8_pc9\2026-12-11_camB_focus`; 20,148 µs, 0 dB; distances by tape; T-mount on the articulated arm, room lighting (user). `markers` at `bb5c5b5`, `--refine subpix`; `edge_width.py`; movement split with `jitter_split.py`
- Result:

  | Recording | Frames passed | Tag edges (IDs 0/1/2/3) | 10–90 % edge width, median (p10–p90) | Sheet movement in the second |
  |---|---|---|---|---|
  | `focus_700mm_171031` | 45 of 45 | 244.5 / 238.1 / 242.0 / 236.9 px | 8.50 px (5.50–16.00) | under 1 px |
  | `focus_600mm_171307` | 45 of 45 | 284.5 / 271.7 / 279.0 / 267.8 px | 18.00 px (14.25–25.00) | 2.6 px |
  | `focus_800mm_171515` | 45 of 45 | 211.4 / 206.8 / 210.0 / 206.1 px | 7.75 px (4.75–13.75) | 11.5 px slow drift, under 1 px frame to frame |

  - 0 wrong IDs; block IDs complete, pylon counters 0, exit 0; FpgaCore 60.3–66.7 °C. Conditions: mains, Balanced, available memory 3.49–3.80 GiB, 1 Chrome process
  - The tags sit in the upper left of camera B's picture (x 553–1374, y 591–1393 px at 700 mm; centre 1920, 1080), and IDs 0 and 2 measure 3–5 % larger than 1 and 3: the sheet is seen at an angle. On 2026-12-09 the tags were near the centre (x 1445–2116, y 853–1523) and the edge width at 700 mm was 5.25 px
  - After refocusing at 700 mm (user), with the run script now showing a live picture (`capture --view`, nothing saved) before each recording and running `markers` and `edge_width.py` straight after it:

    | Recording | Frames passed | Tag edges (IDs 0/1/2/3) | 10–90 % edge width, median (p10–p90) | Sheet movement |
    |---|---|---|---|---|
    | `focus_700mm_180817` | 45 of 45 | 247.9 / 241.4 / 251.9 / 245.4 px | 7.75 px (4.50–16.75) | 1.2 px |
    | `focus_800mm_180939` | 45 of 45 | 210.5 / 205.3 / 211.7 / 207.2 px | 12.25 px (8.50–15.50) | 2.2 px |
    | `focus_600mm_181108` | 45 of 45 | 293.8 / 280.6 / 296.2 / 282.9 px | 14.75 px (11.50–22.25) | 2.6 px |

    - Per tag and side (`edge_width_by.py`, scratchpad): at 700 mm the tags sat in the lower left of the picture (centres x 653–1199, y 1417–1973 px); the two upper tags measure 6.1–8.5 px, the bottom edges of the two lower tags, about 190–310 px from the picture's bottom edge, 12.1 and 15.1 px. At 800 mm (centres x 864–1338, y 1065–1537) 7.6–14.6 px; at 600 mm (x 452–1064, y 1212–1821) 11.1–17.4 px. Corner noise at 700 mm: median 0.24 px per corner
  - The PC-8 runs with the 20 mm sheet, `record_pc8_pc9.ps1 -Camera B` with the live picture before each still; distances by tape; T-mount; room lighting; settings checked in each report:
    - `D:\m2_tests\pc8_pc9\2026-12-11_camB_600mm_1816`: all 8 stills passed, 45 of 45 frames each, 0 wrong IDs; the sheet moved and turned between stills (tag 0 at x 292–2269, y 170–1261 px, −2.6° to 68.7°); tags 278–296 px. Jitter runs 450 of 450 each
    - `D:\m2_tests\pc8_pc9\2026-12-11_camB_800mm_1847`: stills 1–4 at 20 ms / 0 dB and 1–3 at 5 ms / 12 dB passed, 45 of 45 each, tags 206–216 px; still 4 at 5 ms / 12 dB: tag 1 found in 0 of 45 frames, tags 0, 2 and 3 in 45 of 45, 0 wrong IDs. In that still tag 1 is cut off by the picture's bottom edge: its black reaches the last row of the picture (y 2158 of 2159 in frames 0, 22 and 44; crop viewed). The script stopped there, so this run has no jitter runs
    - Every recording: block IDs complete, pylon counters 0, capture exit 0. FpgaCore 76.0–90.6 °C (600 mm run) and 79.7–95.7 °C (800 mm run): the live pictures keep the camera streaming between recordings; the fan was not recorded. Conditions: mains, Balanced, available memory 3.11–3.29 GiB (600 mm), 1 Chrome process
    - M2-PC-9, camera B at 600 mm with the 20 mm sheet (`bb5c5b5`; same columns as camera A's table): 20 ms / 0 dB: 450 frames passed, corner sd 0.83 / 1.53 / 3.18 px, largest combined 4.13 px, largest jump 8.42 px, median 0.109 mm, detection 37.5 ms per frame; 5 ms / 12 dB: 450, 1.24 / 2.22 / 3.22 px, 4.23 px, 11.5 px, 0.158 mm, 65.1 ms. Shared movement of all corners over the 10 s: range 3.8 and 7.0 px; each corner on its own, median 1.44 and 2.07 px
    - `D:\m2_tests\pc8_pc9\2026-12-11_camB_800mm_1900`, repeated as a whole run with the fan on (user): all 8 stills passed, 45 of 45 frames each, 0 wrong IDs; the sheet moved and turned between stills (tag 0 at x 2284–3349, y 1043–1635 px, top edge at 142° to 187°, the sheet upside down); tags 207–221 px. Jitter runs 450 of 450 each. Block IDs complete, pylon counters 0, exit 0; FpgaCore 58.8–84.8 °C; available memory 3.11–3.23 GiB, 1 Chrome process, mains, Balanced
    - M2-PC-9, camera B at 800 mm with the 20 mm sheet: 20 ms / 0 dB: 450 frames passed, corner sd 0.38 / 0.71 / 1.58 px, largest combined 1.96 px, largest jump 6.37 px, median 0.068 mm, detection 33.4 ms per frame; 5 ms / 12 dB: 450, 0.78 / 1.43 / 2.22 px, 2.94 px, 8.59 px, 0.138 mm, 61.9 ms. Shared movement over the 10 s: range under 2.2 px
- Outcome: after the refocus, 700 mm is the sharpest of the three, also when tags at similar places in the picture are compared. Edges near the bottom of camera B's picture are much blurrier than near its middle (Assumption: the lens's sharpness falls off towards the picture's edge; its image format is not given, `docs/project-context.md`); checked again in the M3 calibration. With the 20 mm sheet, camera B's stills all passed at 600 mm (`1816`) and, in the repeated run, at 800 mm (`1900`). In `1847` one still failed because a tag was cut off by the picture's edge (Claude's reading: a placement error, not a detection failure). Which runs count is the user's decision (proposed: D-60)
- Why / lesson: the live picture shows the tags but not how close a tag comes to the picture's edge; the camera heats while the live picture is open (84.8 °C with the fan, 95.7 °C without)
- Next: the user decides which runs count for M2-PC-8. Done 2026-12-11: D-60 (camera A `1624`, `1641`; camera B `1816`, `1900`)

## 2026-12-11: M2 closed; calibration board printed (D-60 to D-62) [M2, decisions]
- Goal: close M2 (roadmap M2, "M2 is done when")
- Did: D-60, the M2-PC-8 runs counted (entries above). The board printed again from the A4 PDF on the inkjet (user): 4 squares 100 mm across (three rows) and down (three columns), read to the mm; not glued, the plate is not available (user). The pen's tags are not attached; its CAD coordinates arrive on Monday (user)
- Result: open against M2's exit rule (D-41): M2-PC-11 and the Hardware items (demo pen, board glued and measured, D-39 orders, I/O cable, camera A's IR-cut check). The roadmap items "Marker detection on still images" and the experiment "Tag detection and corner jitter" ticked
- Outcome: the user closed M2 and moved those items to M3 unchanged (D-61); board layout and inkjet print recorded (D-62, replacing D-33's laser)
- Why / lesson: prints came out scaled three times (repeat of 2026-12-08): the tag sheet at 89–90 % with Edge's default scaling, the board at 97.0–97.5 % with Edge at Scale 100, and the 89 % tag sheet was then used unnoticed for camera B's runs. An A4 PDF at true size, printed at actual size, came out at 100 mm per 4 squares on the same inkjet whose print from the SVG came out at 97.0–97.5 % (Assumption: the PDF's fixed page size kept the printer from fitting the page into its printable area)
- Code review of the branch (`code-reviewer` agent, 2026-12-11): one should-fix and seven minor findings; no must-fix. Fixed with the user's OK: (1) `capture` read the camera's settings again after the grab to write the recording's notes, with no error handling, so a camera that stopped answering would lose the console report and the notes; the settings text is now read once after loading and reused (`app/capture/main.cpp`); (5) a check in `markers` that could never fail removed; (6) comments in `experiments/tag-detection-params/main.cpp` said `markers` uses OpenCV's defaults (true only before D-57). All three programs built (`bb5c5b5-dirty`); `markers` on `2026-12-11_camB_800mm_1900\still_20ms_0dB_1` gave the same report and an identical CSV as before the change. `capture` checked with one 45-frame recording from camera B (`D:\m2_tests\build_check\2026-12-11_193656_camB`, run by the user): 45 of 45 frames received and saved, exit 0, `.raw` 373,436,416 bytes = 4,096 + 45 × 8,298,496; the notes' "Settings in effect" block is line for line the same as in a notes file from the old build (`2026-12-11_camB_800mm_1900\still_20ms_0dB_1`), and the console report still prints it. Conditions: mains, Balanced, available memory 2.00 GiB, 14 Chrome processes, room lighting
- For M3 (minor review findings, not fixed): a run stopped with Esc still ends with "Every frame … (exit code 0)"; the free-space check runs per camera, so two cameras writing to one drive could each pass it and not fit together; the build's "-dirty" mark looks only at `app/`; `drive_write_test.py` overwrites its CSV on a rerun
- The run and analysis scripts were copied from Claude's scratchpad to `experiments/m2-test-runs/` with a README (user's OK)
- Next: commit, `/wrap-up`, pull request, merge and tag `m2-done` (commands shown to the user first); M3 starts with the items moved by D-61
