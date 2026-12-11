# 10-90 % edge rise width (px, full-resolution image) across the outer edges of each tag found, frames 0-9.
import sys, csv, math, os, statistics as st
raw, csvp = sys.argv[1], sys.argv[2]
W, H, REC = 3840, 2160, 8298496
rows = [r for r in csv.DictReader(open(csvp)) if r['status'] == 'expected' and int(r['frame_index']) < 10]
f = open(raw, 'rb'); cache = {}
def frame(k):
    if k not in cache:
        f.seek(4096 + k * REC + 4096); cache[k] = f.read(W * H)
    return cache[k]
def grey(px, x, y):  # bilinear on a 2x2-box-averaged Bayer image
    xi, yi = int(x), int(y); fx, fy = x - xi, y - yi
    g = lambda a, b: (px[b*W+a] + px[b*W+a+1] + px[(b+1)*W+a] + px[(b+1)*W+a+1]) / 4
    return (g(xi,yi)*(1-fx)*(1-fy) + g(xi+1,yi)*fx*(1-fy) + g(xi,yi+1)*(1-fx)*fy + g(xi+1,yi+1)*fx*fy)
widths, lows, highs = [], [], []
for r in rows:
    px = frame(int(r['frame_index']))
    c = [(float(r[f'x{i}_px']), float(r[f'y{i}_px'])) for i in range(4)]
    cx, cy = sum(p[0] for p in c)/4, sum(p[1] for p in c)/4
    edge = math.dist(c[0], c[1]); half = 0.06 * edge   # about half a cell on each side of the edge
    for i in range(4):
        (ax, ay), (bx, by) = c[i], c[(i+1) % 4]
        for t in (0.3, 0.4, 0.5, 0.6, 0.7):
            mx, my = ax + t*(bx-ax), ay + t*(by-ay)
            nx, ny = -(by-ay), (bx-ax); n = math.hypot(nx, ny); nx, ny = nx/n, ny/n
            if (cx-mx)*nx + (cy-my)*ny > 0: nx, ny = -nx, -ny     # normal points outwards (to the white margin)
            prof = [grey(px, mx + s*0.25*nx, my + s*0.25*ny) for s in range(int(-half*4), int(half*4)+1)]
            lo, hi = min(prof), max(prof); lows.append(lo); highs.append(hi)
            if hi - lo < 20: continue
            l10, l90 = lo + 0.1*(hi-lo), lo + 0.9*(hi-lo)
            i10 = next(k for k, v in enumerate(prof) if v >= l10); i90 = next(k for k, v in enumerate(prof) if v >= l90)
            widths.append((i90 - i10) * 0.25)
print(f"{os.path.basename(os.path.dirname(os.path.abspath(csvp)))}: {len(widths)} edge profiles; 10-90 % rise width median {st.median(widths):.2f} px "
      f"(p10 {sorted(widths)[len(widths)//10]:.2f}, p90 {sorted(widths)[9*len(widths)//10]:.2f}); "
      f"black {st.median(lows):.0f}, white {st.median(highs):.0f} of 255; cell {0.125*st.median([math.dist((float(r['x0_px']),float(r['y0_px'])),(float(r['x1_px']),float(r['y1_px']))) for r in rows]):.1f} px")
