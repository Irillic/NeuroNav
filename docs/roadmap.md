# Roadmap

The one plan from now to the final demo: what the demo is, the milestones, and for each milestone what to build, what to try first and what to learn. Tick items here as they are done. `docs/STATUS.md` names the item being worked on now.

Learning notes are kept locally in the vault `../Foundation/Math Foundation CV/` (not in git). Learn items below name the vault folder that covers them.

## Final demo

- **What:** the live 3D position of the tip of a marker pen, tracked by the two Basler daA3840-45uc cameras (stereo) and shown live on the Windows laptop.
- **When and for whom:** before 10 January 2027, presented to an R&D panel (D-35).
- **Reported as numbers:** tip error, jitter, latency and dropout, each with the recording and commit.
- **First working demo (M3):** one camera, marker pose plus tip offset.
- **Conditions:** the camera mount stands in front of the pen, 60–80 cm from the pen tip, cameras 200 mm apart and angled towards the tip (D-51); tip within a 5 × 5 cm area that also moves up and down (0–50 mm assumed, D-28); room light plus a flicker-free lamp over the work area, no light at the camera (D-05, D-30) (`docs/project-context.md`).
- **Targets:** the user proposes tip accuracy and latency targets with their justification after the first measurements, and the lead approves them before M5 (D-36). Until then, results are reported as numbers without pass or fail.
- **Not in scope:** formal V&V, product requirements, regulatory documents.

## Progress

**2 of 6 milestones done.** Current: **M3**.

| M | Milestone | Target week | Deliverable | Status |
|---|---|---|---|---|
| M1 | Both cameras capture stable images | 1 | Each camera at full resolution, saved sequences, 5-minute run | **Done** 2026-11-30 (tag `m1-done`) |
| M2 | Own capture code, recording and replay, marker found in stills | 2 | C++ capture with live view; recorded sequences from both cameras; marker found in still images | **Done** 2026-12-11 by the user's decision, M2-PC-11 and open hardware moved to M3 (D-61); tag `m2-done` once merged |
| M3 | First demo: live 3D tip from one camera | 3 | Live tip position, jitter measured with the pen held still | Next; pass criteria not set yet |
| M4 | Stereo and synchronisation | 4 | Tip from both cameras, compared with the one-camera result | |
| M5 | Tracking and numbers | 5 | Continuous tracking with error, jitter, latency and dropout | |
| M6 | Robust final demo and short report | 6 | The final demo and a short results report | |

```mermaid
flowchart LR
  M1[M1 Cameras capture] --> M2[M2 Capture code and recording]
  M2 --> M3[M3 One-camera demo]
  M3 --> M4[M4 Stereo and sync]
  M4 --> M5[M5 Tracking and numbers]
  M5 --> M6[M6 Final demo and report]
```

Why this order (from the 2026-11-30 revision of the learning roadmap):

- A rough one-camera demo comes early because the demo comes first. One camera gives 3D only with markers of known geometry (RN-001), so markers, pose and pivot calibration come in M3.
- Ground truth and latency are started early: ground truth is the biggest technical risk (RN-002), and lag is HAZ-001.
- Recording and replay come in M2, so later work runs on saved data and results can be repeated.
- Stereo needs both exposures at the same moment, so synchronisation sits with stereo in M4. The daA3840-45uc has a rolling shutter (RN-004), which is treated as an error source.

Each milestone's pass criteria are set by the user when it starts, as PC-1 to PC-8 were for M1.

---

## M1: Both cameras capture stable images (done)

Done 2026-11-30 by the user's decision. Evidence: `experiments/basler-pylon-live/Week_1_Progress.md`, `docs/log.md`. Camera A measured: 1,000 raw frames saved at 44.99 fps; 14,933 frames in 332 s at 44.98 fps, 0 missed, 0 failed, no disconnect. Camera B: settings recorded, 45 fps; saving and continuous run reported by the user, not measured.

