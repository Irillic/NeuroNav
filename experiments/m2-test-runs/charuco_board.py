# ChArUco calibration board for printing (D-33): 10 x 7 squares of 25 mm, markers 18 mm,
# OpenCV dictionary DICT_5X5_100.
# Same layout as OpenCV 5.1's own generator (sources/apps/pattern-tools/generate_pattern.py,
# make_charuco_board), which OpenCV tests against cv.aruco.CharucoBoard:
#   - a square is black where column % 2 == row % 2, so the top-left square is black;
#   - every white square holds one marker, IDs counted row by row from the top-left, from 0;
#   - a marker is a black square with (bits + 2) cells across; a bit of 1 is a white cell.
# Standard library only: that generator needs numpy, which is not installed.
# Usage: python charuco_board.py <output.svg>    (an existing file is not replaced)
import gzip, json, os, sys
from datetime import date

COLS, ROWS = 10, 7
SQUARE_MM = 25.0
MARKER_MM = 18.0
DICT_NAME = 'DICT_5X5_100'
DICT_FILE = os.path.join(os.environ['USERPROFILE'], 'tools', 'opencv', 'sources', 'apps', 'pattern-tools',
                         DICT_NAME + '.json.gz')
PAGE_W, PAGE_H = 270.0, 188.0            # inside A4 landscape's printable area at Edge's default margins
LEFT = (PAGE_W - COLS * SQUARE_MM) / 2   # 10 mm
TOP = 9.0                                # room for one header line above the board

if len(sys.argv) != 2:
    sys.exit('Usage: python charuco_board.py <output.svg>')
out = sys.argv[1]
if os.path.exists(out):
    sys.exit(f'{out} exists; not replaced')

with gzip.open(DICT_FILE, 'rt', encoding='utf-8') as f:
    dictionary = json.load(f)
bits_across = dictionary['markersize']
white_squares = sum(1 for r in range(ROWS) for c in range(COLS) if c % 2 != r % 2)
if dictionary['nmarkers'] < white_squares:
    sys.exit(f'{DICT_NAME} has {dictionary["nmarkers"]} markers; the board needs {white_squares}')

cell = MARKER_MM / (bits_across + 2)
border = (SQUARE_MM - MARKER_MM) / 2
if border < 0.7 * cell:
    sys.exit(f'white border {border} mm is under 70 % of a marker cell ({cell:.3f} mm)')


def rect(x, y, w, h, fill):
    return f'    <rect x="{x:.4f}" y="{y:.4f}" width="{w:.4f}" height="{h:.4f}" fill="{fill}"/>'


def marker_grid(marker_id):
    """(bits + 2) x (bits + 2) cells, border included; 1 = white."""
    bits = dictionary[f'marker_{marker_id}']
    grid = [[0] * (bits_across + 2) for _ in range(bits_across + 2)]
    for i in range(bits_across):
        for j in range(bits_across):
            grid[i + 1][j + 1] = int(bits[i * bits_across + j])
    return grid


def white_runs(grid, mx, my):
    """White cells drawn as vertical and as horizontal runs, as OpenCV's generator does,
    so that no seam shows between neighbouring white cells."""
    size = len(grid)
    shapes = []
    for col in range(size):
        row = 0
        while row < size:
            start = row
            while row < size and grid[row][col]:
                row += 1
            if row > start:
                shapes.append(rect(mx + col * cell, my + start * cell, cell, (row - start) * cell, 'white'))
            row += 1
    for row in range(size):
        col = 0
        while col < size:
            start = col
            while col < size and grid[row][col]:
                col += 1
            if col > start:
                shapes.append(rect(mx + start * cell, my + row * cell, (col - start) * cell, cell, 'white'))
            col += 1
    return shapes


header = (f'ChArUco {COLS} x {ROWS} squares of {SQUARE_MM:g} mm, markers {MARKER_MM:g} mm, OpenCV {DICT_NAME} '
          f'IDs 0-{white_squares - 1}. Print at 100 %: 4 squares = 100.0 mm. Made {date.today().isoformat()}')
svg = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{PAGE_W:g}mm" height="{PAGE_H:g}mm" '
       f'viewBox="0 0 {PAGE_W:g} {PAGE_H:g}">',
       f'  <rect width="{PAGE_W:g}" height="{PAGE_H:g}" fill="white"/>',
       f'  <text x="{LEFT:g}" y="6" font-family="Arial, sans-serif" font-size="3">{header}</text>',
       '  <g shape-rendering="crispEdges">']
marker_id = 0
for r in range(ROWS):
    for c in range(COLS):
        x, y = LEFT + c * SQUARE_MM, TOP + r * SQUARE_MM
        if c % 2 == r % 2:
            svg.append(rect(x, y, SQUARE_MM, SQUARE_MM, 'black'))
        else:
            mx, my = x + border, y + border
            svg.append(rect(mx, my, MARKER_MM, MARKER_MM, 'black'))
            svg.extend(white_runs(marker_grid(marker_id), mx, my))
            marker_id += 1
svg += ['  </g>', '</svg>', '']

with open(out, 'x', encoding='utf-8', newline='\n') as f:
    f.write('\n'.join(svg))
print(header)
print(f'board {COLS * SQUARE_MM:g} x {ROWS * SQUARE_MM:g} mm on a {PAGE_W:g} x {PAGE_H:g} mm page; '
      f'{white_squares} markers (IDs 0-{marker_id - 1}), {COLS * ROWS - white_squares} black squares, '
      f'{(COLS - 1) * (ROWS - 1)} inner corners; marker cell {cell:.3f} mm, white border {border:g} mm')
print(f'written: {out}')
