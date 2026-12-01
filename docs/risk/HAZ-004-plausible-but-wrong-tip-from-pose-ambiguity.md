# HAZ-004: Plausible but wrong tip position from marker pose ambiguity

| Field | Value |
|---|---|
| State | Open |
| Date | 2026-11-25 |
| Related | RN-005, RN-003, HAZ-003, D-27, D-29 |

## Hazard

The tracker reports a tip position that is wrong by millimetres or more, but nothing marks it as unreliable. This happens when the camera sees markers on only one plane. A planar marker has two pose solutions, mirror images of each other, and the wrong one can fit the image almost as well (RN-005 F3, F5, F6). The rotation error then swings the tip, because the tip sits on a lever (RN-005 F4, D2).

## Who could be harmed, and how

- **Proof of concept:** no one directly. Jumps or offsets in recordings could be mistaken for noise, or could steer the marker decision.
- **Later navigation device:** a surgeon sees the instrument tip in the wrong place, with no warning, and acts on it.

## Causes

- Only one flat tag, or one face of a head, is visible.
- The pen is held so that a flat tag faces the camera. Upright, a 1° tilt changes the image by about 0.03 px (RN-005 D2).
- The marker is small relative to its distance from the camera (RN-005 F3).
- The hand or another object hides all faces but one.
- The solver returns one solution and discards the other (RN-005 F5).

## Control ideas

These are ideas, not decisions.

- Decided for the demo (2026-12-01): the pen has two parallel tag levels 80 mm apart (D-27), and a tip is reported only when both levels are seen, never from one level alone (D-29). The corners of the two levels together do not lie in one plane.
- Under D-29 a level may be seen by one camera only, which gives weaker depth: report which tags and cameras each tip used.
- Use marker heads with faces at different angles, so that more than one plane is seen at every lean (RN-005, recommendation 1).
- Treat a pose computed from a single plane as low confidence, or reject it.
- Compare both pose solutions and flag the frame when they are close in fit.
- Check consistency with the previous frames and between faces.
- Report a quality value with every position.
- Test the upright pose and partial occlusion on purpose in the spike.

## Next review

After the camera spike has measured how often pose flips occur, and before any tracker output is shown live.
