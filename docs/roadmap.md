# Roadmap

The one plan from now to the final demo: what the demo is, the milestones, and for each milestone what to build, what to try first and what to learn. Tick items here as they are done. `docs/STATUS.md` names the item being worked on now.

Learning notes are kept locally in the vault `../Foundation/Math Foundation CV/` (not in git). Learn items below name the vault folder that covers them.

## Final demo

- **What:** the live 3D position of the tip of a marker pen, tracked by the two Basler daA3840-45uc cameras (stereo) and shown live on the Windows laptop.
- **Reported as numbers:** tip error, jitter, latency and dropout, each with the recording and commit.
- **First working demo (M3):** one camera, marker pose plus tip offset.
- **Conditions:** camera about 600 mm from the tip, tip within a 5 × 5 cm area that also moves up and down, room light, no light added at the camera (`docs/project-context.md`).
- **Targets:** tip accuracy and latency are not set yet (open question for the lead). Until they are, results are reported as numbers without pass or fail.
- **Not in scope:** formal V&V, product requirements, regulatory documents.

## Progress

**1 of 6 milestones done.** Current: **M2**.

| M | Milestone | Target week | Deliverable | Status |
|---|---|---|---|---|
| M1 | Both cameras capture stable images | 1 | Each camera at full resolution, saved sequences, 5-minute run | **Done** 2026-11-30 (tag `m1-done`) |
| M2 | Own capture code, recording and replay, marker found in stills | 2 | C++ capture with live view; recorded sequences from both cameras; marker found in still images | Next |
| M3 | First demo: live 3D tip from one camera | 3 | Live tip position, jitter measured with the pen held still | |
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

## M2: Own capture code, recording and replay, marker found in stills

Deliverable: a C++ program that grabs from the Basler cameras and shows them live; sequences from both cameras saved with camera timestamp and frame number and replayed through the same code; the pen's marker found in still images.

### Build
- [ ] OpenCV: choose how to get it on the laptop without administrator rights; add it to `docs/third-party.md` before first use
- [ ] Program 1: list the connected cameras (first CMake build; `pylon_DIR` must point at `Development/CMake/pylon`, see log 2026-11-26)
- [ ] Program 2: grab frames; print size, camera timestamp, frame number and frame rate
- [ ] Program 3: live view (Bayer to colour conversion)
- [ ] Recording: save frames losslessly with camera timestamp, frame number and the camera settings
- [ ] Replay: feed a recording through the same code as the live feed
- [ ] Marker detection on still images

### Experiments
- [ ] Both cameras at once on the laptop: at 373 MB/s each they may exceed one USB controller (Week 1 issues)
- [ ] Frame numbers from the camera (FrameID and Timestamp chunks, off by default) to prove no frame is lost

### Hardware
- [ ] Demo pen as in D-27 (spec v0.1 concept with assumed sizes; geometry model in `experiments/demo-pen-geometry/`): needs who builds it and whether a 3D printer is available (open questions)
- [ ] Spike parts from the RN-004 list: ordering in progress (user, 2026-11-24)

### Carried over from M1 (optional)
- [ ] Camera A: white balance under the current lighting, saved over `camA_working.pfs`
- [ ] Camera A, PC-5: centre 1 mm bars after focusing, 4 corner stars, 8 pt text
- [ ] Camera B: measured 1,000-frame save and 5-minute run
- [ ] For the record: what serial 40557021 is; Device Transport Layer counters; the 15 extra buffers at Stop

### Learn 2. Digital images (vault: `Digital Image Foundation/`)
- [ ] Image representation; pixels and pixel coordinates; resolution and dimensions
- [ ] Channels; grayscale, RGB, BGR, HSV; colour spaces
- [ ] Intensity; bit depth; data types
- [ ] Histograms; dynamic range; contrast and brightness
- [ ] Interpolation; resizing, cropping, rotation, scaling, translation
- [ ] File formats; lossless and lossy compression; raw formats
- [ ] Bayer pattern and demosaicing
- [ ] Pixel formats: Mono8, Mono12, BayerRG8, RGB8, BGR8

