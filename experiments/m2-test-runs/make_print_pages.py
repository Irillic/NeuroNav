# Wraps a print sheet (SVG in mm) in an HTML page with a fixed A4 page size and no scaling,
# so that Edge's print-to-PDF gives a PDF at true size.
# Usage: python make_print_pages.py <sheet.svg> <out.html> <page_w_mm> <page_h_mm> <left_mm> <top_mm>
import os, re, sys

svg_path, out, pw, ph, left, top = sys.argv[1], sys.argv[2], *map(float, sys.argv[3:7])
svg = open(svg_path, encoding='utf-8').read()
svg = re.sub(r'<\?xml[^>]*\?>\s*', '', svg, count=1)                 # the declaration is not allowed inside HTML
m = re.search(r'<svg[^>]*\swidth="([\d.]+)mm"\s+height="([\d.]+)mm"', svg)
if not m:
    sys.exit(f'{svg_path}: root width and height in mm not found')
w, h = float(m.group(1)), float(m.group(2))
if left + w > pw + 1e-6 or top + h > ph + 1e-6:
    sys.exit(f'{w} x {h} mm at ({left}, {top}) does not fit a {pw} x {ph} mm page')
page = f'''<!DOCTYPE html>
<html><head><meta charset="utf-8"><title>{os.path.basename(svg_path)}</title>
<style>
@page {{ size: {pw:g}mm {ph:g}mm; margin: 0; }}
html, body {{ margin: 0; padding: 0; width: {pw:g}mm; height: {ph:g}mm; overflow: hidden; }}
.sheet {{ position: absolute; left: {left:g}mm; top: {top:g}mm; width: {w:g}mm; height: {h:g}mm; }}
.sheet svg {{ display: block; }}
</style></head><body><div class="sheet">
{svg}
</div></body></html>
'''
with open(out, 'x', encoding='utf-8', newline='\n') as f:
    f.write(page)
print(f'{svg_path}: {w:g} x {h:g} mm at ({left:g}, {top:g}) mm on a {pw:g} x {ph:g} mm page -> {out}')
