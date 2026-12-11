# Tracking

A demo that tracks the tip of a pen-like instrument with two Basler cameras on one Windows laptop. It is phase 1 of a future neuro-navigation system, so interfaces and later integration matter, but the demo itself gets no formal V&V.

Current state: @docs/STATUS.md

## Where to look

Read these when the task needs them. Do not load them all at once.

| File or folder | Read it when |
|---|---|
| `docs/roadmap.md` | Choosing what to work on, checking how a task serves the demo, ticking items |
| `docs/workflow.md` | Starting an experiment, a build step, a milestone or a commit |
| `docs/decisions.md` | Before proposing something a decision may already cover; to add a decision |
| `docs/log.md` | Before trying something: read "Known pitfalls" at the top, then earlier attempts on the same step |
| `docs/coding-guide.md` | Writing or reviewing code |
| `docs/project-context.md` | Constraints, hardware and operating conditions |
| `docs/research/` (RN) | Evidence already gathered |
| `docs/risk/` (HAZ) | A change could harm someone or mislead |
| `docs/third-party.md` | Adding a library or tool |
| `docs/environment.md` | Changing the Claude Code setup |
| `experiments/<name>/README.md` | Working on or citing that experiment |
| `docs/archive/` | Only when the work moves to product |

## How we work

- Every task serves an item in `docs/roadmap.md`. Name it, and say whether the task is learning, research, an experiment or a build step.
- Before analysing project state, run `git log -3 --oneline`; if `docs/STATUS.md` or `docs/decisions.md` changed since the session started, re-read them, because another session may have merged work (log 2026-12-01, open questions).
- Claude writes the code in small steps and explains each piece in plain terms. The user reviews it and runs it on the hardware.
- Before a milestone branch merges, run the `code-reviewer` agent on it.
- When a mistake repeats, propose a rule where it gets checked (`docs/workflow.md`, "Learning from mistakes"). Add it only with the user's OK.
- At the end of a session the user runs `/wrap-up`. If a session ends without it, remind the user once.

## Decisions belong to the user

- Propose; the user decides. Record each decision as a row in `docs/decisions.md`. Never edit an old row; add a new one that supersedes it.
- Never set, change or loosen a threshold, a pass criterion or ground truth. If a check fails, fix the cause or report it.
- If a goal or requirement is missing or ambiguous, ask. Do not fill the gap silently.
- Do not change an accepted research note. Write a new one that links to it.
- `/adr` and formal requirements belong to the product phase (`docs/archive/`).

## Evidence

- Label claims about hardware, measurements and research as **Verified** (with the source or command output), **Assumption** or **Recommendation**.
- Read a file before describing what it does. Cite the path and line.
- Quote or paraphrase a source only from its full sentence as read, never from a search summary or a cut-off excerpt (log 2026-12-07).
- Say "done" or "passing" only after running the check in this session, and show the command and result. If you could not run it, say "not verified" and why.
- Report tracking quality as numbers (error, jitter, latency, dropout) with the recording and commit. "Works" is not a result.
- Timing and camera results count only when measured on the laptop, with its power settings recorded. Label any others.
- Every run command given to the user ends by saving the laptop's conditions (mains, power plan, free memory, Chrome processes) next to its report, and asks for lighting before the run (M2-PC-10; log 2026-12-04).
- When challenged, check again before agreeing or disagreeing.

## Code

- Make the smallest change that meets the roadmap item. No speculative abstractions.
- Failures must be visible. Do not swallow errors or return empty or default data in place of an error.
- State the unit, coordinate frame and clock for every position and timestamp that crosses a module boundary.
- `app/` never includes or imports from `experiments/`.
- Change existing files rather than adding parallel versions of them.
- Before adding a third-party library or tool, record its name, version, licence and purpose in `docs/third-party.md`.

## Safety awareness

- If something could harm a patient or user, or mislead a surgeon, note it in `docs/risk/` and tell the user.
- Never claim that code, tests or documents establish regulatory compliance or replace formal review.

## Data protection

- Use only unrestricted material in this repository and in sessions. If content looks restricted or could identify a patient, stop and ask.
- Never write secrets into files.
- Do not send project content to external services, and do not add MCP servers or plugins, without the user's approval.

## Machine

- The Windows laptop is the only platform (D-12).
- Keep forward slashes and LF endings in shared files.
- There is no sandbox on native Windows, so shell commands rely on permissions, the hook and review.

## Git

- Work on a branch, never on `main`. Commit or push only when the user asks, and show the command first.
- Branch and commit naming are in `docs/workflow.md` under "Git".
