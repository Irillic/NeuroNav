# RN-007: Stereo-camera kits as an alternative to the two Baslers

| Field | Value |
|---|---|
| State | Draft |
| Date | 2026-12-07 |
| Question | Which stereo camera, within about ₹5,000–6,000, gives uncompressed images at a useful frame rate, a timestamp and frame number on every frame, a calibration and a trigger, for the final demo at 60–80 cm? |
| Decision it supports | The lead's request to look at stereo-camera boards such as the Waveshare "8MP Stereo Camera for Jetson Nano" for the final demo. A change would supersede D-18 (both Baslers) and D-20 (pylon), D-12 (Windows only) for a Jetson, and D-35 if the date moves |
| Related | RN-001, RN-004, D-05, D-12, D-18, D-20, D-27, D-30, D-33, D-34, D-35, D-36, D-39, D-43, D-44, D-50, D-51, HAZ-006 |

## Inputs from the user (2026-12-07)

| Topic | Input |
|---|---|
| Purpose | For the final working demo |
| Demo date | Can be moved (D-35 stands until a new row replaces it) |
| Jetson | One is available. Model and JetPack version not yet known |
| Depth error | A depth error up to about 23 times the Basler pair's (the in-budget kits) is acceptable for the demo |
| Budget | ₹5,000–6,000 per kit |
| What matters, in order | 1. Uncompressed images at a useful frame rate. 2. A timestamp and frame number on every frame. 3. Calibration. 4. Trigger |
| What matters less | On-board processing; the platform (Windows, Linux) |

Conditions used (`docs/project-context.md`): cameras 60–80 cm from the pen tip, in front at about tip height, 200 mm apart and toed in (D-51); tip within 5 × 5 cm, moving 0–50 mm up and down (D-28); AprilTag 36h11 tags with a 20 mm black square, 2.5 mm cells (D-27, D-50); no light at the camera (D-05, D-30).

## Answer in brief

The two Baslers support all four things on the list. Uncompressed capture with a timestamp and frame number on every frame is measured; the trigger exists but is not wired yet (M4), and calibration is planned (D-33). A kit would change size and cost, not add one of the four. Within ₹5,000–6,000, the lead's link (Waveshare IMX219-83 on the Jetson) gives three of them: uncompressed RAW10, and from the Jetson a frame counter and a timestamp in ns for when the frame's first data arrives from the sensor (not the start of exposure). You calibrate it yourself, as planned (D-33). It has no trigger input found, and at full resolution it runs at 21 fps. On paper the best fit for all four is a pair of Arducam OV9281 global-shutter cameras with an external trigger input, on the Jetson's two camera connectors. With 8–12 mm M12 lenses at D-51's 200 mm they come close to the Baslers' precision (calculated, Assumption). The pair costs about twice the budget, and its trigger has not been confirmed on a Jetson.

## Findings

