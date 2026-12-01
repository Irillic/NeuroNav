# RN-004: Arducam B0576 or Basler daA3840-45uc for pen-tip tracking

| Field | Value |
|---|---|
| State | Draft |
| For the demo | Not continued (D-37, 2026-12-01): D-18 chose the Baslers. This note stays as background for the product |
| Date | 2026-11-24 |
| Question | Which camera body and optical set-up suits the proof of concept better, and what must be measured to decide? |
| Decision it supports | The camera for the proof of concept. It joins the combined decision on lens, filter and markers planned after the camera spike |
| Inputs from the user | Given on 2026-11-24 and listed below. Earlier inputs are in RN-001 |
| Related | RN-001 (Arducam B0576), RN-003 (markers), RN-002 (ground truth, not started), HAZ-001, HAZ-002 |

## Answer in brief

Neither camera can be ruled out from documents alone.

The Basler removes two limits that no lens change fixes on the Arducam:
- At full resolution, the Arducam delivers only compressed video.
- The Arducam's datasheet lists no trigger, so its exposures cannot be synchronised.

The Basler also stamps each frame with a 1 ns camera clock. These matter because the proof of concept gives live feedback, and other subsystems will use the tip position later.

The Arducam keeps real advantages:
- pixels with about twice the area
- a deeper sharp range at the same aperture
- about a quarter of the data per frame
- a standard Linux driver with no vendor licence

Whether the Basler's advantages are needed depends on the accuracy and latency targets, which the lead has been asked for. Both cameras and an M12 12 mm lens that fits both are in hand. **Recommendation:** decide by measuring both through the same lens, with the comparison rules fixed before measuring.

## Inputs from the user (2026-11-24)

| Topic | Input |
|---|---|
| Camera choice | Open. Decided by comparing the B0576 and the daA3840-45uc |
| Basler in hand | daA3840-45uc with a lens holder of unknown make, no filter. Order number not yet read |
| No-Mount version required? | To be asked of the lead |
| Colour | Fixed for now. Mono may come later |
| Lenses in hand | Arducam stock 3.9 mm lens; one "12mm 1/2" IR Mega Lens", M12, F-number unknown |
| Accuracy target; latency target | To be asked of the lead |
| Pen speed | Not known |
| Use | Live feedback. The consumers are undecided; other subsystems will use it later |
| Lighting | Indoor room light. Whether we may add our own light is not known |
| Infrared | Test visible and 850 nm in the spike |
| Electronics in the pen | Not known |
| Computer | Ubuntu PC later |
| Mounting | Lab stand or tripod |
| Purchasing | Possible but slow |

## Findings

