# Where does per-corner jitter come from? Three parts, per frame:
#  shared: all 16 corners together (camera or whole sheet moving)
#  tag:    one tag's 4 corners together, beyond the shared part (that patch of paper moving: flutter, bulge)
#  corner: what is left (noise in the picture and the detector)
# Also each tag's edge length over time (the paper moving towards or away from the camera changes it).
# Usage: python jitter_tags.py <markers csv> [...]
import csv, sys, math, statistics as st

for path in sys.argv[1:]:
    rows = [r for r in csv.DictReader(open(path)) if r['status'] == 'expected']
    pos = {}
    for r in rows:
        f = int(r['frame_index'])
        for c in range(4):
            pos.setdefault((r['tag_id'], c), {})[f] = (float(r[f'x{c}_px']), float(r[f'y{c}_px']))
    frames = sorted(set.intersection(*(set(v) for v in pos.values())))
    tags = sorted({k[0] for k in pos})
    mean = {k: (st.mean(v[f][0] for f in frames), st.mean(v[f][1] for f in frames)) for k, v in pos.items()}
    d = {k: [(pos[k][f][0] - mean[k][0], pos[k][f][1] - mean[k][1]) for f in frames] for k in pos}
    n = len(frames)
    shared = [(st.mean(d[k][i][0] for k in d), st.mean(d[k][i][1] for k in d)) for i in range(n)]
    print(path)
    for t in tags:
        ks = [(t, c) for c in range(4)]
        tagm = [(st.mean(d[k][i][0] for k in ks) - shared[i][0], st.mean(d[k][i][1] for k in ks) - shared[i][1]) for i in range(n)]
        corner = [max(st.stdev([d[k][i][0] - shared[i][0] - tagm[i][0] for i in range(n)]),
                      st.stdev([d[k][i][1] - shared[i][1] - tagm[i][1] for i in range(n)])) for k in ks]
        edge = [st.mean(math.dist(pos[(t, c)][f], pos[(t, (c + 1) % 4)][f]) for c in range(4)) for f in frames]
        print(f"  tag {t}: tag part sd x {st.stdev(a for a, _ in tagm):.3f}, y {st.stdev(b for _, b in tagm):.3f} px; "
              f"corner part (larger sd) {min(corner):.3f}-{max(corner):.3f} px; "
              f"edge length {st.mean(edge):.2f} px, sd {st.stdev(edge):.3f}, range {max(edge) - min(edge):.2f} px")
