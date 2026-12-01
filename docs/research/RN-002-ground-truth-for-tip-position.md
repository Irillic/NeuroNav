# RN-002: Ground truth for the tip position

| Field | Value |
|---|---|
| State | Draft |
| Date | 2026-11-25 |
| Question | How can we know the true 3D tip position, in mm, in a known frame and on a known clock, accurately enough to measure the tracker's error and latency in the 5 × 5 cm area at 600 mm? |
| Decision it supports | Which reference methods to build or order for the camera spike and for the recordings the replay harness will use. It does not choose the tracker |
| Inputs from the user | Given on 2026-11-25 and listed below |
| Related | RN-001, RN-003, RN-004 (D3, D9, F7), HAZ-001, HAZ-003 |

## Answer in brief

No single reference covers everything. Surgical navigation accuracy is tested with a machined phantom. The pointer tip touches divots whose positions a coordinate measuring machine (CMM) certified to 0.001 mm, ten times better than the accuracy being assessed (F1, F2). That gives static point accuracy, point-to-point distance and orientation tests. It gives nothing about motion or latency, which need a reference that moves on a known clock.

A commercial optical tracker of the kind navigation systems use is not good enough as ground truth here. At 0.12 mm RMS (F8), it is ten times better only than targets of about 1.2 mm RMS or coarser (D1).

**Recommendation:** build ground truth in layers. Start with checks that need no purchase, then add a small divot plate on the F2554 pattern, an LED latency rig and, later, an encoded stage.

## What ground truth must provide

| Part | Why |
|---|---|
| Position, in mm | The tracker's answer is compared with it |
| Frame | Truth and tracker must describe the same space |
| Clock | When the tip was there: needed for motion and lag (HAZ-001) |
| Its own uncertainty | The truth must be clearly better than what is tested |

## Inputs from the user (2026-11-25)

- The larger system is a neuro-navigation system. Examples given: HRS Navigation, Medtronic StealthStation S8, Stryker Spine Guidance with Copilot, Brainlab Cranial Navigation.
- Tracking the instrument is the core of the proof of concept.
- Suggestions for closing the gap are welcome.
- Not yet answered:
  - whether static truth is enough
  - which measuring equipment can be borrowed
  - whether the accuracy target arrives before the spike

  This note covers static and moving truth, because navigation gives live feedback.

## Findings

| # | Finding | Label | Source |
|---|---|---|---|
| F1 | The ASTM F2554-18 phantom is "machined from a solid block of stainless steel" with 47 divots on five faces. "The location of each divot was certified to .001 mm precision using a calibrated Coordinate Measuring Machine (CMM)" | Verified | S1 |
| F2 | The phantom is "10X more accurate than the accuracy required to be reported by the tracking system being assessed". This is the paper's statement; the standard's own wording was not read | Verified | S1 |
| F3 | F2554-18 tests applied: single point (8.3.3), angle of rotation (8.3.4), angular position perpendicular and parallel (8.3.5, 8.3.6), distance between points (8.3.6.1). The distance tests used CMM-certified divot pairs from 36.94 to 129.99 mm | Verified | S1 |
| F4 | Example result for a head-mounted navigation system: "better than one millimeter (.75 ± SD .37 mm)" over 288 tests. Limitation: "performed in a controlled lab environment on a metal phantom." The paper says this "exceeded FDA regulatory performance standards (<2 mm Euclidian error)". The FDA source was not read | Verified | S1 |
| F5 | F2554-22 limits testing to point localisation with a pointer. It covers single-point accuracy relative to a coordinate system, sensitivity to pointer orientation, and point-to-point accuracy | Assumption (search summary) | S9 |
| F6 | ASTM E3064-16, for the dynamic pose error of 6DOF optical trackers, is "Withdrawn 2025" with "No replacement". Its smallest test volume is "3000 mm long by 2000 mm wide by 2000 mm high" | Verified | S8 |
| F7 | ASTM E3124-17 is a test method for the latency of 6DOF optical tracking systems. It excludes display latency | Assumption (search summary) | S10 |
| F8 | NDI Polaris Vega: "Volumetric Accuracy RMS (Pyramid): 0.12 mm", "95% Confidence Interval (Pyramid): 0.20 mm", "Latency: < 3 ms (XT), < 16 ms (ST, VT)". "The Polaris series is a general-purpose metrology instrument not approved for medical use." No test conditions on this page | Verified | S2 |
| F9 | NDI's figure is based on a single marker stepped through more than 900 positions, with the mean of 30 samples at each, at 20 °C | Assumption (search summary; NDI's pages returned 404) | S2 |
| F10 | Pivot calibration is "rotating the tracked instrument on a stationary point in order to localise the 3D position of the instrument's tip". Accuracy "depends on the shape of the tip of the tool, the length of the tool and the noise on the pivoting data". A soft pivot surface moves the pivot to "the centre of the rotation instead of exactly at the tip" | Verified | S3 |
| F11 | scikit-surgerycalibration takes only tracking matrices and returns "The RMS pointer tip error" computed "about centroid of pivot" | Verified | S4 |
| F12 | The market systems' tracking. Medtronic S8 "offers both optical and electromagnetic (EM) tracking". Stryker uses "active/ passive hybrid optical tracking". Brainlab's "passive marker geometry is automatically recognized by the navigation camera". None of the four pages gives an accuracy figure or says how accuracy is verified. HRS states only "World Class Accuracy" | Verified | S5, S6, S7, S11 |
| F13 | Motorised 50 mm stages: on-axis accuracy from about 0.7 to 10 µm, bidirectional repeatability from about 0.15 to 2.25 µm, depending on model. Definitions differ between vendors | Assumption (search summary; datasheets not opened) | S12 |
| F14 | Optical trackers are commonly characterised by moving a marker through the volume with a CMM | Assumption (search summary) | S13 |

