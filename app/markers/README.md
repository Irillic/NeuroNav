# markers

Roadmap M2, Marker detection on still images (D-50): find the pen's AprilTag 36h11 tags in recordings made with `capture --record`, offline. Step 1: write the print sheet of test tags. Step 2: find the tags in every frame of a recording and report them. Step 3, not yet written: corner jitter (M2-PC-9) and a CSV of the corners.

## Language and tools

C++20; MSVC 19.52 (Build Tools 2026); CMake 4.3.1 and Ninja 1.13.2, bundled with the Build Tools; OpenCV 5.1.0 (`opencv_world510`) (`docs/third-party.md`). No pylon: this program never opens a camera. The recording reader is `capture`'s (`app/capture/recording.h`, `recording.cpp`), built into this program as well.

## Before the first build

In a PowerShell, `echo $env:OpenCV_DIR` must print `C:\Users\ashish.baruah\tools\opencv\build`. If it is empty, sign out of Windows and back in. Without it, CMake stops with a message, and `markers.exe` cannot find the OpenCV DLL.

## Build

From the repository root, in PowerShell:

```
cmd /c '"C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat" && cmake -S app/markers -B app/markers/build -G Ninja -DCMAKE_BUILD_TYPE=Release && cmake --build app/markers/build'
```

The output goes to `app/markers/build/`, which git ignores. The git commit is written into the program by `app/capture/build_info.cmake`, shared with `capture`.

## Run

Write a print sheet of the pen's tags (D-50: IDs 0–3, black square 20 mm), into a new file outside the repository:

```
app\markers\build\markers.exe --sheet D:\m2_tests\tags_36h11_ids0-3_20mm.svg --ids 0,1,2,3 --tag-mm 20
$LASTEXITCODE
```

Print it:

1. Open the `.svg` in Edge and print it (Ctrl+P), on matte paper, at best quality (`docs/log.md`, Known pitfalls: a printed black read 88–102 of 255).
2. Scale 100 % (actual size), never "fit to page".
3. With calipers, measure the scale bar (printed as 100 mm) and the edge of one black square (printed as the `--tag-mm` value). Note both in the log.
4. Glue the sheet flat to a rigid plate, as for the calibration board (D-33).

Find the tags in a recording made with `capture --record` (one camera's `.raw` file), with a check picture of the first frame:

```
app\markers\build\markers.exe --raw D:\m2_tests\stills\2026-12-06_camA_650_test\40314045.raw --ids 0,1,2,3 --refine subpix --picture D:\m2_tests\stills\2026-12-06_camA_650_test\check_subpix.png
$LASTEXITCODE
```

## Interface

Two jobs: `--sheet` writes a print sheet, `--raw` finds the tags in a recording. Each refuses the other's arguments; every wrong argument stops with a message and the usage text.

### Print sheet

- Arguments: `--sheet <file.svg>`, `--ids <id,id,...>` and `--tag-mm <size>`, all three needed.
  - IDs are whole numbers from 0 to 586 (the 587 codes of AprilTag 36h11), separated by commas, none twice.
  - The size is the edge of the black square, in mm, above 0 and at most 40 (D-50).
  - An existing file is never replaced: every sheet gets its own name.
- The sheet: an SVG, A4 portrait, 1 unit = 1 mm, origin at the page's top-left corner, x to the right, y down. 20 mm page margins; three header lines (family, IDs, black-square and cell size, "print at 100 %", the commit and OpenCV version); tags two to a row, 20 mm of white between them, each labelled "ID n" 5 mm below its black square; then a 100 mm × 2 mm scale bar.
- Each tag's cells come from OpenCV's own AprilTag 36h11 list (`generateImageMarker`, one pixel per cell), the list the detector will use. The program checks that each tag is 8 × 8 cells, only black or white, with an all-black border, and stops otherwise. Neighbouring black cells in a row are drawn as one rectangle, and the tags are drawn with sharp edges (`shape-rendering="crispEdges"`).
- Output on the console: the file written, the IDs, the black-square and cell size and the scale-bar length.

### Tags in a recording

- Arguments: `--raw <file.raw>` (a recording of one camera, BayerRG8), `--ids <id,id,...>` (the tags expected in every frame) and `--refine none|subpix|contour|apriltag` (OpenCV's corner refinement method; always given, so every report names it), all three needed; `--picture <file.png>` optional, never replacing an existing file.
- The recording is read in order, unbuffered, by `capture`'s reader, which checks the file header and size first and each frame's index while reading; any mismatch stops the program with exit code 2. Nothing is skipped.
- Per frame: the frame is lent by the reader and used without copying; it is converted from BayerRG8 to grey (OpenCV `COLOR_BayerRGGB2GRAY`) into one grey image reused for every frame, then OpenCV's ArUco detector looks for AprilTag 36h11 tags with the chosen refinement and OpenCV's default settings otherwise. Grey conversion and detection are timed separately on the laptop steady clock.
- Each tag found is one of: an expected ID, counted for that ID; an ID not in `--ids`, a **wrong ID**; or an expected ID already found in that frame, a **repeated ID**. An expected ID not found in a frame is **missed**. A frame passes when every expected ID is found once and there is no wrong ID.
- With `--picture`, frame 0 is converted to colour and saved at full size with each found tag's outline, its corner 0 (a small red square: the tag's top-left corner as printed) and its ID drawn by OpenCV (`drawDetectedMarkers`).
- Positions: corners in px in that camera's image, OpenCV's convention: (0, 0) is the centre of the top-left pixel, x to the right, y down. Frames are named by their index in the file and their block ID (the camera's frame number, D-34).
- Output on the console: the recording (file, frames, camera, size, pixel format), the detector and refinement, the expected IDs; then per expected ID the frames it was found in, the tag's average edge length in px over those frames and the first frame it was missed in; wrong IDs and repeated IDs, each with how often and the first frame; the frames that passed; the grey conversion and detection time per frame (average and longest); and the last line, whether every frame passed.

### Both

- The first line on the console gives the program, the git commit it was built from (`-dirty` if `app/` had uncommitted changes) and the OpenCV version.
- Exit codes: 0 done (sheet written; or every frame of the recording passed); 2 error, including a wrong argument (with the usage text) or a recording that fails its checks; 3 the recording was read to the end, but in at least one frame an expected tag was missed or a wrong or repeated ID found.

## Files

- `CMakeLists.txt`: the build description; also builds `app/capture/recording.cpp`
- `main.cpp`: the program