| # | Finding | Label | Source |
|---|---|---|---|
| F1 | Versions: "S-mount, CS-mount, without mount (bare board)". Size "Bare board model: 8 x 28.3 x 27 mm", weight "<5 g". "S-mount and CS-mount models: 20 x 29 x 29 mm", "<15 g" | Verified | S1 |
| F2 | Sensor "Sony IMX334LQR-C", "Rolling shutter", format "1/1.8"", "Effective Sensor Diagonal 8.86 mm", pixel "2.0 x 2.0 µm", "3840 x 2160 (default resolution)" | Verified | S1 |
| F3 | Frame rate "18.7 fps (default settings)" and "44.9 fps (default settings, disabled Device Link Throughput Limit)" | Verified | S1 |
| F4 | "Corrupt or dropped frames may occur if the DeviceLinkThroughputLimit parameter is too high." "On rolling shutter cameras, image distortion (increased rolling shutter effect) may occur if the DeviceLinkThroughputLimit parameter is too low." | Verified | S1 |
| F5 | Pixel formats for daA3840-45uc: "Mono 8", "Mono 12", "Mono 12p", "Bayer RG 8", "Bayer RG 12", "Bayer RG 12p", "RGB 8", "BGR 8", "YCbCr422_8". Footnotes on the Bayer formats not read | Verified | S4 |
| F6 | Exposure time table, minimum and maximum in µs: "26" and "999999". Two footnotes not read | Verified | S4 |
| F7 | Synchronisation "Via hardware trigger", "Via software trigger", "Via free run". "4 general purpose I/O (GPIO) lines" that "can be configured to operate as inputs or outputs" | Verified | S1 |
| F8 | Timestamp clock "1 GHz (= 1 000 000 000 ticks per second, 1 tick = 1 ns)". The point in the exposure the stamp marks is not stated | Verified | S4 |
| F9 | "Basler dart S-mount color cameras are not equipped with an IR cut filter." "For the bare board variant, Basler recommends installing an IR cut filter or a lens with an integrated IR cut filter." Filter should pass "400–≈700 nm" and cut "≈700–1100 nm". An integrated filter is listed for "CS-Mount Variants Only" | Verified | S1 |
| F10 | "standard Micro-B USB 3.0 connector". Power "≈1.9 W (typical) @ 5 VDC" | Verified | S1 |
| F11 | Operating temperature "0–75 °C", measured "at the hottest point on the board" (bare board), and "0–50 °C", measured "at the camera front" | Verified | S1 |
| F12 | Conformity includes "GenICam 2.x" and "USB3 Vision". pylon "26.10" runs on "Ubuntu 20.04 or newer (64 bit)" on x86 and ARM | Verified | S1, S6 |
| F13 | pylon licence: the acquisition version "solely allows CUSTOMER to operate Basler hardware products" and "does not require a License File". A runtime version "has to be purchased". The software "includes some Open Source software" | Verified | S7 |
| F14 | A mono twin exists: "daA3840-45um (S-Mount)", order number "108271". The colour S-mount version is "108274" | Verified | S2, S3 |
| F15 | Sony IMX334 sensor: "Maximum frame rate in All-pixel scan mode 3840(H) × 2160(V) A/D 12-bit: 60 frame/s". Also "Window cropping mode", and 2/2 binning to "1920 (H) × 1080 (V)" at "120" frame/s | Verified | S5 |
| F16 | Colour IMX334: "Recommended exit pupil distance: –30 mm to –∞". STARVIS "realizes high picture quality in the visible-light and near infrared light regions". No near-infrared figures are given | Verified | S5 |
| F17 | Arducam B0576: 1920 × 1080 pixels of 2.9 µm, rolling shutter, MJPG/H.264 at 30 fps, 650 nm infrared filter in the M12 lens, controls for gain and exposure only | Verified | RN-001 F1–F7 |
| F18 | The B0576 product page lists no trigger input. Arducam documents external triggering for other USB models (OV9782, OV2311), not this one | Assumption (search summary) | S9 |

## Derived figures

Computed in this session with a script, at 600 mm, from F2, F17 and an ideal thin lens at the image centre. Each figure is an **Assumption** until measured.

| # | Figure | Arducam | Basler |
|---|---|---|---|
| D1 | Sensor size; diagonal | 5.57 × 3.13 mm; 6.39 mm | 7.68 × 4.32 mm; 8.81 mm |
| D2 | Pixel area; lens sharpness needed (Nyquist) | 1 (reference); 172 lp/mm | 0.48 of the Arducam's; 250 lp/mm |
| D3 | With the 12 mm lens: pixel on the pen; pixels across 5 cm; field | 0.145 mm; 345; 278 × 157 mm | 0.10 mm; 500; 384 × 216 mm |
| D4 | Image area outside a nominal 1/2" (8.0 mm) image circle | 0% | 2.6%, corners only |
| D5 | Data rate at full resolution | 995 Mbit/s uncompressed at 30 fps, over USB 2.0's 480 Mbit/s, so only compressed (RN-001 D6) | 2.99 Gbit/s at 8 bit and 45 fps; 4.48 Gbit/s at 12-bit packed. USB 3.0 carries at most 4 Gbit/s after encoding, so 45 fps is an 8-bit figure. One 8-bit frame takes about 22 ms to transfer |
| D6 | Diffraction spot at f/2.8, 550 nm / 850 nm | 1.3 / 2.0 pixels | 1.9 / 2.9 pixels |
| D7 | Sharp range at 600 mm, 12 mm lens, blur ≤ 2 pixels, at f/2 / f/2.8 / f/4 (F-number unknown) | 58 / 82 / 117 mm | 40 / 56 / 80 mm |
| D8 | Motion blur at 50 mm/s and 5 ms exposure. The blur in mm is the same for both: 0.25 mm | 1.7 pixels | 2.5 pixels |
| D9 | Marker centre at 0.1 pixel, then tip error with leverage 3 (RN-003 F5) | 0.014 mm, then ~0.04 mm | 0.010 mm, then ~0.03 mm |
| D10 | Lag in live use = speed × latency. At 50 mm/s: 33 ms → 1.6 mm, 100 ms → 5 mm | Same for both | Same for both |
| D11 | Rolling-shutter skew over a marker group 300 rows tall, read out in 1/60 s, at 50 mm/s | Not computed: readout time unknown | About 0.12 mm |

