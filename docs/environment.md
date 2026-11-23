# Environment architecture

The approved design of the Claude Code environment. `docs/STATUS.md` says which parts are built.

## How it fits together

```mermaid
%%{init: {"flowchart": {"wrappingWidth": 460, "nodeSpacing": 40, "rankSpacing": 55}}}%%
flowchart TB
    YOU(["<b>YOU</b><br/>give a task or start a skill"])
    LOAD["<b>Loaded every session</b><br/>CLAUDE.md: universal rules, document map<br/>docs/STATUS.md: current state, next steps<br/>Auto memory index: preferences, this machine only<br/>Skill descriptions: names and when to use them"]
    SKILLS["<b>Skills: how each task is done</b><br/>research-brief, requirement<br/>Started only by you: adr, module-plan, handoff"]
    LATER["<b>Added later, only when needed</b><br/>verify-tracking skill, format-and-test hook<br/>Language plugin, MCP server, shared plugin<br/>claude-mem, as an isolated trial"]
    CLAUDE["<b>CLAUDE CODE SESSION</b><br/>VS Code, starts in plan mode<br/>Built in: Explore, Plan mode, /verify, /security-review"]
    GUARD["<b>Local safety</b><br/>Permissions: every tool call<br/>Sandbox: shell commands, Ubuntu only<br/>protect-records hook: file edits"]
    REPO["<b>Git repository: source of truth</b><br/>docs/: research, requirements, ADRs, interfaces, risk, STATUS<br/>modules/ and tests: after the first stack ADR<br/>spikes/: disposable experiments<br/>data/: manifests only, recordings stored elsewhere"]
    CHECK["<b>Independent checks: findings only</b><br/>decision-challenger: ADRs and plans<br/>conformance-reviewer: changes against requirements<br/>/code-review, built in: bugs"]
    GATE["<b>GitHub: final gate</b><br/>CI: traceability, protected records, tests,<br/>replay metrics, build ID and checksum<br/>Branch protection"]
    DECIDE(["<b>YOU DECIDE</b><br/>approve the ADR, approve the plan, merge the PR"])

    YOU -->|"task"| CLAUDE
    LOAD -->|"context"| CLAUDE
    SKILLS -->|"procedure, when used"| CLAUDE
    LATER -.-> CLAUDE
    CLAUDE -->|"every action"| GUARD
    GUARD -->|"allowed changes only"| REPO
    REPO -.->|"read when needed"| CLAUDE
    REPO -->|"drafts and changes"| CHECK
    REPO -->|"pull request"| GATE
    CHECK -->|"findings"| DECIDE
    GATE -->|"results"| DECIDE
    DECIDE -.->|"changes or next task"| YOU

    classDef human fill:#f6c453,stroke:#8a5a00,color:#1f1300,stroke-width:2px
    classDef claude fill:#5b7fd6,stroke:#27448c,color:#ffffff,stroke-width:2px
    classDef input fill:#eef2fb,stroke:#5b7fd6,color:#1b2430
    classDef review fill:#f3ecfa,stroke:#8357b0,color:#1b2430
    classDef guard fill:#fdecea,stroke:#c0392b,color:#1b2430
    classDef record fill:#e9f6ec,stroke:#2e8b57,color:#1b2430
    classDef later fill:#f4f5f7,stroke:#7a8699,color:#1b2430,stroke-dasharray:5 4
    class YOU,DECIDE human
    class CLAUDE claude
    class LOAD,SKILLS input
    class CHECK review
    class GUARD,GATE guard
    class REPO record
    class LATER later
```

## Components