| # | Finding | Label | Source |
|---|---|---|---|
| F1 | The lead's link is Waveshare's "8MP Stereo Camera for Jetson Nano" (MPN 17742): "€ 45.99" ex VAT; "Sensor: Sony IMX219", "3280 × 2464 (per camera)", "Baseline Length: 60mm", "Focal Length: 2.6mm", "Angle of View: 83/73/50 degree"; for "NVIDIA Jetson Nano Developer Kit" and "Raspberry Pi CM3/CM3+" boards. Nothing on sync, trigger, shutter or frame rate | Verified | S1 |
| F2 | In India: "Rs 4,799.00" "(Excluding GST)", "Out Of Stock"; "1 x FFC (2PCS)", one ribbon cable per camera. With 18 % GST about ₹5,660 (calculated). Other sellers ₹4,917 ex GST and ₹6,650 | Verified (Rhydolabz); Assumption (others) | S2, S15 |
| F3 | IMX219: pixel "1.12 µm × 1.12 µm", image area "3.68 × 2.76 mm". Its shutter is not stated; rolling shutter is assumed | Verified (pixel); Assumption (shutter) | S3 |
| F4 | IMX219 modes on Jetson: "3280x2464" "21fps", "1920x1080" "30fps", "1640x1232" "30fps", "1280x720" "60fps"; "Raw Bayer 10bit"; "2-lane mode". Nothing on sync or trigger. The page says Nano and Xavier NX are supported "out of the box"; its table also lists Orin | Verified | S23 |
| F5 | Two IMX219 on a Jetson: a forum reply points to software sync, "The case is supported in Argus. Please refer to the sample: …/argus/samples/syncSensor", and "suggest check with camera vendor if the cameras can be initialized in synchronization mode." Another thread reports that the IMX219 has no sync pin | Verified (quotes); Assumption (no sync pin) | S4, S24 |
| F6 | Jetson frame metadata (libargus): `getSensorTimestamp()` "Returns the start timestamp for the sensor (in nanoseconds)", "the time that the first data from this capture arrives from the sensor"; `getCaptureId()` "Returns the capture id"; `getSourceIndex()` tells "which sensor captured frame … in case of sync sensor usecase". Exposure, frame duration and readout time are also given in ns. The clock is not named | Verified | S20 |
| F7 | Linux video capture (V4L2), which Jetson camera drivers use: `sequence` is "Set by the driver, counting the frames", and "The count starts at zero and includes dropped or repeated frames"; `timestamp` is the "time when the first data byte was captured"; a flag marks a `CLOCK_MONOTONIC` timestamp | Verified | S21 |
| F8 | On Jetson, users report the sensor timestamp on `CLOCK_MONOTONIC`, changing with PTP; JetPack releases have moved where the V4L2 timestamp is taken | Assumption (forum summaries) | S24 |
| F9 | Jetson Orin Nano developer kit: "MIPI CSI camera connectors (x2)", "22-pin, 0.5mm pitch"; "CAM0: CSI 1 x2 lane", "CAM1: CSI 1 x2 lane or 1 x4 lane"; a 15-pin Raspberry Pi camera needs "a 15-pin to 22-pin conversion cable" | Verified | S22 |
| F10 | Jetson Nano: "Jetson Nano \| January 2027" (available through); its developer kit has "reached End of Life". Orin Nano: "January 2032"; runs "JetPack 7.2.1", "Jetson Linux (L4T) r39.2.1" | Verified | S5, S18 |
| F11 | IMX219-83 on an Orin Nano with JetPack 6.x: set up with the jetson-io overlay "Camera IMX219 Dual"; several users report the second camera failing on some releases | Assumption (forum summaries; threads refused access) | S24 |
| F12 | Arducam OV9281 module B0223: "59,90 €" incl. VAT, "ca. 5 weeks"; "Pixel size: 3 µm x 3 µm", "1280 x 800", "1/4 inch", "Global Shutter"; stock lens "130°(D) 110 °(H) 90°(V)"; "RAW8/RAW10: 1280x800@80fps"; "Support External Trigger Global Shutter Camera", "Support Dual Camera Synchronzation" (sic); "Platform Support: Jetson Nano". Arducam: "the camera is equiped with a M12 Lens" (sic), run by "our proprietary general-purpose camera solution" (its own driver). Trigger pin, voltage and the Jetson trigger procedure not found | Verified | S25, S26 |
| F13 | The OV9281 module is also listed for Jetson Orin Nano, at $51.99 | Assumption (search summary) | S24 |
| F14 | Arducam OV9281 stereo kit (CamArray): B0263 "Mono Global Shutter Stereo Camera", "M12", "70°(H) x 43.75°(V)". Listed elsewhere as RAW8/RAW10 2560 × 800 at 60 fps on Jetson, external trigger supported, Orin listed, about $174, with modules customised for the HAT; baseline not found | Verified (B0263 row); Assumption (rest) | S27, S16, S24 |
| F15 | USB 2.0 stereo modules: AR0144 ("Global Shutter", 52 mm, 65° H, "$73.9") sends uncompressed YUY2 at "5FPS 2560 × 720" and MJPG at 30 fps; OS02G10 ("Rolling shutter", 62 mm, 84° H, "$61.49") sends YUY2 at "2FPS 3480×1080" (sic). Both claim "Synchronized Driving Ensures Both Image Channels Output In The Same Frame" | Verified | S6, S7 |
| F16 | Above budget, factory-calibrated depth cameras with on-board processing: OAK-D Pro $429 (75 mm), OAK-D LR $779 (150 mm), ZED 2i from $499 (120 mm, rolling), RealSense D455 $499 (95 mm). Whether they meet criteria 1, 2 and 4 was not checked | Verified (prices, baselines) | S9, S10, S11 |

