# Project context

Background and constraints. Update it when a fact changes. Decisions belong in ADRs, not here.

## What we are building

- Phase 1 is an application on an Ubuntu-based system that detects and tracks the tip of a pen-like instrument.
- It will become one component of a surgical assistance system that tracks instruments and assists the surgeon. Laparoscopy and neurosurgery are possible uses. The procedure is not decided.
- It is not the whole medical device. Design for integration, extension and clear interfaces.

## Fixed for now

| Item | State |
|---|---|
| Camera | Arducam B0576 (Sony IMX662, USB 2.0, UVC). Fixed for the proof of concept, may change later. Capabilities in RN-001. Its 650 nm infrared filter is part of the M12 lens (user, 2026-11-23). |
| Reference platform | Native Ubuntu |

Keep the camera behind a sensor-input interface so that changing it stays contained.

The pen-like instrument is not designed yet. Designing it is part of this project, so its markers and geometry can suit the camera.

Operating conditions given by the user on 2026-11-23:

- Camera to pen tip is about 600 mm.
- The tip stays within a 5 × 5 cm area. The area is not flat: the tip also moves up and down. The range will be decided after the camera test.
- The camera looks at the area roughly from above.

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
- Developers have a laptop and the camera. The pen is still to be designed (see "Fixed for now"). Hardware-in-the-loop testing is unconfirmed.

## Development machines

- The same Claude Code setup must work on different computers.
- Languages, tools and frameworks may change during development.
- No development container for now. Revisit after the stack ADR.
