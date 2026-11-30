---
name: wrap-up
description: End-of-session update. Drafts the log entry, rewrites docs/STATUS.md, ticks finished items in docs/roadmap.md, adds decisions the user made to docs/decisions.md, updates experiment READMEs, checks for repeated mistakes and proposes rules for them, and proposes a commit for the user's OK. Started only by the user.
argument-hint: "[anything to add, for example what you did away from the laptop]"
disable-model-invocation: true
---

# Wrap-up

Notes from the user: $ARGUMENTS

Bring the project files up to date with this session, so the next session can start from `docs/STATUS.md` alone. Each fact goes in one place (`docs/workflow.md`, "Recording progress").

## 1. Gather

- What happened in this conversation, plus the user's notes above.
- `git status`, `git diff` and `git log` since the last commit that changed `docs/STATUS.md`.
- `docs/STATUS.md`, the current milestone in `docs/roadmap.md`, the last rows of `docs/decisions.md` and the last entries of `docs/log.md`.

If the branch is `main`, stop and propose a branch name first (`docs/workflow.md`, "Git").

## 2. Draft the updates

| File | Change |
|---|---|
| `docs/log.md` | One entry for the session in the format in `docs/workflow.md`, newest at the bottom. One per attempt if there were several. Numbers with their recording and commit. A failure says why. If the session was only learning, two lines are enough |
| `docs/roadmap.md` | Tick items finished this session: only those verified in the session or confirmed done by the user. Update the Progress line and milestone status only if the user declared a milestone done |
| `docs/decisions.md` | A new row for each decision the user made this session, with date and who decided. Claude's proposals are not decisions. Superseding a row means a new row plus "Superseded by D-nn" in the old row's last column |
| `docs/STATUS.md` | Rewrite: date, milestone, Now (learning / researching / building, each naming its roadmap item), Next session (at most 3), Blockers, Recently done (the last 5; older items live in the log). Keep it under 40 lines |
| `experiments/<name>/README.md` | Status and result, if an experiment was answered or changed |

Rules for the updates:

- Do not invent or round up results. Say "reported by the user, not measured" where that is the case.
- Never set or change a threshold, pass criterion or ground truth.
- Do not repeat detail across files. Link instead.

## 3. Check for repeated mistakes

For each failure or correction in this session, compare its cause with "Known pitfalls" at the top of `docs/log.md`, earlier log lessons, the rules in `docs/coding-guide.md` and `CLAUDE.md`:

- **A repeat:** mark the log entry "repeat of YYYY-MM-DD" and add the date to "Seen" if it is a listed pitfall. Propose a rule, or a stronger one if an existing rule did not prevent it, for example an automatic check instead of a note.
- **New, and likely to happen again:** propose a rule.
- Put the proposal where it gets checked (`docs/workflow.md`, "Learning from mistakes"): a pitfall row, a coding-guide rule, or a `CLAUDE.md` rule. One line, naming the log entry. Add it only if the user agrees.

## 4. Show the user

Show a short summary of each change and any proposed rule, then the diff stat. Ask for corrections and apply them.

## 5. Commit

Propose the exact commands: `git add` with the file names, and `git commit` with a message in the form `<scope>: <what changed>` (scopes and rules in `docs/workflow.md`, "Git"), ending with the Co-Authored-By line. Run them only after the user agrees. Do not push unless the user asks.
