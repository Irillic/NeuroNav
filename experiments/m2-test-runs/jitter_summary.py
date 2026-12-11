# Min / median / max of the "larger" column, and the largest combined and jump, from markers' jitter tables.
# Usage: python jitter_summary.py <markers txt> [...]
import sys, statistics as st
for path in sys.argv[1:]:
    larger, combined, jump = [], [], []
    for line in open(path):
        p = line.split()
        if len(p) == 11 and p[0].isdigit() and p[1].isdigit() and p[2].isdigit():
            larger.append(float(p[7])); combined.append(float(p[8])); jump.append(max(float(p[9]), float(p[10])))
    print(f"{path}\n  corners {len(larger)}; larger sd min {min(larger):.3f}, median {st.median(larger):.3f}, max {max(larger):.3f} px; "
          f"combined max {max(combined):.3f} px; largest jump {max(jump):.3f} px")
