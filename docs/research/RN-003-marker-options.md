# RN-003: Marker options for the pen

| Field | Value |
|---|---|
| State | Accepted by the user, 2026-11-23 |
| Date | 2026-11-23 |
| Question | Which marker types and marker layouts suit tracking the pen tip with the current camera at about 600 mm, and which should the camera spike compare? |
| Decision it supports | The shortlist for the camera spike; the pen's design; a later combined decision on lens, infrared filter and markers |
| Inputs from the user | The infrared filter is part of the lens. The up-and-down range will be decided after the camera test. Given on 2026-11-23 |
| Related | RN-001 (camera); RN-002 (ground truth, not started) |

## Answer in brief

No single best marker can be chosen yet. That needs an accuracy target and measurements on this camera, and both need ground truth (RN-002).

The evidence narrows the field to three marker families worth measuring:

- circular dots in a known 3D layout
- printed square tags on several faces of a small body
- small LEDs

Infrared versions of these become possible only if the lens changes, because the filter is on the lens.

The evidence also gives clear rules for the pen's marker layout:

- at least three markers, in a layout unique to the pen
- markers spread out, and not far from the tip
- the tip found by pivot calibration, because markers cannot sit on the tip itself

## Findings

| # | Finding | Label | Source |
|---|---|---|---|
| F1 | Optical trackers see markers that are either "usually LEDs" (active), or "Retro-reflective spheres ... illuminated and detected by the infra-red cameras" (passive) | Verified | S1 |
| F2 | "Each tool must have a uniquely identifiable marker"; one commercial tracker uses "an arrangement of 3 or more markers" | Verified | S1 |
| F3 | "it is not possible to place the tracking markers at the tip", so the tip is found from the markers | Verified | S1 |
| F4 | Pivot calibration: "the tip of pointer is held stationary and the body of the pointer is pivoted about this fixed point", through "a cone of around 60 degrees", with "at least 20 poses, around 100 would be ideal" | Verified | S1 |
| F5 | "The longer the distance between the marker and the tip of the tool, the larger the error may be" | Verified | S1 |
| F6 | With one camera, pose comes from Perspective-n-Point. Tracking "errors normal to the camera lens are typically 3 times those parallel" | Verified | S1 |
| F7 | Tip error includes the pivot calibration error, because "the tracking system does not make any direct localisation of the tool-tip". Shown by simulation only | Verified | S3 |
| F8 | In a high-precision infrared system, "positioning accuracy of the tip is far worse than 3D reconstruction accuracy of single marker", which the authors attribute to pivot registration | Verified | S2 |
| F9 | Passive markers "require an external light source" and can fail when "metal surgical instruments or other reflective devices" are in view | Verified | S2 |
| F10 | Active markers need "additional power supply devices, which increases weight", and with infrared LEDs "it is rather difficult to obtain high positioning accuracy" | Verified | S2 |
| F11 | That system works at 850 nm "to eliminate environmental distractions". Beyond 30° of tilt, "the measurement error increases sharply" | Verified | S2 |
| F12 | In simulation, "the ellipse is localized better than the quad for all standard deviation values" (circle centres versus square corners) | Verified | S4 |
| F13 | Dot patterns are "difficult to detect robustly from acute viewing angles and long distances". One circular design's "main contribution is robustness against motion blur" | Verified | S4 |
| F14 | Thin cylinders "offer little space for planar markers". Curved stripe markers bound roll error at 0.21° to 0.38°, against 2.00° for a flat marker, at 15 cm. This is analytical and simulated, in a preprint | Verified (claims); Assumption (applicability) | S5 |
| F15 | A passive pen tracked by one ordinary camera, with square tags on a 12-sided body, is reported at about 0.4 mm | Assumption: the paper was not readable | S6 |

## How big markers look to this camera

Calculated from RN-001: 0.45 mm per pixel at 600 mm with the current lens, 0.14 mm with a 12 mm lens. Each figure is an **Assumption** until measured.

| Marker size | Current lens | 12 mm lens |
|---|---|---|
| 5 mm dot or LED | 11 pixels | 35 pixels |
| 10 mm | 22 pixels | 69 pixels |
| 20 mm square tag | 45 pixels | 138 pixels |

## Options compared

The criteria are mine. A tick means the option fits as the camera is now.

| Option | Works with the current lens | Strengths | Weaknesses | For the spike? |
|---|---|---|---|---|
| Circular dots in a 3D layout | Yes | Precise centres (F12), cheap, no power | Needs a unique layout (F2); weaker at steep angles (F13) | Yes |
| Square tags on several faces, like DodecaPen | Yes | Ready-made libraries; a pen like this has reportedly been tracked with one camera (F15) | Square corners localize less precisely (F12); the body is bulky; tags are small at 600 mm | Yes, as a quick baseline |
| Visible-light LEDs, below 650 nm | Yes | Bright, so short exposures and less blur; easy to detect | Power in the pen (F10) | Yes |
| Infrared LEDs or reflectors | No, needs a lens without the filter | Clinical precedent (F1); robust to room light (F11) | Light source or power needed; reflections (F9); this sensor's infrared response is unknown | Only if the lens changes |
| Coloured markers | Yes | Simple | Depend on lighting; imprecise | No |
| Stripes wrapped around the pen | Yes | Suit a thin pen (F14) | Preprint, roll only, simulated | Not yet |
| No markers, machine learning on the tip | Yes | Pen unchanged | Hard to make accurate, and hard to verify for a medical device | No |

