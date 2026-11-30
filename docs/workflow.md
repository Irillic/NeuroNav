# How we work

The working rules for the demo. The decisions behind them are D-16 to D-24 in `docs/decisions.md`. The product-phase process (lifecycle, formal records, V&V) is kept in `docs/archive/product-process.md` for later.

## The loop

Every task serves an item in `docs/roadmap.md`. Say which item, and which of these activities the task is.

| Activity | What it is | Output | Done when |
|---|---|---|---|
| Learn | Understand a concept the current milestone needs | Notes in the vault (local); tick in the roadmap | You can use it in the next step |
| Research | Compare options from sources before choosing | A research note in `docs/research/`, only if it drives a decision. Quick facts need no record | A recommendation with evidence |
| Experiment | Test an assumption on the real hardware or data | `experiments/<name>/` and a log entry | The question is answered with numbers |
| Build | Put a validated result into the demo | Code in `app/` on the milestone branch | It runs end to end on the laptop |
| Test | Developer checks (see "Testing for the demo") | Numbers in the log; small tests next to the code | Numbers recorded with recording and commit |
| Document | Keep the trail | `/wrap-up` at the end of the session | STATUS, log, roadmap and decisions are current |

Not every item needs every step. Skip an experiment when nothing is uncertain; skip research when there is nothing to choose.

## A milestone, start to finish

1. Branch `milestone/mN-<purpose>` from an up-to-date `main`.
2. If the milestone needs pass criteria, the user sets them. Claude may suggest what needs a value, never the value.
3. Work through the roadmap items: learn enough, experiment where something is unproven, build, measure, tick.
4. Before merging: run the `code-reviewer` agent and `/code-review` on the branch. Fix the findings, or the user decides to leave them, with the reason in the pull request.
5. The user declares the milestone done. Pull request into `main`, merged by the user or by Claude after the user approves the command; tag `mN-done`; keep the branch; update the roadmap.

## Experiments

- One folder per question: `experiments/<short-name>/`, with a `README.md`: the question, setup (hardware, settings, laptop power state), result in numbers, status (open, answered or dropped), and links to log entries.
- Any language. Quick code is fine. `app/` never includes or imports from `experiments/`.
- Recordings stay outside git. The README names their folder, size and how they were made.
- When two approaches compete for the same step, compare them on the same recording, with numbers.
- An answered experiment that settles a choice gets a row in `docs/decisions.md`. If the evidence is substantial, it also gets a research note (`research-brief` skill).

## Building the demo

- Claude writes the code in small steps. For each step it explains what the code does and why, and names the concept from the roadmap's Learn list. The user reviews, runs it on the hardware and asks about anything unclear.
- One folder per module in `app/`, for example `app/capture/`. Each has a `README.md`: language, how to build and run it, and its interface (data format, unit, coordinate frame, clock).
- Code follows `docs/coding-guide.md`.
- A library or tool gets a row in `docs/third-party.md` before first use.
- A new language or technology for a module: experiment first, then a row in `docs/decisions.md`, then its own module folder, a section in `docs/coding-guide.md`, and `.gitignore` patterns for its build output.

## Testing for the demo

| Do | Not for the demo (product phase) |
|---|---|
| Report each milestone result as numbers (fps, drops, jitter, error in mm, latency) with recording and commit | Traceability matrices, signed verification records |
| Replay saved recordings to reproduce a problem | Held-out datasets, CI gates |
| Small unit tests for pure maths (pivot calibration, pose, triangulation, transforms) when cheap | Coverage targets, hardware-in-the-loop CI |
| Run `code-reviewer` before a merge | Formal reviews and sign-off |

Formal V&V is not done for the demo. Developer tests do not replace it, and no result here claims compliance.

## Recording progress

| Information | Lives in |
|---|---|
| What is happening now, next, blockers | `docs/STATUS.md`, rewritten each session |
| What happened, with numbers and why things failed | `docs/log.md`, newest at the bottom |
| Plan, milestones, learning progress | `docs/roadmap.md` checkboxes |
| Choices that constrain later work | `docs/decisions.md` |
| Detail of one experiment | its `README.md` |

Each fact has one home; other files link to it. `/wrap-up` updates all of them at the end of a session.

Log entry format:

```
## YYYY-MM-DD: short title [M2, experiment]
- Goal:
- Did: what, commit, recording
- Result: numbers or observation
- Outcome: worked / partly / failed
- Why / lesson:
- Next:
```

A failure always says why, so it is not tried again blind.

### Learning from mistakes

A mistake that could happen again becomes a rule where it is checked:

| Kind of mistake | Becomes | Checked by |
|---|---|---|
| Hardware, tools, set-up | A row in "Known pitfalls" at the top of `docs/log.md` | Read before trying something (`CLAUDE.md`) |
| Code | A rule under "Rules from past mistakes" in `docs/coding-guide.md` | `code-reviewer` on every merge |
| How Claude works | A rule in `CLAUDE.md` | Loaded in every session |

- `/wrap-up` compares each failure in the session with the pitfalls and earlier log lessons. A repeat is marked in the log entry ("repeat of YYYY-MM-DD") and gets a proposed rule, or a stronger one if the existing rule did not prevent it.
- Rules are added only with the user's OK, so they stay few. A rule that no longer applies is removed the same way.

Hazard notes (`docs/risk/`) are written only when something could harm a patient or user, or mislead a surgeon, in the demo or the later device.

## Sessions

| When | Do this |
|---|---|
| Start | STATUS loads on its own. Name the roadmap item for the session |
| During | One purpose per session where possible. If Claude drifts, press `Esc`; after two failed corrections, `/clear` and write a better prompt |
| End | `/wrap-up`, read the diff, approve the commit |

## Git

- `main` holds finished, working states. Never commit to it directly.
- Branches: `milestone/mN-<purpose>` for milestone work; `docs/<purpose>`, `fix/<purpose>` or `setup/<purpose>` for anything else. Experiments are folders, not branches.
- Commit at least at the end of every session, in small logical steps. Commands are shown to the user before they run.
- Message: `<scope>: <what changed>`. Scopes: `app`, `exp/<name>`, `docs`, `roadmap`, `setup`. Add a record ID when one is involved (`exp/marker-detect: RN-006 ...`). The body says why, and gives numbers.
- Merging: pull request into `main` with a merge commit, merged by the user or by Claude after the user approves the command.
- Tags: `mN-done` on the merge commit of each finished milestone.
- After merging: keep `milestone/` branches, locally and on GitHub. Delete `docs/`, `fix/` and `setup/` branches; their commits stay in `main`.
- Never rewrite published history or force-push.

## Reviews

| Tool | Checks | When |
|---|---|---|
| `code-reviewer` agent | Project rules in `docs/coding-guide.md`, demo scope, over- and under-engineering | Before each merge, or on request |
| `/code-review` (built in) | Bugs in the diff | Before each merge |
| `/simplify` (built in) | Cleanups; applies them | When code feels heavy |

Findings are reported, not silently applied. The user decides which to act on.

## When the demo becomes product

Review with QA and V&V first, recorded in `docs/decisions.md`. Then restore the formal process from `docs/archive/`: requirements, ADRs, interfaces, the lifecycle and CI.
