"""Sustained write test on drive D before the D-40/D-43 two-camera test.

Writes one file of TOTAL_GIB GiB to D: with the Windows file cache off
(FILE_FLAG_NO_BUFFERING | FILE_FLAG_WRITE_THROUGH), one request at a time,
in 8 MiB blocks (about one raw 3840 x 2160 frame). Times every 1 GiB with
time.perf_counter (laptop monotonic clock). Speeds in MB/s, MB = 10^6 bytes.
Deletes the file at the end, also after an error or Ctrl+C.
"""
import csv
import ctypes
import ctypes.wintypes as wt
import datetime
import os
import shutil
import subprocess
import sys
import time

TARGET_DIR = r"D:\claude-write-test"
TARGET_FILE = os.path.join(TARGET_DIR, "write_test.bin")
TOTAL_GIB = 125
BLOCK = 8 * 1024 * 1024            # bytes per write request
GIB = 1024 ** 3
BLOCKS_PER_GIB = GIB // BLOCK
NEEDED_MB_S = 746.0                # user's figure: two cameras at 45 fps
MARGIN_GIB = 10                    # free space left on D during the test
CSV_OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "drive_write_test.csv")

k32 = ctypes.WinDLL("kernel32", use_last_error=True)
k32.CreateFileW.argtypes = [wt.LPCWSTR, wt.DWORD, wt.DWORD, wt.LPVOID, wt.DWORD, wt.DWORD, wt.HANDLE]
k32.CreateFileW.restype = wt.HANDLE
k32.WriteFile.argtypes = [wt.HANDLE, wt.LPCVOID, wt.DWORD, ctypes.POINTER(wt.DWORD), wt.LPVOID]
k32.WriteFile.restype = wt.BOOL
k32.CloseHandle.argtypes = [wt.HANDLE]
k32.CloseHandle.restype = wt.BOOL
k32.VirtualAlloc.argtypes = [wt.LPVOID, ctypes.c_size_t, wt.DWORD, wt.DWORD]
k32.VirtualAlloc.restype = wt.LPVOID

GENERIC_WRITE = 0x40000000
CREATE_NEW = 1
FILE_FLAG_NO_BUFFERING = 0x20000000
FILE_FLAG_WRITE_THROUGH = 0x80000000
INVALID_HANDLE = wt.HANDLE(-1).value


class PowerStatus(ctypes.Structure):
    _fields_ = [("ACLineStatus", ctypes.c_ubyte), ("BatteryFlag", ctypes.c_ubyte),
                ("BatteryLifePercent", ctypes.c_ubyte), ("SystemStatusFlag", ctypes.c_ubyte),
                ("BatteryLifeTime", wt.DWORD), ("BatteryFullLifeTime", wt.DWORD)]


class MemoryStatus(ctypes.Structure):
    _fields_ = [("dwLength", wt.DWORD), ("dwMemoryLoad", wt.DWORD),
                ("ullTotalPhys", ctypes.c_ulonglong), ("ullAvailPhys", ctypes.c_ulonglong),
                ("ullTotalPageFile", ctypes.c_ulonglong), ("ullAvailPageFile", ctypes.c_ulonglong),
                ("ullTotalVirtual", ctypes.c_ulonglong), ("ullAvailVirtual", ctypes.c_ulonglong),
                ("ullAvailExtendedVirtual", ctypes.c_ulonglong)]


def conditions(label):
    ps = PowerStatus()
    if not k32.GetSystemPowerStatus(ctypes.byref(ps)):
        raise ctypes.WinError(ctypes.get_last_error())
    ms = MemoryStatus()
    ms.dwLength = ctypes.sizeof(MemoryStatus)
    if not k32.GlobalMemoryStatusEx(ctypes.byref(ms)):
        raise ctypes.WinError(ctypes.get_last_error())
    scheme = subprocess.run(["powercfg", "/getactivescheme"], capture_output=True, text=True, check=True).stdout.strip()
    ac = {0: "battery", 1: "mains", 255: "unknown"}.get(ps.ACLineStatus, str(ps.ACLineStatus))
    print(f"[{label}] {datetime.datetime.now().isoformat(timespec='seconds')} | power: {ac}, battery {ps.BatteryLifePercent} % | "
          f"{scheme} | free memory {ms.ullAvailPhys / GIB:.1f} of {ms.ullTotalPhys / GIB:.1f} GiB | "
          f"D free {shutil.disk_usage('D:\\').free / GIB:.1f} GiB", flush=True)


