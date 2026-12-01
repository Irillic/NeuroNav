# Status

Updated 2026-12-01. A snapshot of now, rewritten at the end of every session with `/wrap-up`. History is in `docs/log.md`, the plan in `docs/roadmap.md`, decisions in `docs/decisions.md`.

**Milestone:** M2, own capture code, recording and replay, marker found in stills. 1 of 6 milestones done (M1, tag `m1-done`).

## Now

- **Learning:** Digital images, camera hardware and Basler ecosystem (roadmap M2, Learn 2–4)
- **Researching:** nothing open
- **Building:** M2 code not started. Demo pen designed with assumed sizes (D-27), not built (roadmap M2, Hardware)

## Next session

1. Merge the pull request for `docs/demo-pen-design`, delete that branch, update `main` (Known pitfalls: `git merge --ff-only origin/main`)
2. Create the M2 branch `milestone/m2-<purpose>`; choose how to get OpenCV without administrator rights and add it to `docs/third-party.md`
3. M2 build: Program 1, list the connected cameras (first CMake build)

## Blockers

- Demo pen (needed for M3): who builds it, and is a 3D printer available? (roadmap, open questions)
- Accuracy and latency targets from the lead (needed for M5 and M6 pass criteria)

## Recently done

- 2026-12-01: demo pen settled: spec v0.1 concept with assumed sizes, camera set-up and tracking rule B (D-27 to D-29); occlusion model in `experiments/demo-pen-geometry/`; HAZ-005 opened
- 2026-12-01: milestone branches kept after merge (D-26); M1 branch `spike/basler-pylon-live` restored
- 2026-11-30: learning from mistakes added: Known pitfalls, rules from past mistakes, repeat check in `/wrap-up` (D-25)
- 2026-11-30: project reset merged into `main` (PR #4, `cb55961`); `m1-done` tag pushed
- 2026-11-30: M1 done. Camera A: 14,933 frames in 332 s at 44.98 fps, 0 missed, 0 failed
