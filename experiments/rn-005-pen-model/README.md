# Experiment: pen geometry model for RN-005

**Question:** with one camera at 600 mm, which marker head gives the smallest tip error across lean angles: one flat tag, a flat plate of 4 tags, a cube, a truncated pyramid with 5 tags, or a 3D cluster of 6 dots? Compared for the Arducam (12 mm and stock 3.9 mm lens) and the Basler with a 12 mm lens (`pen_model.js` lines 13–24).

**Status:** model done; it produces figures D1–D7 in `docs/research/RN-005-simplest-pen-for-the-proof-of-concept.md` (draft). It is a linearised, best-case model with ideal pinhole cameras; it ignores pose flips, lens distortion, blur and calibration error (`pen_model.js` lines 1–8). Its numbers are Assumptions until measured with a real pen (M3). A Monte Carlo pose solve agrees with it within about 1% (run 2026-11-30).

## Files

| File | What it is |
|---|---|
| `pen_model.js` | The geometry model |
| `derived_figures.js` | Prints the figures used in RN-005. Run from the repository root: `node experiments/rn-005-pen-model/derived_figures.js` |
| `index.html` | Interactive explainer for choosing the lean range. Opens locally in a browser, no internet needed |

Language: JavaScript (Node.js, already installed for the Claude Code hook). Experiment only; not used by `app/`.
