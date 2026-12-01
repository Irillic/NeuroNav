# HAZ-005: Wrong tip position from a bent or loose needle

| Field | Value |
|---|---|
| State | Open |
| Date | 2026-12-01 |
| Related | D-27, HAZ-003, spec v0.1 §3.1 and §6 |

## Hazard

The cameras see only the tag levels. The tip is computed from their pose plus a fixed offset found by pivot calibration (D-27). If the needle bends, slips in its holder or is changed, the real tip moves but the reported tip does not. Nothing in the images shows it, so the error has no warning.

## Who could be harmed, and how

- **Proof of concept:** no one directly. Tip error numbers would be wrong and could steer decisions (HAZ-003).
- **Later navigation device:** a surgeon sees the instrument tip in the wrong place, with no warning, and acts on it.

## Causes

- The needle bends on contact with the working surface or while entering it. The spec allows both (§6), and treats needle stiffness as a preliminary assumption (§3.1).
- The needle is loose in its holder, or is removed for maintenance and refitted (§3.1, not decided).
- A tag level shifts on the shaft (plate attachment not decided, §4).

## Control ideas

These are ideas, not decisions.

- Decided for the demo (2026-12-01): the needle is held mechanically, not by glue alone, has a short exposed length and can be removed only with a tool; pivot calibration is repeated after any refit (D-32).
- A stiff needle with a short exposed length.
- At the start and end of each session, put the tip in a known divot and compare the tracked tip with the divot; record the check with the recording.
- Repeat pivot calibration after any change to the needle or the plates.
- Fix the needle and plates so they cannot move without tools.

## Next review

When the demo pen is built, and before any tip accuracy is measured.
