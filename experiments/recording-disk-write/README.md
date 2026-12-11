# Recording disk write speed

**Question:** can the disk that takes the recordings hold 746 MB/s (two cameras, 3840 × 2160 BayerRG8, 45 fps) for a whole 3-minute run (125.1 GiB)? Asked by the user before the two-camera test (D-43), so a disk problem is not mistaken for a USB problem.

**Status:** answered for drive D: no. Open for the SSD on order (D-42).

## Method

`drive_write_test.py` (Python 3.15, standard library only) writes one 125 GiB file of random data in 8 MiB blocks (about one raw frame), one request at a time, with the Windows file cache off (`FILE_FLAG_NO_BUFFERING`, `FILE_FLAG_WRITE_THROUGH`). It times each 1 GiB with `time.perf_counter` and reports MB/s, MB = 10^6 bytes. It deletes the file at the end, also after an error or Ctrl+C, and records power, power plan, free memory and free space before and after. The target folder `D:\claude-write-test` is fixed in the script; change `TARGET_DIR` for another disk.

Run: `python -I -u drive_write_test.py`. The per-GiB results go to `drive_write_test.csv` next to the script.

## Run 1: drive D, 2026-12-02, 15:02–15:13

Setup: drive D, a 200 GiB partition of the laptop's internal Phison 512 GB NVMe SSD `P0327`, on the same disk as C:; 191.9 GiB free. Laptop on mains, battery 100 %, Balanced plan; 1.1 of 15.2 GiB memory free.

| Part of the file | Write speed |
|---|---|
| GiB 1–69 | 3,110–3,616 MB/s |
| GiB 70 | 326 MB/s |
| GiB 71–125 | 76–103 MB/s |

- 125 GiB in 697.5 s, average 192 MB/s
- Slowest 1 GiB: 76 MB/s (GiB 100); 56 GiB at or below 746 MB/s
- Every GiB: `run1_drive_d.csv`
- Test file deleted; D back to 191.9 GiB free

Reading (Assumption): a fast write cache of about 69 GiB, then about 90 MB/s. The user's earlier tests on D (16 GiB at 2,511 MB/s and 30 GiB at 2,252 MB/s average; tool not recorded) stayed inside it. At 45 fps the fast phase lasts about 99 s of the recording (4,466 frames per camera), at 30 fps about 149 s (calculated). Whether, and how fast, the cache recovers when the disk is idle is not measured.

Outcome: drive D cannot take the 3-minute saving run. It is used for recordings up to about 69 GiB (D-42).

## Next

When the SSD arrives (D-42): record its model, capacity and connection, set `TARGET_DIR` to it and run the same test.

Log: `docs/log.md`, "2026-12-02: drive D sustained write test".
