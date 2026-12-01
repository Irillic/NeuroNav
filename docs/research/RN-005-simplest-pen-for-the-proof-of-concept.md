# RN-005: The simplest pen for the proof of concept

| Field | Value |
|---|---|
| State | Draft |
| For the demo | Replaced by D-27 (2026-12-01): the demo uses the two-level pen with 2 + 2 AprilTags from spec v0.1. This note stays as background for the product |
| Date | 2026-11-25 |
| Question | What is the simplest, lowest-cost pen that can prove single-camera tip tracking in the proof of concept, with passive markers in room light, and which other pen approaches should be kept for the product? |
| Decision it supports | Which test pen to build for the camera spike, and which grip and lean range to design for. The final choice joins the combined decision on camera, lens, filter and markers (STATUS, Next 5) |
| Inputs from the user | Given on 2026-11-25 and listed below |
| Related | RN-001, RN-002, RN-003 (accepted; this note builds on it), RN-004, HAZ-003, HAZ-004 |

## Answer in brief

The simplest pen that should work has three parts. All rest on F1–F7 and D1–D2:

- a rigid shaft with a pointed steel tip
- about 120 mm up the shaft, a small head shaped like a truncated pyramid: a flat top and four faces sloping at 45°
- five printed square tags on the head, read by an existing open-source detector

It needs no electronics and no added light. The tip is found by pivot calibration.

**Why not simpler.** A single flat tag, or any head with one face pointing up, is weakest exactly when the pen is held upright:

- Tilting such a tag by 1° changes its image by 0.03 pixels, while the tip 120 mm away moves 2 mm (D2).
- One published webcam tracker using one flat tag reported a median error of 20 mm (F1).

The grip and lean range are still open. The lean range decides how deep the head moves, and with no added light, focus depth is the tightest limit (D4, D5). A visual explainer shows these effects; see "Grip and lean range".

## Inputs from the user (2026-11-25)

- The proof of concept only has to prove tracking. Any pen approach will do, but it should be simple and lowest cost. Other approaches are kept for designing the product.
- No light may be added at the camera.
- Electronics in the pen: the user will ask the lead.
- Grip and lean: not decided. The user asked for a visual explanation first.

## Findings

| # | Finding | Label | Source |
|---|---|---|---|
| F1 | A webcam tracker using one ArUco tag "stuck" on "a planar surface" had "median errors of 20.0mm and 4.1 degrees in a 200x200x200mm tracking volume". Depth errors were "between 11% and 15%". Conclusion: "does not yet have satisfactory accuracy" | Verified | S1 |
| F2 | Single-camera tag trackers "struggle to determine the distance of objects", because they "rely on knowledge of camera intrinsics and marker geometry to compute the depth" | Verified | S1 |
| F3 | A planar marker has "a two-fold rotational ambiguity that corresponds to an unknown reflection of the plane". It is worse "when the imaged marker is small or the marker is at a distance which is significantly larger than the focal length" | Verified | S2 |
| F4 | In that ambiguity "the translation component is the same", so the error is in rotation. A lever turns rotation error into tip error | Verified (quote); Recommendation (consequence) | S2 |
| F5 | OpenCV's IPPE method "requires coplanar object points", and `solvePnPGeneric` "allows retrieving all the possible solutions". IPPE is listed among the methods that "can return multiple solutions" | Verified | S3 |
| F6 | "a single marker supplies four coplanar corners, which permit PnP pose estimation but can yield ambiguous or noise-sensitive estimates". One camera "consistently produced the largest outliers when it could observe only a single marker" | Verified | S4 |
| F7 | A low-cost tracked pointer: "multiple markers are attached to a regular dodecahedron" of "77 mm circumscribed diameter" with "24×24 mm ArUco markers on each face". It has "a handle diameter of 5.4 mm and a total length of 220 mm", a 3D-printed body and a metal tip. The aim: "resilience against marker-level occlusion and rotational ambiguity" | Verified | S4 |
| F8 | That pointer, with one camera (1456×1088 pixels, 3.45 µm, 6 mm lens, 1 m away), had a median target-point RMSE of 1.49 mm (± 0.32) on a machined grid and 2.86 mm (± 1.29) on a head phantom. The reference, a commercial optical tracker, showed its own errors of 0.54–1.09 mm in the same table. Its accuracy is not stated | Verified | S4 |
| F9 | Marker positions on the body were refined by "bundle adjustment to arrive at a least-squares estimate that does not depend on precise manufacturing". The authors list "potential warping of the SLA-printed material" as a limitation | Verified | S4 |
| F10 | A teaching pointer is made "using the “pointer” markers, a pen, some cardboard and some sort of adhesive". Calibration: "Obtain around 100 pointer positions". "The last number is the RMS pointer tip spread". No accuracy figure is given | Verified | S5 |
| F11 | Tip error from marker error: ⟨TRE²⟩ = ⟨FLE²⟩/n × (1 + ⅓ Σ d_k²/f_k²), "assuming identical isotropic FLE". "TRE depends strongly on configuration of markers". "FRE is poor indicator of registration quality". This first-order formula "is not appropriate for FLE that is anisotropic", and one camera's error is anisotropic (RN-003 F6) | Verified | S6, S7 |
| F12 | Tablet users' "comfortable and natural range for pen tilt was 58.8° with an SD of 8.6°" from the surface (90° is upright), so about 31° from vertical. Pilot study, 12 right-handed users. At one angle "the pen was obstructed by the hand" | Verified | S8 |
| F13 | For AprilTag pose, yaw error dominates, and accuracy is best when the camera points at the tag centre | Assumption: search summary only | S9 |