### Learn 3. Camera hardware (vault: `Camera-Hardware-Foundation/`)
- [ ] Camera architecture; CMOS and CCD
- [ ] Sensor resolution, pixel size, aspect ratio, readout
- [ ] Global and rolling shutter (the daA3840-45uc is rolling shutter)
- [ ] Exposure time, gain, frame rate and frame interval
- [ ] Sensitivity, signal-to-noise ratio, dynamic range
- [ ] Lens: focal length, f-number, aperture, field of view, depth of field, focus distance
- [ ] Lens distortion; mounts; lens and sensor compatibility; working distance
- [ ] Lighting: ambient light, reflections and glare, motion blur

### Learn 4. Basler ecosystem (vault: `Basler-Camera-Ecosystem/`)
- [ ] Model and interface identification; USB3 Vision and GigE Vision
- [ ] Power, pinouts and connectors
- [ ] pylon installation, pylon Viewer, pylon SDK
- [ ] GenICam and GenTL
- [ ] Discovery, configuration, acquisition
- [ ] Exposure, gain, pixel format and frame rate settings
- [ ] Free-run, software trigger, hardware trigger
- [ ] Buffers, frame timestamps, acquisition statistics

### Learn 5. OpenCV basics
- [ ] OpenCV structure and installation; using it from C++
- [ ] `cv::Mat`: layout, channels, data types, copying versus sharing
- [ ] Load, save and display images
- [ ] Pixel access; masks; arithmetic; ROI
- [ ] Colour conversion, including Bayer to BGR
- [ ] Converting a pylon grab result to `cv::Mat` without an extra copy
- [ ] Debugging: inspecting images and values

### Learn 6. Recording and replay
- [ ] Save frames losslessly with camera timestamp and frame number
- [ ] Record pairs from both cameras with their timestamps
- [ ] Note settings with each recording: exposure, gain, pixel format, power settings
- [ ] Replay a recording through the same code as the live feed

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

### Build
- [ ] Single-camera calibration, stored with camera serial, lens and date
- [ ] Live marker detection and pose (PnP) on the demo pen; one camera must see both tag levels
- [ ] Pivot calibration of the tip offset
- [ ] Live tip position with unit, frame and clock stated; visible state when the pen is lost

### Experiments
- [ ] Marker detection limits: blur, glare, tilt, marker size in pixels
- [ ] Pose ambiguity on the demo pen (HAZ-004)
- [ ] Jitter with the pen held still; spread while pivoting in one divot (RN-002 level L0)

### Hardware
- [ ] Demo pen built and measured (M2, D-27)
- [ ] A divot for pivot calibration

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
- [ ] Latency measurement (LED, RN-002 level L2)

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
- [ ] Capture, processing and display on separate threads with a bounded queue
- [ ] Occlusion, lost tracking and camera disconnect shown to the user, never hidden
- [ ] Live view of both cameras with marker, tip and axes overlays and tracking status
- [ ] Long run with frame rate, latency, jitter, dropped frames, CPU and memory recorded
- [ ] Short results report: numbers, datasets, commits, limits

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
| Tip accuracy and latency targets | M5, M6 pass criteria | Lead |
| Ground truth: CNC, CMM, stages or optical trackers available? (RN-002) | M5, M6 | Hardware, V&V |
| Demo pen (D-27): who builds it, and is a 3D printer available? | M2, M3 | User |
| May a later pen carry electronics? The demo pen has none (D-27) | Product | Lead |
| How far the tip moves up and down: 0–50 mm assumed (D-28) | M3, M4 | User, on the rig |
| Camera timestamps on Windows (RN-001 relied on Linux behaviour) | M4 | Check by experiment |
| Is the Arducam comparison (RN-004) still wanted, now that the demo uses two Baslers? Does "no light added at the camera" drop its 850 nm tests? RN-004 lists a Linux driver as a criterion; only the user can change that | RN-004 | User |
| Must the Basler be the No-Mount version? | Hardware | Lead |
| Drafts waiting for review: RN-002, RN-004, RN-005; HAZ-001 to HAZ-005 (some still mention Ubuntu) | Records | User |

## Later: when the work moves to product

- Dense stereo (StereoBM, StereoSGBM); feature matching (ORB, SIFT, FLANN); Hough; PCA
- Markerless detection; deep learning (CNNs, YOLO, segmentation)
- Optical flow; EKF and UKF
- Qt user interface; OpenGL 3D views
- Unit, integration and hardware-in-the-loop testing; CI; whether CI can reach hardware (ask hardware and V&V)
- Packaging and deployment on Windows; versioning; release documents
- Formal process: requirements, ADRs, interfaces, traceability, V&V. See `docs/archive/product-process.md`
