# Experiment: demo pen geometry

**Question:** with the two-level AprilTag pen of spec v0.1 and two Baslers looking down from above, which tags can each camera see as the pen leans? What blur and tip-error trends follow from the pen's sizes and the working distance?

**Status:** model done 2026-12-01. It supports D-27 (demo pen and assumed sizes), D-28 (camera set-up) and D-29 (tracking rule B). All figures are **Assumptions**, first-order geometry, until checked with the built pen on the rig.

## Files

| File | What it is |
|---|---|
| `index.html` | Interactive explainer. Shows a side view with lines of sight, both camera views, a lean map under rule B or rule A, and a table per tag. Opens locally in a browser and makes no network requests. Add `#proposed` to the address to start from the assumed demo pen (D-27). `#spec`, `#outboard` and `#turned` open the spec layout and two example layouts |
| `pen_spec_figures.py` | Scale, tag size in pixels, blur, tilt sensitivity, parallax and a first-order tip-error ratio |
| `working_distance_blur.py` | Worst blur at the fixed F1.6 aperture, for the spacing between the levels and each reading of "60–70 cm" |

Run the scripts from the repository root, for example `python experiments/demo-pen-geometry/working_distance_blur.py`. Both use only Python's standard library (`docs/third-party.md`). Experiment only; not used by `app/`.

## Results (2026-12-01)

Counts are lean directions, out of 36, in which rule B can report a tip. They are taken from the page's map: 10° steps of direction, 3° steps of lean.

| Lean | Spec layout as drawn | Assumed demo pen (D-27) |
|---|---|---|
| 0–9° | 0 | 36 |
| 12° | 10 | 36 |
| 15° | 18 | 36 |
| 18° | 32 | 36 |
| 21–48° | 36 | 36 |
| 54° | 30 | 30 |
| 60° | 26 | 26 |

- **Spec layout as drawn** (example sizes: upper plate 80 × 36 mm over lower tags at ±22 mm): seen from above, the lower tags are under the upper plate, so the upper plate hides them from both cameras when the pen is upright.
- **Assumed demo pen, upright:** both cameras see U1 and U2. L1 is fully seen by camera A only, and L2 by camera B only; each is 43% hidden in the other camera. So rule A (all four tags in both cameras) would fail here.
- **Past about 51° toward ±Y:** the upper level leaves the short side of the image. This comes from the framing, not from occlusion.
- **Blur at F1.6, upper level at 650 mm, levels 80 mm apart:** worst 3.9 / 4.7 / 5.9 px for 0 / 20 / 50 mm of pen travel. If "60–70 cm" were the range the pen moves through, the worst blur would be 8.8–15.2 px, depending on which part is measured.
- **One camera, pen upright, levels 80 mm apart:** 1° of tilt moves the upper level 12.9 px relative to the lower. A single flat tag changes by only 0.034 px (RN-005 D2).
- **Tip error relative to corner error** (RN-005 F11, first order): it falls as the spacing between the levels grows, and grows as the needle gets longer. With 80 mm spacing: 0.49 with the lower level 50 mm above the tip, 0.93 at 150 mm.

## Model

- **World frame**, in mm: origin on the working surface below the midpoint between the cameras; X along the camera baseline, toward camera B; Y along the surface; Z up.
- **Cameras:** ideal pinhole, 12 mm, 2.0 µm pixels, 3840 × 2160 (RN-004 F2). They look straight down, with the long image side along X. In the model they are 200 mm apart and 810 mm above the surface; neither value is chosen yet.
- **Plates:** flat rectangles with no thickness, centred on the shaft. The shaft ends at the upper level; the page has a slider for a shaft end above it.
- **"Fully visible":** every point of a 7 × 7 grid over the tag's black square has a clear line to the camera, and the tag faces the camera. The map uses a 5 × 5 grid.
- **Rule B as in D-29:** one fully visible tag per level, in at least one camera, counts as the level being seen.
- **Not modelled:**
  - the operator's hand (turn the pen so the tag pair runs left–right for the operator)
  - blur in the visibility check, glare, and detection at steep angles
  - lens distortion and plate thickness
  - the lower plate touching the surface: along the tag pair it touches beyond about 52° of lean

## Next

Build the demo pen (roadmap M2, hardware) and measure its real sizes. Then check visibility on the rig at 0°, 15°, 30° and 45° of lean in four directions, and update D-27 with the measured sizes.
