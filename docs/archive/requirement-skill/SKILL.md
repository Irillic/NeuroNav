---
name: requirement
description: Interviews the user and drafts or revises one requirement (REQ) in docs/requirements/ with an ID, rationale, acceptance criteria, verification method and links. Use before any change to a REQ ID or a file in docs/requirements/, even a one-number edit, because baselined requirements need the user to see what a change affects first. Also use whenever the user says what the system must, shall or should do, must not do, or how accurate, fast or reliable it has to be, or asks to capture, refine, split or baseline a requirement, even if they do not say "requirement". Not for reading a requirement, or for instructions about how to write code or documents.
argument-hint: "[what the system must do, or a REQ ID to revise]"
---

> **Archived 2026-11-30 (D-22).** Not loaded by Claude Code while it is here. To use it again, move this folder back to `.claude/skills/requirement/`.

# Requirement

Input: $ARGUMENTS

A requirement is useful only if someone can later tell whether it was met. Most of the work is finding out what the user means, not writing the sentence.

## 1. Check what exists

- Look in `docs/requirements/` for duplicates and conflicts. Report any you find.
- If the input combines several needs, propose how to split them. Handle one at a time.

## 2. Interview

Ask only what is missing. Ask at most three short questions, one line each and without sub-questions, then wait. A long list gets skimmed, so leave the rest for the next round. Topics to cover:

- **Need:** who needs it, and why?
- **Conditions:** when does it apply?
- **How well:** which number, in which unit, under which conditions?
- **Failure:** what happens if it is not met? Could it harm someone or mislead a surgeon?
- **Verification:** how would we check it: test, analysis, inspection or demonstration?
- **Larger system:** does it affect another subsystem?

Numbers come from the user, because whoever sets a threshold decides what counts as safe enough. Do not supply one, not even as an example to confirm, and not when asked to choose. Write `TBD`, and name what would settle it, such as a research note. If the user gives a number without a source, record it as provisional.

Wait for answers before writing the file if the need, the condition or the way to check it is unknown.

## 3. Write one clear statement

- One "shall" per requirement.
- Say what is needed, not how to build it, unless it is a genuine constraint.
- Replace words that cannot be checked, such as fast, accurate, robust or easy, with a measure or `TBD`.
- State the unit, coordinate frame and clock for any position or time.

Useful patterns:

| Situation | Pattern |
|---|---|
| Always true | The system shall ... |
| On an event | When ..., the system shall ... |
| During a state | While ..., the system shall ... |
| On a fault | If ..., then the system shall ... |

## 4. Write the file

- Copy the structure of [template.md](template.md) into `docs/requirements/REQ-NNN-short-title.md`, one file per requirement.
- Use the next unused number. Never reuse one.
- Leave the state as Draft.
- If failure could harm or mislead someone, also write `docs/risk/HAZ-NNN-short-title.md` with the hazard, the possible harm and the linked requirement, state Open, and tell the user. Do not rate severity or likelihood.
- In Plan mode, present the draft first and write the file once the user approves.

## 5. Baselining and revising

- Set the state to Baselined only when the user names the ID and says to baseline it. If any `TBD` remains, list them and do not baseline.
- To revise a baselined requirement, first show the old and new text, search the repository for its ID, and list the affected plans, tests and records. Then stop and ask. A request for the change is not approval of it, because the user has not yet seen what it affects. After approval, edit it, increase the revision and add a History row.

## 6. Report back

Show the statement, the open `TBD` items, any conflicts and any possible hazard. Do not commit.