## Options compared

The criteria are the user's evaluation framework (dimensions A–G). The weights are not set.

| Criterion | A: Arducam B0576 | B: Basler daA3840-45uc |
|---|---|---|
| A. Sensor and output | 2.07 MP, 2.9 µm, rolling. Full resolution only as MJPG/H.264 at 30 fps (F17) | 8.3 MP, 2.0 µm, rolling. Uncompressed 8 or 12 bit (F5); 18.7 fps by default, 44.9 fps with the bandwidth limit off (F3) |
| B. Lens | M12; the filter is in the lens. Needs a 6.4 mm image circle and 172 lp/mm (D1, D2) | Holder in hand. Needs an 8.8 mm image circle and 250 lp/mm. The 12 mm lens leaves 2.6% of the corners outside its nominal circle (D4) |
| C. Filter | 650 nm infrared-cut, fixed to the stock lens. Visible only unless the lens is swapped | None in hand (F9). Free choice: infrared-cut for visible markers, 850 nm bandpass for infrared |
| D. Image quality and tracking | Compression artefacts of unknown size; larger pixels, more light each; deeper sharp range (D7) | No compression; finer sampling (D3, D9); half the light per pixel at the same aperture (D2); throttling increases rolling-shutter skew (F4) |
| Live feedback and timing | Host timestamps (RN-001 F9). No trigger, so no strobed lighting (F18) | Trigger and 4 GPIO (F7); 1 ns camera timestamps (F8). Strobed light can freeze motion. Each frame carries 4× the pixels |
| E. Software | Kernel UVC driver, no vendor code | pylon, Basler's licence (F13), or another USB3 Vision driver (F12). Either is a third-party dependency to record |
| F. Mechanical | Housed module | Board level (F1); exposed electronics; Micro-B connector (F10); board up to 75 °C at its hottest point (F11). Fine on a lab stand |
| G. Cost and procurement | In hand | In hand. Prices and lead times not found: the shop and the distributor blocked automated access |

## Conflicts between sources

- **Size.** The user's brief says 27 × 27 × 7.2 mm. Basler's current docs say 8 × 28.3 × 27 mm for the bare board (F1). A 2021 Basler page gives "19.9 mm x 29.3 mm x 29 mm" for the S-mount version (S2). The CAD drawing linked from S1 would settle it.
- **I/O.** The 2021 page lists "Digital Input 1", "Digital Output 2", "General Purpose I/O 2" (S2). The current docs list four configurable lines (F7). The current docs are newer.
- **Frame rate.** The 2021 page says "45 fps" (S2). The current docs make that conditional on turning the bandwidth limit off (F3).
- **Production status.** S2 says "Series Production: February 2021". S1's HTML contains "This camera is not in series production yet." That notice appears in the page template, so it may not apply to this model. Confirm with Basler or the distributor.

## Unknowns and limits

- **Price, stock and lead time** for every version: not found.
- **The 12 mm lens:** F-number, real image circle, sharpness, exit pupil and what "IR" means for it.
- **The Basler in hand:** which version it is, who made the holder, and whether a filter fits in it.
- **Readout:** the camera's rolling-shutter readout time and its frame rate with a smaller image region. Basler points to its frame-rate calculator, which was not read.
- **Timestamps:** when they are taken, and the delay from trigger to exposure.
- **Infrared:** near-infrared sensitivity of both sensors at 850 nm.
- **Arducam trigger:** whether the B0576 has one. Arducam's site blocks automated access.
- **Targets:** accuracy and latency, awaiting the lead. Ground truth is RN-002, not started.
- **Not measured:** nothing here has been measured. Timing counts only when measured on the Windows laptop (D-12).

## Recommendation

**Recommendation:** these rest on F3–F9, F13, F17, F18 and D2–D10.

