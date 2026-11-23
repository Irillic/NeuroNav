# RN-001: What the current camera allows for pen-tip tracking

| Field | Value |
|---|---|
| State | Accepted by the user, 2026-11-23 |
| Date | 2026-11-23 |
| Question | What can the current camera support for tracking the pen tip, under which conditions, and what does that mean for designing the pen? |
| Decision it supports | Provisional targets for accuracy, latency and update rate; whether to change the lens; the pen's marker design; which tracking approaches are worth a spike |
| Inputs from the user | Camera to pen tip about 600 mm. The tip stays within a 5 × 5 cm area. Given on 2026-11-23 |
| Related | RN-002 (ground truth, not started) |

The camera is an Arducam B0576 (Sony IMX662, USB 2.0, UVC). The pen is not designed yet and is part of this project.

## Answer in brief

The camera can deliver colour 1920×1080 images at up to 30 frames per second, so tracking can update at 30 Hz at most.

At 600 mm, its wide lens spreads the image over a field about a metre across. The 5 × 5 cm area therefore covers only about 112 × 112 pixels, each about 0.45 mm on the pen. The lens is focused at 3 m or more, so it must be refocused to 600 mm.

The lens blocks infrared above 650 nm, and the shutter is rolling. One camera gives 3D position only if the pen carries markers of known geometry.

Nothing here has been measured on the real camera yet.

## Findings

From the datasheet supplied by the user (S1), unless stated otherwise.

| # | Finding | Label | Source |
|---|---|---|---|
| F1 | Shutter: "Rolling". Sensor: "SONY's STARVIS 2", colour, 1920(H) × 1080(V) active pixels of "2.9 µm x 2.9 µm" | Verified | S1 |
| F2 | Formats "MJPG/YUV/H.264". Rates are listed only for MJPG/H.264: "1920x1080@30FPS, 1280x720@30FPS, 640x480@30FPS". No rates are listed for YUV | Verified | S1 |
| F3 | "Integral 650nm IR Filter, visible light only" | Verified | S1 |
| F4 | "Fixed Focus", "Default Focus Range 3m-INF", "M12" lens mount, "F1.0", "E.F.L 3.9mm" | Verified | S1 |
| F5 | Field of view "102°(D)×86°(H)×47°(V)" | Verified | S1 |
| F6 | "USB 2.0 Device", UVC "No additional drivers required", "Supported OS Windows, Linux" | Verified | S1 |
| F7 | UVC controls include "Gain" and "Exposure(Auto/Manual)" | Verified | S1 |
| F8 | The sensor is listed for "Full HD video at 90 fps", so the 30 fps limit comes from the camera board | Verified (sensor rate); Assumption (cause) | S3 |
| F9 | Linux frame timestamps can come from `CLOCK_MONOTONIC`. A flag says whether the time is taken "when the last pixel of the frame has been received" or "when the exposure of the frame has begun" | Verified | S2 |
| F10 | The frame counter "includes dropped or repeated frames", but "may count the frames received e.g. over USB, without taking into account the frames dropped by the remote hardware" | Verified | S2 |

## Figures derived for 600 mm

Calculated in this session from F1, F2, F4 and F5, at the image centre, assuming an ideal thin lens. Each is an **Assumption** until measured.

| # | Figure | Result |
|---|---|---|
| D1 | Size of one pixel on the pen | 0.45 mm |
| D2 | Pixels across the 5 × 5 cm area | About 112 × 112, which is 0.6% of the image |
| D3 | Field of view at 600 mm | About 857 × 482 mm from the focal length; 1119 × 522 mm from the datasheet angles. The two disagree, so expect strong lens distortion, or datasheet figures that need checking |
| D4 | Sharp range at the default focus of 3 m (blur up to 2 pixels) | From about 1.4 m outward, so the pen at 600 mm would be blurred |
| D5 | Sharp range if refocused to 600 mm | 488 to 778 mm with blur up to 2 pixels; 538 to 677 mm with blur up to 1 pixel. Enough for a flat area at a fixed distance |
| D6 | Data rate for uncompressed 1920×1080 at 30 fps | About 995 Mbit/s, above USB 2.0's 480 Mbit/s. Full resolution at 30 fps probably arrives only compressed (MJPG or H.264) |
| D7 | Time between frames at 30 fps | 33.3 ms. Latency also includes exposure, readout, transfer and decoding, which are unknown |
| D8 | Motion blur with the pen moving 0.5 m/s | 11 pixels at 10 ms exposure; 2.2 pixels at 2 ms |

## Options compared: lens focal length at 600 mm

