# Status

Last updated: 2026-11-23

Keep this file under 60 lines. It loads in every session. Move detail to the record it belongs to.

## Now

- Setting up the Claude Code environment, one increment at a time.
- Increment 1 (repository, CLAUDE.md, STATUS.md, line endings): approved by the user.
- Increment 2 (settings and permissions): approved by the user. Tested on Windows, not yet on Ubuntu.
- Increment 3 (`research-brief` and `requirement` skills): approved by the user.
- Increment 4 (`/adr` skill and `decision-challenger` agent): approved by the user. Tested on Windows, not yet on Ubuntu.
- Increment 5 (`protect-records` hook): approved by the user. Tested on Windows, including its prompt in VS Code; not yet on Ubuntu.
- A reference design was compared and kept in `docs/environment.md`. The current design stays.

- RN-001 (camera capabilities and what they mean for the pen): accepted by the user.
- RN-003 (marker options for the pen): accepted by the user.

## Next

1. Increment 6: `module-plan` and `handoff` skills, `conformance-reviewer` agent
2. Increment 7: CI checks
3. Camera spike proposed in RN-001, with the marker targets from RN-003, once the Ubuntu machine and the camera are available
4. The first real ADR, after the spike: one combined decision on lens, infrared filter and markers

RN-002 (ground truth for the tip position) is reserved and not started.

## Open questions

- Whether to change the camera's M12 lens (RN-001; the current lens puts about 112 pixels across the 5 cm area)
- How far the tip moves up and down. To be decided after the camera test (RN-001 has the lens trade-offs)
- The pen is not designed yet and is part of this project. Marker options are in RN-003
- The accuracy target for the proof of concept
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
