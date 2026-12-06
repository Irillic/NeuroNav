# Status

Updated 2026-12-06. A snapshot of now, rewritten at the end of every session with `/wrap-up`. History is in `docs/log.md`, the plan in `docs/roadmap.md`, decisions in `docs/decisions.md`.

**Milestone:** M2, own capture code, recording and replay, marker found in stills. 1 of 6 milestones done (M1, tag `m1-done`). Work is on `milestone/m2-capture-recording`, not pushed yet.

**Final demo:** before 10 January 2027, for an R&D panel (D-35).

## Now

- **Learning:** Digital images, camera hardware and Basler ecosystem (roadmap M2, Learn 2–4)
- **Researching:** nothing open; a short note on the source of the "under 2 mm" figure is planned before M6 (D-36). `docs/research/RN-006-latency-kit-and-camera-io-parts.md` is untracked in the working tree, not from the last session
- **Building:** `app/capture/` lists, grabs, shows, records and replays both cameras (roadmap M2 Build: Programs 1–3, Recording, Replay done). Next build item: marker detection on still images
  - The cameras run hot: on plastic mounts both stopped after 4–5 minutes once warm; with a desk fan both ran 10 minutes (log 2026-12-04, HAZ-006). Use the fan for runs over 3 minutes; start two `capture` processes about 5 s apart (Known pitfalls)

## Next session

1. Camera A's lens and the work station back to the D-28 set-up (F1.6, focus about 650 mm); then propose the build step "Marker detection on still images" (M2-PC-8)
2. When the SSD arrives: its 125 GiB write test, then the 3-minute two-camera saving run (M2-PC-4), with the fan
3. Draft "Measures defined" for the user to approve (roadmap M2 Build; D-36)

## Blockers

- Demo hardware from the mechanical team before M3, about 7 December: the main schedule risk (D-32). The user also asks them for a metal camera mount for cooling (HAZ-006)
- The SSD for the saving run (M2-PC-4, D-42)
- With the user: ask Basler support for the daA3840-45uc FpgaCore temperature limit; send the lead's two questions and the mechanical team's brief (roadmap, open questions; D-32); order the D-39 items; decide whether to delete the replay copies on drive D (about 63 GiB)
- From the lead: what to cut if time runs short (before M4); approval of the proposed targets (about 21 December, D-36)

## Recently done

- 2026-12-04: camera stops traced to heat, fan test passed; camera temperature in the capture report (`7514271`); HAZ-006 opened, HAZ-001 note on 2 s window freezes (log)
- 2026-12-04: Replay done, M2-PC-7 met: replayed files identical (SHA-256) at both paces (D-49)
- 2026-12-04: Recording done: one raw file per camera (D-48); both cameras 3,600 of 3,600 frames saved on drive D
- 2026-12-03: Program 3, live view on its own thread (D-46); both cameras 8,200 of 8,200 frames shown (M2-PC-6, D-47)
- 2026-12-03: Program 2 and the D-43 live test: 0 of 8,200 frames lost per camera (M2-PC-3, D-45); chunks not needed (D-44)
