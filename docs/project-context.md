# Project context

Background and constraints. Update it when a fact changes. Decisions belong in ADRs, not here.

## What we are building

- Phase 1 is an application on an Ubuntu-based system that detects and tracks the tip of a pen-like instrument.
- It will become one component of a surgical assistance system that tracks instruments and assists the surgeon. Laparoscopy and neurosurgery are possible uses. The procedure is not decided.
- It is not the whole medical device. Design for integration, extension and clear interfaces.

## Fixed for now

| Item | State |
|---|---|
| Camera and pen kit | Fixed for the proof of concept, expected to change later. Models to be recorded in RN-001. |
| Reference platform | Native Ubuntu |

Keep the kit behind a sensor-input interface so that changing it stays contained.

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
- Developers have a laptop, a camera and a tracking pen. Hardware-in-the-loop testing is unconfirmed.

## Development machines

- The same Claude Code setup must work on different computers.
- Languages, tools and frameworks may change during development.
- No development container for now. Revisit after the stack ADR.