### Learn 1. Mathematics (vault: `Maths/`): done
- [x] Scalars, vectors, matrices; addition, magnitude, normalisation
- [x] Dot and cross product; matrix multiplication, transpose, inverse
- [x] Linear equations; coordinate geometry; 2D, 3D, Cartesian and polar coordinates
- [x] Trigonometry; degrees and radians; 2D and 3D rotations
- [x] Linear transformations; homogeneous coordinates
- [x] Probability and statistics: mean, median, standard deviation, variance, covariance
- [x] Measurement error and uncertainty; least-squares estimation

Learn 2 to 4 carry over to M2.

---

## M2: Own capture code, recording and replay, marker found in stills (done)

Deliverable: a C++ program that grabs from the Basler cameras and shows them live; sequences from both cameras saved with camera timestamp and frame number and replayed through the same code; the pen's marker found in still images.

### Pass criteria (D-41)

Set by the user on 2026-12-02. Each result is reported against them with its recording and commit.

M2 is done when:
- the Build items are done, except "Measures defined";
- the experiments "Both cameras at once", "Frame numbers from the camera" and "Tag detection and corner jitter" are answered;
- the Hardware items are done: an order counts once it is placed, and the lamp is not part of M2 (it moves with the flicker experiment);
- M2-PC-1 to M2-PC-11 are met.

