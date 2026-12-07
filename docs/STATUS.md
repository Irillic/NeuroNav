# Status

Updated 2026-12-07. A snapshot of now, rewritten at the end of every session with `/wrap-up`. History is in `docs/log.md`, the plan in `docs/roadmap.md`, decisions in `docs/decisions.md`.

**Milestone:** M2, own capture code, recording and replay, marker found in stills. 1 of 6 milestones done (M1, tag `m1-done`). Work is on `milestone/m2-capture-recording`, not pushed yet.

**Final demo:** before 10 January 2027, for an R&D panel (D-35). RN-007 asks the lead whether the date moves.

## Now

- **Learning:** Digital images, camera hardware and Basler ecosystem (roadmap M2, Learn 2–4)
- **Researching:** RN-007, stereo-camera kits in place of the Baslers (draft, 2026-12-07, the lead's request): no kit in the budget gives sync, calibration and on-board processing together; recommends testing one kit beside the Baslers. RN-006, latency kit and camera I/O parts (draft, D-39). Neither committed yet. A note on the source of the "under 2 mm" figure is planned before M6 (D-36)
- **Building:** marker detection on still images (roadmap M2 Build; M2-PC-8, M2-PC-9; D-50). `app/markers/` writes the print sheet, finds the tags in every frame of a recording and gives each corner's jitter. Built on the laptop only up to step 2 (`7f91352-dirty`); no detection result recorded yet (log 2026-12-06)
  - The camera mount moves in front of the pen at about tip height (D-51); how the pen's tag plates tilt towards the cameras is open
  - The cameras run hot: use the fan for runs over 3 minutes; start two `capture` processes about 5 s apart (HAZ-006, Known pitfalls)

## Next session

1. Build `markers` at the current commit and run it on the two recordings in `D:\m2_tests\stills\` (2026-12-06), saving the console output, picture and CSV to files
2. Settle the distances for the M2-PC-8 stills (user's decision): the criterion names 650 and 730 mm from D-31, which D-51 replaced. Then camera A's lens back to F1.6, focus at that distance, and the stills (M2-PC-8, M2-PC-9)
3. Draft "Measures defined" for the user to approve (roadmap M2 Build; D-36)

## Blockers

- Demo hardware from the mechanical team before M3, due about 7 December (D-32), now with the T-mount and the tag-plate tilt question (D-51): the main schedule risk. Also a metal camera mount for cooling (HAZ-006)
- The SSD for the saving run (M2-PC-4, D-42): its 125 GiB write test, then 3 minutes with both cameras and the fan
- With the user: ask Basler support for the daA3840-45uc FpgaCore temperature limit; send the lead's two questions, RN-007's three questions and the mechanical team's brief (roadmap, open questions; D-32); order the D-39 items; decide whether to delete the replay copies on drive D (about 63 GiB)
- From the lead: what to cut if time runs short (before M4); approval of the proposed targets (about 21 December, D-36); an answer on RN-007

## Recently done

- 2026-12-06: `app/markers/` steps 1–3: print sheet, tags in every frame, corner jitter (D-50; `0d4314e`, `7f91352`, `bec907d`); two camera A test recordings, marker results not recorded (log)
- 2026-12-06: camera mount in front of the pen, 60–80 cm from the mount to the tip (D-51)
- 2026-12-04: camera stops traced to heat, fan test passed; camera temperature in the capture report (`7514271`); HAZ-006 opened (log)
- 2026-12-04: Replay done, M2-PC-7 met: replayed files identical (SHA-256) at both paces (D-49)
- 2026-12-04: Recording done: one raw file per camera (D-48); both cameras 3,600 of 3,600 frames saved on drive D
