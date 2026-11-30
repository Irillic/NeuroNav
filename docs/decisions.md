# Decisions

Every choice that constrains later work, one row each, oldest first. Add a row when a decision is made. Do not edit an old row: add a new one and mark the old one superseded. Longer reasoning belongs in a research note or the log; link it.

| # | Date | Decision | Why | By | Revisit when |
|---|---|---|---|---|---|
| D-01 | 2026-11-22 | Phase 1 is a proof of concept and research prototype. Formal standards are not applied, but the work should not make later IEC 62304-type compliance harder | Demo first; product later | User | Work moves to product |
| D-02 | 2026-11-23 | Claude Code memory: built-in memory plus files in git. claude-mem only as an isolated trial, if those fall short about three times | Keep components few | User | Three recorded failures |
| D-03 | 2026-11-24 | All third-party software goes in one table, `docs/third-party.md`, before first use; demo-only entries marked | One place to check names, versions, licences | User | — |
| D-04 | 2026-11-25 | Demo and software first; every attempt and failure is logged with the reason, so it is not repeated | The process was slowing the work down | User | — |
| D-05 | 2026-11-25 | No light may be added at the camera for the proof of concept | User constraint | User | — |
| D-06 | 2026-11-25 | The whole proof of concept runs on the spike track | Speed | User | Superseded by D-17 |
| D-07 | 2026-11-26 | Source code on GitHub, `Irillic/NeuroNav`, private, in the company organization | Lead's request | User, lead | — |
| D-08 | 2026-11-26 | `main` is not protected on GitHub for now; working on a branch is still the rule | Single developer | Lead | A second developer joins |
| D-09 | 2026-11-26 | `docs/drawings/` and `docs/presentations/` stay on the laptop, never pushed | User's choice | User | — |
| D-10 | 2026-11-26 | Camera experiments in C++ with pylon, built with CMake, on the Windows laptop | pylon supports CMake directly; Build Tools and pylon installed by IT | User (C++, pylon); Claude proposed CMake | Superseded by D-20 |
| D-11 | 2026-11-26 | The user writes the code; Claude explains and reviews | Learning was a goal | User | Superseded by D-19 |
| D-12 | 2026-11-28 | The Windows laptop is the only platform; Ubuntu is out of scope | Ubuntu PC not available | User; lead agreed for the proof-of-concept software | Product platform is decided with the lead |
| D-13 | 2026-11-28 | Learning notes are kept locally in the vault, not in git | Personal study material | User | — |
| D-14 | 2026-11-30 | M1 pass criteria PC-1 to PC-8, in `experiments/basler-pylon-live/Week_1_Progress.md` | "Stable", "clear" and "usable" needed numbers | User | — |
| D-15 | 2026-11-30 | M1 declared done; camera B's saving and continuous run left as reported, not measured | User's judgement | User | — |
| D-16 | 2026-11-30 | One roadmap in the repo, `docs/roadmap.md`; vault `Roadmap.md` becomes a pointer | One place for direction and learning progress | User | — |
| D-17 | 2026-11-30 | Light records for the demo: research notes (RN) and hazard notes (HAZ) kept; decisions go in this file; ADR, requirement, interface and module-plan records and the 9-stage lifecycle move to `docs/archive/` until product work starts. `spikes/` becomes `experiments/`, `poc-log.md` becomes `log.md` | The demo has no formal V&V; the process was costing more than it gave | User | Work moves to product |
| D-18 | 2026-11-30 | Final demo: live tip from both Baslers (stereo), with error, jitter, latency and dropout as numbers; first working demo from one camera at M3 | Roadmap as written | User | After M3 numbers, if needed |
| D-19 | 2026-11-30 | Claude writes the code; the user reviews it, runs it on the hardware and asks about anything unclear | Faster progress | User | — |
| D-20 | 2026-11-30 | The demo application is C++ with pylon and OpenCV | Installed toolchain, roadmap, team experience, 4K at 45 fps | User | Work moves to product |
| D-21 | 2026-11-30 | Any module may use another language or technology (for example Python for offline analysis) after an experiment and a row here; it lives in its own `app/` folder with a stated interface | Keep the structure open to new tools | User | — |
| D-22 | 2026-11-30 | Claude tooling: add a read-only `code-reviewer` agent and a `/wrap-up` skill; archive the `requirement` skill; keep `research-brief`, `adr`, `decision-challenger` and the `protect-records` hook. Planned increments 6 and 7 (handoff, module-plan, conformance-reviewer, CI) are dropped for the demo | Review of Claude-written code; one-step session end; no formal requirements | User | Work moves to product |
| D-23 | 2026-11-30 | Git: one branch per milestone, merged by pull request, tagged `mN-done`, then deleted. Merged branches deleted; `m1-done` tagged at `6588a54` | Simple history, results findable by name | User | Superseded by D-26 |
| D-24 | 2026-11-30 | Old single-file learning notes stay where they are: `basler_camera_ecosystem_notes.md` (now git-ignored) and `docs/learning/` | User's choice | User | — |
| D-25 | 2026-11-30 | Learning from mistakes: "Known pitfalls" at the top of `docs/log.md`, "Rules from past mistakes" in `docs/coding-guide.md`, and `CLAUDE.md` rules; `/wrap-up` checks each failure for repeats and proposes a rule; rules are added only with the user's OK | Lessons were recorded but buried in the log, and nothing caught a repeat | User | — |
| D-26 | 2026-12-01 | Git: one branch per milestone, merged by pull request and tagged `mN-done`. After merging, `milestone/` branches are kept locally and on GitHub; `docs/`, `fix/` and `setup/` branches are deleted. Replaces D-23 | Keep each milestone's branch to look back at; small branches would only clutter the list, and their commits stay in `main` | User | — |
