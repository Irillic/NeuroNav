# Status

Last updated: 2026-11-30

Keep this file under 60 lines. It loads in every session. Move detail to the record it belongs to.

## Now

- Windows only (user, 2026-11-28; lead agreed for the proof-of-concept software): this laptop is the platform and Ubuntu is out of scope. RN-001, RN-002, RN-004, RN-005 and HAZ-001 still mention Ubuntu or Linux; drafts are to be revised, accepted records stay unchanged.
- Proof-of-concept mode (user, 2026-11-25): the end-to-end demo and software come first, testing is low priority, and every attempt and failure goes in `docs/poc-log.md`. Rules in `docs/workflow.md` under "Proof of concept".
- Claude Code environment: increments 1–5 approved by the user, tested on Windows. Increments 6 and 7 paused until proof-of-concept code moves to product.

- Basler live-feed spike, C++ and pylon on the Windows laptop (user, 2026-11-26): Build Tools 2026 and pylon 26.10.1 installed by IT and checked by a test build; then Program 1 (the user writes the code). Detail in `spikes/basler-pylon-live/SESSION_NOTES.md`; dependencies in `docs/third-party.md`.
- Week 1 milestone, both Basler cameras capture stable images: declared done by the user (2026-11-30). Two daA3840-45uc cameras (the second is also a Basler, not the Arducam): A 40314045, B 40556966. Pass criteria PC-1 to PC-8 set by the user. Camera A meets PC-1 to PC-4, PC-6 and PC-7, and PC-5 and PC-8 in part. Camera A measured: 1,000 raw frames saved at 44.99 fps; 14,933 frames in 332 s at 44.98 fps, 0 missed, 0 failed, no disconnect (full resolution, Bayer RG 8, throughput limit off). Camera B: settings recorded, 45 fps; its frame saving and continuous test reported by the user, not measured. Detail in `spikes/basler-pylon-live/Week_1_Progress.md`.

- GitHub: https://github.com/Irillic/NeuroNav, private, owned by the company organization (user, 2026-11-26). PR #1 merged the research branch into `main` on 2026-11-26. `main` is not protected on GitHub for now (lead, 2026-11-26); the rule to work on a branch, not on `main`, still applies. `docs/drawings/` and `docs/presentations/` stay local.

- Maths learning notes for the user (2026-11-27): `../Foundation/Math Foundation CV/Maths/` (outside this repository), 15 files from foundations to stereo, with practice questions and answers. Learning material, not records; Python snippets do not choose a language. Kept local, not in git (user, 2026-11-28).
- RN-001 (camera capabilities and what they mean for the pen): accepted by the user.
- RN-003 (marker options for the pen): accepted by the user.
- RN-004 (Arducam B0576 or Basler daA3840-45uc): draft, for review. The camera is no longer fixed; both are in hand.
- RN-002 (ground truth for the tip position): draft, for review (2026-11-25).
- RN-005 (simplest pen for the proof of concept): draft, for review (2026-11-25). Recommends a test pen with a truncated-pyramid tag head.
- HAZ-001 (lagged or stale position in live feedback), HAZ-002 (infrared light and the eyes), HAZ-003 (accuracy overstated by a flawed reference) and HAZ-004 (wrong tip from marker pose ambiguity): open, drafts for review.

## Next

1. End-to-end demo as a spike: camera, find the pen, tip position, live display
2. Spike parts (list in RN-004): ordering in progress (user, 2026-11-24)
3. Camera spike (RN-001, RN-003, RN-004): both cameras through the same 12 mm lens, visible and 850 nm, on the Windows laptop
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
- Camera timestamps on Windows: RN-001 relies on Linux behaviour, so check again
- RN-004 lists a Linux driver among its criteria; only the user can change it

Decided 2026-11-24: third-party software goes in one table, `docs/third-party.md`, with spike-only entries marked. The file is created with the first entry.

Decided 2026-11-25: the whole proof of concept, camera spike included, runs on the spike track.

## Trials and reviews

- Memory: built-in memory plus git files. Record each time they fall short here; about three failures trigger an isolated claude-mem trial.
- Environment review due two weeks after increment 7 (paused).