## Derived figures

Calculated from the findings above. Each is an **Assumption** until measured.

| # | Figure | Value |
|---|---|---|
| D1 | Finest target each reference can check at 10× (F2) | CMM-certified plate (F1): about 0.01 mm. Encoded stage (F13): about 0.007–0.1 mm on one axis. NDI Polaris Vega (F8): about 1.2 mm RMS, 2.0 mm at 95% |
| D2 | For comparison, this tracker's own scale (RN-004 D3, D9) | 0.10–0.145 mm per pixel on the pen; tip noise about 0.03–0.04 mm. A Polaris would be noisier than the tracker it is meant to check |
| D3 | Position error from a clock offset between reference and camera, at 50 mm/s | 1 ms → 0.05 mm; 10 ms → 0.5 mm. Pen speed is not known; 50 mm/s is RN-004's working figure |
| D4 | Size of the standard phantom against the working area | F2554-18 distances reach 129.99 mm (F3). The area's diagonal is 70.7 mm. A plate sized to the area matches the use better |

## Options compared

The criteria are the four parts of ground truth above and the F2554 test types (F3, F5).

| Option | What it measures | Reference quality | Frame and clock | Cost and effort |
|---|---|---|---|---|
| A. Frame-free checks: pen held still; tip pivoted in one divot | Jitter; tip consistency across tilt | Precision only. Cannot reveal a bias shared by all poses (F11) | None needed | Nothing to buy |
| B. Divot plate on the F2554 pattern, CMM-measured (F1, F3) | Static point accuracy; point-to-point distance; orientation | About 0.001 mm if CMM-certified (F1) | Point errors need the plate registered to the camera. Distance errors do not. No clock | Machining and CMM time. Static only |
| C. Encoded linear stage carrying the pen | Error while moving; latency | µm on axis (F13). Straightness and axis alignment add error | Needs a hardware time link to the camera (D3). Basler has trigger and GPIO (RN-004 F7) | Purchase; one axis at a time |
| D. LED switched by a microcontroller, in view | Latency from light to output | Limited by LED switching and exposure time | Clock is the microcontroller's | Arduino already planned (RN-004) |
| E. Commercial optical tracker (NDI class) | Comparison with what navigation systems use | 0.12 mm RMS (F8): not 10× better (D1, D2) | Needs a transform between two trackers | Expensive; borrowing may be possible |

## Conflicts between sources

- **E3064.** NIST pages (search summaries) present it as a base for optical tracker tests. ASTM's newer store page says it was withdrawn in 2025 with no replacement (F6). It also targets room-sized volumes, so it does not fit a 5 cm area.
- **NDI figures.** Search summaries assign 0.12 mm to the ST, VT and XT models. The MedicalExpo copy does not say which model each figure belongs to (S2). NDI's own pages returned 404.
- **F2554 editions.** S1 used the 2018 edition. The 2022 edition is current, and its scope differs (F5, unconfirmed).

## Unknowns and limits

- **ASTM F2554 full text,** including the phantom drawing and the reference requirement: paywalled. ASTM's store shows a notice against AI use of its standards, so a person should read the purchased copy.
- **Not read:**
  - the ASTM E3124 latency method
  - the stage datasheets
  - Wiles 2004
  - Elfring 2010
  - the York framework for error at the stylus tip
  - the LED latency-device paper

  Reasons are in Sources.
- **In house:** whether the company has CNC machining, a CMM, motion stages or an optical tracker.
- **Targets:** accuracy and latency, awaiting the lead. Pen speed and the up-and-down range are also unknown.
- **Pen tip:** its shape decides whether it seats repeatably in a divot (F10). The pen is not designed.
- **Phantom supply:** whether an F2554 phantom can be bought.
- **Not measured:** nothing here has been measured.

## Recommendation

**Recommendation:** this rests on F1–F3, F8, F10, F11 and D1–D3.

1. **Build ground truth in layers.** Each layer answers one question.
   - **L0, now, nothing to buy:** jitter with the pen held still, and tip spread while pivoting in one divot. This shows precision, not accuracy.
   - **L1, static accuracy:** a divot plate on the F2554 pattern, sized to the area, with two or three height levels, measured by a CMM. Report distance errors between divots, which need no registration. Also report point errors after registering on some divots and testing on the others.
   - **L2, latency:** an LED switched by the planned Arduino, seen by the camera. Use the Basler's trigger where it helps (RN-004 F7).
   - **L3, later:** an encoded stage carrying the pen, linked to the camera by hardware timing (D3).
