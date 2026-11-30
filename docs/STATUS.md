# Status

Updated 2026-11-30. A snapshot of now, rewritten at the end of every session with `/wrap-up`. History is in `docs/log.md`, the plan in `docs/roadmap.md`, decisions in `docs/decisions.md`.

**Milestone:** M2, own capture code, recording and replay, marker found in stills. 1 of 6 milestones done (M1, tag `m1-done`).

## Now

- **Learning:** Digital images, camera hardware and Basler ecosystem (roadmap M2, Learn 2–4)
- **Researching:** nothing open
- **Building:** M2 code not started; the project reset is merged (PR #4)

## Next session

1. Create the M2 branch `milestone/m2-<purpose>` from an up-to-date `main` (Known pitfalls: use `git merge --ff-only origin/main` if `git pull` fails)
2. M2 build: choose how to get OpenCV without administrator rights; add it to `docs/third-party.md`
3. M2 build: Program 1, list the connected cameras (first CMake build)

## Blockers

- Test pen (needed for M3): lean range and 3D printer availability not decided (roadmap, open questions)
- Accuracy and latency targets from the lead (needed for M5 and M6 pass criteria)

## Recently done

- 2026-11-30: learning from mistakes added: Known pitfalls, rules from past mistakes, repeat check in `/wrap-up` (D-25)
- 2026-11-30: project reset merged into `main` (PR #4, `cb55961`); merged branches deleted; `m1-done` tag pushed
- 2026-11-30: M1 done. Camera A: 14,933 frames in 332 s at 44.98 fps, 0 missed, 0 failed