| Component | What it does | Who starts it | Scope | Increment |
|---|---|---|---|---|
| `CLAUDE.md` | Rules every session needs, under 200 lines | Loads automatically | Project | 1 |
| `docs/STATUS.md` | Current state and next steps, under 60 lines | Loads automatically | Project | 1 |
| `.claude/settings.json` | Permissions and sandbox | Applies automatically | Project | 2 |
| `research-brief` skill | Writes a research note with labeled, sourced findings | User or Claude | Reusable | 3 |
| `requirement` skill | Interviews the user and drafts a requirement | User or Claude | Reusable | 3 |
| `adr` skill | Drafts options, trade-offs and reversibility. The ADR stays Proposed until the user accepts it | User only | Reusable | 4 |
| `decision-challenger` agent | Read-only attack on an ADR or plan. Backs each point with evidence. May search the web, with general terms only | `adr`, `module-plan` or the user | Reusable | 4 |
| `protect-records` hook | Checks Claude's edits to records against their state. Denies changes to accepted and withdrawn records. Asks before changing baselined, agreed or approved records, before moving a record into those states, and before shell commands that name a records folder. Details below | Runs on every edit and shell command | Project | 5 |
| `module-plan` skill | Scopes a module's responsibility, interface, tests and requirement links | User only | Reusable | 6 |
| `handoff` skill | Updates STATUS.md on the branch before the pull request | User only | Reusable | 6 |
| `conformance-reviewer` agent | Read-only check of changes against requirements, interfaces and the module plan | User or Claude | Project | 6 |
| CI checks | Traceability, protected records, tests, replay metrics, build ID and checksum | Every pull request | Project | 7 |

- Built-in features are used instead of copies: Explore, Plan mode, `/code-review`, `/security-review`, `/verify`, `/debug` and `/doctor`.
- The reviewers have no persistent memory, because that feature would give them write access.
- No MCP servers for now. `gh` covers GitHub.

Added later, when the trigger occurs:

| Component | Trigger |
|---|---|
| `verify-tracking` skill | The replay harness exists |
| Format-and-test hook, language plugin | The stack ADR is accepted |
| MCP server | A requirements tool with an approved server is adopted |
| Shared plugin | A second repository needs the same setup |
| claude-mem, as an isolated trial | Built-in memory and git files fall short about three times |
| Ground-truth and threshold paths in `protect-records` | RN-002 or the replay harness decides where those files live |

## How a piece of work moves through it

```mermaid
%%{init: {"flowchart": {"wrappingWidth": 420, "nodeSpacing": 40, "rankSpacing": 40}}}%%
flowchart TB
    START["<b>Start session</b><br/>CLAUDE.md, STATUS.md and memory load"] --> RB["<b>research-brief</b><br/>evidence note: verified, assumed, recommended"]
    RB -.->|"try something"| SP["<b>Spike</b><br/>throwaway code in spikes/"]
    SP -.->|"result"| RB
    RB --> RQ["<b>requirement</b><br/>ID, rationale, verification method"]
    RQ --> REV{"Hard to<br/>reverse?"}
    REV -->|"Yes"| ADR["<b>adr</b>: options and trade-offs<br/>decision-challenger attacks it"]
    REV -->|"No"| NOTE["Short note"]
    ADR --> A1{"YOU approve<br/>the ADR?"}
    A1 -->|"No"| ADR
    A1 -->|"Yes"| MP["<b>module-plan</b>: scope, interface, tests<br/>decision-challenger attacks it"]
    NOTE --> MP
    MP --> A2{"YOU approve<br/>the plan?"}
    A2 -->|"No"| MP
    A2 -->|"Yes"| IMP["<b>Implement</b><br/>small steps, with tests"]
    IMP --> T{"Tests and replay<br/>metrics pass?"}
    T -->|"No"| IMP
    T -->|"Yes"| REVW["<b>Review</b><br/>/code-review: bugs<br/>conformance-reviewer: requirements"]
    REVW -->|"Problems found"| IMP
    REVW -->|"Clean"| HO["<b>handoff</b><br/>updates STATUS.md on the branch"]
    HO --> PR["Open pull request with gh"]
    PR --> CI{"CI passes?"}
    CI -->|"No"| IMP
    CI -->|"Yes"| A3{"YOU merge?"}
    A3 -->|"No"| IMP
    A3 -->|"Yes"| DONE["<b>Merged, then /clear</b><br/>next session starts from STATUS.md"]

    classDef human fill:#f6c453,stroke:#8a5a00,color:#1f1300,stroke-width:2px
    classDef auto fill:#fdecea,stroke:#c0392b,color:#1b2430
    classDef review fill:#f3ecfa,stroke:#8357b0,color:#1b2430
    classDef step fill:#eef2fb,stroke:#5b7fd6,color:#1b2430
    classDef done fill:#e9f6ec,stroke:#2e8b57,color:#1b2430
    class A1,A2,A3 human
    class T,CI auto
    class REVW review
    class START,RB,SP,RQ,REV,NOTE,ADR,MP,IMP,HO,PR step
    class DONE done
```

Claude proposes the answer to "Hard to reverse?". The user can overrule it.

## How tracking is checked

