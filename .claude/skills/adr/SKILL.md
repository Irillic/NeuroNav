---
name: adr
description: Drafts an architecture decision record (ADR) in docs/adr/ with options, trade-offs, reversibility and an independent challenge. Also records the user's acceptance of an ADR, or a new ADR that supersedes one. Started only by the user.
argument-hint: "[decision to make, or accept/supersede ADR-NNNN]"
disable-model-invocation: true
---

# ADR

Input: $ARGUMENTS

An ADR records a decision that is hard to reverse, so that someone can later see what was chosen, what else was possible and why. The user decides. This skill prepares the decision and tests it. It does not make it.

## 1. Frame the decision

- State the decision in one sentence, and what forces it now. If either is unclear, ask.
- Read the records it rests on: research notes, requirements, hazards, interfaces and accepted ADRs. Check `docs/adr/` for one that already covers it.
- If evidence is missing, say so and propose `/research-brief` first. If a requirement is missing, ask. Do not fill the gap.
- Ask at most three short questions at a time, then wait.

## 2. Get the criteria from the user

- The user chooses the criteria and their order of importance. You may suggest candidates, as questions. Write `TBD` for any the user has not confirmed.
- If options will be measured, write the criteria and thresholds into the ADR before any results exist. Thresholds come from the user. Never set or loosen one.

## 3. Describe the options

- Include at least two real options. Include deferring the decision when that is honest.
- For each option give how it meets each criterion, the evidence with record IDs and labels, the cost, the risks and possible hazards.
- **Reversibility:** what undoing it would take, what it locks in (formats, interfaces, suppliers, data), and which event should reopen it.
- **Third-party software:** name, version, license and purpose of each new dependency.
- Do not present an Assumption as a fact. If the evidence supports no option, say so instead of recommending one.

## 4. Write the draft

- Copy the structure of [template.md](template.md) into `docs/adr/ADR-NNNN-short-title.md`.
- Use the next number that is neither in `docs/adr/` nor reserved in `docs/STATUS.md` or `docs/workflow.md`. Use a reserved number only for the topic it is reserved for.
- Set the state to Proposed.
- In Plan mode, present the decision, options, criteria and evidence gaps first. Write the file once the user approves.

## 5. Challenge it

- Ask the `decision-challenger` subagent to challenge the file. Give it only the path, so its view stays independent of this conversation. Wait for its report before continuing.
- Copy each objection into the Challenge section with your response: changed the draft, disagree because ..., or for the user. Re-check before disagreeing. Do not drop or soften an objection.
- Challenge again only if the draft changed substantially, at most twice in all.

## 6. Report back

Give the decision, the options, your recommendation if any, the objections still open and the evidence gaps. Say that `/adr accept ADR-NNNN` accepts it. Then stop. Do not commit.

## Accepting and superseding

- Set the state to Accepted only when the user names the ADR ID and says to accept it. Record the option the user chose, which may differ from the recommendation, the reason, the date and who decided.
- When accepting, change only the State, Date, Decided by and Decision. The user is accepting the text they read. If anything else needs changing, say what and stop.
- Change the State line first. If that change is refused, change nothing else and tell the user.
- If an objection is still open for the user, list it and ask once whether to accept anyway.
- Never edit an accepted ADR. To change a decision, write a new ADR whose Supersedes field names the old one. When the user accepts the new ADR, change only the State line of the old one to "Superseded by ADR-NNNN".
