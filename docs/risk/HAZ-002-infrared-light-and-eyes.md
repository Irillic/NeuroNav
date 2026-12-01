# HAZ-002: Infrared light and the eyes during tests

| Field | Value |
|---|---|
| State | Open |
| Date | 2026-11-24 |
| For the demo | Does not apply (D-37, 2026-12-01): the demo uses no infrared light; 850 nm tests are dropped. Open for the product, if it uses infrared |
| Related | RN-004 (proposed spike), RN-003 (F10, F11) |

## Hazard

The camera spike will use 850 nm LEDs or lighting. Near-infrared light is invisible, so it does not make people blink or look away as bright visible light does (**Assumption**). A strong source close to the eyes could exceed safe exposure without anyone noticing.

## Who could be harmed

- People running or watching the tests
- Later, staff and patients near the device, if it uses infrared

## Control ideas

These are ideas, not decisions.

- Before first use, check each source's datasheet output against the photobiological lamp-safety standard. IEC 62471 is the likely one (**Assumption**: that it applies was not checked).
- Use the lowest power that gives enough signal. Pulse the light only during exposures.
- Aim the light at the work area, not at faces. Do not look into it.

## Next review

Before the infrared part of the camera spike.
