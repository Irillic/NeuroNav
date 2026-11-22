---
name: research-brief
description: Investigates a technical question and writes a research note (RN) in docs/research/ with sourced, labeled findings. Use whenever the user wants to research, investigate, compare, evaluate or understand a technology, library, method, standard, sensor or approach before deciding, even if they do not ask for a "research note". Not for quick factual questions that need no record, and not for making the decision itself, which belongs in an ADR.
argument-hint: "[question]"
---

# Research brief

Question: $ARGUMENTS

A research note lets someone check the evidence later without repeating the work. Its value is that a reader can tell what was confirmed from what was assumed.

## 1. Frame the question

- State the question in one sentence, and the decision it supports. If either is unclear, ask before searching.
- Look in `docs/research/` for a note that already covers it. Extend a Draft note. If the note is Accepted, write a new one that links to it.

## 2. Gather evidence

- Prefer primary sources: standards, official documentation, datasheets, papers, source code and measurements. Blogs and vendor claims are leads to follow, not evidence.
- Open the source. A search result, or a tool's summary of a page, is not the source. If a page came back cut off or partly summarized, read the rest before relying on it.
- Search with general terms. Queries leave this machine, so keep project details out of them.
- Look for evidence against the leading option as well as for it.
- For every number, record the unit and the conditions it was measured under. Accuracy without conditions cannot be compared.

## 3. Label every finding

| Label | Use it when |
|---|---|
| **Verified** | The exact passage, or the command output, was returned in this session, directly or by a fetch tool. Quote it briefly so a reader can check |
| **Assumption** | You believe it but did not confirm it. This includes anything paraphrased, or seen only in a search result or summary |
| **Recommendation** | It is your judgment. Name the findings it rests on |

Do not add other labels. If you could not open a source, or a standard is behind a paywall, say so in the Sources table.

## 4. Write the note

- Copy the structure of [template.md](template.md) into `docs/research/RN-NNN-short-title.md`.
- Use the next number that is neither in `docs/research/` nor reserved in `docs/STATUS.md` or `docs/workflow.md`. Use a reserved number only for the topic it is reserved for.
- Leave the state as Draft. Only the user accepts a note.
- Keep it to about two pages. Remove template sections that do not apply.
- In Plan mode, present the findings first and write the file once the user approves.

## 5. If reading is not enough

Propose a spike: what to try, what to measure and when to stop. Start it only if the user agrees.

## 6. Report back

Give the answer, the weakest finding, what is still unknown and the proposed next step. A recommendation is input to a decision, so do not act on it or write the ADR unless asked. Do not commit.
