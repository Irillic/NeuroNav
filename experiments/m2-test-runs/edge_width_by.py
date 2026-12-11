# 10-90 % edge rise width (px) per tag and per edge side (top, right, bottom, left of the tag), frames 0-9,
# with the same profile method as edge_width.py; and each tag's centre in the picture.
# Usage: python edge_width_by.py <file.raw> <markers csv>
import sys, csv, math, statistics as st
raw, csvp = sys.argv[1], sys.argv[2]
W, H, REC = 3840, 2160, 8298496
rows = [r for r in csv.DictReader(open(csvp)) if r['status'] == 'expected' and int(r['frame_index']) < 10]
f = open(raw, 'rb'); cache = {}
def frame(k):
    if k not in cache:
        f.seek(4096 + k * REC + 4096); cache[k] = f.read(W * H)
    return cache[k]
def grey(px, x, y):
    xi, yi = int(x), int(y); fx, fy = x - xi, y - yi
    g = lambda a, b: (px[b*W+a] + px[b*W+a+1] + px[(b+1)*W+a] + px[(b+1)*W+a+1]) / 4
    return (g(xi,yi)*(1-fx)*(1-fy) + g(xi+1,yi)*fx*(1-fy) + g(xi,yi+1)*(1-fx)*fy + g(xi+1,yi+1)*fx*fy)
widths = {}; centres = {}
for r in rows:
    px = frame(int(r['frame_index']))
    c = [(float(r[f'x{i}_px']), float(r[f'y{i}_px'])) for i in range(4)]
    cx, cy = sum(p[0] for p in c)/4, sum(p[1] for p in c)/4
    centres.setdefault(r['tag_id'], []).append((cx, cy))
    half = 0.06 * math.dist(c[0], c[1])
    for i, side in enumerate(('top', 'right', 'bottom', 'left')):
        (ax, ay), (bx, by) = c[i], c[(i+1) % 4]
        for t in (0.3, 0.4, 0.5, 0.6, 0.7):
            mx, my = ax + t*(bx-ax), ay + t*(by-ay)
            nx, ny = -(by-ay), (bx-ax); n = math.hypot(nx, ny); nx, ny = nx/n, ny/n
            if (cx-mx)*nx + (cy-my)*ny > 0: nx, ny = -nx, -ny
            prof = [grey(px, mx + s*0.25*nx, my + s*0.25*ny) for s in range(int(-half*4), int(half*4)+1)]
            lo, hi = min(prof), max(prof)
            if hi - lo < 20: continue
            l10, l90 = lo + 0.1*(hi-lo), lo + 0.9*(hi-lo)
            i10 = next(k for k, v in enumerate(prof) if v >= l10); i90 = next(k for k, v in enumerate(prof) if v >= l90)
            widths.setdefault((r['tag_id'], side), []).append((i90 - i10) * 0.25)
print(f'{csvp}')
for tag in sorted(centres):
    cx = st.mean(p[0] for p in centres[tag]); cy = st.mean(p[1] for p in centres[tag])
    sides = '  '.join(f"{s} {st.median(widths[(tag, s)]):5.2f}" for s in ('top', 'right', 'bottom', 'left') if (tag, s) in widths)
    print(f'  tag {tag} centre ({cx:6.0f}, {cy:6.0f}) px; median width by side: {sides}')