## Derived figures

Pinhole model at the image centre, parallel cameras, an assumed camera-to-tag distance Z (D-51 leaves it open), disparity precision 0.1 px (as RN-004 D9; not yet measured). If 0.1 px is the precision of each corner instead, the disparity error, and so the depth error, is about √2 times larger (corrected 2026-12-07: the figures were first described as "corner and disparity precision"). Calculated in this session (`stereo_figs.py`, `stereo_figs2.py`, scratchpad). Every figure is an **Assumption** until measured.

| Option | Uncompressed frame rate | Field at 700 mm | px per tag cell at 600 / 700 / 800 mm | Depth error (1σ) at 600 / 700 / 800 mm |
|---|---|---|---|---|
| Basler pair, 12 mm, 200 mm (now) | 45 fps (M2) | 448 × 252 mm | 25 / 21 / 19 | 0.03 / 0.04 / 0.05 mm |
| IMX219-83, 3280 × 2464, 60 mm | 21 fps (F4) | 989 × 743 mm | 9.7 / 8.3 / 7.3 | 0.26 / 0.35 / 0.46 mm |
| IMX219-83, 1640 × 1232 (binned, assumed) | 30 fps (F4) | 989 × 743 mm | 4.8 / 4.1 / 3.6 | 0.52 / 0.70 / 0.92 mm |
| 2 × OV9281, 8 mm M12 lens, 200 mm | 80 fps (F12) | 336 × 210 mm | 11 / 9.5 / 8.3 | 0.07 / 0.09 / 0.12 mm |
| 2 × OV9281, 12 mm M12 lens, 200 mm | 80 fps (F12) | 224 × 140 mm | 17 / 14 / 13 | 0.05 / 0.06 / 0.08 mm |
| OV9281 with its stock 110° lens | 80 fps | 1,999 × 1,250 mm | 1.9 / 1.6 / 1.4 | — |
| OV9281 CamArray kit, 70° lens | 60 fps (F14) | 980 × 613 mm | 3.8 / 3.3 / 2.9 | baseline unknown |
| AR0144 USB, 52 mm | 5 fps (F15) | 892 × 501 mm | 4.2 / 3.6 / 3.1 | 0.69 / 0.94 / 1.23 mm |

- Depth error is Z² ÷ (focal length in px × baseline) × 0.1 px. A longer lens or a wider baseline lowers it. The tip error is larger, because the tip lies 80–160 mm below the tags (RN-003 F5).
- The OV9281 rows need lenses other than the stock one. The two Evetar 12 mm M12 lenses now on the Baslers would fit; an 8 mm M12 lens would have to be bought. Whether a 140 mm tall field holds both tag levels with the pen moving and leaning is to be checked with the geometry model (`experiments/demo-pen-geometry/`).
- The OV9281 is mono. AprilTags are black and white, so colour is not needed (Assumption).
- D-43 lets the Baslers go no lower than 30 fps. Whether that floor applies to a kit is the user's choice.

## Options compared

Criteria and their order: the user, 2026-12-07.

