import csv, sys, statistics as st
for path in sys.argv[1:]:
    by = {}
    for r in csv.DictReader(open(path)):
        if r['status'] != 'expected': continue
        by.setdefault(r['tag_id'], []).append((int(r['frame_index']), float(r['x0_px']), float(r['y0_px'])))
    print(path.split('/')[-3][-11:], path.split('/')[-2])
    for t in sorted(by):
        v = by[t]; n = len(v)
        q = max(1, n // 10)
        first = (st.mean(a[1] for a in v[:q]), st.mean(a[2] for a in v[:q])); last = (st.mean(a[1] for a in v[-q:]), st.mean(a[2] for a in v[-q:]))
        # residual sd after removing a straight-line drift in x and y over the frame index
        def detr(i):
            f = [a[0] for a in v]; y = [a[i] for a in v]; mf, my = st.mean(f), st.mean(y)
            b = sum((fi - mf) * (yi - my) for fi, yi in zip(f, y)) / sum((fi - mf) ** 2 for fi in f)
            return st.stdev([yi - (my + b * (fi - mf)) for fi, yi in zip(f, y)]), st.stdev(y)
        (rx, sx), (ry, sy) = detr(1), detr(2)
        print(f"  tag {t} corner 0: first 10 % ({first[0]:.1f}, {first[1]:.1f}) -> last 10 % ({last[0]:.1f}, {last[1]:.1f}) px; sd x {sx:.3f} -> {rx:.3f} and sd y {sy:.3f} -> {ry:.3f} px after removing a straight drift")