Closed on 2026-12-11 by D-61: M2-PC-11 and the Hardware items not done (the demo pen, the calibration board, the D-39 orders, the I/O cable, camera A's IR-cut check) moved to M3 unchanged.

Not required for M2: the flicker and pen-speed experiments, and the items carried over from M1.

| # | Criterion | Decided |
|---|---|---|
| M2-PC-1 | Capture settings | 3840 × 2160, BayerRG8, 45 fps, throughput limit Off, auto exposure, gain and white balance Off; each camera with its own `.pfs` (as M1 PC-1) |
| M2-PC-2 | Frame rate | Average within ±1 % of the set rate, per camera, live and while saving (44.55–45.45 fps at 45 fps) |
| M2-PC-3 | Both cameras, live only | 3 minutes at 45 fps; 0 dropped frames, 0 errors |
| M2-PC-4 | Both cameras, saving | 80 s at 45 fps to drive D (D-55; no SSD); 0 dropped frames, 0 errors (3,600 frames per camera, 55.6 GiB) |
| M2-PC-5 | Fallbacks if frames drop | In this order: another USB controller for a camera or the SSD; a lower frame rate, not below 30 fps; faster hardware (D-43). No smaller image region; never save fewer frames than are captured |
| M2-PC-6 | Live view | At least 30 fps displayed; capture still keeps every frame |
| M2-PC-7 | Replay | Both modes: recorded pace and as fast as possible. Identical: every pixel and every D-34 field (camera timestamp, frame ID, arrival time) matches the saved data, all frames in order |
| M2-PC-8 | Markers in stills | Printed AprilTag 36h11, 20 mm (D-27); at 600 mm and 800 mm, lens front to tag sheet (D-54, D-50); 2 exposure and gain settings, 20,148 µs with 0 dB and 5,000 µs with 12 dB, at F1.6 focused at 700 mm (D-54; camera B at its fixed aperture, F1.8, D-58); 4 stills per setting at each distance (16 per camera); both cameras, each passing on its own. Pass: every tag found with the right ID, 0 wrong IDs |
| M2-PC-9 | Corner jitter | 450 frames (10 s at 45 fps) per measurement; standard deviation in pixels for each corner, and the largest across all corners. Numbers only, no limit |
| M2-PC-10 | Conditions and repeats | As M1 PC-8: laptop on mains, power plan recorded, no heavy programs running; 1 run per test (2 if the first fails). Also recorded: lighting, free memory, which USB port is on which controller |
| M2-PC-11 | Hardware measured | The built pen (tag corners, tip) and the board squares are measured with calipers; the values are recorded and used. No tolerance against the design. Moved to M3 (D-61) |

### Build
- [x] OpenCV: 5.1.0, the official pre-built package, unpacked in the user's profile without administrator rights; recorded in `docs/third-party.md` (2026-12-01)
- [x] Program 1: list the connected cameras (first CMake build; `pylon_DIR` must point at `Development/CMake/pylon`, see log 2026-11-26): done 2026-12-02, `app/capture/`
- [x] Program 2: grab frames; print size, camera timestamp, frame number and frame rate: done 2026-12-03, `app/capture/`
- [x] Program 3: live view (Bayer to colour conversion): done 2026-12-03, `app/capture/`; display on its own thread (D-46); M2-PC-6 met with both cameras (log)
- [x] Recording: save frames losslessly with the D-34 fields (camera timestamp, frame ID, arrival time), the camera settings and the lighting; the file format is chosen at this step: done 2026-12-04, `app/capture/`; raw file per camera (D-48); both cameras 80 s on drive D, 0 lost (log)
- [x] Replay: feed a recording through the same code as the live feed: done 2026-12-04, `app/capture/` (`capture --replay`); M2-PC-7 met, replay identical to the saved data (SHA-256) at both paces; two-camera runs with the window on the new code clean, 0 of 8,200 frames lost per camera, twice (log)
- [x] Marker detection on still images: AprilTag 36h11 with OpenCV's ArUco detector, on printed test tags (tag IDs chosen here). Program in `app/markers/` (D-50), steps 1–3 committed 2026-12-06; threshold windows up to 53 px (D-57, `bb5c5b5`). Done 2026-12-11: M2-PC-8 met on both cameras with the 20 mm sheet, 32 of 32 stills, and M2-PC-9 measured (D-60, log)
- [ ] Measures defined: static tip error, jitter, latency and dropout, with conditions and number of repeats (D-36; Claude drafts, the user approves)

### Experiments
- [x] Both cameras at once, as in D-43 and D-55: map ports to USB controllers; both cameras at 45 fps for 3 minutes, live only; then 80 s while saving to drive D (no SSD, D-55); fallbacks in D-43's order. Ports mapped and live part done 2026-12-03: 0 of 8,200 frames lost per camera over 182 s together, one controller (log); saving rehearsal on drive D done 2026-12-04: 3,600 of 3,600 frames saved per camera over 80 s together (log); M2-PC-4 met 2026-12-10: 3,870 of 3,870 frames saved per camera over 81 s together, 0 errors (log)
- [x] Drive D write test (2026-12-02): over 3 GB/s for about 69 GiB, then 76–103 MB/s; too slow for the 3-minute saving run (`experiments/recording-disk-write/`, D-42)
- [x] Frame numbers from the camera (FrameID and Timestamp chunks, off by default) to prove no frame is lost (D-34): answered 2026-12-03, chunks not needed; the block ID and frame timestamp suffice (D-44)
- [ ] Flicker: look for stripes at about 5 ms exposure under the room lights and the lamp (D-30)
- [ ] Pen speed: natural movement, from smear length × mm per pixel ÷ exposure (working figure 50 mm/s until measured)
- [x] Tag detection and corner jitter at the fixed F1.6 aperture with 4–6 px of focus blur, at two or three exposure and gain settings (D-28, D-30): answered 2026-12-11 for the M2 conditions: with threshold windows up to 53 px every tag is found in every still at 600 and 800 mm on both cameras, 0 wrong IDs; corner jitter 0.16–2.63 px (median per run) depending on camera, distance and setting (`experiments/tag-detection-params/`, D-57, D-60, log)

### Hardware
- [ ] Demo pen as in D-27, built by the mechanical team to the D-32 brief before M3; measured with calipers once built. Moved to M3 (D-61): tags not attached yet, CAD coordinates due on Monday (user, 2026-12-11)
- [x] Camera T-mount (D-51; replaces the D-31 rail), pivot divot and pen clamp (D-33), built by the mechanical team before M3: delivered by 2026-12-08 (user)
- [ ] Calibration board: ChArUco, A4, printed and glued to a flat plate by the user; squares measured with calipers (D-33). Printed 2026-12-11 from an A4 PDF on the inkjet: 4 squares 100 mm across and down at three places each (user, to the mm); not yet glued (layout and print: D-62). Moved to M3 (D-61)
- [ ] Orders (D-39): board materials; Arduino Nano 33 IoT kit; a lamp if the existing one flickers. Moved to M3 (D-61)
- [ ] A cable for the cameras' 6-pin I/O connector: identify it from Basler's documentation and check the I/O ratings in a browser before ordering (D-39). Moved to M3 (D-61)
- [ ] Check whether camera A's Evetar lens has an infrared-cut filter (camera B's 16 mm lens is IR-cut, D-58). Moved to M3 (D-61)