| Criterion | Basler pair (now) | IMX219-83 on Jetson (lead's link) | 2 × Arducam OV9281 on Jetson | OV9281 CamArray kit | AR0144 / OS02G10 USB |
|---|---|---|---|---|---|
| 1. Uncompressed, useful rate | Yes: 3840 × 2160, 8 bit, 45 fps | RAW10: 21 fps full size, 30 fps at 1640 × 1232, 60 fps at 1280 × 720 (F4) | RAW8/10, 1280 × 800, 80 fps (F12) | RAW, 2560 × 800, 60 fps (Assumption, F14) | No: 2–5 fps uncompressed (F15) |
| 2. Timestamp and frame number | Camera clock in ns and block ID (D-44) | Yes: a frame counter and a time in ns for when the frame's first data arrives from the sensor (F6, F7); both cameras on one Jetson clock | Likely the same, if Arducam's driver fills the V4L2 fields (not confirmed) | As left; both views in one frame | Not stated |
| 3. Calibration | By us (D-33); 200 mm, adjustable | By us; fixed 60 mm | By us; spacing as mounted (D-51) | By us; baseline unknown | By us |
| 4. Trigger | Yes, 4 I/O lines (RN-004 F7) | None found; software start sync only (F5) | Claimed by the vendor (F12); pin, voltage, Jetson procedure not found | Claimed (Assumption, F14) | Not stated |
| Shutter; colour | Rolling; colour | Rolling (Assumption); colour | Global; mono | Global; mono | Global or rolling |
| Price | In hand | ≈ ₹5,660 with GST (F2) | ≈ €100 for two, plus an 8 mm lens if needed; ≈ ₹10,000 (rate not checked) | ≈ $174 (Assumption) | $61–74 |
| Within ₹5,000–6,000 | — | Yes | No, about twice | No, about three times | About at the limit |
| Jetson support | — | Native IMX219 driver; dual set-up on Orin Nano reported as fragile (F11) | Arducam's driver; listed for Jetson Nano (F12), Orin per a listing (F13) | Orin listed (Assumption) | — |

## Conflicts between sources

- **OV9281 documentation.** Arducam's Jetson OV9281 page has a spec table that names the IMX219 (8 MP); it looks copied from another page (S26). Welectron says "2-lane MIPI" and "1-lane MIPI" on one page (S25).
- **IMX219 on Orin.** Arducam says the IMX219 is supported out of the box on Nano and Xavier NX, and its table also lists Orin (S23). Forum users report trouble with two IMX219 on Orin Nano under JetPack 6.x (S24).
- **IMX219-83 field of view.** The listing gives 73° horizontal; the sensor width and lens give 70.6° (calculated). Small.

## Unknowns and limits

- **Which Jetson and JetPack.** A Jetson Nano (JetPack 4) and an Orin Nano (JetPack 6–7) differ in which camera drivers work.
- **OV9281 trigger.** The pin, its voltage and how it is enabled on a Jetson were not found. The latency kit's Arduino Nano 33 IoT gives 3.3 V pulses (D-39).
- **Arducam driver.** Whether it fills the frame counter and timestamp, and which JetPack versions it supports.
- **IMX219-83 pairing.** Without a trigger, the two sensors run free. How far apart their exposures drift has to be measured; pairing would then be by nearest timestamp (D-34 pairs by trigger).
- **Clock.** Which clock the Jetson timestamps use (F8).
- **Lenses and light.** The OV9281 "NoIR" version has no infrared-cut filter. Whether the room light and lamp need one (D-30) is not known.
- **Supply.** No Indian seller found for the OV9281 modules or the USB modules; Welectron quotes about 5 weeks.
- **Pages refused.** Waveshare, Arducam product pages and two NVIDIA forum threads refused automated access (S8, S17, S24).
- **Not measured.** Nothing here was measured; 0.1 px disparity precision is assumed.

## Recommendation

**Recommendation** (rests on F1–F15 and the derived figures):

1. **Know what changes.** The Baslers support all four criteria; their trigger and calibration are not yet exercised. A kit makes the set-up smaller and cheaper. On these four points it gives the same at best, and the in-budget kit gives less.
2. **Within ₹5,000–6,000:** the IMX219-83 on the Jetson. It meets criteria 1–3 (21 fps at full size, 30 fps at a quarter of the pixels) but not 4. It costs ₹5,660 with GST and is the lead's own suggestion.
3. **Best match to all four, at about twice the budget:** two Arducam OV9281 modules on the Jetson's two camera connectors, with M12 lenses of 8–12 mm, mounted 200 mm apart as in D-51, both wired to one trigger. They have a global shutter, send uncompressed frames at 80 fps, and come close to the Baslers' precision on paper. Before ordering, confirm with Arducam that the trigger works on the Jetson model in hand.
4. **Not recommended:** the USB 2.0 modules (fail criteria 1 and 2), and any OV9281 kit with its stock wide lens (under 4 px per tag cell at 700 mm).

## Proposed next step

1. The user gives the Jetson model and JetPack version (for example from `cat /etc/nv_tegra_release`), and says whether the budget can stretch to about ₹10,000 for the OV9281 pair.
2. The user's choices go into `docs/decisions.md` as new rows: the camera for the final demo (replaces D-18, D-20), Jetson as a platform (replaces D-12 for the demo), and the new demo date (replaces D-35). Claude can draft them.
3. With agreement, an experiment `experiments/stereo-kit-trial/` (`docs/workflow.md`, "Experiments") on the chosen camera and the Jetson. Measure:
   - uncompressed frame rate achieved, and frames lost (gaps in the frame counter)
   - the timestamp and frame number on every frame, and which clock
   - left-right exposure offset, with the Arduino LED (and trigger-locked capture for the OV9281)
   - tag detection and corner jitter at 600, 700 and 800 mm, as in M2-PC-8 and M2-PC-9
   - stereo calibration with the ChArUco board (D-33), and depth jitter in mm
   - Stop when each has a number, or a reason it cannot be measured.

## Sources

| # | Title | Location | Version or date | Accessed | How read |
|---|---|---|---|---|---|
| S1 | Kiwi Electronics, "8MP Stereo Camera for Jetson Nano" (Waveshare 17742) | https://www.kiwi-electronics.com/en/8mp-stereo-camera-for-jetson-nano-9982 | Not stated | 2026-12-07 | Full, by a fetch tool |
| S2 | Rhydolabz, IMX219-83 Stereo Camera | https://www.rhydolabz.com/imx219-83-stereo-camera-8mp-binocular-camera-module | Not stated | 2026-12-07 | Full, by a fetch tool |
| S3 | Raspberry Pi documentation, Camera hardware | https://www.raspberrypi.com/documentation/accessories/camera.html | Not stated | 2026-12-07 | Full, verbatim table |
| S4 | NVIDIA forum, "Sync IMX-219-83 with DeepStream" | https://forums.developer.nvidia.com/t/sync-imx-219-83-with-deepstream/196087 | 2021-11-24 to 26 | 2026-12-07 | Full; replier's staff status not shown |
| S5 | NVIDIA Jetson product lifecycle | https://developer.nvidia.com/embedded/lifecycle | Not stated | 2026-12-07 | Full, by a fetch tool |
| S6 | Spotpear, USB Camera (A) AR0144 Stereo 2MP | https://spotpear.com/index.php/shop/USB-Camera-A-AR0144-Stereo-2MP.html | Not stated | 2026-12-07 | Full, verbatim |
| S7 | Spotpear, USB Camera (A) OS02G10 Stereo 2MP | https://spotpear.com/index.php/shop/USB-Camera-A-OS02G10-Stereo-2MP.html | Not stated | 2026-12-07 | Full, verbatim |
| S8 | Waveshare product pages and wikis: IMX219-83, AR0144 and OS02G10 stereo | waveshare.com | — | 2026-12-07 | Not read: HTTP 403 and a bot check |
| S9 | Luxonis docs and shop: OAK-D LR, OAK-D Pro | https://docs.luxonis.com/hardware/products/OAK-D%20LR ; https://shop.luxonis.com/products/oak-d-lr | Not stated | 2026-12-07 | Full, by a fetch tool |
| S10 | Stereolabs comparison table; ZED 2i page | https://support.stereolabs.com/hc/en-us/articles/24824513333015 ; https://www.stereolabs.com/zed-2i/ | Not stated | 2026-12-07 | Full, by a fetch tool |
| S11 | RealSense product family pages | https://www.realsenseai.com/products/ | Not stated | 2026-12-07 | Full, by a fetch tool |
| S15 | Web search results: Indian prices of the IMX219-83 (Electropi, ThinkRobotics) | Search engine | — | 2026-12-07 | Search summary only |
| S16 | Arducam OV9281 stereo kit with CamArray HAT (RobotShop) | https://www.robotshop.com/en/arducam-stereoscopic-camera-kit-w-1mp-ov9281-2x-camarray-stereo-camera-hat.html | — | 2026-12-07 | Search summary only |
| S17 | Arducam product pages; Avnet listing | arducam.com; my.avnet.com | — | 2026-12-07 | Not read: HTTP 403 |
| S18 | NVIDIA Jetson Orin Nano Developer Kit quick start | https://docs.nvidia.com/jetson/orin-nano-devkit/user-guide/latest/quick_start.html | JetPack 7.2.1 | 2026-12-07 | Full, by a fetch tool |
| S20 | NVIDIA Jetson Linux API reference, `Argus::ICaptureMetadata` | https://docs.nvidia.com/jetson/archives/r39.2/ApiReference/classArgus_1_1ICaptureMetadata.html | r39.2 | 2026-12-07 | Full, by a fetch tool |
| S21 | Linux kernel documentation, V4L2 buffers | https://www.kernel.org/doc/html/latest/userspace-api/media/v4l/buffer.html | 7.4.0-rc6 | 2026-12-07 | Full, by a fetch tool |
| S22 | NVIDIA Jetson Orin Nano Developer Kit hardware layout | https://docs.nvidia.com/jetson/orin-nano-devkit/user-guide/latest/hardware_layout.html | Not stated | 2026-12-07 | Full, by a fetch tool |
| S23 | Arducam docs, IMX219 on Jetson | https://docs.arducam.com/Nvidia-Jetson-Camera/Native-Camera/imx219/ | Not stated | 2026-12-07 | Full, by a fetch tool |
| S24 | Web search results: NVIDIA forum threads on Argus and V4L2 timestamps, IMX219 sync and dual IMX219 on Orin Nano; Arducam OV9281 listings. Threads 256831 and 323091 refused access | Search engine; forums.developer.nvidia.com | — | 2026-12-07 | Search summary only |
| S25 | Welectron, Arducam B0223 OV9281 for Jetson Nano | https://welectron.com/Arducam-B0223-OV9281-1MP-Global-Shutter-NoIR-Camera-Module-for-Jetson-Nano_1 | Not stated | 2026-12-07 | Full, by a fetch tool |
| S26 | Arducam docs, OV9281 on Jetson (Jetvariety) | https://docs.arducam.com/Nvidia-Jetson-Camera/Jetvariety-Camera/OV9281/ | Not stated | 2026-12-07 | Full; its spec table names the IMX219 |
| S27 | Arducam docs, CamArray on Jetson | https://docs.arducam.com/Nvidia-Jetson-Camera/Multi-Camera-CamArray/Multi-Camera-CamArray/ | "2024.1.1 Update" | 2026-12-07 | Full, by a fetch tool |
