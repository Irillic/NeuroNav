# Tracking

Phase 1 of a future surgical assistance system: an application that tracks the tip of a pen-like instrument. The proof of concept runs on one Windows laptop. It is a research prototype and one subsystem of a larger device, so interfaces and later integration matter.

Current state: @docs/STATUS.md

## Where to look

Read these when the task needs them. Do not load them all at once.

| File or folder | Read it when |
|---|---|
| `docs/project-context.md` | You need constraints, infrastructure, or what is fixed and what is open |
| `docs/workflow.md` | You are starting a change, choosing a track, or creating a record |
| `docs/poc-log.md` | You are about to try something, so you can see what was tried and what failed |
| `docs/environment.md` | You are changing the Claude Code setup |
| `docs/research/` (RN) | You need evidence already gathered |
| `docs/requirements/` (REQ) | You need what the system must do |
| `docs/adr/` (ADR) | You need a decision and its reasons |
| `docs/interfaces/` (IF) | You are working across a module boundary |
| `docs/risk/` (HAZ) | A change could affect safety |

Folders are created when their first record is written.

## Decisions belong to the user

- No sensing approach, algorithm, language, framework or data format is chosen until an accepted ADR says so. Do not assume one. A spike may try any of them; trying is not choosing.
- Before starting a change, propose a track (spike, small or significant) and let the user decide.
- Do not change the content of an accepted ADR. Write a new one that supersedes it.
- ADRs are drafted, accepted and superseded only with `/adr`, a skill that only the user can start. If the user asks in other words, ask them to run it.
- Never set, change or loosen a threshold, an acceptance criterion or ground truth. If a check fails, fix the cause or report it.
- If a requirement is missing or ambiguous, ask. Do not fill the gap silently.

## Evidence

- Label claims as **Verified** (with the source or command output), **Assumption** or **Recommendation**.
- Read a file before describing what it does. Cite the path and line.
- Say "done" or "passing" only after running the check in this session, and show the command and result. If you could not run it, say "not verified" and why.
- Report tracking quality as numbers (error, jitter, latency, dropout) with the dataset and commit. "Works" is not a result.
- When challenged, check again before agreeing or disagreeing.

## Proof of concept

- The end-to-end demo and software come first; testing is low priority. Details in `docs/workflow.md` under "Proof of concept".
- Log every attempt, including failures and why, in `docs/poc-log.md`.
- Update `docs/STATUS.md` at the end of every session.

## Changing things

- Change existing files rather than adding parallel versions of them.
- Failures must be visible. Do not swallow errors or return empty or default data in place of an error.
- Make the smallest change that meets the requirement. No speculative abstractions.
- Product code must not import from `spikes/`.
- State the unit, coordinate frame and clock for every position and timestamp that crosses an interface.

## Medical device awareness

- If something could harm a patient or user, or mislead a surgeon, note it in `docs/risk/` and tell the user.
- Before adding a third-party dependency, record its name, version, license and purpose.
- Never claim that code, tests or documents establish regulatory compliance or replace formal review.

## Data protection

- Use only unrestricted material in this repository and in sessions. If content looks restricted or could identify a patient, stop and ask.
- Never write secrets into files.
- Do not send project content to external services, and do not add MCP servers or plugins, without the user's approval.

## Machines

- The Windows laptop is the only platform. Ubuntu is out of scope (user, 2026-11-28; lead agreed for the proof-of-concept software).
- Keep forward slashes and LF endings in shared files.
- Timing and camera results count only when measured on that laptop, with its power settings recorded. Label any others.
- There is no sandbox on native Windows, so shell commands rely on permissions, hooks and review.

## Git

- Work on a branch, not on `main`. Commit or push only when the user asks.
- Put record IDs in commit messages, for example `REQ-003: ...`.
