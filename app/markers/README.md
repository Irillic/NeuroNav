# markers

Roadmap M2, Marker detection on still images (D-50): find the pen's AprilTag 36h11 tags in recordings made with `capture --record`, offline. Step 1, this version: write the print sheet of test tags.

## Language and tools

C++20; MSVC 19.52 (Build Tools 2026); CMake 4.3.1 and Ninja 1.13.2, bundled with the Build Tools; OpenCV 5.1.0 (`opencv_world510`) (`docs/third-party.md`). No pylon: this program never opens a camera.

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

## Interface

- Arguments: `--sheet <file.svg>`, `--ids <id,id,...>` and `--tag-mm <size>`, all three needed.
  - IDs are whole numbers from 0 to 586 (the 587 codes of AprilTag 36h11), separated by commas, none twice.
  - The size is the edge of the black square, in mm, above 0 and at most 40 (D-50).
  - An existing file is never replaced: every sheet gets its own name.
  - Every wrong argument stops with a message and the usage text.
- The sheet: an SVG, A4 portrait, 1 unit = 1 mm, origin at the page's top-left corner, x to the right, y down. 20 mm page margins; three header lines (family, IDs, black-square and cell size, "print at 100 %", the commit and OpenCV version); tags two to a row, 20 mm of white between them, each labelled "ID n" 5 mm below its black square; then a 100 mm × 2 mm scale bar.
- Each tag's cells come from OpenCV's own AprilTag 36h11 list (`generateImageMarker`, one pixel per cell), the list the detector will use. The program checks that each tag is 8 × 8 cells, only black or white, with an all-black border, and stops otherwise. Neighbouring black cells in a row are drawn as one rectangle, and the tags are drawn with sharp edges (`shape-rendering="crispEdges"`).
- Output on the console: the program, the git commit it was built from (`-dirty` if `app/` had uncommitted changes) and the OpenCV version, then the file written, the IDs, the black-square and cell size and the scale-bar length.
- Exit codes: 0 sheet written; 2 error, including a wrong argument (with the usage text).

## Files

- `CMakeLists.txt`: the build description
- `main.cpp`: the program