## Derived figures

These were computed with `experiments/rn-005-pen-model/pen_model.js`. Run `node experiments/rn-005-pen-model/derived_figures.js` to reproduce them. They are **Assumptions until measured**. The script is a best-case, first-order model with these conditions:

- camera 600 mm from the tip, looking straight down, ideal pinhole lens
- 12 mm lens unless stated
- lever (tip to head centre) 120 mm, tags 20 mm
- 0.1 px of independent noise on every corner or dot
- a face is used only if seen within 70° of face-on
- the pen leans along the image's long side

A Monte Carlo pose solve agreed with the model within about 3% in four cases, so the code is consistent. That checks the arithmetic only, not the assumptions.

| # | Figure | Value |
|---|---|---|
| D1 | Best-case 3D tip error (mm, 1 σ) at 0° / 30° / 45° / 60° lean, Arducam + 12 mm | One flat tag: 4.72 / 0.41 / 0.39 / no pose. Flat plate of 4 tags: 0.69 / 0.13 / 0.13 / no pose. Cube with 5 tags: 4.95 / 0.16 / 0.18 / 0.30. **Truncated pyramid with 5 tags: 0.08 / 0.10 / 0.10 / 0.54.** Six dots in 3D: 0.14 / 0.15 / 0.16 / 0.18. The Basler is about 0.7× these; the Arducam's stock 3.9 mm lens about 3×. Error scales linearly with the pixel noise |
| D2 | How much 1° of head rotation changes the image (shape only, sideways shift removed) | Flat tag facing the camera: 0.034 px. The same tag at 30° lean: 0.87 px. Pyramid upright: 1.6 px. The tip 120 mm away moves 2.09 mm |
| D3 | Effect of the lever, pyramid at 30° lean | 60 → 200 mm: 3D error 0.095 → 0.099 mm. The sideways part grows from 0.034 to 0.074 mm; the depth part falls from 0.088 to 0.067 mm, because the head comes closer (548 → 427 mm) |
| D4 | Where the head sits, lever 120 mm | Centre at 0° / 30° / 45° / 60° lean: 480 / 496 / 515 / 540 mm from the camera, and 0 / 60 / 85 / 104 mm sideways of the tip. The whole pyramid spans 471–541 mm over 0–45°, which is 70 mm deep, and 471–569 mm over 0–60° |
| D5 | Sharp range around 500 mm (blur at most 2 px) at f/2 / f/2.8 / f/4 | Arducam: 39 / 55 / 79 mm. Basler: 27 / 38 / 54 mm. The 0–45° range fits only the Arducam at about f/4, before adding any up-and-down travel of the tip |
| D6 | Framing, with the tip anywhere in the 5 × 5 cm area | The whole head stays in the image for 0–60° only if the pen leans along the image's long side. For the Arducam, the camera must also be aimed about 40 mm toward the head (at most 0.85 of the half-width used). Leaning along the short side, the head is already outside the image at 15° lean (Arducam) or 30° (Basler) |
| D7 | Scale against F8 | One pixel covers about 0.12 mm at the head here (Arducam + 12 mm), against about 0.58 mm in F8. Scaling F8's 1.5–2.9 mm by that ratio gives 0.3–0.6 mm. This is a rough Assumption: the head, distance, software and reference all differ |

## Options compared

