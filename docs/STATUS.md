# Status

Updated 2026-12-01. A snapshot of now, rewritten at the end of every session with `/wrap-up`. History is in `docs/log.md`, the plan in `docs/roadmap.md`, decisions in `docs/decisions.md`.

**Milestone:** M2, own capture code, recording and replay, marker found in stills. 1 of 6 milestones done (M1, tag `m1-done`).

**Final demo:** before 10 January 2027, for an R&D panel (D-35).

## Now

- **Learning:** Digital images, camera hardware and Basler ecosystem (roadmap M2, Learn 2–4)
- **Researching:** nothing open; a short note on the source of the "under 2 mm" figure is planned before M6 (D-36)
- **Building:** M2 code not started. Demo pen, camera rail, pivot divot and clamp with the mechanical team, due before M3 (roadmap M2, Hardware; D-32, D-33)

## Next session

1. Commit `docs/resolve-open-questions`, open its pull request from the push link, merge, then update `main` (`git merge --ff-only origin/main`)
2. Create `milestone/m2-<purpose>` from fresh `main`; the user sets the M2 pass criteria
3. M2 build: Program 1, list the connected cameras (first CMake build)

## Blockers

- Demo hardware from the mechanical team before M3, about 7 December: the main schedule risk (D-32)
- With the user: send the lead's two questions and the mechanical team's brief (roadmap, open questions; D-32); order the D-39 items
- From the lead: what to cut if time runs short (before M4); approval of the proposed targets (about 21 December, D-36)

## Recently done

- 2026-12-01: open questions resolved: D-30 to D-40; deferred items listed in the roadmap's open questions; OpenCV 5.1.0 recorded
- 2026-12-01: demo pen settled: spec v0.1 concept with assumed sizes, camera set-up and tracking rule B (D-27 to D-29); HAZ-005 opened
- 2026-12-01: milestone branches kept after merge (D-26)
- 2026-11-30: learning from mistakes added: Known pitfalls, rules from past mistakes, repeat check in `/wrap-up` (D-25)
- 2026-11-30: project reset merged into `main` (PR #4, `cb55961`); `m1-done` tag pushed