1. **Do not choose from documents.** The Basler's advantages (no compression, trigger, camera timestamps) matter most for live feedback and later synchronisation. The Arducam's advantages (light per pixel, sharp range, data volume, no vendor licence) matter most if the targets turn out modest.
2. **Measure like for like.** Fit the same 12 mm M12 lens to each camera at 600 mm, with the same filter. Keep the Arducam with its stock lens as a baseline.
3. **Fix the comparison rules before measuring.** Proposed metrics:
   - marker-centre jitter (pixels and mm)
   - detection rate
   - sharp range
   - latency and its spread
   - frame interval, jitter and dropouts
   - blur and skew at measured pen speeds
   - tip error once RN-002 provides ground truth

   You set the weights and any thresholds.
4. **Run the Basler at 8 bit** where frame rate matters (D5). Keep the bandwidth limit high enough to avoid extra skew, but within what the USB port can carry (F4).
5. **Keep the version open** (No-Mount, S-mount or CS-mount) until the lead answers. Note that the CS-mount version's built-in filter would block the infrared tests (F9).

## Proposed next step

1. Order early, as test materials, not product choices:
   - an 850 nm bandpass filter that fits M12
   - an infrared-cut filter (about 650–700 nm) for visible tests on the Basler
   - 850 nm LEDs with an Arduino driver
   - optional: a second identical 12 mm lens, so both cameras can record the same motion at once
2. Read the order number on the Basler's label. Get the 12 mm lens's datasheet or label text.
3. Check prices and lead times in a browser, or with the distributor.
4. Before the spike uses pylon, record it as a third-party dependency (name, version, licence, purpose). Where such records live is still an open question in STATUS.
5. On the Windows laptop (D-12), extend the RN-001 spike to both cameras. Measure:
   - sharpness with a slanted edge, and corner shading
   - jitter of compressed against uncompressed images
   - latency, using an LED switched by the Arduino
   - frame timing and dropouts
   - readout time
   - strobed 850 nm lighting through the Basler's trigger
   - sharp range at 600 mm
   - natural pen speeds

   Stop when each item has a measured value with its conditions, or a reason it cannot be measured.

## Sources

| # | Title | Location | Version or date | Accessed | How read |
|---|---|---|---|---|---|
| S1 | Basler docs, daA3840-45uc | https://docs.baslerweb.com/daa3840-45uc | Page marked "Draft Version"; no date found | 2026-11-24 | Full HTML downloaded; text extracted by script, quotes verbatim |
| S2 | Basler product page, daA3840-45uc (S-Mount), printed to PDF | https://docs.rs-online.com/1f2e/A700000016175340.pdf | © 2021 | 2026-11-24 | Full |
| S3 | Basler product page, daA3840-45um (S-Mount), printed to PDF | https://docs.rs-online.com/2462/A700000016175344.pdf | © 2021 | 2026-11-24 | Full |
| S4 | Basler docs feature pages: Exposure Time, Pixel Format, Timestamp, Image ROI | https://docs.baslerweb.com/exposure-time and the sibling pages `pixel-format`, `timestamp`, `image-roi` | No date found | 2026-11-24 | This model's table rows extracted by script. Table footnotes and the Image ROI header not read |
| S5 | Sony product information, IMX334LLR (Ver.1.1) and IMX334LQR (Ver.1.2) | https://1stvision.com/cameras/sensor_specs/IMX334.pdf | 2017–2018 | 2026-11-24 | Full; distributor copy of Sony documents |
| S6 | Basler docs, pylon Software Suite | https://docs.baslerweb.com/pylon-software-suite | Release date 19 November 2026, version 139 | 2026-11-24 | Part, verbatim quotes returned by a fetch tool |
| S7 | pylon End-User License Agreement | https://docs.baslerweb.com/pylon-end-user-license-agreement | Release date 19 November 2026 | 2026-11-24 | Full, by a fetch tool |
| S8 | RN-001, Arducam B0576 | `docs/research/RN-001-camera-capabilities.md` | Accepted 2026-11-23 | 2026-11-24 | Full |
| S9 | Arducam B0576 product page | https://www.arducam.com/2mp-imx662-ultra-low-light-usb2-uvc-camera.html | Not stated | 2026-11-24 | Search summary only; the site refused automated access before |
| S10 | Mouser, Basler 108273 | Link supplied by the user | — | 2026-11-24 | Not read: "Access to this page has been denied" |
| S11 | Basler shop, daA3840-45uc No-Mount and S-Mount | https://www.baslerweb.com/en/shop/daa3840-45uc-no-mount/ and `.../daa3840-45uc-s-mount/` | — | 2026-11-24 | Not read: HTTP 406 |