Criteria are the user's (simple, low cost, proves tracking) plus robustness across lean. Errors are from D1.

| Option | Make it from | Best case 0° / 30° / 60° | Main weakness | For the proof of concept? |
|---|---|---|---|---|
| One flat tag on top | Paper and card | 4.7 / 0.41 / none | Weak when upright (D2); can flip (F3–F6); 20 mm measured (F1) | No |
| Flat plate, 4 tags | Card | 0.69 / 0.13 / none | Still one plane; lost past about 50° | Cheap comparison only |
| Cube, 5 tags | Printed cube | 4.95 / 0.16 / 0.30 | Upright, only the top face is seen | No |
| **Truncated pyramid, 5 tags** | 3D print or folded card on a core | 0.08 / 0.10 / 0.54 | About 63 mm wide; weaker past about 50° | **Yes** |
| Six dots in 3D | Printed posts and dots | 0.14 / 0.15 / 0.18 | Needs own detection and identification software, and dots placed and measured in 3D | Later, if accuracy demands |
| Twelve-sided body (F7) | Resin print | Not modelled | Larger; more faces to calibrate | Product idea |

## Grip and lean range

**This is a decision for you.** The explainer (see "Proposed next step") shows each case.

| Range designed for | Covers | Consequence |
|---|---|---|
| 0–30° | Pivot calibration centred on vertical (RN-003 F4) | Head 471–517 mm away, 46 mm deep: fits the Arducam at f/2.8 and the Basler at f/4 (D5). But the natural grip is 31° ± 9° (F12), so many natural poses fall outside |
| 0–45° | Natural grip within ± 1 SD (F12), and the pivot cone | Head 70 mm deep (D4): needs about f/4 on the Arducam (D5). Less light, so longer exposure and more motion blur in room light |
| 0–60° | Nearly any hand-held pose | Head 98 mm deep: does not fit D5 at any aperture computed. Pyramid best case drops to 0.54 mm (D1) |

A smaller head, or a pen held in a fixture during the proof of concept, would ease these limits.

## Kept for the product

These approaches are recorded and not pursued in the proof of concept:

- **Retro-reflective spheres with infrared light.** The clinical norm (RN-003 F1), but they need light at the camera, which is not allowed now.
- **LEDs on the pen.** Visible or infrared. They need electronics, which wait on the lead (RN-003 F10).
- **Many-sided bodies and more cameras.** These handle occlusion; errors fell with more cameras (F7, F8).
- **Precise 3D dot clusters.** See D1 and RN-003 F12.
- **Stripes around a thin shaft.** See RN-003 F14.
- **Electromagnetic tracking.** A different principle, offered by one navigation system (RN-002 F12).
- **Materials that survive cleaning and sterilisation.**

## Conflicts between sources

- **Lever.** RN-003 F5 says tip error grows with marker-to-tip distance, while D3 shows almost no change. Both hold: F5 assumes a fixed tracker distance, but here a longer lever also brings the head closer to the camera. The sideways part does grow.
- **LARK figures.** F8's paper headlines 0.64 mm and 0.73 mm, which do not match its own five-camera table (0.75 mm and others). Only table values are used here.

## Unknowns and limits

- **The model is a floor.** It ignores pose flips (F3), blur, compression (the Arducam sends MJPG), lens distortion, printing error and calibration error. F8 suggests real errors are several times larger (D7).
- **Assumed inputs:**
  - 0.1 px of corner noise
  - the 70° visibility limit
  - a hand covering 15–90 mm above the tip
  - the up-and-down range, which is not yet known
- **Not read:**
  - S9
  - the original Fitzpatrick 1998 paper
  - West and Maurer 2004 (RN-003 S8)
- **Not known:** whether a 3D printer is available, and the 12 mm lens's F-number.

## Recommendation

**Recommendation:** these rest on F1–F12 and D1–D6.

1. **Build test pen A** for the camera spike, as a test article, not a product choice:
   - rigid shaft, 8–12 mm across, with no flex between tip and head
   - hardened conical steel tip that seats repeatably in a divot (RN-002, recommendation 4)
   - truncated-pyramid head, centre about 120 mm from the tip; 26 mm top; four faces at 45°
   - five 20 mm tags with unique IDs from one dictionary, printed matte at 100% and measured with calipers
2. **Add a flat card with 4 tags** on a second shaft. It costs almost nothing and should show the upright weakness in real data (D1, D2).
3. **Set up the camera:**
   - make the pen lean along the image's long side
   - aim the camera about 40 mm toward the head
   - focus on the head, not the tip (D4–D6)
