# HAZ-001: Lagged or stale tip position shown as current

| Field | Value |
|---|---|
| State | Open |
| Date | 2026-11-24 |
| Related | RN-004 (D10), RN-001 (F9, F10), log 2026-12-04 |

## Hazard

Live feedback reports where the tip was one latency ago, not where it is. After a dropped or repeated frame, it can report an old position as if it were current.

The lag equals speed × latency. At 50 mm/s, 100 ms of latency gives 5 mm (RN-004 D10). **Assumption:** this is calculated, not measured.

## Who could be harmed, and how

- **Proof of concept:** no one. The pen is not used on people.
- **Later surgical device:** a surgeon, or another subsystem, could act on a position that is millimetres out of date and harm a patient.

## Causes

- Time spent on exposure, readout, transfer, decoding and processing
- Dropped or repeated frames. A counter kept on the computer may miss frames dropped by the camera itself (RN-001 F10); the Basler's own frame ID is used to detect them (D-34)
- Timestamps taken when a frame arrives rather than when it was exposed
- The display can freeze while tracking continues: in live-view and replay tests on 4 December, a window showed no new frame for 1.3–3.6 s, four times, while every frame was still received and saved (log 2026-12-04). The cause is not found, and the window gave no sign of it

## Control ideas

These are ideas, not decisions.

- Measure latency and its spread on the Windows laptop (D-12), and report them with every tracking result.
- Send each position across the interface with its exposure time, clock and unit.
- Detect missing or stale data and show it, rather than repeating the last position.
- Agree a latency target before claiming live use. The user proposes it and the lead approves it before M5 (D-36).
- Show on screen how old the displayed frame or position is, so a frozen display is visible; keep the longest gap between shown frames in every run's report (the capture report already gives it)

## Next review

When the latency target and the first measurements exist.
