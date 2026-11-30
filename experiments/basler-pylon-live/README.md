# Experiment: Basler cameras with pylon on the Windows laptop

**Question:** can both Basler daA3840-45uc cameras deliver stable, clear full-resolution images on this laptop, and what settings does that take?

**Status:** answered for M1 (user, 2026-11-30, D-15). Camera A measured; camera B partly reported.

## Result

| | Camera A (serial 40314045) | Camera B (serial 40556966) |
|---|---|---|
| Settings | 3840 × 2160, BayerRG8, exposure 20,148 µs, gain 0 dB, throughput limit Off: `configs/camA_working.pfs` | Same, own white balance: `configs/camB_working.pfs` |
| Frame rate | 44.98 fps over 332 s (T6-A1) | 45 fps from the status bar (user's reading) |
| Dropped frames, errors | 0 missed, 0 failed of 14,933; no USB disconnect (T6-A1) | Reported by the user, not measured |
| 1,000-frame save | 1,000 of 1,000 raw frames at 44.99 fps (T5-A1) | Reported by the user; no files found |

Conditions: Windows laptop on mains, Balanced power plan, one camera at a time, pylon Viewer 15.3.1. Repository at `1f21b23` during the tests; the files here were committed later. Pass criteria PC-1 to PC-8 and the full results against them: `Week_1_Progress.md`.

Lessons worth keeping:
- The factory throughput limit (160,000,000 bytes/s) silently caps full resolution at 18.7 fps. Turn it off (`DeviceLinkThroughputLimitMode` = Off) before measuring frame rate.
- One camera at 45 fps sends about 373 MB/s, so two cameras on one USB controller may not fit (not tested).
- pylon Viewer saves TIFF as RGB (25 MB per frame) but Raw as the 8.3 MB Bayer frame; Raw keeps up at 45 fps. Set "Record a frame every 1 Frame(s)"; the default skips frames.
- `find_package(pylon)` needs `pylon_DIR` = `$ENV{PYLON_DEV_DIR}/CMake/pylon`.

## Files

| File | What it is |
|---|---|
| `Week_1_Progress.md` | M1 detail: tasks, camera facts, settings, pass criteria, test results T5-A1 and T6-A1, issues |
| `SESSION_NOTES.md` | Install and build checks for Build Tools and pylon (2026-11-26) |
| `configs/` | Camera settings saved from pylon Viewer: factory (`camA_default.pfs`) and working settings for each camera |
| `targets/` | The printed A4 test target (`week1_target_A4.pdf`) and its source |

## Recordings

Outside git, on `D:\Pylon_Feeds\`. Camera A's 1,000-frame recording (T5-A1, 7.72 GiB) was found in the D: Recycle Bin on 2026-11-30; whether to restore it is open.

## Log entries

`docs/log.md`: 2026-11-26, 2026-11-28, 2026-11-30.