### Carried over from M1 (optional)
- [ ] Camera A: white balance under the current lighting, saved over `camA_working.pfs`
- [ ] Camera A, PC-5: centre 1 mm bars after focusing, 4 corner stars, 8 pt text
- [ ] Camera B: measured 1,000-frame save and 5-minute run
- [ ] For the record: what serial 40557021 is; Device Transport Layer counters; the 15 extra buffers at Stop

### Learn 2. Digital images (vault: `Digital Image Foundation/`)
- [x] Image representation; pixels and pixel coordinates; resolution and dimensions
- [x] Channels; grayscale, RGB, BGR, HSV; colour spaces
- [x] Intensity; bit depth; data types
- [x] Histograms; dynamic range; contrast and brightness
- [ ] Interpolation; resizing, cropping, rotation, scaling, translation
- [ ] File formats; lossless and lossy compression; raw formats
- [ ] Bayer pattern and demosaicing
- [ ] Pixel formats: Mono8, Mono12, BayerRG8, RGB8, BGR8

### Learn 3. Camera hardware (vault: `Camera-Hardware-Foundation/`)
- [x] Camera architecture; CMOS and CCD
- [x] Sensor resolution, pixel size, aspect ratio, readout
- [x] Global and rolling shutter (the daA3840-45uc is rolling shutter)
- [x] Exposure time, gain, frame rate and frame interval
- [x] Sensitivity, signal-to-noise ratio, dynamic range
- [ ] Lens: focal length, f-number, aperture, field of view, depth of field, focus distance
- [ ] Lens distortion; mounts; lens and sensor compatibility; working distance
- [ ] Lighting: ambient light, reflections and glare, motion blur

### Learn 4. Basler ecosystem (vault: `Basler-Camera-Ecosystem/`)
- [x] Model and interface identification; USB3 Vision and GigE Vision
- [x] Power, pinouts and connectors
- [x] pylon installation, pylon Viewer, pylon SDK
- [x] GenICam and GenTL
- [x] Discovery, configuration, acquisition
- [x] Exposure, gain, pixel format and frame rate settings
- [x] Free-run, software trigger, hardware trigger
- [x] Buffers, frame timestamps, acquisition statistics

### Learn 5. OpenCV basics
- [ ] OpenCV structure and installation; using it from C++
- [ ] `cv::Mat`: layout, channels, data types, copying versus sharing
- [ ] Load, save and display images
- [ ] Pixel access; masks; arithmetic; ROI
- [ ] Colour conversion, including Bayer to BGR
- [ ] Converting a pylon grab result to `cv::Mat` without an extra copy
- [ ] Debugging: inspecting images and values

### Learn 6. Recording and replay
- [x] Save frames losslessly with camera timestamp and frame number
- [x] Record pairs from both cameras with their timestamps
- [x] Note settings with each recording: exposure, gain, pixel format, power settings
- [x] Replay a recording through the same code as the live feed

### Learn 7. Filtering and enhancement (short)
- [ ] Image noise; Gaussian, median and box filtering
- [ ] Brightness, contrast and gamma
- [ ] Histogram equalisation and CLAHE (when they help and when they distort)

### Learn 8. Segmentation and morphology (short)
- [ ] Global, Otsu and adaptive thresholding
- [ ] Colour and HSV thresholding; masks
- [ ] Connected components
- [ ] Erosion, dilation, opening, closing

### Learn 9. Edges and contours (short)
- [ ] Image gradients; Sobel; Canny
- [ ] Contour detection and hierarchy
- [ ] Polygon approximation (the four corners of a square tag)
- [ ] Area, perimeter, bounding and rotated rectangles
- [ ] Image moments and centroids

### Learn 10. Sub-pixel precision
- [ ] Why sub-pixel corner or centre accuracy matters for millimetre results
- [ ] Sub-pixel corner refinement (for example `cornerSubPix`)

---

