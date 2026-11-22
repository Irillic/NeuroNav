# Status

Last updated: 2026-11-23

Keep this file under 60 lines. It loads in every session. Move detail to the record it belongs to.

## Now

- Setting up the Claude Code environment, one increment at a time.
- Increment 1 (repository, CLAUDE.md, STATUS.md, line endings): approved by the user.
- Increment 2 (settings and permissions): approved by the user. Tested on Windows, not yet on Ubuntu.
- Increment 3 (`research-brief` and `requirement` skills): approved by the user.
- A reference design was compared and kept in `docs/environment.md`. The current design stays.

## Next

1. RN-001: what the current kit provides. The user chose to do this before increment 4, to try the skills on real work.
2. Increment 4: `adr` skill and `decision-challenger` agent
3. Increment 5: `protect-records` hook with tests
4. Increment 6: `module-plan` and `handoff` skills, `conformance-reviewer` agent
5. Increment 7: CI checks

RN-002 (ground truth for the tip position) is reserved and not started.

## Open questions

- Camera and pen models (needed for RN-001)
- How to obtain ground truth for the tip position (RN-002, biggest technical risk)
- GitHub repository to connect to
- Whether CI can reach physical hardware (ask the hardware and V&V teams)
- Where to record third-party software (decide when the first dependency is added)

## To check on Ubuntu

Steps are in `docs/environment.md` under "Set up each machine".

- Whether the sandbox starts, and whether the camera is visible inside it
- That permission rules and hooks behave the same as on Windows

## Trials and reviews

- Memory: built-in memory plus git files. Record each time they fall short here; about three failures trigger an isolated claude-mem trial.
- Environment review due two weeks after increment 7.
