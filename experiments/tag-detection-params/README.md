# Tag detection settings for blurred tags

**Question:** `markers` (OpenCV's ArUco detector with its default settings, D-50) finds no tags at 600 mm with the lens focused at 700 mm (D-54), but finds them at 700 and 800 mm, although the blur measured against a tag cell is about the same at 600 and 800 mm. Does another detector setting find them, without wrong IDs? Roadmap M2, experiment "Tag detection and corner jitter" (D-28, D-30); the failure blocks M2-PC-8 at 600 mm.

**Suspects (Assumption, before the runs):**
1. The adaptive threshold windows: OpenCV tries windows of 3, 13 and 23 px (`adaptiveThreshWinSizeMax` = 23). At 600 mm a tag cell is about 31 px, wider than the largest window, so a blurred tag may break apart before it becomes a candidate.
2. The cell margin ignored when the bits are read (`perspectiveRemoveIgnoredMarginPerCell` = 0.13): blur may spoil the bits of a tag that did become a candidate.

**Status:** answered for the M2 conditions (see "Answer"); a change to `markers` is proposed to the user.

## Method

`tag_params` (C++20, OpenCV 5.1.0, `main.cpp`) reads `capture`'s `.raw` recordings with `capture`'s reader, converts each frame to grey as `markers` does (`COLOR_BayerRGGB2GRAY`) and runs five detector settings on every frame, all with subpix corner refinement as in the M2 runs:

| Setting | `adaptiveThreshWinSizeMax` | `perspectiveRemoveIgnoredMarginPerCell` |
|---|---|---|
| default | 23 px | 0.13 |
| window 3-53 px | 53 px | 0.13 |
| window 3-103 px | 103 px | 0.13 |
| cell margin 0.30 | 23 px | 0.30 |
| both | 103 px | 0.30 |

For each recording and setting it reports: frames passed (every ID 0-3 found once, no wrong ID; the M2-PC-8 rule), frames each ID was found in, wrong and repeated IDs, rejected candidates of tag size (perimeter at least 400 px) per frame, detection time per frame (laptop steady clock) and, for tags found by both, the largest corner distance to the default setting's corners, in px.

Build (from the repository root, PowerShell; `OpenCV_DIR` set as for `markers`):

```
cmd /c '"C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat" && cmake -S experiments/tag-detection-params -B experiments/tag-detection-params/build -G Ninja -DCMAKE_BUILD_TYPE=Release && cmake --build experiments/tag-detection-params/build'
```

Run: `experiments\tag-detection-params\build\tag_params.exe <file.raw> [<file.raw> ...]`, with OpenCV's `bin` folder on `PATH`.

## Run 1: four 45-frame recordings, 2026-12-09

Build `9cec62b-dirty` (`app/capture/README.md` changed, not code; this program itself not yet committed). Output: `D:\m2_tests\pc8_pc9\tag_params_2026-12-09_run1.txt`. Camera B, focused at 700 mm, 20,148 µs, 0 dB; lens: a 16 mm IR-cut M12 lens (user, told on 2026-12-09 after the runs; about 15 mm by the tag sizes, `docs/log.md`), fixed aperture F1.8 (Basler 2000035184, an Evetar, by the vendor's listing, 2026-12-11; F1.6 was assumed at the time; D-58), not the 12 mm lens of D-28; paper sheet pinned to a fabric partition, camera on an articulated arm (user).

| Recording | default | window 3-53 | window 3-103 | margin 0.30 | both |
|---|---|---|---|---|---|
| focus check 600 mm (`2026-12-09_camB_focus\focus_600mm_130555`) | 0 of 45 | 45 of 45 | 45 of 45 | 0 of 45 | 45 of 45 |
| focus check 700 mm (`focus_700mm_125932`) | 45 of 45 | 45 of 45 | 45 of 45 | 45 of 45 | 45 of 45 |
| focus check 800 mm (`focus_800mm_130303`) | 45 of 45 | 45 of 45 | 45 of 45 | 45 of 45 | 45 of 45 |
| still at about 570 mm, tags at the frame's top edge (`2026-12-09_camB_600mm_1151\still_20ms_0dB_1`) | 0 of 45 | 45 of 45 | 45 of 45 | 0 of 45 | 45 of 45 |
| detection per frame | 18.3-29.5 ms | 32.5-45.7 ms | 57.2-86.1 ms | 18.5-29.6 ms | 57.2-86.6 ms |

- Wrong IDs: 0 and repeated IDs: 0, in every recording and setting. Tag-sized rejected candidates: 0.00 per frame everywhere: the missed tags never became candidates, which fits suspect 1.
- Corners against the default setting, where both found the tag: at 700 mm the same to 0.1 px; at 800 mm median 0.04-0.18 px, largest 7.4-9.4 px; at 600 mm median 2.8-4.1 px, largest 10.5 px. With blurred edges the corner found depends on the window (Assumption: the threshold puts the outline at another place on the blurred edge, and subpix refinement starts from there). Which corner is nearer the true one is not measured.

Reading: suspect 1 holds for these recordings; suspect 2 changes nothing. A window up to 53 px is enough here and costs about 1.6 times the detection time of the default; up to 103 px about 2.9 times.

## Run 2: three 450-frame recordings, 2026-12-09

Same build. Output: `D:\m2_tests\pc8_pc9\tag_params_2026-12-09_run2.txt`. Frames passed of 450:

| Recording | default | window 3-53 | window 3-103 | margin 0.30 | both |
|---|---|---|---|---|---|
| 5 ms, 12 dB, about 670 mm by tag size, labelled 600 mm (`2026-12-08_camB_600mm_1706\jitter_5ms_12dB`) | 416 | 450 | 450 | 416 | 450 |
| 5 ms, 12 dB, 800 mm (`2026-12-08_camB_800mm_1702\jitter_5ms_12dB`) | 444 | 450 | 450 | 444 | 450 |
| 20 ms, 0 dB, 800 mm with the lens focused at 600 mm (`2026-12-08_camB_800mm_attempt1\jitter_20ms_0dB`) | 12 | 430 | 446 | 12 | 429 |
| detection per frame | 18.2-45.5 ms | 30.7-67.3 ms | 54.3-120.7 ms | 18.8-46.1 ms | 54.0-119.9 ms |

- Wrong IDs 0 and repeated IDs 0 in every recording and setting. Tag-sized rejected candidates 0.00-0.05 per frame.
- Corners against the default, where both found the tag: median 0.03-0.22 px, largest 9.8-10.3 px in the first two recordings; median 9.4-10.9 px, largest 21.5 px in the third, where the default found few tags.

Reading: a window up to 53 px also removes the 5 ms / 12 dB misses, at 1.5 times the detection time. With the lens 200 mm out of focus it still misses some frames (430 of 450); up to 103 px misses fewer (446 of 450) at about 3 times the time. The cell margin changes nothing.

## Answer

For the M2 conditions (D-54: F1.6, focused at 700 mm, 600 and 800 mm, 20 ms / 0 dB and 5 ms / 12 dB), OpenCV's default threshold windows (up to 23 px) are the cause of the missed tags; windows up to 53 px find every tag in every frame of the six recordings made with the lens focused at 700 mm (1,080 frames, at about 570 to 800 mm), and no setting gave a wrong ID in 1,530 frames. Caveat: the setting is chosen on these recordings, so a new recording is the first independent check. Open for M3: detection time (33-67 ms per frame against 22.2 ms between frames at 45 fps) and which corner position is nearer the truth on blurred tags.

## Check on new recordings, 2026-12-09

`markers` at `bb5c5b5` (windows up to 53 px) on recordings not used to choose the setting:

- `2026-12-09_camB_600mm_1711` (made after the change; 600 mm by tape and tag size, sheet moved between stills, T-mount): all 1,260 frames passed (8 stills of 45 frames and 2 jitter runs of 450, both settings), 0 wrong IDs.
- `2026-12-08_camB_600mm_1731` (made before the change, analysed after it): 20 ms / 0 dB stills 45 of 45 each; 5 ms / 12 dB stills 0, 11, 45 and 45 of 45, the two failing ones with tags of 275–292 px (sheet about 500–530 mm from the lens, nearer than D-54's 600 mm); jitter runs 450 and 343 of 450, the misses from frame 289 on while the picture drifted. 0 wrong IDs.

The M2-PC-8 runs of 2026-12-11 with the 20 mm sheet (D-60) are a further independent check: `markers` at `bb5c5b5` found every tag in all 32 stills on both cameras at 600 and 800 mm, 0 wrong IDs; the only miss, in a run not counted, was a tag cut off by the picture's edge (log 2026-12-11).

The tag size for `2026-12-08_camB_600mm_1706` (Run 2, first row) is 229 px: about 650 mm against 245 px at a taped 600 mm and 186 px at 800 mm (Assumption: size inversely proportional to distance), nearer than the "about 670 mm" written above.

Log: `docs/log.md`, 2026-12-09 "tag detection settings for blurred tags (D-57)".
