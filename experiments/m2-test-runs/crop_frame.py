# Crop the tag area of frame k from a capture .raw (BayerRG8), 2x2-binned to grey, save as PNG; print levels.
import sys, csv, struct, zlib
raw, csvp, out, k = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4])
W, H, REC = 3840, 2160, 8298496
xs, ys = [], []
for r in csv.DictReader(open(csvp)):
    for i in range(4):
        xs.append(float(r[f'x{i}_px'])); ys.append(float(r[f'y{i}_px']))
m = 120
x0, x1 = max(0, int(min(xs)) - m) & ~1, min(W, int(max(xs)) + m) & ~1
y0, y1 = max(0, int(min(ys)) - m) & ~1, min(H, int(max(ys)) + m) & ~1
with open(raw, 'rb') as f:
    f.seek(4096 + k * REC)
    idx = struct.unpack('<q', f.read(8))[0]
    assert idx == k, idx
    f.seek(4096 + k * REC + 4096)
    px = f.read(W * H)
w, h = (x1 - x0) // 2, (y1 - y0) // 2
img = bytearray(w * h)
for j in range(h):
    r0 = (y0 + 2 * j) * W; r1 = r0 + W
    for i in range(w):
        c = x0 + 2 * i
        img[j * w + i] = (px[r0 + c] + px[r0 + c + 1] + px[r1 + c] + px[r1 + c + 1]) // 4
s = sorted(img)
p = lambda q: s[int(q * (len(s) - 1))]
print(f"{out}: crop x {x0}-{x1}, y {y0}-{y1}; grey levels p2 {p(0.02)}, p50 {p(0.5)}, p98 {p(0.98)}, max {s[-1]}; saturated(255) {s.count(255)} of {len(s)}")
rows = b''.join(b'\x00' + bytes(img[j * w:(j + 1) * w]) for j in range(h))
chunk = lambda t, d: struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xffffffff)
open(out, 'wb').write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 0, 0, 0, 0)) + chunk(b'IDAT', zlib.compress(rows, 6)) + chunk(b'IEND', b''))
