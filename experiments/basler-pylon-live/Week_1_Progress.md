# Week 1 progress: both Basler cameras capture stable images

Milestone: each of the two Basler cameras, on its own, produces clear, usable images, saves image sequences, and passes a 5-minute continuous acquisition test.

Separate from the main project records on purpose (user, 2026-11-28). Track: spike, like the whole proof of concept. Longer explanations and build details stay in `SESSION_NOTES.md` in this folder.

Platform: the Windows laptop only. Every frame rate, drop count or timing below names the laptop's power settings at the time.

## Milestone status

**Declared done by the user on 2026-11-30.** What the record shows:

| | Camera A (40314045) | Camera B (40556966) |
|---|---|---|
| Live picture, USB 3, settings (tasks 2–3) | Measured: 45 fps, 373 MB/s; `configs/camA_working.pfs` | Measured from the user's readings: 45 fps, 373 MB/s; `configs/camB_working.pfs` |
| Image quality on the target (task 4) | Done by the user; RGB values after the fixes not sent | 0.25 mm bars resolved, 10 of 11 grey steps (user) |
| 1,000 frames saved (task 5) | Measured (T5-A1): 1,000 of 1,000 raw frames at 44.99 fps, no index gaps. Files later moved to the Recycle Bin | Reported done by the user; no files found on disk, not measured |
| Continuous acquisition (task 6) | Measured (T6-A1): 14,933 frames in 332 s, 44.98 fps, 0 missed, 0 failed, no disconnect; meets PC-2 to PC-4 | Reported done by the user ("verified the facts myself"); no numbers sent, not measured. Left as reported at the user's decision |

All pass criteria PC-1 to PC-8 set by the user (PC-5 to PC-8 after the milestone was declared done); results against them under "Results against the pass criteria". Still open, not blocking the user's decision: PC-5 and PC-8 partly shown for camera A; camera A's white balance under the fixed lighting not in `camA_working.pfs`; the 15 extra buffers in T6-A1; the Device Transport Layer counters.

## Tasks

| # | Task | Status |
|---|---|---|
| 1 | Install and configure pylon and drivers | Done (installed 2026-11-26, checked again 2026-11-28) |
| 2 | Detect, connect and test each camera on its own | Camera A done 2026-11-28: detected, live picture at 3840 × 2160, USB 3 link. Camera B done 2026-11-28, checked by the user (same cable and port, live picture, link speed); details not sent to Claude. Which serial is camera B: open (see Issues) |
| 3 | Set resolution, pixel format, frame rate, exposure, gain, trigger mode | Camera A done 2026-11-30: 3a factory settings, 3b frame rate (throughput limit off, 45 fps), 3c exposure 20,148 µs, gain 0 dB, white balance fixed; saved as `configs/camA_working.pfs`. Open: low black-to-white contrast (Issues). Camera B (40556966) done 2026-11-30: same exposure, gain and format as camera A, own white balance; 45 fps, 373 MB/s; saved as `configs/camB_working.pfs` |
| 4 | Live feed; check image quality on a physical target | Camera A: reported done by the user 2026-11-30 (reprint, glare and stray-light fixes, focus); the re-measured values, covered-lens value, corner and centre-star results were not sent, so they are not recorded. Camera B: done 2026-11-30, smallest resolved bar group 0.25 mm vertical and horizontal, 10 of 11 grey steps (user). White, black and covered-lens RGB values and corner stars not sent for either camera. Open: `configs/camA_working.pfs` is still the 15:17 save; the user reported camera A's white balance redone, but it is not in the file (Issues) |
| 5 | Save single images and about 1,000 frames per camera | In progress 2026-11-30. Single image saved: `MEAF0027__40314045__20261130_174241447_0039.tiff`, 24,896,312 bytes, from camera A, serial 40314045 (confirmed by the user). Moved by Claude with the user's OK to `D:\Pylon_Feeds\single\40314045\` (separate from the recording folder, so its file count stays 1,000); hash checked before and after. Camera A, 1,000 frames: done 2026-11-30, raw, 1,000 of 1,000 saved at 44.99 frames per second (test T5-A1). Later the folder `D:\Pylon_Feeds\frames\40314045` was found in the D: Recycle Bin (Claude, 2026-11-30, after the camera B report). Camera B: reported done by the user 2026-11-30 ("verified the facts myself"), but no camera B raw files (`MMAG0001__…`) exist on D: or in the user profile, and no numbers were sent. Not recorded as a result |
| 6 | 5-minute continuous acquisition test per camera | Procedure given 2026-11-30: pylon Viewer Continuous Shot for 5 minutes, no saving; frames and errors read from pylon's stream statistics (search `Statistic`), the Message Log and the status bar; Claude checks the Windows event log for USB disconnects in the test window. Expected about 13,500 frames. Camera A run 2026-11-30 (T6-A1): 14,933 frames in 332 s, 44.98 fps, 0 missed, 0 failed, no disconnect; meets PC-2 to PC-4 with two small items open. Camera B: reported done by the user 2026-11-30 ("verified the facts myself"); no counters, frame rate or log sent, so no measured result is recorded and PC-2 to PC-4 cannot be shown as met |
| 7 | Record actual frame rate, dropped frames, errors, configuration | Done for camera A (tests T5-A1, T6-A1, configurations below). Camera B: configuration recorded; frame rate 45 fps from the user's reading; tasks 5–6 reported only |

