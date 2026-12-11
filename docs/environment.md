# Claude Code setup

The Claude Code setup as it is now, and how to set up a machine. The original full design, including the parts never built, is in `docs/archive/environment-design.md`.

## Components

| Component | What it does | Who starts it |
|---|---|---|
| `CLAUDE.md` | Rules every session needs | Loads automatically |
| `docs/STATUS.md` | Current state and next steps | Loads automatically (through `CLAUDE.md`) |
| `.claude/settings.json` | Permissions, plan mode at start, the hook | Applies automatically |
| `/wrap-up` skill | End of session: log entry, STATUS, roadmap ticks, decisions, commit command | User only |
| `code-reviewer` agent | Read-only review of a diff against `docs/coding-guide.md` and the demo scope | User or Claude, before each merge |
| `research-brief` skill | Writes a research note with labelled, sourced findings | User or Claude |
| `adr` skill, `decision-challenger` agent | Formal decision records and their challenge. Dormant until product work | User only |
| `protect-records` hook | Stops edits to accepted records (details below) | Runs on every edit and shell command |

Built-in features are used instead of copies: Plan mode, Explore, `/code-review`, `/simplify`, `/security-review`. No MCP servers; `gh` covers GitHub.

## Plugins

Installed in user scope, so they are not shared through git: each machine installs them itself.

| Plugin | Version | License | Source | Purpose | Added |
|---|---|---|---|---|---|
| `powerpoint-toolkit@powerpoint-toolkit` | 0.1.0 | MIT, from its `plugin.json` | GitHub `MungoHarvey/powerpoint-toolkit`, added as a marketplace | `/deck`, `/deck-design` and `/deck-baseline` commands; skills and agents for building and checking PowerPoint decks | 2026-12-07, by the user |

- **Install:** `claude plugin marketplace add MungoHarvey/powerpoint-toolkit`, then `claude plugin install powerpoint-toolkit@powerpoint-toolkit --scope user`, in a terminal. The VS Code chat panel does not take `/plugin`; its own `/plugins` opens a plugin manager.
- **Contents,** read before install on 2026-12-07: instruction files only (3 agents, 3 commands, 5 skills). No hooks, no MCP server, no scripts, and no install or network commands.
- **Watch for:**
  - Its slide-render step ends with `$ppt.Quit()`, which closes PowerPoint and any deck open in it.
  - It says to commit the deck generator, but `docs/presentations/` stays local (D-09).
  - Libraries it asks for (pptxgenjs, python-pptx, Quarto, LibreOffice) need a `docs/third-party.md` entry before they are installed.
- **Remove:** `claude plugin uninstall powerpoint-toolkit@powerpoint-toolkit`, then `claude plugin marketplace remove powerpoint-toolkit`.

## Permissions

`.claude/settings.json` applies on every machine.

- **Denied:** reading secrets, force-pushing, and bypass mode.
- **Always asks first:** commits, pushes, merges, package installs, and shells started inside another shell.
- **Starts in Plan mode** in the terminal. VS Code needs the setting below.

Every shell rule exists twice, for Bash and for PowerShell, because some Windows sessions offer only PowerShell. Keep both when adding a rule.

Permissions are not a hard boundary. Known gaps, confirmed by test on Windows with Claude Code 2.1.309:

- A program can read a denied file, for example a Node or Python script.
- A script file can run a command that would otherwise ask, such as `git commit`.

The sandbox does not run on native Windows, so nothing local covers these gaps. Review is the gate: CI is not built and `main` is not protected on GitHub.

## protect-records hook

`.claude/hooks/protect-records.mjs` runs before every Edit, Write, Bash and PowerShell call, including calls made by subagents. For a record file in `docs/research/`, `docs/requirements/`, `docs/adr/`, `docs/interfaces/` or `docs/plans/`, it reads the record's current State and works out the State after the edit. Only `docs/research/` holds records during the demo.

| Situation | Decision |
|---|---|
| Any change to an Accepted RN or ADR, a Superseded ADR or a Withdrawn REQ | Denied |
| An Accepted ADR where only the State changes to "Superseded by ADR-NNNN" | Asks |
| Any change to a Baselined REQ, an Agreed IF or an Approved MP | Asks |
| An edit that sets a record to Accepted, Baselined, Agreed or Approved | Asks |
| A shell command that names one of the record folders | Asks |
| The hook fails, times out or cannot start | Blocked, because of `onFailure: "block"` |
| Anything else | No decision. The normal permission rules apply |

- A denied call tells Claude to write a new record or ask the user to edit the file by hand. Hooks never apply to the user's own edits.
- In a headless `claude -p` run nobody can answer, so "asks" means refused.
- Not covered: scripts that write files, and shell commands that reach a record without naming its folder.
- If the hook breaks, every edit and shell command is blocked. Run the tests to find the fault. To get unstuck, remove the `hooks` block from `.claude/settings.json` by hand.
- Tests: `node --test .claude/hooks/protect-records.test.mjs`. Run them after any change to the hook.

## Tools the setup depends on

| Tool | Version | License | Purpose |
|---|---|---|---|
| Node.js | 18 or later. v24.22.1 on the Windows laptop | MIT permission text, from the Node.js `LICENSE` file, read 2026-11-23 | Runs the `protect-records` hook and its tests. Not part of the demo |
| Claude Code | 2.1.295 or later. 2.1.309 on the Windows laptop | Anthropic's terms | Older versions ignore `onFailure`, so a failing hook would let edits through |

## Set up each machine

These steps cannot be shared through git.

1. Set your own git name and email, then check with `git var GIT_AUTHOR_IDENT`.
2. In VS Code user settings, set `"claudeCode.initialPermissionMode": "plan"`. The extension does not read the project setting.
3. Open a new session and run `/permissions` to see the rules.
4. Check `node --version` (18 or later) and `claude --version` (2.1.295 or later). Without Node, every edit is blocked.
5. Run `node --test .claude/hooks/protect-records.test.mjs`. All tests should pass.

Claude Code warns at startup that the sandbox is off. This is expected.
