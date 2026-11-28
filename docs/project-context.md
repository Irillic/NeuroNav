# Project context

Background and constraints. Update it when a fact changes. Decisions belong in ADRs, not here.

## What we are building

- Phase 1 is an application that detects and tracks the tip of a pen-like instrument. The proof-of-concept software runs on one Windows laptop.
- It will become one component of a surgical assistance system that tracks instruments and assists the surgeon. The larger system is for neuro-navigation (user, 2026-11-25). Comparable commercial systems are listed in RN-002. The procedure is not decided.
- It is not the whole medical device. Design for integration, extension and clear interfaces.

## Fixed for now

| Item | State |
|---|---|
| Camera | Not fixed (user, 2026-11-24). A comparison decides between the Arducam B0576 (Sony IMX662, USB 2.0, UVC; RN-001) and the Basler daA3840-45uc (Sony IMX334, USB 3.0, board level; RN-004). If the integrated Arducam is not used, the Basler is the required camera. Both are in hand. The Arducam's 650 nm infrared filter is part of its M12 lens (user, 2026-11-23). The Basler in hand has a lens holder and no filter. Colour is fixed for now; mono may follow. |
| Lenses in hand | The Arducam's stock 3.9 mm lens, and one M12 "12mm 1/2" IR Mega Lens" (user, 2026-11-24) |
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

- Sensing and tracking approach
- Algorithms
- Programming languages, frameworks and tools
- Data and recording formats
- System architecture and module boundaries

Existing team experience (C++, Python, JavaScript, TypeScript, Angular, Qt, Node.js, Arduino, computer vision) is information, not a constraint. Choose on technical suitability.

## What carries forward

- **Carry forward:** interfaces, data tools, recordings and tests.
- **Disposable:** algorithms, until an ADR promotes them.
- Architecture and implementation may change. Superseding a decision is normal.

## Regulatory position

- Phase 1 is a proof of concept and research prototype. Formal standards are not applied yet.
- Standards such as IEC 62304 are expected to apply later, so work should not make that harder.
- **Done now:** record IDs, ADRs, hazard notes, third-party versions and licenses, origin of every recording, builds that carry a commit ID and checksum.
- **Deferred:** formal templates, safety classification, formal verification and validation protocols.
- Do not hard-code IEC 62304 class A/B/C labels into templates. Edition 2 is expected to replace them.
- Moving from proof of concept to product work needs a review with QA and V&V, recorded in an ADR.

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
- No development container for now. Revisit after the stack ADR.
