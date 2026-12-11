import csv, sys, os, statistics as st
root = sys.argv[1]
csv_name = sys.argv[2] if len(sys.argv) > 2 else 'markers_subpix.csv'
for name in sorted(os.listdir(root)):
    p = os.path.join(root, name, csv_name)
    if not os.path.exists(p): continue
    rows = [r for r in csv.DictReader(open(p)) if r['tag_id'] == '0' and r['status'] == 'expected']
    x = st.mean(float(r['x0_px']) for r in rows); y = st.mean(float(r['y0_px']) for r in rows)
    x1 = st.mean(float(r['x1_px']) for r in rows); y1 = st.mean(float(r['y1_px']) for r in rows)
    import math
    ang = math.degrees(math.atan2(y1 - y, x1 - x))
    print(f"{name:20s} tag 0 corner 0 at ({x:8.2f}, {y:8.2f}) px, top edge angle {ang:7.3f} deg, frames {len(rows)}")