## M3: First demo, live 3D tip from one camera

Deliverable: live 3D tip position from one camera, with jitter measured on the pen held still.

### Moved from M2 (D-61): done before M3's calibration and pen work
- [ ] M2-PC-11, unchanged: the built pen (tag corners, tip) and the board squares are measured with calipers; the values are recorded and used. No tolerance against the design
- [ ] Calibration board glued to a flat plate; squares measured across and down to 0.01 mm, and flatness checked, after gluing (D-33, D-62)
- [ ] Orders (D-39): board materials; Arduino Nano 33 IoT kit; a lamp if the existing one flickers
- [ ] A cable for the cameras' 6-pin I/O connector: identify it from Basler's documentation and check the I/O ratings in a browser before ordering (D-39)
- [ ] Check whether camera A's Evetar lens has an infrared-cut filter (camera B's 16 mm lens is IR-cut, D-58)

### Build
- [ ] Single-camera calibration with the ChArUco board (D-33, D-62), stored with camera serial, lens and date
- [ ] Live marker detection and pose (PnP) on the demo pen; one camera must see both tag levels
- [ ] Pivot calibration of the tip offset
- [ ] Live tip position with unit, frame and clock stated; visible state when the pen is lost

### Experiments
- [ ] Marker detection limits: blur, glare, tilt, marker size in pixels
- [ ] Pose ambiguity on the demo pen (HAZ-004)
- [ ] Jitter with the pen clamped still; spread while pivoting in one divot (RN-002 level L0)
- [ ] Usable motion range on the rig (spec v0.1 §3.2, §12): lean 0°, 15°, 30° and 45° in four directions, rotation about the shaft, the hand between the levels; how often one camera sees both levels
- [ ] Pen travel up and down on the rig (0–50 mm assumed, D-28)

### Hardware
- [ ] Demo pen built and measured (M2, D-27, D-32; moved from M2 by D-61; CAD coordinates due on Monday, tags to be attached)
- [ ] Pivot divot and pen clamp from the mechanical team (D-33)

### Learn 11. Camera geometry
- [ ] World, camera, image and pixel coordinate systems
- [ ] Pinhole model and perspective projection
- [ ] Intrinsic matrix: focal length in pixels, principal point
- [ ] Extrinsics: rotation matrix and translation vector
- [ ] Projection matrix; camera-to-world transformation

### Learn 12. Single-camera calibration
- [ ] Calibration targets: checkerboard, circle grid, ChArUco
- [ ] Choosing calibration images (coverage, tilt, distance)
- [ ] Radial and tangential distortion; distortion coefficients
- [ ] Reprojection error and what it does and does not tell you
- [ ] Undistortion
- [ ] Storing calibration parameters with camera serial, lens and date
- [ ] Validation on images not used for calibration

### Learn 13. Fiducial markers
- [ ] How ArUco and AprilTag encode an ID and find corners
- [ ] Marker dictionaries and size
- [ ] Marker detection parameters and corner refinement
- [ ] Detection failures: blur, glare, tilt, small size in pixels
- [ ] Several markers on one rigid body (the two-level demo pen, D-27)

### Learn 14. Pose from one camera
- [ ] 3D-to-2D correspondences
- [ ] Perspective-n-Point: P3P, EPnP, iterative, IPPE for planar targets
- [ ] PnP with RANSAC
- [ ] Rotation vectors and the Rodrigues formula
- [ ] Pose ambiguity for planar markers: why it happens and how it flips the tip (HAZ-004)
- [ ] Pose error: why depth along the viewing axis is the weakest direction

### Learn 15. Tip offset and pivot calibration
- [ ] Rigid body frame; marker-to-tip offset
- [ ] Pivot calibration: tip fixed in a divot, body rotated through a cone of about 60°, about 100 poses (RN-003 F4)
- [ ] Least-squares solution for tip offset and pivot point
- [ ] RMS pivot residual; soft surfaces shift the pivot (RN-002 F10)
- [ ] Keep calibration poses apart from test poses (RN-002)

### Learn 16. First measurements
- [ ] Jitter of the tip with the pen held still (RN-002 level L0)
- [ ] Spread of the tip while pivoting in one divot
- [ ] Report as numbers with the dataset and commit

