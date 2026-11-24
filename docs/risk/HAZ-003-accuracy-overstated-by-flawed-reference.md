# HAZ-003: Accuracy overstated because the reference or the test is flawed

| Field | Value |
|---|---|
| State | Open |
| Date | 2026-11-25 |
| Related | RN-002, RN-005, HAZ-001 |

## Hazard

A reported tracking error is smaller than the real error, because the ground truth or the way it is used is flawed. The number then travels into requirements, decisions and later claims.

## Who could be harmed, and how

- **Proof of concept:** no one directly. A wrong number could steer the camera, marker or tracker decision.
- **Later navigation device:** a surgeon trusts a stated accuracy that the system does not reach, and acts on a position that is further off than they believe.

## Causes

- The reference is not clearly better than the tracker. A commercial optical tracker at 0.12 mm RMS is not ten times better than a sub-millimetre target (RN-002 D1).
- Calibration and test use the same data. For example, a tip offset fitted to pivots and then tested on the same pivots.
- Registration error between the reference frame and the camera frame is ignored or hidden.
- Clock offset between the reference and the camera during motion (RN-002 D3).
- A precision figure, such as jitter or pivot residual, reported as accuracy (RN-002 F11).
- Only best-case conditions reported: static pen, lab light, centre of the area.
- A modelled best-case figure quoted as measured accuracy, such as the tip errors in RN-005 D1.
- Ground-truth files edited after recording.

## Control ideas

These are ideas, not decisions.

- Report every accuracy figure with its reference, the reference's uncertainty, the dataset and the commit.
- Keep calibration data and test data separate.
- Report distance errors between reference points, which need no registration, alongside point errors.
- Protect ground-truth files from edits, as `protect-records` does for other records.
- Report conditions with every result, including the worst case.

## Next review

When the first ground-truth method is built, and again before any accuracy figure leaves the team.