2. **Do not use a commercial tracker as ground truth (D1, D2).** If one can be borrowed, use it as a benchmark against the market, not as truth.
3. **Keep calibration data apart from test data.** A tip offset tested on the same pivots it was fitted to looks better than it is.
4. **Design the pen tip to seat repeatably in a divot** (F10). This feeds into the pen design and RN-003.
5. **Every ground-truth record needs:**
   - position in mm
   - frame
   - clock
   - uncertainty
   - origin: how, when and by whom it was measured

   Where these files live is open. The `protect-records` hook waits on that decision (`docs/environment.md`, line 80). It belongs with ADR-0001, the recording format.

## Proposed next step

1. **Ask the hardware and V&V teams:**
   - access to CNC machining and a CMM, and the CMM's uncertainty
   - any motion stage or optical tracker they could lend
   - whether anyone holds a copy of ASTM F2554
2. **Draft a one-page plate specification for the user to review before anything is made.** It covers:
   - size, material and grid
   - height levels
   - divot shape matched to the pen tip
   - CMM measurement with stated uncertainty

   Order it with the spike parts, because purchasing is slow.
3. **Spike on the Windows laptop (D-12), alongside the camera spike.** Run L0 and L2 first, and L1 when the plate arrives. Measure:
   - jitter, in pixels and mm
   - pivot spread
   - distance and point errors
   - latency and its spread

   Fix the comparison rules before measuring; the user sets any thresholds. Stop when each item has a number with its conditions and the reference's uncertainty, or a reason it cannot be measured.

## Sources

| # | Title | Location | Version or date | Accessed | How read |
|---|---|---|---|---|---|
| S1 | Morley et al., accuracy of a mixed-reality navigation system using ASTM F2554-18 | https://pmc.ncbi.nlm.nih.gov/articles/PMC10773158 | Surgical Innovation, 2023 | 2026-11-25 | Methods and results verbatim by a fetch tool; reference list summarised |
| S2 | NDI Polaris Vega model comparison, distributor copy | https://pdf.medicalexpo.com/pdf/ndi/polaris-vega-model-comparison/84723-258842.html | Not stated | 2026-11-25 | Full, by a fetch tool. NDI's own pages (`ndigital.com/?p=172`, `?p=174`) returned 404; NDI brochure PDFs returned no readable text |
| S3 | MPHY0026, pivot calibration (UCL) | https://mphy0026.readthedocs.io/en/latest/calibration/pivot_calibration.html | latest | 2026-11-25 | Full, by a fetch tool |
| S4 | scikit-surgerycalibration, pivot module | https://scikit-surgerycalibration.readthedocs.io/en/stable/sksurgerycalibration.algorithms.pivot.html | stable | 2026-11-25 | Full, by a fetch tool |
| S5 | Medtronic StealthStation S8 | https://www.medtronic.com/en-us/healthcare-professionals/products/surgical-navigation-imaging/surgical-navigation-systems/stealthstation-s8-navigation-platform.html | Not stated | 2026-11-25 | Full, by a fetch tool. Vendor claims |
| S6 | Stryker Spine Guidance 5 with Copilot | https://www.stryker.com/us/en/nse/products/spine-guidance-software-copilot.html | Not stated | 2026-11-25 | Full, by a fetch tool. Vendor claims |
| S7 | Brainlab Cranial Navigation | https://www.brainlab.com/surgery-products/overview-neurosurgery-products/cranial-navigation/ | Not stated | 2026-11-25 | Full, by a fetch tool. Vendor claims |
| S8 | ASTM E3064-16, store page | https://store.astm.org/e3064-16.html | Last updated 2025-01-08 | 2026-11-25 | Scope section only, by a fetch tool |
| S9 | ASTM F2554-22 and F2554-18 | https://store.astm.org/f2554-22.html | 2022 | 2026-11-25 | Search summary only. Paywalled; free samples returned 404 |
| S10 | ASTM E3124-17 | https://standards.iteh.ai/catalog/standards/astm/e9cca250-63b7-49d0-9c69-469f0fa5bd33/astm-e3124-17 | 2017 | 2026-11-25 | Search summary only; the page returned no content |
| S11 | HRS Navigation (easyNav) | https://hrsnavigation.com/ | Not stated | 2026-11-25 | Full, by a fetch tool. Vendor claims |
| S12 | Thorlabs LNR50 and MKS FCL50, MLT50, ILS50CC stage pages | Thorlabs obsolete catalogue PDFs; `np.p1.mks.com/p/ILS50CC` | Thorlabs pages marked obsolete | 2026-11-25 | Search summary only. Thorlabs PDF returned a stub; MKS failed a certificate check |
| S13 | Wiles et al. 2004; Elfring et al. 2010; York framework for TRE at a stylus tip; LED end-to-end latency device paper | SPIE 10.1117/12.536128; 10.3109/10929081003647239; eecs.yorku.ca; eprints.whiterose.ac.uk/179726 | 2004–2016 | 2026-11-25 | Not read: paywall, HTTP 403, or PDF text could not be extracted on this machine |