---

## M4: Stereo and synchronisation

Deliverable: tip position from both cameras, compared with the one-camera result.

### Build
- [ ] Both cameras triggered together; frames paired by timestamp and frame number
- [ ] Stereo calibration
- [ ] Triangulated marker points and tip position

### Experiments
- [ ] Hardware trigger delay and jitter between the two cameras
- [ ] Rolling-shutter skew on a moving pen (RN-004 D11); readout time with a short LED flash (RN-001)
- [ ] Camera timestamps on Windows (open question)

### Learn 17. Stereo setup
- [ ] Baseline, parallel and converging configuration
- [ ] Overlap, stereo field of view and working volume
- [ ] Depth resolution and accuracy versus baseline and distance

### Learn 18. Synchronisation
- [ ] Why unsynchronised frames give wrong 3D positions on a moving pen
- [ ] Hardware trigger for both cameras; trigger delay and jitter
- [ ] Software trigger and its limits
- [ ] Camera timestamps; pairing frames by timestamp and sequence number
- [ ] Dropped frame detection

### Learn 19. Rolling shutter
- [ ] Readout time and row-by-row exposure
- [ ] Skew of a moving marker group (RN-004 D11)
- [ ] Measuring readout time with a short LED flash (RN-001)

### Learn 20. Epipolar geometry (core only)
- [ ] Epipolar plane, lines and epipoles
- [ ] Essential and fundamental matrices
- [ ] Epipolar constraint as a check on correspondences

### Learn 21. Stereo calibration
- [ ] Camera-to-camera rotation and translation
- [ ] Stereo calibration validation
- [ ] Rectification: what it is (needed mainly for dense matching; optional here)

### Learn 22. Triangulation
- [ ] Back-projection: pixel to ray
- [ ] Linear triangulation with projection matrices; `triangulatePoints`
- [ ] Homogeneous to Euclidean coordinates
- [ ] Reprojection check of the result
- [ ] Depth uncertainty and how it grows with distance

---

## M5: Tracking and numbers

Deliverable: continuous tracking with error, jitter, latency and dropout reported as numbers.

### Build
- [ ] Rigid-body pose of the pen from the tag corners in both images together, since under rule B a level may be seen by one camera only (D-29); tip from pose plus pivot-calibrated offset; each tip states which tags and cameras it used
- [ ] Tracking over time: start, loss and recovery shown on screen
- [ ] Accuracy and latency targets proposed by the user and approved by the lead before M5 starts (D-36)
- [ ] Latency measurement (LED switched by the Arduino Nano 33 IoT, RN-002 level L2, D-39)
- [ ] Ground truth for tip accuracy decided (open questions) and the accuracy test run against it

### Learn 23. Transformations
- [ ] Homogeneous transforms; composition and inversion
- [ ] Euler angles, axis-angle, rotation vectors, quaternions
- [ ] Rotation interpolation

### Learn 24. Rigid-body pose from 3D points
- [ ] Marker correspondence across cameras
- [ ] Kabsch and Procrustes
- [ ] 6-DoF pose of the pen from triangulated points, and from the corners in both images together when a level is seen by one camera only (D-29)
- [ ] Tip from pose plus pivot-calibrated offset
- [ ] Camera-to-world calibration

### Learn 25. Tracking over time
- [ ] Track start, maintenance, loss and recovery
- [ ] Simple smoothing and its delay
- [ ] Kalman filter: state, prediction, update, process and measurement noise
- [ ] Outlier rejection; motion discontinuity detection

### Learn 26. Latency
- [ ] Where latency comes from: exposure, readout, transfer, processing, display
- [ ] Measuring it with an LED (RN-002 level L2)
- [ ] Stale or lagged positions as a hazard (HAZ-001)

---

## M6: Robust final demo and short report

Deliverable: the final demo and a short results report.