## Conflicts between sources

Bi et al. call active tools "more suitable for the surgical environment" (S2), yet commercial passive systems are in wide clinical use (F1). The literature read here does not settle this. It matters for the later surgical device, not for the proof of concept.

## Unknowns and limits

- **Missing inputs:** the accuracy target, the ground-truth method (RN-002), and the up-and-down range, which waits for the camera test.
- **Occlusion:** the camera looks from above, so the hand holding the pen may hide markers near the grip. Markers above the hand avoid that, but sit further from the tip (F5).
- **Not readable:** the main marker comparison (S7), the tool-design paper on marker layout and tip distance (S8), and DodecaPen (S6). Their findings are not used as evidence.
- **This sensor:** its infrared response is unknown.
- **Out of scope for now:** a future surgical tool needs markers that survive cleaning and sterilization.

## Recommendation

**Recommendation:** these rest on F2 to F13 and RN-001.

1. **What the spike should compare, on the same recordings:**
   - circular dots in a 3D layout
   - square tags on several faces, as a quick baseline
   - visible-light LEDs

   Add an infrared option only if a lens without the filter is obtained.
2. **Pen layout:**
   - Use at least three markers, not in one line and ideally not in one plane, in a layout unique to the pen.
   - Place them above the hand, but spread them widely relative to their distance from the tip.
   - Find the tip offset by pivot calibration, with about 100 poses.
3. **What to measure for each option:**
   - detection rate and centre jitter, in pixels and millimetres
   - tolerance to blur at different exposures
   - tilt tolerance up to 30° and 60°
   - tip error against ground truth, once RN-002 provides it
4. **Then decide together, in one ADR:** the lens, the filter and the marker family.

## Proposed next step

Add marker targets to the camera spike from RN-001. They need little: a printed dot pattern, a printed tag body, and an LED board driven by the Arduino.

If your organization has journal access, attach S7 and S8. Their findings could then become Verified.

## Sources

| # | Title | Location | Version or date | Accessed | How read |
|---|---|---|---|---|---|
| S1 | UCL MPHY0026 course notes: optical tracking, tracking errors, pivot calibration demo | https://mphy0026.readthedocs.io/en/latest/tracking/optical.html and sibling pages `tracking/errors.html`, `summerschool/pivot_calibration_demo.html` | "latest"; authors and license not stated on the pages read | 2026-11-23 | Full, verbatim quotes returned by a fetch tool |
| S2 | Bi et al., "High Precision Optical Tracking System Based on near Infrared Trinocular Stereo Vision", Sensors 21(7):2528 | https://doi.org/10.3390/s21072528, read via Europe PMC full text | 2021, CC BY 4.0 | 2026-11-23 | Full |
| S3 | Min, Ren, Meng, "Estimation of surgical tool-tip tracking error distribution in coordinate reference frame involving pivot calibration uncertainty", Healthcare Technology Letters 4(5):193-198 | https://doi.org/10.1049/htl.2017.0065, read via Europe PMC full text | 2017, CC BY-NC-ND 3.0 | 2026-11-23 | Full except references |
| S4 | Benligiray et al., "STag: A Stable Fiducial Marker System" | https://arxiv.org/abs/1707.06292 | v2, 2019; accepted in Image and Vision Computing | 2026-11-23 | Part: about 40,000 of 73,000 characters verbatim |
| S5 | "Curvature as a Baseline: Monocular Pose Measurement of Cylindrical Objects with Dual Colour Stripe Markers" | https://arxiv.org/abs/2610.26003 | Preprint, v1, 2026-10-19 | 2026-11-23 | Abstract only |
| S6 | Wu et al., "DodecaPen: Accurate 6DoF Tracking of a Passive Stylus", UIST 2017 | https://research.facebook.com/publications/dodecapen-accurate-6dof-tracking-of-a-passive-stylus/ | 2017 | 2026-11-23 | Not read: project page certificate expired; PDF over the size limit. Claims seen only in a search summary |
| S7 | Kalaitzakis et al., "Fiducial Markers for Pose Estimation", Journal of Intelligent & Robotic Systems 101 | https://doi.org/10.1007/s10846-020-01307-9 | 2021 | 2026-11-23 | Not read: publisher login required |
| S8 | West and Maurer, "Designing optically tracked instruments for image-guided surgery", IEEE Transactions on Medical Imaging 23 | Index entry only | 2004 | 2026-11-23 | Not read: abstract index only |