```mermaid
flowchart LR
    KIT["Camera and pen kit<br/>fixed for now"] --> IFC["Sensor-input interface"]
    REC["Recorded data<br/>with ground truth"] --> RH["Replay harness"]
    SIM["Simulated data<br/>later"] -.-> RH
    RH --> IFC
    IFC --> TR["Tracker<br/>replaceable algorithm"]
    TR --> OUT["Tip position"]
    OUT -->|"replay run"| CMP["Compare with ground truth"]
    CMP --> MET["Error and latency report"]
    MET --> LOCAL["Claude checks its own work"]
    MET --> CI["CI passes or fails"]
    OUT -->|"live run"| HW["Hardware tests<br/>with the V&V team"]

    classDef hw fill:#f6c453,stroke:#8a5a00,color:#1f1300
    classDef data fill:#e9f6ec,stroke:#2e8b57,color:#1b2430
    classDef core fill:#eef2fb,stroke:#5b7fd6,color:#1b2430
    classDef result fill:#fdecea,stroke:#c0392b,color:#1b2430
    class KIT,HW hw
    class REC,SIM,RH data
    class IFC,TR,OUT core
    class CMP,MET,LOCAL,CI result
```

## How records connect

```mermaid
%%{init: {"flowchart": {"wrappingWidth": 320, "nodeSpacing": 35, "rankSpacing": 50}}}%%
flowchart LR
    RN["<b>RN-001</b><br/>research note"] --> REQ["<b>REQ-001</b><br/>requirement"]
    HAZ["<b>HAZ-001</b><br/>hazard note"] --> REQ
    REQ --> ADR["<b>ADR-0001</b><br/>decision"]
    ADR --> IF["<b>IF-001</b><br/>interface"]
    IF --> MP["<b>MP-001</b><br/>module plan"]
    REQ --> MP
    MP --> CODE["Code<br/>pull request"]
    REQ --> TEST["Tests and replay runs<br/>tagged with REQ-001"]
    THR["Thresholds<br/>set by you"] --> TEST
    CODE --> BUILD["Build<br/>commit ID and checksum"]
    BUILD --> TEST
    TEST --> REP["Trace report<br/>from CI"]
    REP --> VV["V&V engineers<br/>verify and sign"]
    TEST -.->|"failure becomes a new recording"| REC["Recordings"]
    REC -.-> TEST

    classDef human fill:#f6c453,stroke:#8a5a00,color:#1f1300,stroke-width:2px
    classDef auto fill:#fdecea,stroke:#c0392b,color:#1b2430
    classDef step fill:#eef2fb,stroke:#5b7fd6,color:#1b2430
    classDef record fill:#e9f6ec,stroke:#2e8b57,color:#1b2430
    class THR,VV human
    class TEST,REP auto
    class CODE,BUILD step
    class RN,HAZ,REQ,ADR,IF,MP,REC record
```

## Permissions

`.claude/settings.json` applies on every machine.

- **Denied:** reading secrets, force-pushing, and bypass mode.
- **Always asks first:** commits, pushes, merges, package installs, and shells started inside another shell.
- **Starts in Plan mode** in the terminal. VS Code needs the setting below.

Every shell rule exists twice, for Bash and for PowerShell, because some Windows sessions offer only PowerShell. Keep both when adding a rule.

Permissions are not a hard boundary. Known gaps, confirmed by test on Windows with Claude Code 2.1.309:

- A program can read a denied file, for example a Node or Python script.
- A script file can run a command that would otherwise ask, such as `git commit`.

On Ubuntu, the sandbox should cover the first gap for shell commands. This is not tested yet. CI, branch protection and review are the final gate.

## protect-records hook

`.claude/hooks/protect-records.mjs` runs before every Edit, Write, Bash and PowerShell call, including calls made by subagents. For a record file in `docs/research/`, `docs/requirements/`, `docs/adr/`, `docs/interfaces/` or `docs/plans/`, it reads the record's current State and works out the State after the edit.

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
- Not covered: scripts that write files, and shell commands that reach a record without naming its folder. CI is the final gate.
- If the hook breaks, every edit and shell command is blocked. Run the tests to find the fault. To get unstuck, remove the `hooks` block from `.claude/settings.json` by hand.
- Tests: `node --test .claude/hooks/protect-records.test.mjs`. Run them after any change to the hook.

## Tools the environment depends on

