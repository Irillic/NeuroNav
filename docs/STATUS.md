# Status

Updated 2026-12-11. A snapshot of now, rewritten at the end of every session with `/wrap-up`. History is in `docs/log.md`, the plan in `docs/roadmap.md`, decisions in `docs/decisions.md`.

**Milestone:** M3, first demo: live 3D tip from one camera; its pass criteria are not set yet. 2 of 6 milestones done: M1 (tag `m1-done`) and M2, closed on 2026-12-11 with M2-PC-11 and the open hardware moved to M3 (D-61). M2's work is committed on `milestone/m2-capture-recording`, not pushed or merged yet; tag `m2-done` after the merge.

**Final demo:** before 10 January 2027, for an R&D panel (D-35). The lead has not yet said whether the date moves (RN-007).

## Now

- **Learning:** Digital images, camera hardware and Basler ecosystem (roadmap M2, Learn 2–4; lens, lighting, Bayer and pixel formats still open)
- **Researching:** RN-007, stereo-camera kits in place of the Baslers (draft, committed; no answer from the lead). RN-006, latency kit and camera I/O parts (draft, committed; D-39). A note on the source of the "under 2 mm" figure is planned before M6 (D-36)
- **Building:** M3 starts with the items moved from M2 (roadmap M3, "Moved from M2", D-61): M2-PC-11 (pen tag corners and tip, board squares measured with calipers and used); the board glued and measured to 0.01 mm after gluing (D-62); the D-39 orders; the I/O cable; camera A's IR-cut check
  - Lenses: camera A Evetar 12 mm at F1.6, camera B Evetar 16 mm fixed F1.8 (D-58); both focused near 700 mm by the three-distance focus check (log 2026-12-10 to 2026-12-11). Camera B's picture is blurry near its bottom edge (Assumption: lens; checked in the M3 calibration)
  - Run scripts in `experiments/m2-test-runs/`: a live picture before each recording and `markers` straight after it
  - The cameras run hot: the fan for runs over 3 minutes and while the live picture is used (camera B 95.7 °C without it); start two `capture` processes about 5 s apart (HAZ-006, Known pitfalls)
  - Code review findings left for M3: Esc-stopped runs end with "exit code 0", per-camera free-space check, "-dirty" mark only for `app/`, `drive_write_test.py` overwrites its CSV (log 2026-12-11)
- **Reporting (lead's request, not a roadmap item):** progress deck, `docs/presentations/Phase1-progress-architecture-roadmap.pptx`, 29 slides, local only (D-09); waiting for the user's review. It does not yet show the M2 results or the two lenses (log 2026-12-07)

## Next session

1. Push `milestone/m2-capture-recording`, open the pull request, merge it, tag `m2-done` (commands shown first; no `gh`, Known pitfalls)
2. M3 pass criteria (the user sets them); the pen's tag-corner and tip coordinates from the CAD (due Monday) and a caliper measuring sheet for the pen (M2-PC-11, now in M3)
3. Update the deck with the M2 numbers and the two lenses (`make_deck.ps1`); draft "Measures defined" for the user to approve (D-36)

## Blockers

- **Demo pen** (D-27, D-32): arrived, but its tags are not attached; the CAD coordinates of tag corners and tip are due on Monday (user, 2026-12-11). Open with the mechanical team: the tag-plate tilt question (D-51) and a metal camera mount for cooling (HAZ-006). The main schedule risk
- **Board plate** not available, so the printed board is not glued (user, 2026-12-11)
- **With the user:** review the deck and send it to the lead; ask Basler support for the FpgaCore temperature limit; send the lead's two questions, RN-007's three questions and the mechanical brief (D-32); place the D-39 orders; decide whether to delete the replay copies in `D:\recordings` (59.1 GiB) and the logged M2 recordings in `D:\m2_tests` (60.5 GiB of `.raw`, D-56; drive D 70.2 GiB free)
- **From the lead:** what to cut if time runs short (before M4); approval of the proposed targets (about 21 December, D-36); an answer on RN-007 and the demo date

## Recently done

- 2026-12-11: M2 closed by the user (D-61); code review, one fix in `capture` checked on the laptop (`bfd1e0f`); board layout and inkjet print at true size (D-62)
- 2026-12-11: M2-PC-8 met on both cameras with the 20 mm sheet, 32 of 32 stills; camera B's earlier runs had used the 88 % print and are replaced (D-60); M2-PC-9 jitter measured (log)
- 2026-12-10: M2-PC-4 met: 3,870 of 3,870 frames saved per camera to drive D, 81.2 s together, 0 errors (log)
- 2026-12-10: lenses per camera decided (D-58; camera B F1.8 by the vendor's listing, 2026-12-11)
- 2026-12-09: threshold windows up to 53 px find the blurred tags at 600 mm (D-57, `bb5c5b5`)
