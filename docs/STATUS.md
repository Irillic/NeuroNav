# Status

Last updated: 2026-11-27

Keep this file under 60 lines. It loads in every session. Move detail to the record it belongs to.

## Now

- Proof-of-concept mode (user, 2026-11-25): the end-to-end demo and software come first, testing is low priority, and every attempt and failure goes in `docs/poc-log.md`. Rules in `docs/workflow.md` under "Proof of concept".
- Claude Code environment: increments 1–5 approved by the user, tested on Windows, not yet on Ubuntu. Increments 6 and 7 paused until proof-of-concept code moves to product.

- Basler live-feed spike, C++ and pylon on the Windows laptop (user, 2026-11-26): Build Tools 2026 and pylon 26.10.1 installed by IT and checked by a test build; next, the camera in pylon Viewer, then Program 1 (the user writes the code). Detail in `spikes/basler-pylon-live/SESSION_NOTES.md`; dependencies in `docs/third-party.md`.

- GitHub: https://github.com/Irillic/NeuroNav, private, owned by the company organization (user, 2026-11-26). PR #1 merged the research branch into `main` on 2026-11-26. `main` is not protected on GitHub for now (lead, 2026-11-26); the rule to work on a branch, not on `main`, still applies. `docs/drawings/` and `docs/presentations/` stay local.

- Maths learning notes for the user (2026-11-27): `docs/learning/maths/`, 15 files from foundations to stereo, with practice questions and answers. Learning material, not records; Python snippets do not choose a language. Not yet committed; whether they go to GitHub is the user's call.
- RN-001 (camera capabilities and what they mean for the pen): accepted by the user.
- RN-003 (marker options for the pen): accepted by the user.
- RN-004 (Arducam B0576 or Basler daA3840-45uc): draft, for review. The camera is no longer fixed; both are in hand.
- RN-002 (ground truth for the tip position): draft, for review (2026-11-25).
- RN-005 (simplest pen for the proof of concept): draft, for review (2026-11-25). Recommends a test pen with a truncated-pyramid tag head.
- HAZ-001 (lagged or stale position in live feedback), HAZ-002 (infrared light and the eyes), HAZ-003 (accuracy overstated by a flawed reference) and HAZ-004 (wrong tip from marker pose ambiguity): open, drafts for review.

## Next

1. End-to-end demo as a spike: camera, find the pen, tip position, live display
2. Spike parts (list in RN-004): ordering in progress (user, 2026-11-24)
3. Camera spike (RN-001, RN-003, RN-004): both cameras through the same 12 mm lens, visible and 850 nm, once the Ubuntu PC is available
4. Simple tip-accuracy measurement against a few known points (RN-002)
5. Later, when work moves to product: increments 6 and 7, then the first real ADR (camera, lens, filter and markers)

## Open questions

- Which camera and lens (RN-004). The Arducam's stock lens puts about 112 pixels across the 5 cm area
- For the lead: must the Basler be the No-Mount version; the tip accuracy target; the latency target for live feedback
- How far the tip moves up and down. To be decided after the camera test (RN-001 has the lens trade-offs)
- The pen (RN-005): which lean range to design for (0–30°, 0–45°, 0–60°, or a fixture); whether a 3D printer is available
- Whether the pen may carry electronics (ask the lead). No light may be added at the camera (user, 2026-11-25); whether that also drops the 850 nm tests in RN-004 is not confirmed
- How to obtain ground truth for the tip position (RN-002 draft, biggest technical risk). Ask hardware and V&V about CNC, CMM, stages and optical trackers
- Whether CI can reach physical hardware (ask the hardware and V&V teams)

Decided 2026-11-24: third-party software goes in one table, `docs/third-party.md`, with spike-only entries marked. The file is created with the first entry.

Decided 2026-11-25: the whole proof of concept, camera spike included, runs on the spike track.

## To check on Ubuntu

Steps are in `docs/environment.md` under "Set up each machine".

- Whether the sandbox starts, and whether the camera is visible inside it
- That permission rules and hooks behave the same as on Windows

## Trials and reviews

- Memory: built-in memory plus git files. Record each time they fall short here; about three failures trigger an isolated claude-mem trial.
- Environment review due two weeks after increment 7 (paused).