| Tool | Version | License | Purpose |
|---|---|---|---|
| Node.js | 18 or later. v24.22.1 on the Windows laptop | MIT permission text, from the Node.js `LICENSE` file, read 2026-11-23 | Runs the `protect-records` hook and its tests. Not part of the product |
| Claude Code | 2.1.295 or later. 2.1.309 on the Windows laptop | Anthropic's terms | Older versions ignore `onFailure`, so a failing hook would let edits through |

## Set up each machine

These steps cannot be shared through git.

All machines:

1. Set your own git name and email, then check with `git var GIT_AUTHOR_IDENT`.
2. In VS Code user settings, set `"claudeCode.initialPermissionMode": "plan"`. The extension does not read the project setting.
3. Open a new session and run `/permissions` to see the rules.
4. Check `node --version` (18 or later) and `claude --version` (2.1.295 or later). Without Node, every edit is blocked.
5. Run `node --test .claude/hooks/protect-records.test.mjs`. All tests should pass.

Ubuntu only:

1. Install the sandbox packages: `sudo apt-get install bubblewrap socat`. Install Node.js 18 or later too, and check its version, because some releases ship an older `nodejs` package.
2. In `~/.claude/settings.json`, set `"sandbox": { "failIfUnavailable": true }`, so Claude Code refuses to start without the sandbox. Never put this in the shared file, because it would stop Claude Code from starting on Windows.
3. Run `/sandbox` to check that it is active.
4. Ask Claude to run `touch ~/sandbox-probe`. It should fail with a read-only error.
5. Check whether the camera is visible to a sandboxed command. Record the result in `docs/STATUS.md`.

On Windows, Claude Code warns at startup that the sandbox is off. This is expected.

## Reference design, not adopted

Kept for future reference (2026-11-23). The user compared this design with ours and chose to keep ours. Redrawn from a picture, so its gate definitions are not known.

```mermaid
%%{init: {"flowchart": {"wrappingWidth": 460, "nodeSpacing": 50, "rankSpacing": 55}}}%%
flowchart TB
    U["<b>You and reviewers</b><br/>Steer the work; decide at gates G1 to G5"]
    subgraph B["Enforcement boundary"]
        G["Permissions, sandbox, hooks"]
        MS["<b>Main session (VS Code)</b><br/>Loads CLAUDE.md, conduct rules, top of STATUS.md;<br/>drafts and implements"]
        SK["<b>Skills</b><br/>How each activity is done:<br/>research, requirements, ADR, SOUP, hazards, status"]
        SA["<b>Subagents</b><br/>researcher, challenger, verifier (Phase 1);<br/>own context, summary back"]
    end
    PR["<b>Pull request on GitHub</b><br/>CI checks and your review"]
    D["<b>docs/: source of truth</b><br/>requirements, ADRs, architecture,<br/>hazards, SOUP, STATUS"]

    U -->|"asks, steers"| MS
    MS --> SK
    MS <--> SA
    MS -->|"drafts on a branch"| PR
    PR -->|"merged when approved"| D
    U -->|"approves at gates"| PR
    D -.->|"reads on demand"| SK

    classDef node fill:#f4f5f7,stroke:#7a8699,color:#1b2430
    classDef truth fill:#eef2fb,stroke:#5b7fd6,color:#1b2430,stroke-width:2px
    class U,G,MS,SK,SA,PR node
    class D truth
    style B fill:#ffffff,stroke:#7a8699,color:#1b2430,stroke-dasharray:5 4
```

| Topic | Reference design | Our design |
|---|---|---|
| Meaning of approved | Work reaches `docs/` only after approval | Drafts may be in `docs/`; the record state says what is approved |
| Gates | Numbered G1 to G5 | Named approval points, not numbered |
| Third-party software | SOUP skill and register | Rule in CLAUDE.md, with no register yet |
| Subagents | Researcher, challenger, verifier | `decision-challenger`, `conformance-reviewer`, built-in Explore |
| Conduct rules | Separate from CLAUDE.md | Inside CLAUDE.md |
| STATUS.md | Top part loads | Whole file loads, 60-line limit |
| Tracking quality | Not shown | Replay harness, protected thresholds, held-out recordings, spikes |

Worth reconsidering later:

- **Merge means approved:** when a second person reviews pull requests.
- **SOUP register:** when the first third-party dependency is added.
- **Numbered gates:** when QA or V&V join the reviews.
