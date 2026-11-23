# Engineering workflow

## Choose a track

Claude proposes a track. The user decides.

| Track | Use it when | What it needs |
|---|---|---|
| Spike | You want to learn or try something | Code in `spikes/`, ending in a research note. No tests. |
| Small change | Easy to reverse, inside one module, no interface change | Short plan in Plan mode, tests, review, pull request |
| Significant change | Affects sensing, stack, interfaces, data format, timing or possible hazards | The full lifecycle below |

## Lifecycle for a significant change

Stages 1 to 4 loop. Going back is normal.

| Stage | Output | Move on when |
|---|---|---|
| 1. Research | Research note (RN) | User accepts the evidence |
| 2. Requirements | Requirement (REQ), hazard note (HAZ) | User baselines them |
| 3. Architecture | ADR, interface (IF) | User accepts the ADR |
| 4. Technology evaluation | ADR with measurements; criteria set before results exist | User accepts the ADR |
| 5. Module planning | Module plan (MP) | User approves it |
| 6. Module development | Code and unit tests | Module tests pass |
| 7. Testing | Error and latency report | Thresholds set by the user are met |
| 8. Integration | Merged pull request, traceable build | CI passes and the user merges |
| 9. Verification | Verification records | V&V accepts them |

Claude drafts verification material. Engineers perform and sign it.

## Records

| Prefix | Record | Folder | States |
|---|---|---|---|
| RN-001 | Research note | `docs/research/` | Draft, Accepted |
| REQ-001 | Requirement | `docs/requirements/` | Draft, Baselined, Withdrawn |
| HAZ-001 | Hazard note | `docs/risk/` | Open, Addressed |
| ADR-0001 | Architecture decision | `docs/adr/` | Proposed, Accepted, Superseded |
| IF-001 | Interface | `docs/interfaces/` | Draft, Agreed |
| MP-001 | Module plan | `docs/plans/` | Draft, Approved |

IDs are never reused. A requirement links to its research and hazards. An ADR links to the requirements it serves. Tests carry the requirement ID they check.

Only the user moves a record to Accepted, Baselined, Agreed or Approved.

## Rules that keep results honest

1. Claude never sets or loosens a threshold.
2. Some recordings are held out. Development uses one set and CI also runs another.
3. Acceptance tests come from the requirement, are written before the code, and in a separate session.
4. Review happens in a fresh context.
5. A failure found only on hardware becomes a recording.

## Working day

| When | Do this |
|---|---|
| Start | Open a session and ask what is next |
| During | Give each session one purpose: research, decide, build or review |
| Claude drifts | Press `Esc`. After two failed corrections, use `/clear` and write a better prompt |
| Switching tasks or ending | Update `docs/STATUS.md` on the branch, then `/clear` |

`docs/STATUS.md` is updated before the pull request opens, so it merges with the work. Split it by module when a second developer joins.

## When something changes

| Event | Response |
|---|---|
| An ADR turns out wrong | Write a new ADR that supersedes it |
| A requirement changes | Revise it with the user's approval and list affected plans and tests |
| The user disagrees with a reviewer | The user decides, and the reason goes in the pull request |
| The kit changes | Update the sensor-input interface, then make new recordings |
| Proof of concept becomes product work | Review with QA and V&V, recorded in an ADR, before reusing code |

## First steps on this project

1. RN-001: what the current camera can provide, and what that means for the pen design
2. RN-002: how to obtain ground truth for the tip position
3. Requirements: provisional targets for accuracy, latency, update rate, working volume and loss of sight
4. ADR-0001: recording format and sensor-input interface, independent of language
5. Walking skeleton: recording, interface, trivial tracker and replay report, end to end
6. Spikes: compare two or three tracking approaches on the same recordings
7. ADR-0002 and ADR-0003: tracking approach, then stack