## System check (2026-11-28, run by Claude with PowerShell)

| Item | Result |
|---|---|
| Laptop | Dell Pro 14 PC14255, AMD Ryzen 5 220 (6 cores, 12 threads), 15.2 GB RAM |
| OS | Windows 11 Enterprise 64-bit, 10.0.26300 |
| Free disk on C: | 138.7 GB |
| pylon | Basler pylon 26.10.1 (C++ SDK 12.5.2, pylon Viewer 15.3.1) |
| pylon Viewer | `C:\Program Files\Basler\pylon\Applications\x64\bin\pylonviewer.exe`; Start menu: Basler > pylon Viewer. Also installed: pylon USB Configurator |
| USB camera driver | Basler (plnu3v) PylonUSB 11.4.0.1020 |
| `PYLON_DEV_DIR` | Set for the machine (`C:\Program Files\Basler\pylon\Development\`). Not visible in the VS Code terminal yet: restart VS Code before building any code |
| USB controllers | 4 × AMD USB 3.10 xHCI host controllers, 2 × USB4 host routers, all status OK |
| Basler cameras connected | None |
| Basler cameras Windows has seen before | One: serial 40314045 (USB product ID BA06), with the pylon driver |
| Power | Balanced plan, on mains power, battery 100 % |

## Cameras

| | Camera A | Camera B |
|---|---|---|
| Model | daA3840-45uc (pylon Viewer device info, user screenshot 2026-11-28) | daA3840-45uc (user, 2026-11-28) |
| Name shown in pylon Viewer | MEAF0027 | MMAG0001 (user screenshot, 2026-11-30) |
| Serial | 40314045 | 40556966 (user screenshot of Device Info, 2026-11-30). 40557021 also seen by Windows on 2026-11-28, role unknown |
| Version (as pylon Viewer shows it) | 108273-05 | 108273-08 |
| Firmware | `p=du1_imx334c/s=r/v=1.2.1/i=6515.14/h=61c0643`, version 1.2.1 | `p=du1_imx334c/s=r/v=2.5.0/i=9122.27/h=cdd2419`, version 2.5.0 (user, 2026-11-30). Newer than camera A's, which explains the different product version GUID in its settings file (4548942b… against 3fbec473…) and its extra features (`ExposureTimeSelector`, `BslContrastMode`, `BslDemosaicingMode`) |
| Device GUID | 267601C9E048 | 267601CBAEE8 |
| Transport layer | U3V (USB3 Vision) | U3V (USB3 Vision) |
| Lens | Evetar M12B1216W, see "Lens" | Evetar M12B1216W, the same model (user, 2026-12-01). Corrected 2026-12-10: camera B has a 16 mm IR-cut "Mega" M12 lens, fixed aperture F1.8 (Basler 2000035184, an Evetar, by the vendor's listing, 2026-12-11; D-58); which lens it had during M1 is not known |
| USB connection | Windows: "USB Root Hub (USB 3.0)" on an AMD USB 3.10 xHCI controller, port 6 (PowerShell, 2026-11-28). Device Link Speed in pylon Viewer: 4,000,000,000 (user, 2026-11-28); USB 3, see "Camera A: first live picture" | to fill in |

### Lens (user, 2026-11-28)

- Evetar M12B1216W, sold by Basler: https://www.baslerweb.com/en/shop/evetar-lens-m12b1216w-f1-6-f12mm-1-2/
- Focal length 12 mm, F-number F1.6 (the F-number is a ratio, with no unit), M12 thread, for 1/2" sensors (from the product name)
- "Distance from lens to sensor: 6 mm" as given by the user. Most likely the back focal length, the gap between the rear of the lens and the sensor (Assumption, not checked on the datasheet)
- Expect slightly darker or softer corners: the sensor is a little larger than a 1/2" lens is designed for, and about 2.6 % of the image, in the corners, lies outside the nominal 8.0 mm image circle (`docs/research/RN-004-camera-architecture-comparison.md`, D4). Look for this in task 4

### Camera A: first live picture (2026-11-28)

- pylon Viewer, Continuous Shot, default settings. The user saved one frame: 3840 × 2160 pixels, a desk with a phone, a laptop corner, a cable and a hand
- Link speed: Device Link Speed = 4,000,000,000. This equals USB 3 SuperSpeed's 5 Gbit/s line rate less its 8b/10b encoding overhead (4 Gbit/s), so the value is in bits per second. USB 2 would show 480,000,000. Conclusion: the camera runs at USB 3 speed. The unit is inferred from the number, not read from pylon Viewer (Assumption)
- Correction: Claude's earlier guide expected a value in bytes per second (about 400,000,000). That expectation was wrong; the conclusion above does not depend on it
- Seen in the frame, to fix in tasks 3 and 4: dark (underexposed); soft focus (the edges of the phone are not sharp); slight blue-grey colour cast (white balance not set). These are settings, not faults

### Camera A, step 3c: exposure, gain, white balance (2026-11-30)

Target `targets/week1_target_A4.pdf`, printed, fixed flat; camera about 65–70 cm from the page (closer did not show the whole page). Room light. Values read by the user in pylon Viewer; settings read by Claude from `configs/camA_working.pfs` (line numbers in brackets).

| Item | Value |
|---|---|
| Checked before starting (user) | Throughput limit Off, BayerRG8, Exposure Auto Off, Gain Auto Off, Trigger Mode Off, Gamma 1.0 |
| Balance ratios before (Balance White Auto = Continuous) | R 1.0, G 1.1965, B 1.6072 (user). They differ from the factory file (G 1.2329, B 1.4163) because Continuous keeps changing them |
| Balance ratios after Once, read by the user | R 1.1367, G 1.0, B 0.9172 |
| Balance ratios saved in the file | R 1.1150, G 1.0000, B 0.9331 (99–101); Balance White Auto Off (103). They differ slightly from the user's reading; possibly Once ran a second time before saving (Assumption). The file values are the configuration |
| Exposure time | 20,148 µs (13). Requested 20,000; the camera adjusts to its own step size (Assumption) |
| Gain | 0 dB (81) |
| White square | 220 (user) |
| Black square | 88–102 (user). Much brighter than expected; see Issues |
| Grey scale | 10 of 11 steps distinguishable (user); which two merge not recorded |
| Flicker | None seen (user) |
| Frame rate | Resulting acquisition frame rate about 45; status bar 45 fps, 373 MB/s (user) |
| Other settings unchanged from factory | Black level 0 (85), throughput limit Off (189) |

Saved: `configs/camA_working.pfs`.

### Camera B, working settings (2026-11-30)

Saved by the user from pylon Viewer as `configs/camB_working_2.pfs` (17:19, re-saved 17:23 after white balance), renamed by Claude to `configs/camB_working.pfs` with the user's OK; read by Claude (line numbers in brackets). Readings by the user in pylon Viewer: status bar 45 fps, 373 MB/s; 10 of 11 grey steps distinguishable; smallest bar group with 3 separate lines 0.25 mm, vertical and horizontal (better than camera A's first look, 0.5 mm vertical only). White, black and covered-lens RGB: "same as pfs file" (user), but the file holds settings, not pixel values, so not recorded. Corner stars not reported.

| Setting | Camera B | Same as camera A? |
|---|---|---|
| Width × Height, offsets | 3840 × 2160, 12, 8 (6–9) | Yes |
| PixelFormat | BayerRG8 (10) | Yes |
| ExposureTime | 20,148 µs (13) | Yes, exactly |
| ExposureAuto, GainAuto, Gain | Off, Off, 0 dB (15, 84, 82) | Yes |
| AcquisitionFrameRateEnable | 0 (19) | Yes |
| TriggerMode (FrameStart) | Off (23) | Yes |
| Gamma, BlackLevel | 1.0, 0 (88, 86) | Yes |
| BalanceRatio R, G, B | 1.0000, 1.1658, 1.0815 (102–104), from camera B's own Balance White Once; file re-saved at 17:23 | No. The 17:19 save had camera A's ratios exactly (1.1150, 1.0000, 0.9331); the user reported "some issue" and redid it. Relative to green: camera A R 1.115, B 0.933; camera B R 0.858, B 0.928. Not a like-for-like comparison: camera A's white balance was set before the lighting fixes, camera B's after |
| BalanceWhiteAuto | Off (106) | Yes |
| DeviceLinkThroughputLimitMode | Off (192) | Yes |

### Camera A, task 4: focus, first look (2026-11-30)

One screenshot from the user, zoomed on the bar groups (right of the image centre). The 10 mm-wide 2 mm group spans about 100 screen pixels, so the view is close to 100 % and about 0.1 mm per pixel, consistent with the calculation for 65–70 cm (Assumption: read from the screenshot, not measured). Claude's reading of the screenshot:

| Bar group | Vertical bars (detail across the image) | Horizontal bars (detail up and down) |
|---|---|---|
| 2 mm | 3 lines, clear | 3 lines, clear |
| 1 mm | 3 lines, clear | 3 lines, clear |
| 0.5 mm (about 5 px) | 3 lines, separated | Merged into a band, lines only faintly visible |
| 0.25 mm (about 2.5 px) | 2 lines visible, not 3: not resolved (possibly aliasing) | One band: not resolved |
| 0.125 mm | One line: not resolved, as expected | One line: not resolved, as expected |

Also seen: black now looks dark blue rather than grey (contrast better than in step 3c, but a blue tint); the page is tilted, as suggested against glare. Horizontal bars resolve worse than vertical ones. Possible causes: focus not yet at its best, astigmatism away from the image centre, or slight vertical movement (Assumption). Not yet received: Part B numbers, lock nut, centre star, corner stars, text.

## Physical target (2026-11-29)

`targets/week1_target_A4.pdf` (print this) and `targets/week1_target_A4.html` (source), made by Claude. A4 landscape, sizes in millimetres. PDF checked: 1 page, 841.9 × 595.0 pt = 297 × 210 mm.

| Part | Size | Used for |
|---|---|---|
| White patch | 50 × 50 mm | White balance; highlights must not reach 255 |
| Black patch | 50 × 50 mm | Dark level and noise (grain from gain) |
| Grey scale | 11 steps, 0–100 % black | Exposure: every step should stay distinguishable. Printed greys are not calibrated |
| Centre Siemens star | 90 mm, 36 black wedges | Focus (task 4) |
| Corner stars | 24 mm, 18 wedges | Sharpness and brightness in the corners (lens image circle, RN-004 D4) |
| Bar groups | Line width 2, 1, 0.5, 0.25, 0.125 mm, vertical and horizontal | Finest detail resolved |
| Text | 12, 8, 6, 4 pt | Quick check by eye |
| Ruler | 100 mm, 1 mm ticks | Check the print scale |

Field of view, calculated with the thin-lens approximation (Assumption: 2.0 µm pixels, 7.68 × 4.32 mm image, 12 mm lens). Size at the target = sensor size × (distance − 12 mm) / 12 mm:

| Distance, lens to target | Field of view | One pixel on the target | Whole A4 page visible? |
|---|---|---|---|
| 40 cm | 248 × 140 mm | 0.065 mm | No: corner stars outside |
| 60 cm | 377 × 212 mm | 0.098 mm | Yes |

The 0.125 mm bars are about 1–2 pixels wide at these distances, so they are not expected to resolve; the 0.25 mm bars should, if focus is good.

## Pass criteria

The milestone says "stable", "clear" and "usable". Each needs a value before a test can pass or fail. Values are set by the user only; Claude records them and does not change them.

PC-1 to PC-4 decided by the user, 2026-11-30; PC-5 to PC-8 decided by the user later the same day, after the milestone was declared done (values as the user gave them).

| ID | Criterion | Question to decide | Why it matters | Value |
|---|---|---|---|---|
| PC-1 | Test settings | Which resolution, pixel format and frame rate are used for the 1,000-frame save and the 5-minute test? | The data rate, and so the chance of dropped frames, depends on these | **Decided:** 3840 × 2160, Bayer RG 8, throughput limit Off, trigger Off, auto exposure, gain and white balance Off. Each camera uses its own `cam?_working.pfs`. User's reason: the maximum data rate; if this passes, smaller settings will too. Fixed settings keep frames comparable |
| PC-2 | Frame rate achieved | How close must the measured frame rate be to the set frame rate? | Shows that the camera and laptop keep up | **Decided:** average over the test within ±1 % of the resulting frame rate (44.55–45.45 fps); status bar about 373 MB/s |
| PC-3 | Dropped frames in 5 minutes | Is zero required, or is a count or percentage allowed? | The core of "stable" | **Decided:** 0 of about 13,500 frames per camera. User's reason: a dropped frame means tracking shows an old position (HAZ-001) |
| PC-4 | Acquisition errors | Are any errors allowed (failed grabs, incomplete frames, buffer underruns, disconnects)? | A grab can fail without the frame count showing it | **Decided:** 0 (no failed or incomplete frames, no buffer underruns, no disconnects). User's reason: every error is a gap in tracking |
| PC-5 | Image clarity | What counts as clear? | "Clear" by eye differs between people | **Decided:** at the test distance, after focusing: 1 mm bars resolved (3 lines) in both directions at the centre; all 4 corner stars visible, with softness recorded but allowed; 8 pt text readable by eye. User's reason: matches what the setup achieved; 0.5 mm and finer is recorded but not required, because it is near the pixel limit at 65–70 cm |
| PC-6 | Exposure | Is any saturated or fully dark area allowed? | Saturated pixels lose detail and positions | **Decided:** white square 180–230, never 255; at least 10 of 11 grey steps distinguishable. User's reason: no lost highlights, and most of the brightness range is used |
| PC-7 | Saved sequence | Must all frames be saved, in order, without gaps? Which format? | Later work reads these files | **Decided:** 1,000 of 1,000 frames saved, lossless (TIFF, PNG or raw), in order, with no gaps in frame numbers. Record the rate achieved while saving; it does not have to be 45 fps. User's reason: later work reads these files, and JPEG would change the pixels |
| PC-8 | Conditions | One camera at a time? Repeats? Power? | Results are valid only for the conditions they were measured in | **Decided:** one camera at a time; same cable, port, target, distance and lights; laptop on mains, power plan recorded; no heavy programs running; 1 run per camera (2 if the first fails). Both cameras at once is optional and gets no pass or fail. User's reason: results only count under recorded conditions |

### Results against the pass criteria (Claude, 2026-11-30)

Checked against what this record holds. "Not shown" means the evidence was not sent or not measured, not that it failed.

| Criterion | Camera A (40314045) | Camera B (40556966) |
|---|---|---|
| PC-1 settings | Met: `camA_working.pfs` loaded for T6-A1 (user); 3840 × 2160, BayerRG8, throughput limit Off, trigger and autos Off. Its white balance dates from before the lighting fixes, but it is camera A's own file | Met: `camB_working.pfs` holds the same settings with camera B's own white balance; its use in tasks 5–6 is reported, not shown |
| PC-2 frame rate | Met: 44.98 fps average over 332 s (T6-A1) | Not shown: status bar 45 fps (user), no average over a run |
| PC-3 dropped frames | Met: 0 of 14,933 (T6-A1) | Not shown (reported) |
| PC-4 errors | Met: 0 failed, 0 resynchronizations, 0 out of memory, no disconnect, no log errors (T6-A1). Device Transport Layer counters not read | Not shown (reported) |
| PC-5 clarity | Partly shown: 1 mm bars, 3 lines in both directions, seen right of centre before final focus (task 4 screenshot), not at the centre after focusing. 8 pt text legible in Claude's half-size image of frame 0999 (T5-A1). Corner stars not reported; out of view in T5-A1 | Partly shown: 0.25 mm bars in both directions (user), which exceeds 1 mm. Corner stars and 8 pt text not reported |
| PC-6 exposure | Met: white square 220 (step 3c); no pixel at 255 in frames 0000 and 0999 of T5-A1 (maximum 241 and 243, raw data); 10 of 11 grey steps | Partly shown: 10 of 11 grey steps; white square value not sent |
| PC-7 saved sequence | Met: 1,000 of 1,000 raw frames, in order, file index 0000–0999 with no gaps, saved at 44.99 fps (T5-A1). The index counts saved files, not camera frame numbers | Not shown: no files on disk |
| PC-8 conditions | Partly met: one camera at a time, mains, Balanced plan recorded, one run each. Deviations: in T5-A1 the target was rotated about 90° and only partly in view, so not the task 4 framing; Chrome was running right after T5-A1 (closed for T6-A1) | Not shown |

Summary: camera A meets PC-1, PC-2, PC-3, PC-4, PC-6 and PC-7, meets PC-5 and PC-8 in part. Camera B meets PC-1; the rest is reported or partly shown. The user declared the milestone done on 2026-11-30, before PC-5 to PC-8 were set; this table does not change that decision.

## Configurations

### Camera A, factory settings (2026-11-28)

Loaded with `UserSetSelector` = Default, `UserSetLoad` (user), saved by pylon Viewer to `configs/camA_default.pfs`. Values read from that file by Claude (line numbers in brackets).

| Setting | Value | Meaning |
|---|---|---|
| Firmware | `p=du1_imx334c/s=r/v=1.2.1/i=6515.14/h=61c0643` (user, from pylon Viewer) | Firmware 1.2.1 for the IMX334 colour dart |
| Width × Height | 3840 × 2160 (6, 7) | Full image |
| OffsetX, OffsetY | 12, 8 (8, 9) | The image window is centred on a slightly larger sensor area |
| PixelFormat | BayerRG8 (10) | Raw colour, 8 bits, 1 byte per pixel: 8,294,400 bytes per frame |
| ExposureAuto, ExposureTime | Off, 15,000 µs (14, 13) | Fixed 15 ms |
| GainAuto, Gain | Off, 0 dB (83, 81) | No amplification |
| AcquisitionFrameRateEnable | 0 (18) | Frame-rate limit off: the camera runs as fast as other limits allow. The 100 fps value (17) is ignored while this is 0 |
| TriggerMode (FrameStart) | Off (22) | Free run |
| BalanceWhiteAuto | Continuous (103) | White balance keeps changing. Fix it for tests |
| Gamma | 1.0 (87) | Linear brightness |
| DeviceLinkThroughputLimitMode, DeviceLinkThroughputLimit | On, 160,000,000 (189, 190) | Caps the data the camera sends. If the unit is bytes per second (Assumption), the cap allows at most 160,000,000 / 8,294,400 ≈ 19.3 full frames per second, well below 45 |
| ChunkModeActive | 0 (165) | Off. The camera offers FrameID, Timestamp and PayloadCRC16 chunks (169, 173, 172); these can later count dropped frames and check data |

Pixel formats offered (user screenshot, 2026-11-28): Mono 8, Mono 12, Mono 12p, RGB 8, BGR 8, YCbCr 422, Bayer RG 8, Bayer RG 12, Bayer RG 12p.

### Camera A, step 3b: frame rate (2026-11-28)

Factory settings, full image, BayerRG8, exposure 15,000 µs. Power: Balanced plan, on mains (checked by Claude earlier the same day). Values read by the user in pylon Viewer.

| Condition | Resulting frame rate (camera's calculation) | Measured in pylon Viewer status bar |
|---|---|---|
| Throughput limit On, 160,000,000 (factory) | Acquisition 18.73, Transfer 18.73, Frame Burst 18.73 | 18.7 fps, 155.3 MB/s (screenshot, after 85 images) |
| Throughput limit Off | About 45 (user: "bumped up to 45 fps") | 45.0 fps, 373 MB/s (user, from the status bar) |

Result: the factory throughput limit caps camera A at 18.7 fps at full resolution. 155.3 MB/s ÷ 8,294,400 bytes per frame = 18.7 frames per second, so the limit is in bytes per second (now Verified by the measurement). Turning it off allows about 45 fps.

Changed from factory: `DeviceLinkThroughputLimitMode` = Off. Saved since in `configs/camA_working.pfs` (line 189).

### Task 5: saving images with pylon Viewer (2026-11-30)

Single image (Claude, PowerShell): TIFF (header `4D 4D 00 2A`), 24,896,312 bytes = 3840 × 2160 × 3 bytes (24,883,200) plus 13,112 bytes of header. So pylon Viewer saves the colour image after converting from Bayer (RGB, 3 bytes per pixel), not the raw 8.3 MB Bayer frame. 1,000 such frames = about 25 GB; at 45 fps that is about 1,120 MB/s to write.

Recording Settings dialog as the user found it (screenshot): "Sequence of still images", output format Tiff; recording buffer 100 frames; "Record a frame every 40 milliseconds"; "Stop recording after" unticked (5 minutes); output folder `D:\Pylon_Feeds\frames`. Video option: AVI, 25 fps playback, compression off.

Meaning:
- Every 40 ms = 25 frames per second, so at 45 fps about 44 % of frames would be skipped
- 100 frames of buffer × 25 MB = about 2.5 GB of memory; 1.0 GB was available
- `D:` is a 200 GB partition of the same NVMe SSD as `C:`, 199.6 GB free, outside the repository. It already holds files from 2026-11-28 (`daA3840-45uc_40314045.pfs`, a PNG image, `Recipe.precipe`)
- The `_0039` at the end of the single image's name may be an image counter; if so, gaps in it show skipped frames (Assumption, to check)

## Test results

Each result needs: camera, settings, frames requested and received, measured frame rate, dropped frames, errors, duration, and power settings.

### T5-A1: camera A, 1,000-frame raw recording (2026-11-30, 17:58)

| Item | Value |
|---|---|
| Camera | A, serial 40314045 (MEAF0027), firmware 1.2.1 |
| Camera settings | 3840 × 2160, BayerRG8, exposure 20,148 µs, gain 0 dB, throughput limit Off, trigger Off (PC-1, as set by the user). Whether `camA_working.pfs` was re-saved first is not confirmed: the file was still the 15:17 save at the last check |
| Tool | pylon Viewer 15.3.1, Recording: sequence of still images, Raw, buffer 100 frames, record every 1 frame, stop after 1,000 frames |
| Output | `D:\Pylon_Feeds\frames\40314045\`, 1,000 files `MEAF0027__40314045__20261130_175838212_0000.raw` to `_0999.raw` (not in the repository) |
| Frames requested / saved | 1,000 / 1,000 |
| File size | 8,294,400 bytes each, all 1,000 = 3840 × 2160 × 1 byte: raw Bayer frames, no header. Total 7.72 GiB |
| Index gaps in file names | None: 0000 to 0999, all present |
| Timing (file creation times) | First 17:58:38.222, last 17:59:00.428: 22.206 s for 999 intervals = **44.99 frames per second**. Interval between files: mean 22.23 ms, median 22.21 ms, min 17.78 ms, max 29.63 ms; none above 33 ms |
| Image content | Frames 0000 and 0999 converted to images by Claude: the target, in focus, rotated about 90° and only partly in view (the setup changed since task 4). Pixel values min 0, max 241 and 243, mean 122.7 and 123.3; no pixel at 255 |
| Power, memory | Balanced plan, on mains, battery 100 %; read after the recording. Available memory 2.4 GB after the recording, Chrome still running. Not measured during the recording |
| Commit | Repository at `1f21b23`; this spike's files are not committed |
| Checked with | `Get-ChildItem` (count, sizes, times) and `check_rec.py` (index gaps, intervals, pixel statistics, half-size images), Claude's temporary script |

What this shows:
- pylon Viewer saved raw frames as fast as the camera sent them: 1,000 files in 22.21 s, the time 1,000 frames take at 45 fps
- No frame was skipped on purpose (record every 1 frame), and the saving rate equals the camera rate, so no frame was lost while saving (inference). The file index counts saved files, not camera frames; proof per frame needs the camera's FrameID chunk (`ChunkModeActive`, available but off)
- Against PC-2 (average within 44.55–45.45 fps): 44.99, within. PC-2 was set for the test runs; whether it applies to this recording is the user's call
- Against PC-7 (saved sequence): still undecided, so no pass or fail

### T6-A1: camera A, continuous acquisition, about 5.5 minutes (2026-11-30, 19:14)

| Item | Value |
|---|---|
| Camera | A, serial 40314045 (MEAF0027), firmware 1.2.1 |
| Settings | PC-1: `camA_working.pfs` loaded (user); 3840 × 2160, BayerRG8, throughput limit Off, trigger Off, exposure 20,148 µs, gain 0 dB |
| Tool | pylon Viewer 15.3.1, Continuous Shot with live display, no saving. Viewer started 19:10:30, camera opened 19:12:46 (Message Log), so the stream counters started fresh; they read 0 before the run (user screenshot) |
| Start, stop | Message Log: "Continuous shot on MEAF0027 (40314045)" at 19:14:05.858 and again at 19:19:37.866; the second is taken as the stop (message text cut off in the screenshot; Assumption). Duration **332.0 s** (5 min 32 s) |
| Duration by the user | Stopwatch: "ran for extra 2 seconds", about 302 s. That does not fit the frame count: 14,933 frames in 302 s would be 49.4 fps, above the camera's 45. 14,933 ÷ 45 = 331.8 s, which matches the Message Log. The log duration is used |
| Status bar, minutes 1–5 | 45 fps, 373 MB/s at each reading (user) |
| Images (status bar) | 14,933 |
| Stream Parameters → Statistic, after | Total Buffer Count 14,948; Failed Buffer Count 0; Last Failed Buffer Status 0x0; Missed Frame Count 0; Resynchronization Count 0; Last Block Id 14,933; Out Of Memory Error Count 0 (user screenshot) |
| Device Transport Layer → Statistic | Not reported |
| Message Log | Information entries only, no warnings or errors (user screenshot) |
| Windows event log 19:12–19:21 | System log: one unrelated entry (IsolatedUserMode, 19:15:57). Kernel-PnP configuration log: no entries, so no device removal or re-arrival. Camera present, status OK, after the test (Claude, PowerShell `Get-WinEvent`, `Get-PnpDevice`) |
| Power, memory | Balanced, on mains, battery 100 % (read after the test). Chrome closed during the test (user); available memory 3.3 GB after the test, Chrome running again |
| Commit | Repository at `1f21b23`; spike files not committed |

Calculated:
- Average frame rate = 14,933 ÷ 332.0 s = **44.98 fps**
- Last Block Id (the camera's frame number) = 14,933 = frames displayed, and Missed Frame Count 0: no gap in the camera's frame numbering
- Total Buffer Count is 15 higher than the frames received (14,948 against 14,933) while Failed Buffer Count is 0. Likely the buffers still queued when acquisition stopped, returned unused and counted (Assumption, to check on camera B's run: read Total Buffer Count just before and just after Stop)

Against the user's criteria:

| Criterion | Measured | Meets? |
|---|---|---|
| PC-2: average 44.55–45.45 fps | 44.98 fps (duration from the Message Log) | Yes, if the 19:19:37 entry is the stop |
| PC-3: 0 dropped of about 13,500 | 0 missed of 14,933 (Missed Frame Count 0, block IDs continuous) | Yes |
| PC-4: 0 errors | Failed 0, resynchronization 0, out of memory 0, no disconnect, no log errors | Yes, pending the Device Transport Layer counters and the 15-buffer explanation |

## Issues

| Date | Issue | Status |
|---|---|---|
| 2026-11-28 | Project records list one Basler (daA3840-45uc) and one Arducam; this milestone uses two Basler cameras | User: the second camera is also a daA3840-45uc. `docs/STATUS.md` to be updated at the end of the session |
| 2026-11-28 | "Stable", "clear" and "usable" have no numbers yet | Closed: PC-1 to PC-8 decided by the user 2026-11-30 |
| 2026-11-28 | Windows' device history (PowerShell `Get-PnpDevice`) shows three Basler daA-series USB devices (product ID BA06): 40314045 (camera A), 40556966 and 40557021. At the start of the session it showed only 40314045. The milestone names two cameras | Camera B is 40556966 (user screenshot). Open: what 40557021 is |
| 2026-11-28 | pylon Viewer 15.3.1 has no Beginner / Expert / Guru selector | Its "Features – All" tab shows every feature (inferred from the user's screenshot) |
| 2026-11-28 | Factory setting `DeviceLinkThroughputLimit` = 160,000,000 caps full-resolution frames at 18.7 fps | Found in step 3b. Fix: `DeviceLinkThroughputLimitMode` = Off, giving about 45 fps. Without the limit, one camera sends about 373 MB/s, close to what USB 3 (5 Gbit/s) carries in practice (Assumption), so the 5-minute test must show whether frames drop. Two cameras on one USB controller would exceed it |
| 2026-11-30 | Camera A, step 3c: the black square reads 88–102 while white reads 220, a contrast of only about 2.3 : 1. The screenshot shows the black square and star wedges as mid-grey. With gamma 1.0 and black level 0, printed black (a few % reflectance) should read far lower (Assumption) | Causes found by the user, 2026-11-30, by eye and by shading (no numbers recorded): (1) the printed black is greyish; (2) glare from room lights on the page; (3) stray light entering the lens. Lens-covered test (camera offset) not reported. Fix in progress: reprint at best quality, rearrange lights, add a simple lens hood, then measure black and white again |
| 2026-11-30 | User reported saving camera A's features again and doing camera B steps 3a to 3c, but no new `.pfs` file exists: `configs/` holds only `camA_default.pfs` and `camA_working.pfs` (unchanged since 15:17), and a search of WORK, Documents, Desktop, Downloads, OneDrive and Pictures for settings files changed in the last day found none (PowerShell) | Open: save again and check the file appears; camera B's settings are still in the camera while it stays powered |
| 2026-11-30 | `configs/camB_working.pfs` is a copy of `camA_working.pfs`, not camera B's settings: same SHA-256 (D9CAF103CF43F168…), same last-write time 15:17:29, but created 17:16:30. A file copy keeps the original last-write time; a save from pylon Viewer would write a new one. Identical white-balance ratios to four decimals on two cameras are also very unlikely (PowerShell `Get-FileHash`, `Compare-Object`) | Closed 2026-11-30: camera B's settings saved from pylon Viewer as `camB_working_2.pfs`; with the user's OK Claude deleted the copy (after checking its hash still matched camera A's file) and renamed `camB_working_2.pfs` to `camB_working.pfs` |
| 2026-11-30 | User reported camera A's white balance redone (item 3), but `configs/camA_working.pfs` is unchanged since 15:17 (balance ratios 1.1150, 1.0000, 0.9331, set before the lighting fixes). Camera B was the camera connected at the time | Open: with camera A connected, Balance White Auto Once, check Off, Save Features over `camA_working.pfs`. PC-1 requires each camera's own working file |
| 2026-11-30 | Memory: 1.0 GB available of 15.2 GB, 29.2 GB committed; Chrome about 1.8 GB, VS Code about 1.5 GB, Memory Compression 1.8 GB, pylon Viewer 0.4 GB (PowerShell `Get-Counter`, `Get-Process`). Recording 1,000 full frames needs 8.3 GB (Bayer) or about 25 GB (RGB); under memory pressure Windows pages to disk, which may cause dropped frames | Open: close Chrome and other large programs before tasks 5 and 6; record available memory with each test |
| 2026-11-30 | Camera naming: the user said the task 5 work is "all camera B", but the camera connected (PowerShell) and named in the saved image is serial 40314045, name MEAF0027, which this record calls camera A since 2026-11-28 (camera B is 40556966, MMAG0001) | Closed 2026-11-30: the user confirmed it is camera A (40314045). Still open: `camA_working.pfs` unchanged since 15:17, so camera A's white balance under the fixed lighting is not saved |
| 2026-11-30 | After the user reported camera B's tasks 5 and 6 done: `D:\Pylon_Feeds\frames` is empty; camera A's recording folder `40314045` (1,000 raw frames, 7.72 GiB, test T5-A1) is in the D: Recycle Bin; no camera B raw files on D: or in the user profile (PowerShell). The T5-A1 measurements were taken before the deletion and stand | Open: user to say whether the deletion was intended (restore from the Recycle Bin if not) and where camera B's frames were saved |
| 2026-11-30 | Camera B tasks 5 and 6 reported done without numbers | Open: the record shows them as reported, not measured. For the milestone: Stream Parameters and Device Transport Layer statistics, Message Log and duration for camera B's run, and camera B's 1,000 frames on disk |
| 2026-11-30 | Disk: system disk is a 512 GB Phison NVMe SSD, 135.8 GB free (PowerShell `Get-PhysicalDisk`). Its sustained write speed is not measured | Open: task 5 will show whether it keeps up with 373 MB/s |
| 2026-11-28 | First PowerShell check after the camera was plugged in found no Basler device; a second check a few minutes later found it, status OK | Probably checked before Windows had finished setting up the device (Assumption). No action |

## Pending (after the milestone)

- Camera A: white balance under the current lighting and Save Features over `camA_working.pfs`
- Camera B: measured tasks 5 and 6, if wanted later
- Camera A, to complete PC-5: centre 1 mm bars after focusing, all 4 corner stars, 8 pt text, with the target framed as in task 4
- For the record: white, black and covered-lens RGB and corner stars, both cameras; which physical port is used; what serial 40557021 is; Device Transport Layer counters; whether the 15 extra buffers appear at Stop
- Whether camera A's recording in the D: Recycle Bin should be restored