### Build
- [ ] Capture, processing and display on separate threads with a bounded queue (display thread since M2, D-46)
- [ ] Occlusion, lost tracking and camera disconnect shown to the user, never hidden
- [ ] Live view of both cameras with marker, tip and axes overlays and tracking status
- [ ] Long run with frame rate, latency, jitter, dropped frames, CPU and memory recorded
- [ ] Recovery numbers (spec v0.1 §9: retry count, timeouts, re-acquisition threshold) and the display layout (§7), set by the user
- [ ] Short results report for the R&D panel (D-35): numbers, datasets, commits, limits; HAZ-001 to HAZ-005 reviewed first; the source of the "under 2 mm" figure checked in a short research note (D-36)

### Learn 27. Application structure
- [ ] Modern C++: RAII, smart pointers, move semantics, exceptions
- [ ] Threads, mutexes, condition variables, atomics
- [ ] Producer-consumer with a bounded image queue; ring buffers
- [ ] Logging and visible errors (no silent default values)
- [ ] Configuration files; CMake basics

### Learn 28. Robustness
- [ ] Partial and full occlusion
- [ ] False positives and negatives; marker mismatch
- [ ] Detection and tracking confidence
- [ ] Lighting changes, reflections, motion blur
- [ ] Workspace boundary; tracking failure shown to the user
- [ ] Camera disconnection and reconnection

### Learn 29. Display
- [ ] Live view of both cameras with overlays (an OpenCV window is enough)
- [ ] Marker, tip and axes overlays; tracking status and warnings

### Learn 30. Accuracy and performance
- [ ] Accuracy versus precision; repeatability
- [ ] Position, angular and tip errors
- [ ] Static and moving tests; tests across the workspace
- [ ] Frame rate, latency, jitter, dropped frames, CPU and memory
- [ ] Long-duration run

### Learn 31. Ground truth (start the questions now)
- [ ] Reference frames for measurement
- [ ] Fixtures, CNC parts, stages, CMM, optical trackers (ask hardware and V&V)
- [ ] Uncertainty of the reference itself (HAZ-003)
- [ ] Comparing measurements; error distributions
- [ ] RN-002 levels L0 to L2

---

## Open questions that affect the plan

| Question | Affects | Ask |
|---|---|---|
| If time runs short before the R&D panel demo, which matters more: tracking with both cameras, or measured accuracy and latency numbers? | M4–M6 | Lead, before M4 |
| Approve the accuracy and latency targets the user proposes (D-36) | M5, M6 pass criteria | Lead, about 21 December |
| Ground truth for tip accuracy (RN-002). Deferred to M5. No other team can help within the timeline; software checks show precision only; a printed-board distance test and a self-made divot bar measured with calipers are the low-cost options | M5, M6 | User, at M5 |
| How far the tip moves up and down: 0–50 mm assumed (D-28) | M3, M4 | User, on the rig |
| Camera frame IDs and timestamps on Windows (D-34) | M2, M4 | Check by experiment |
| Recovery numbers (spec v0.1 §9) and display layout (spec v0.1 §7) | M6 | User, at M6 |
| Demo working surface, and whether the needle enters it (D-33) | M6 | User, at M6 |
| May a later pen carry electronics? The demo pen has none (D-27). Deferred to the product phase | Product | Lead |
| Must the Basler be the No-Mount version? Deferred to the product phase | Product | Lead |
| Drafts to review: RN-004 and RN-005 during M2; RN-002 at M5; HAZ-001 to HAZ-005 before the M6 report | Records | User |
| Spec v0.1 (kept outside the repo) is behind D-29 to D-33: §10 visibility rule, §3.1 tip point, §5 rig. Its owner updates it | Records | User |

## Later: when the work moves to product

- Dense stereo (StereoBM, StereoSGBM); feature matching (ORB, SIFT, FLANN); Hough; PCA
- Markerless detection; deep learning (CNNs, YOLO, segmentation)
- Optical flow; EKF and UKF
- Infrared markers and lighting, the clinical norm (RN-003, RN-004; not used in the demo, D-37)
- Qt user interface; OpenGL 3D views
- Unit, integration and hardware-in-the-loop testing; CI; whether CI can reach hardware (ask hardware and V&V)
- Packaging and deployment on Windows; versioning; release documents
- Formal process: requirements, ADRs, interfaces, traceability, V&V. See `docs/archive/product-process.md`