def main():
    conditions("before")
    free_gib = shutil.disk_usage("D:\\").free / GIB
    if free_gib < TOTAL_GIB + MARGIN_GIB:
        sys.exit(f"ERROR: D has {free_gib:.1f} GiB free; the test needs {TOTAL_GIB + MARGIN_GIB} GiB. Nothing written.")
    if os.path.exists(TARGET_DIR):
        sys.exit(f"ERROR: {TARGET_DIR} already exists; not touching it. Nothing written.")

    buf = k32.VirtualAlloc(None, BLOCK, 0x3000, 0x04)   # page-aligned, as unbuffered I/O requires
    if not buf:
        raise ctypes.WinError(ctypes.get_last_error())
    ctypes.memmove(buf, os.urandom(BLOCK), BLOCK)        # random data, so nothing compresses

    os.mkdir(TARGET_DIR)
    handle = k32.CreateFileW(TARGET_FILE, GENERIC_WRITE, 0, None, CREATE_NEW,
                             FILE_FLAG_NO_BUFFERING | FILE_FLAG_WRITE_THROUGH, None)
    if handle == INVALID_HANDLE:
        os.rmdir(TARGET_DIR)
        raise ctypes.WinError(ctypes.get_last_error())

    rates = []
    written = wt.DWORD(0)
    t_start = time.perf_counter()
    try:
        for g in range(1, TOTAL_GIB + 1):
            t0 = time.perf_counter()
            for _ in range(BLOCKS_PER_GIB):
                if not k32.WriteFile(handle, buf, BLOCK, ctypes.byref(written), None):
                    raise ctypes.WinError(ctypes.get_last_error())
                if written.value != BLOCK:
                    raise RuntimeError(f"short write in GiB {g}: {written.value} of {BLOCK} bytes")
            dt = time.perf_counter() - t0
            rate = GIB / dt / 1e6
            rates.append((g, dt, rate))
            print(f"GiB {g:3d}: {rate:8,.0f} MB/s{'  BELOW NEED' if rate <= NEEDED_MB_S else ''}", flush=True)
    finally:
        total_s = time.perf_counter() - t_start
        k32.CloseHandle(handle)
        try:
            os.remove(TARGET_FILE)
            os.rmdir(TARGET_DIR)
            print(f"Test file deleted; {TARGET_DIR} removed.", flush=True)
        except OSError as e:
            print(f"ERROR: could not delete {TARGET_FILE}: {e}. Delete it by hand.", flush=True)
        with open(CSV_OUT, "w", newline="") as f:
            w = csv.writer(f)
            w.writerow(["gib_index", "seconds", "mb_per_s"])
            w.writerows(rates)

    done = len(rates)
    slow = min(rates, key=lambda r: r[2])
    below = [g for g, _, r in rates if r <= NEEDED_MB_S]
    print()
    print(f"Written: {done} GiB in {total_s:.1f} s; average {done * GIB / total_s / 1e6:,.0f} MB/s")
    print(f"Slowest 1 GiB: GiB {slow[0]} at {slow[2]:,.0f} MB/s; fastest {max(r for _, _, r in rates):,.0f} MB/s")
    print(f"GiB at or below {NEEDED_MB_S:.0f} MB/s: {len(below)}" + (f" (first at GiB {below[0]})" if below else ""))
    print(f"Per-GiB results: {CSV_OUT}")
    conditions("after")


if __name__ == "__main__":
    main()
