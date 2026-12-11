# M2 test runs: run scripts and analysis scripts

The scripts that made and analysed the M2 pass-criteria runs of 2026-12-08 to 2026-12-11 (M2-PC-4, M2-PC-8, M2-PC-9; D-55, D-60). They were written in Claude's scratchpad during the sessions and copied here on 2026-12-11 so that the runs cited in `docs/log.md` stay reproducible. Throw-away test code, not part of `app/`: nothing in `app/` uses them.

**Needs:** `app/capture` and `app/markers` built (their READMEs); Windows PowerShell 5.1; Python 3.15 with the standard library only (`docs/third-party.md`); OpenCV's `bin` folder, which `record_pc8_pc9.ps1` puts on `PATH` for its own window. Recordings go to drive D under `D:\m2_tests\` and are never overwritten: every run makes a new folder.

**Run** each PowerShell script with `powershell -ExecutionPolicy Bypass -File experiments\m2-test-runs\<script>.ps1 <arguments>` from the repository root. Every run script asks for the lighting before recording and saves the laptop's conditions (`conditions.txt`: mains, power plan, free memory, Chrome processes) next to the recording.

## Run scripts

| Script | What it does | Used for |
|---|---|---|
| `record_pc8_pc9.ps1 -Camera A\|B -DistanceMm 600\|700\|800 [-FocusCheck] [-StillsOnly]` | Checks the camera is a "USB Composite Device" and free; asks for the mount, focus, lighting, measured distance and the tag sheet's caliper readings; before each recording opens a live picture (`capture --view`, nothing saved) until Esc; records 4 stills of 45 frames per setting (20,148 µs / 0 dB, 5,000 µs / 12 dB), the sheet moved between stills, then one 450-frame jitter run per setting; runs `markers` on each recording straight away and stops if a still misses a tag. `-FocusCheck`: one 45-frame recording plus the edge width (`edge_width.py`) | M2-PC-8 and M2-PC-9 (D-50, D-54, D-60) |
| `pc4_both.ps1 [-Frames 3600\|3870]` | Both cameras saving to drive D, camera B started 5 s after camera A, fan on | M2-PC-4 (D-55) |
| `capture_check.ps1` | One 45-frame recording from camera B, to check a new `capture` build | The code-review fix of 2026-12-11 |

The live picture and the immediate `markers` check were added on 2026-12-11, after camera A's runs and before camera B's second set (log).

## Print files

| Script | What it does |
|---|---|
| `charuco_board.py <out.svg>` | The ChArUco board of D-62 as an SVG at true size (10 × 7 squares of 25 mm, 18 mm markers, DICT_5X5_100 IDs 0–34), in the layout of OpenCV's `generate_pattern.py`, which needs numpy (not installed) |
| `make_print_pages.py <sheet.svg> <out.html> <page_w_mm> <page_h_mm> <left_mm> <top_mm>` | Wraps a print sheet in an HTML page with a fixed A4 page size; Edge's `--print-to-pdf` then gives a PDF at true size (printed at actual size: 100 mm per 4 board squares on the inkjet, where the SVG printed at 97 %) |

## Analysis scripts

All read `markers`' CSV (`--csv`), and some the `.raw` recording; positions in px in the camera's image (OpenCV's convention), times on the laptop clock at 44.988 fps.

| Script | What it prints |
|---|---|
| `edge_width.py <file.raw> <markers.csv>` | 10–90 % edge rise width (px) across the tags' outer edges in frames 0–9: the focus checks |
| `edge_width_by.py <file.raw> <markers.csv>` | The same per tag and per side, with each tag's centre in the picture |
| `still_positions.py <run folder> [csv name]` | Tag 0's corner 0 and top-edge angle in each still: shows that the sheet moved between stills |
| `jitter_summary.py <markers.txt> ...` | Min, median and max of the per-corner sd, the largest combined sd and the largest jump, from `markers`' report |
| `jitter_split.py <markers.csv> ...` | Splits corner jitter into the part shared by all corners (sheet or camera moving) and each corner on its own |
| `jitter_tags.py <markers.csv> ...` | Splits it three ways: shared, per tag, per corner |
| `drift.py`, `track.py <markers.csv> ...` | Movement of the picture over a recording (2026-12-08 runs) |
| `crop_frame.py <file.raw> <markers.csv> <out.png> <frame>` | A 2 × 2-binned grey crop of the tag area of one frame, as PNG |
