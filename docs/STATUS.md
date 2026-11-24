# Status

Last updated: 2026-11-25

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
- RN-004 (Arducam B0576 or Basler daA3840-45uc): draft, for review. The camera is no longer fixed; both are in hand.
- RN-002 (ground truth for the tip position): draft, for review (2026-11-25).
- RN-005 (simplest pen for the proof of concept): draft, for review (2026-11-25). Recommends a test pen with a truncated-pyramid tag head.
- HAZ-001 (lagged or stale position in live feedback), HAZ-002 (infrared light and the eyes), HAZ-003 (accuracy overstated by a flawed reference) and HAZ-004 (wrong tip from marker pose ambiguity): open, drafts for review.

## Next

1. Increment 6: `module-plan` and `handoff` skills, `conformance-reviewer` agent
2. Increment 7: CI checks
3. Spike parts (list in RN-004): ordering in progress (user, 2026-11-24)
4. Camera spike (RN-001, RN-003, RN-004): both cameras through the same 12 mm lens, visible and 850 nm, once the Ubuntu PC is available
5. The first real ADR, after the spike: one combined decision on camera, lens, filter and markers

## Open questions

- Which camera and lens (RN-004). The Arducam's stock lens puts about 112 pixels across the 5 cm area
- For the lead: must the Basler be the No-Mount version; the tip accuracy target; the latency target for live feedback
- How far the tip moves up and down. To be decided after the camera test (RN-001 has the lens trade-offs)
- The pen (RN-005): which lean range to design for (0–30°, 0–45°, 0–60°, or a fixture); whether a 3D printer is available
- Whether the pen may carry electronics (ask the lead). No light may be added at the camera (user, 2026-11-25); whether that also drops the 850 nm tests in RN-004 is not confirmed
- How to obtain ground truth for the tip position (RN-002 draft, biggest technical risk). Ask hardware and V&V about CNC, CMM, stages and optical trackers
- GitHub repository to connect to
- Whether CI can reach physical hardware (ask the hardware and V&V teams)
- Camera spike track: not yet approved by the user (2026-11-24)

Decided 2026-11-24: third-party software goes in one table, `docs/third-party.md`, with spike-only entries marked. The file is created with the first entry.

## To check on Ubuntu

Steps are in `docs/environment.md` under "Set up each machine".

- Whether the sandbox starts, and whether the camera is visible inside it
- That permission rules and hooks behave the same as on Windows

## Trials and reviews

- Memory: built-in memory plus git files. Record each time they fall short here; about three failures trigger an isolated claude-mem trial.
- Environment review due two weeks after increment 7.
