import csv, sys, statistics as st
for path in sys.argv[1:]:
    rows = [r for r in csv.DictReader(open(path)) if r['tag_id'] == '0' and r['status'] == 'expected']
    xs = [float(r['x0_px']) for r in rows]; ys = [float(r['y0_px']) for r in rows]
    fr = [int(r['frame_index']) for r in rows]
    steps = [((xs[i]-xs[i-1])**2 + (ys[i]-ys[i-1])**2) ** 0.5 for i in range(1, len(xs)) if fr[i] == fr[i-1] + 1]
    print(path)
    print(f"  tag 0 corner 0: x {min(xs):.1f}..{max(xs):.1f}, y {min(ys):.1f}..{max(ys):.1f} px over {len(xs)} frames")
    print(f"  frame-to-frame step: median {st.median(steps):.2f} px, largest {max(steps):.2f} px")
    print("  every 45th frame (x, y):", [(fr[i], round(xs[i]), round(ys[i])) for i in range(0, len(xs), 45)])
