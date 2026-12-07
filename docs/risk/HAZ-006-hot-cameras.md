# HAZ-006: Hot cameras: burns, camera damage and a stop during the demo

| Field | Value |
|---|---|
| State | Open |
| Date | 2026-12-04 |
| Related | log 2026-12-04 (camera B stops; camera temperature), D-32 |

## Hazard

Both daA3840-45uc cameras are bare boards on plastic mounts. At full resolution and 45 fps, each camera's own temperature reading (FpgaCore) rose to 88–100 °C within 3–6 minutes and was still rising when the runs ended (**Verified**: `D:\m2_tests\solo_camB.txt`, `view6_*`, `view7_*`, `view8_10min_*`). Basler's limit for the bare board is 0–75 °C at the hottest point on the board; FpgaCore is read inside the camera, so it cannot be compared with that directly, and Basler gives no limit for it (docs.baslerweb.com, read through a summary). Basler warns that overheating "may cause burns or lead to a camera shutdown". With a desk fan across both cameras, both ran 10 minutes and ended at 94 °C (`view10_fan_*`).

## Who could be harmed, and how

- **People handling the cameras** in tests and at the demo: burns from touching a board during or just after a run (**Assumption**: the board surface temperature was not measured).
- **The demo:** a camera that overheats stops tracking in front of the panel. On 4 December both cameras stopped after 4–5 minutes of a 10-minute run, each reading 97.6 °C after the stop; heat is the most likely cause: with a fan, both ran the full 10 minutes (log).
- **The cameras:** damage from running hot for long periods (**Assumption**, from Basler's warning).
- **Later navigation device:** a camera that overheats stops tracking during a procedure, or staff touch a hot surface.

## Causes

- Bare boards with no housing or heat sink; plastic mounts and plastic washers conduct almost no heat (user, 2026-12-04).
- Basler's advice is not followed yet: heat out through the four corner mounting holes into a substantial metal part, a heat-conducting mat, airflow.
- The demo runs the cameras longer than the 3-minute tests (**Assumption**: demo length not set).

## Control ideas

These are ideas, not decisions.

- Do not touch a camera board while it runs or just after; handle the cameras by their mounts.
- Unplug the cameras when not in use: they heat up while idle (camera A read 65.6 °C before a run).
- Read the temperature line in every report and log it with the run.
- The demo camera mount (D-51) gives each camera metal contact at its corner holes, with a heat-conducting mat, and nothing touching the board's parts (user asks the mechanical team, D-32).
- A desk fan at the side kept both cameras running for 10 minutes, ending at 94 °C (**Verified**, one run); use it for test runs over 3 minutes until the demo mount is fitted, and consider one at the demo.
- Ask Basler support for the FpgaCore limit of the daA3840-45uc (user).

## Next review

When the demo camera mount is fitted.
