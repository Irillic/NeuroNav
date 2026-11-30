# Project context

Background and constraints. Update it when a fact changes. Decisions belong in `docs/decisions.md`, not here.

## What we are building

- Phase 1 is an application that detects and tracks the tip of a pen-like instrument. The proof-of-concept software runs on one Windows laptop. It is a demo and gets no formal V&V (D-01, D-17). The final demo uses both Basler cameras (D-18); see `docs/roadmap.md`.
- It will become one component of a surgical assistance system that tracks instruments and assists the surgeon. The larger system is for neuro-navigation (user, 2026-11-25). Comparable commercial systems are listed in RN-002. The procedure is not decided.
- It is not the whole medical device. Design for integration, extension and clear interfaces.

## Fixed for now

| Item | State |
|---|---|
| Cameras | Two Basler daA3840-45uc (Sony IMX334, USB 3.0, board level, colour, rolling shutter; RN-004): camera A serial 40314045, camera B serial 40556966 (user, 2026-11-28 and 2026-11-30). The demo uses both (D-18). Also in hand: an Arducam B0576 (Sony IMX662, USB 2.0, UVC; RN-001), whose 650 nm infrared filter is part of its M12 lens (user, 2026-11-23). Whether the Arducam comparison in RN-004 continues is open (`docs/roadmap.md`, open questions). The Baslers have lens holders and no filter. Colour for now; mono may follow |
| Lenses in hand | The Arducam's stock 3.9 mm lens, and one M12 "12mm 1/2" IR Mega Lens" (user, 2026-11-24). Camera A uses an Evetar M12B1216W, 12 mm, F1.6 (user, 2026-11-28; `experiments/basler-pylon-live/Week_1_Progress.md`). Camera B's lens is not recorded |
| Platform | The Windows 11 laptop only; Ubuntu is out of scope (user, 2026-11-28). The lead agreed for the proof-of-concept software. The platform for later product work is not confirmed with the lead |

Keep the camera behind a sensor-input interface so that changing it stays contained.

The pen-like instrument is not designed yet. Designing it is part of this project, so its markers and geometry can suit the camera.

Operating conditions given by the user on 2026-11-23:

- Camera to pen tip is about 600 mm.
- The tip stays within a 5 × 5 cm area. The area is not flat: the tip also moves up and down. The range will be decided after the camera test.
- The camera looks at the area roughly from above.

Given by the user on 2026-11-24:

- Indoor room light. No light may be added at the camera for the proof of concept (user, 2026-11-25).
- The proof of concept gives live feedback. Its consumers are not decided. Other subsystems will use it in later phases, so leave room for synchronisation.
- The camera sits on a lab stand or tripod.
- Whether the pen may carry electronics, such as LED markers, is not known.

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
- Developers have a Windows laptop and both cameras. The laptop account has no administrator rights, so IT does such installs. The pen is still to be designed (see "Fixed for now"). Hardware-in-the-loop testing is unconfirmed.
- Purchases are possible but slow, so order test parts early.

## Development machines

- The proof of concept uses one Windows laptop (user, 2026-11-28). Keep the Claude Code setup in git so it can move to another computer.
- Languages, tools and frameworks may change during development.
- No development container for now. Revisit for product work.
