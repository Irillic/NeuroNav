# Project context

Background and constraints. Update it when a fact changes. Decisions belong in `docs/decisions.md`, not here.

## What we are building

- Phase 1 is an application that detects and tracks the tip of a pen-like instrument. The proof-of-concept software runs on one Windows laptop. It is a demo and gets no formal V&V (D-01, D-17). The final demo uses both Basler cameras (D-18) and is presented to an R&D panel before 10 January 2027 (D-35); see `docs/roadmap.md`.
- It will become one component of a surgical assistance system that tracks instruments and assists the surgeon. The larger system is for neuro-navigation (user, 2026-11-25). Comparable commercial systems are listed in RN-002. The procedure is not decided.
- It is not the whole medical device. Design for integration, extension and clear interfaces.

## Fixed for now

| Item | State |
|---|---|
| Cameras | Two Basler daA3840-45uc (Sony IMX334, USB 3.0, board level, colour, rolling shutter; RN-004): camera A serial 40314045, camera B serial 40556966 (user, 2026-11-28 and 2026-11-30). The demo uses both (D-18). Also in hand: an Arducam B0576 (Sony IMX662, USB 2.0, UVC; RN-001), whose 650 nm infrared filter is part of its M12 lens (user, 2026-11-23). The Arducam comparison in RN-004 is not continued for the demo; the Arducam is a spare (D-37). The Baslers have lens holders and no filter. Colour for now; mono may follow |
| Lenses in hand | The Arducam's stock 3.9 mm lens, and one M12 "12mm 1/2" IR Mega Lens" (user, 2026-11-24; whether this is camera B's lens is not known). Camera A uses an Evetar M12B1216W, 12 mm, F1.6 (user, 2026-11-28; `experiments/basler-pylon-live/Week_1_Progress.md`). Camera B uses Basler's lens 2000035184: "Evetar S-mount lens with a fixed focal length of 16 mm and a fixed F-stop of F1.8. With IR-cut filter" (Mouser's listing, screenshot from the user, 2026-12-11); about 15 mm by the tag sizes, and about F1.9 from an 8.13 mm caliper reading of the entrance pupil (user, 2026-12-09 and 2026-12-10; D-58). The listing gives no image format or closest focus distance. It was recorded on 2026-12-01 as the same Evetar; since when camera B has had the 16 mm lens is not known. The two cameras have different lenses (D-58, replacing D-28's same lens on both) |
| Platform | The Windows 11 laptop only; Ubuntu is out of scope (user, 2026-11-28). The lead agreed for the proof-of-concept software. The platform for later product work is not confirmed with the lead |

Keep the camera behind a sensor-input interface so that changing it stays contained.

The demo pen is the concept in "Physical Design Specification v0.1" with assumed sizes (D-27): two upward-facing levels of two AprilTag 36h11 tags each, and a needle tip the cameras do not see. Its markers and geometry can still change to suit the cameras. The specification is kept outside the repo.

Operating conditions given by the user on 2026-11-23, updated 2026-12-01:

- Camera to instrument is 60–80 cm (spec v0.1 §5; user, 2026-12-01; earlier "60–70 cm" and "camera to pen tip about 600 mm"). Measured from the bottom of the camera mount to the pen tip (user, 2026-12-06; D-51, which replaces D-31's 650 mm to the upper tags). The camera-to-tag distance is not set; the best value is found by experiment.
- The tip stays within a 5 × 5 cm area. The area is not flat: the tip also moves up and down, assumed 0–50 mm (D-28); to be checked on the rig.
- The cameras stand in front of the pen at about tip height and look across at the tip, 200 mm apart (start value) and angled slightly towards it; the angle is found by experiment (user, 2026-12-06; D-51, which replaces "look down from above" of 2026-12-01). The pen's tags face up (D-27), so how their plates tilt towards the cameras is open.
- The instrument is held freely and normally about vertical, needle down; it can lean in any direction and turn about its shaft; the tip may touch or enter the working surface (spec v0.1 §3, §6).

Given by the user on 2026-11-24:

- Indoor room light. No light may be added at the camera for the proof of concept (user, 2026-11-25). A diffuse, flicker-free lamp over the work area, not on the camera rig, is allowed (D-30).
- The proof of concept gives live feedback. Its consumers are not decided. Other subsystems will use it in later phases, so leave room for synchronisation.
- The cameras sit on one rigid mount attached to the working table (spec v0.1 §5; earlier: a lab stand or tripod): a T-shaped mount built by the mechanical team (D-51; earlier an overhead rail, D-31).
- The demo pen carries no electronics (D-27). Whether a later pen may, for example LED markers, is a question for the lead.

These are not yet requirements.

## Open

- Tracking approach beyond what the roadmap sets out (marker pen, one camera then stereo)
- Data and recording formats
- Module boundaries inside `app/`

The demo stack is C++ with pylon and OpenCV (D-20); other languages may be added per module (D-21). These are demo decisions, revisited for the product.

Existing team experience (C++, Python, JavaScript, TypeScript, Angular, Qt, Node.js, Arduino, computer vision) is information, not a constraint. Choose on technical suitability.

## What carries forward

- **Carry forward:** interfaces, data tools, recordings and tests.
- **Disposable:** algorithms, until a decision promotes them.
- Architecture and implementation may change. Superseding a decision is normal.

## Regulatory position

- Phase 1 is a proof of concept and research prototype. Formal standards are not applied, and the demo gets no formal V&V.
- Standards such as IEC 62304 are expected to apply later, so work should not make that harder.
- **Done now:** a decisions log, research and hazard notes, third-party versions and licences, the origin of every recording, results that cite their commit.
- **Deferred to product:** requirements, ADRs, interfaces, formal templates, safety classification, verification and validation protocols (`docs/archive/`).
- Do not hard-code IEC 62304 class A/B/C labels into templates. Edition 2 is expected to replace them.
- Moving from proof of concept to product work needs a review with QA and V&V, recorded in `docs/decisions.md`.

## Organization and infrastructure

- Cross-functional team: software, V&V, hardware and others.
- A quality system exists. Its procedures and tools are not yet known to this project.
- GitHub for source code, GitHub Actions for builds.
- Build artifacts are moved to test machines by USB or SSD, so each build must identify its source.
- Developers have a Windows laptop and both cameras. The laptop account has no administrator rights, so IT does such installs. The mechanical team builds the demo pen, camera mount (D-51), pivot divot and pen clamp before M3 (D-32); no other work from other teams fits the timeline (user, 2026-12-01). Hardware-in-the-loop testing is unconfirmed.
- Purchases are possible but slow, so order test parts early.

## Development machines

- The proof of concept uses one Windows laptop (user, 2026-11-28). Keep the Claude Code setup in git so it can move to another computer.
- Languages, tools and frameworks may change during development.
- No development container for now. Revisit for product work.