4. **Calibrate:** pivot calibration over about ±30° with about 100 poses (RN-003 F4, F10). Keep calibration and test data apart (RN-002).
5. **Record the tag detector** in `docs/third-party.md` as spike-only before using it.
6. **Never quote D1 as accuracy.** Report only measured errors with their reference (HAZ-003).

## Proposed next step

1. **You:** open the explainer, `experiments/rn-005-pen-model/index.html`, in a browser, and choose the lean range or a fixture. It runs locally and needs no internet.
2. **Ask:** whether a 3D printer is available; the lead about electronics.
3. **Me, if you agree:** a one-page drawing of test pen A for your review before anything is made. Order the steel tips with the spike parts.
4. **Spike on the Windows laptop (D-12),** for pen A and the card. Measure:
   - corner noise in pixels, to replace the 0.1 px assumption
   - jitter with the pen still (RN-002 L0)
   - pivot spread
   - detection rate and jitter at 0–60° lean, in 10° steps, at two apertures
   - whether the hand hides the head

   Stop when each has a number with its conditions, or a reason it cannot be measured.

## Sources

| # | Title | Location | Version or date | Accessed | How read |
|---|---|---|---|---|---|
| S1 | Asselin, Lasso, Ungi, Fichtinger, "Towards webcam-based tracking for interventional navigation", Proc. SPIE 10576 | https://labs.cs.queensu.ca/perklab/wp-content/uploads/sites/3/2024/02/Asselin2018a.pdf | 2018 | 2026-11-25 | Full, PDF read directly |
| S2 | Ch'ng, Sogi, Purkait, Chin, Fukui, "Resolving Marker Pose Ambiguity by Robust Rotation Averaging with Clique Constraints" | https://arxiv.org/abs/1909.11888 | v1, 2019-09-26 | 2026-11-25 | Part: abstract, and about 64% of the HTML (Introduction, Sections II–IV) verbatim by a fetch tool |
| S3 | OpenCV, "Perspective-n-Point (PnP) pose computation" | https://docs.opencv.org/4.x/d5/d1f/calib3d_solvePnP.html | 4.13.0 | 2026-11-25 | Full, by a fetch tool |
| S4 | Sideris et al., "LARK: A Low-Cost, Accurate, Occlusion-Resilient, Kalman Filter-Assisted Tracking System for Image-Guided Surgery" | https://arxiv.org/abs/2610.07561 | v1, 2026-10-06 | 2026-11-25 | Most of the HTML verbatim by a fetch tool, including Table 1 and Appendix C; references not read. Licence stated as CC BY 4.0, not confirmed |
| S5 | SciKit-Surgery BARD documentation: "Make your own pointer"; "Tracking with ArUco tags" | https://scikit-surgerybard.readthedocs.io/en/stable/02_3_Make_Your_Own_Pointer.html and https://github.com/SciKit-Surgery/scikit-surgerybard/blob/master/doc/02_2_Tracking_With_AuRcoTags.rst | "stable"; no date | 2026-11-25 | Full, by a fetch tool |
| S6 | York University EECS 6338, "Day 06: Horn's Method and Fiducial Registration Error" (lecture slides; cites Fitzpatrick, West, Maurer, IEEE TMI 17(5), 1998) | https://www.eecs.yorku.ca/course_archive/2010-11/W/6338/lectures/Day%2006.pdf | 2011-01-24 | 2026-11-25 | Full, 24 slides, PDF read directly |
| S7 | Danilchenko, Fitzpatrick, "General Approach to First-Order Error Prediction in Rigid Point Registration", IEEE TMI 30(3) | https://pmc.ncbi.nlm.nih.gov/articles/PMC4607070/ | Author manuscript, 2011 | 2026-11-25 | Part: about 40% verbatim |
| S8 | Xin, Bi, Ren, "Acquiring and Pointing: An Empirical Study of Pen-Tilt-Based Interaction", CHI 2011 | https://www3.cs.stonybrook.edu/~xiaojun/pdf/PenTilt.pdf | 2011 | 2026-11-25 | Full, PDF read directly |
| S9 | Abbas et al., "Analysis and Improvements in AprilTag Based State Estimation", Sensors 19(24):5480 | https://pmc.ncbi.nlm.nih.gov/articles/PMC6960891/ | 2019 | 2026-11-25 | Not read: PMC returned a browser check; MDPI returned HTTP 403. Search summary only |