The camera takes standard M12 lenses (F4). Same sensor, ideal lens:

| Focal length | Size of one pixel | Pixels across 5 cm | Field of view |
|---|---|---|---|
| 3.9 mm (current) | 0.45 mm | 112 | 857 × 482 mm |
| 8 mm | 0.22 mm | 230 | 418 × 235 mm |
| 12 mm | 0.14 mm | 345 | 278 × 157 mm |
| 16 mm | 0.11 mm | 460 | 209 × 117 mm |
| 25 mm | 0.07 mm | 718 | 134 × 75 mm |

The criteria are mine. The field must also hold the pen's markers, which sit on the pen body above the tip, plus a margin. A longer lens usually has a smaller aperture and a different depth of field. Whether a new lens keeps the infrared filter depends on where the filter sits.

## Conflicts between sources

- The datasheet gives "Max Still Resolution 2.4 Megapixels" but 1920 × 1080 active pixels, which is 2.07 megapixels. The FRAMOS page says "2.40 million effective pixels" and also "1980 x 1080", which looks like a typing error. The camera outputs 1920 × 1080.
- The datasheet's field of view does not match its own focal length and sensor size (D3).
- A search summary of a Sony flyer gave 90 fps at 10 bit and 60 fps at 12 bit. The flyer link was dead, so this is an Assumption.

## Unknowns and limits

- **Area:** whether the 5 × 5 cm area is a flat surface or has depth, the camera's viewing angle, and the tolerance on 600 mm.
- **Pen:** its length, and where its markers could go.
- **Not stated by the datasheet:** where the infrared filter sits, which modes YUV supports, the exposure range, the rolling-shutter readout time, and the lens distortion.
- **Driver:** which timestamp the Linux camera driver (uvcvideo) reports. Its documentation page returned "not found".
- **Not measured:** nothing here is measured. Timing counts only when measured on Ubuntu.
- **Out of scope for now:** markers on a future surgical instrument must survive cleaning and sterilization.

## Recommendation

**Recommendation:** these rest on D1 to D5, F3, F4 and the lens table.

1. **Reconsider the lens.** The camera body can stay; only the M12 lens would change. The current lens wastes over 99% of the image on the area around the 5 cm patch. A longer lens could put 3 to 6 times more pixels on it. Choose it after the pen's marker layout is known, because the markers must stay in view. This changes the kit, so it is your decision, with the hardware team.
2. **Refocus to 600 mm,** whichever lens is used.
3. **Markers:** use markers visible below 650 nm, such as coloured, visible-light LED or reflective markers. Infrared needs the filter question answered first.
4. **Geometry:** give the pen markers of known geometry, so one camera can estimate position and orientation. The tip then follows from a calibrated offset. Keep markers near the tip, or spread them widely, because orientation errors grow with distance to the tip.

## Proposed next step

A camera spike on the Ubuntu machine, using only standard tools. Stop when each item has a measured value with its conditions, or a reason it cannot be measured:

1. List formats, frame rates and controls, including the exposure range.
2. Capture about 1,000 frames. Record timestamps, their flags and sequence numbers, then report the frame interval, jitter and dropped frames.
3. Refocus to 600 mm, then measure the sharp range and the size of one pixel with a printed target.
4. Calibrate distortion with a checkerboard. Compare the error of a standard lens model and a fisheye model.
5. Measure latency from light to image with an LED switched by an Arduino.
6. Estimate the rolling-shutter readout time from a short LED flash.

## Sources

| # | Title | Location | Version or date | Accessed | How read |
|---|---|---|---|---|---|
| S1 | Arducam B0576 datasheet, 3 pages | Supplied by the user in this session | No version or date on the document | 2026-11-23 | Full |
| S2 | Linux kernel documentation, V4L2 buffers | https://docs.kernel.org/userspace-api/media/v4l/buffer.html | Documentation build 7.4.0-rc4 | 2026-11-23 | Full, verbatim quotes returned by a fetch tool |
| S3 | FRAMOS product page, Sony IMX662AAQR-C | https://framos.com/products/sensors/area-sensors/sony-starvis-2-imx662aaqr-c-25935/ | Not stated | 2026-11-23 | Part; distributor page, not Sony |
| S4 | Arducam product page for B0576 | https://www.arducam.com/2mp-imx662-ultra-low-light-usb2-uvc-camera.html | Not read | 2026-11-23 | Not read: the site refused automated access (HTTP 403) |
| S5 | uvcvideo driver documentation | https://docs.kernel.org/admin-guide/media/uvcvideo.html | Not read | 2026-11-23 | Not read: page not found (HTTP 404) |
