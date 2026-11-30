# NeuroNav: pen-tip tracking demo

Phase 1 of a neuro-navigation system: a demo that tracks the tip of a pen-like instrument with two Basler cameras and shows its 3D position live, on one Windows laptop. It is a research prototype and gets no formal V&V.

## Start here

| Question | Read |
|---|---|
| Where are we now, and what is next? | [docs/STATUS.md](docs/STATUS.md) |
| Where are we going, and how far is it? | [docs/roadmap.md](docs/roadmap.md) |
| How do we work? | [docs/workflow.md](docs/workflow.md) |
| What has been decided, and why? | [docs/decisions.md](docs/decisions.md) |
| What has been tried, and what failed? | [docs/log.md](docs/log.md) |

## Repository map

| Path | Holds | Does not hold |
|---|---|---|
| `app/` | The demo application, one folder per module (created in M2) | Code from `experiments/` |
| `experiments/` | One folder per question: quick code, settings, measurements, a README with the result | Code the demo depends on |
| `docs/roadmap.md` | Final demo, milestones, what to build, try and learn for each | Daily notes |
| `docs/STATUS.md` | Snapshot of now: milestone, current work, next, blockers | History |
| `docs/log.md` | Dated entries: what was tried, numbers, why it failed | Plans, rules |
| `docs/decisions.md` | Every choice that constrains later work | Long reasoning |
| `docs/research/` | Research notes (RN-nnn): evidence for questions that drive a decision | Quick facts, how-tos |
| `docs/risk/` | Hazard notes (HAZ-nnn): what could harm someone or mislead | Process |
| `docs/coding-guide.md` | Code rules, general and per language | |
| `docs/project-context.md` | Constraints, hardware, operating conditions | Decisions |
| `docs/third-party.md` | Every library and tool: version, licence, purpose | |
| `docs/environment.md` | The Claude Code setup and how to set up a machine | |
| `docs/archive/` | Product-phase process and the original environment design, kept for later | Anything in use |
| `.claude/` | Claude Code settings, skills, agents and the record-protection hook | |

Learning notes are kept locally, outside this repository. Recordings are stored outside git; each experiment's README says where.

## Build and run

Nothing to build yet. The first demo code arrives in M2; each module's README will say how to build and run it.
