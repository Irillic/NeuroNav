# Split corner jitter into the part shared by all 16 corners (camera or sheet moving as a whole)
# and the rest (each corner on its own: noise in the picture and the detector).
# Usage: python jitter_split.py <markers csv> [...]
import csv, sys, math, statistics as st

FPS = 44.988  # laptop clock, from the capture reports

for path in sys.argv[1:]:
    rows = [r for r in csv.DictReader(open(path)) if r['status'] == 'expected']
    pos = {}  # (tag, corner) -> {frame: (x, y)}
    for r in rows:
        f = int(r['frame_index'])
        for c in range(4):
            pos.setdefault((r['tag_id'], c), {})[f] = (float(r[f'x{c}_px']), float(r[f'y{c}_px']))
    frames = sorted(set.intersection(*(set(v) for v in pos.values())))
    mean = {k: (st.mean(v[f][0] for f in frames), st.mean(v[f][1] for f in frames)) for k, v in pos.items()}
    cx = [st.mean(pos[k][f][0] - mean[k][0] for k in pos) for f in frames]
    cy = [st.mean(pos[k][f][1] - mean[k][1] for k in pos) for f in frames]
    resid_sd = []
    for k in pos:
        rx = [pos[k][f][0] - mean[k][0] - cx[i] for i, f in enumerate(frames)]
        ry = [pos[k][f][1] - mean[k][1] - cy[i] for i, f in enumerate(frames)]
        resid_sd.append(max(st.stdev(rx), st.stdev(ry)))
    n = len(frames); q = max(1, n // 10)
    drift = (st.mean(cx[-q:]) - st.mean(cx[:q]), st.mean(cy[-q:]) - st.mean(cy[:q]))
    # frame-to-frame change of the shared part; sd / sqrt(2) is its fast (white-noise-like) part
    d1x = st.stdev([cx[i + 1] - cx[i] for i in range(n - 1)]) / math.sqrt(2)
    d1y = st.stdev([cy[i + 1] - cy[i] for i in range(n - 1)]) / math.sqrt(2)
    # strongest frequency in the shared movement (plain DFT, 0.2 Hz to Nyquist)
    def peak(sig):
        best = (0.0, 0.0)
        for kf in range(1, n // 2):
            hz = kf * FPS / n
            if hz < 0.2: continue
            re = sum(s * math.cos(2 * math.pi * kf * i / n) for i, s in enumerate(sig))
            im = sum(s * math.sin(2 * math.pi * kf * i / n) for i, s in enumerate(sig))
            amp = 2 * math.hypot(re, im) / n
            if amp > best[1]: best = (hz, amp)
        return best
    px, py = peak(cx), peak(cy)
    print(path)
    print(f"  frames {n}; shared movement of all corners: sd x {st.stdev(cx):.3f}, sd y {st.stdev(cy):.3f} px; "
          f"range x {max(cx) - min(cx):.2f}, y {max(cy) - min(cy):.2f} px; first 10 % -> last 10 %: ({drift[0]:+.2f}, {drift[1]:+.2f}) px")
    print(f"  shared, fast part (frame-to-frame sd / sqrt 2): x {d1x:.3f}, y {d1y:.3f} px; "
          f"strongest frequency x {px[0]:.2f} Hz ({px[1]:.3f} px), y {py[0]:.2f} Hz ({py[1]:.3f} px)")
    print(f"  each corner on its own (larger of sd x, sd y after removing the shared part): "
          f"min {min(resid_sd):.3f}, median {st.median(resid_sd):.3f}, max {max(resid_sd):.3f} px")
