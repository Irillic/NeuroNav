# First-order geometry figures for the pen in "Physical Design Specification v0.1"
# with a Basler daA3840-45uc and a 12 mm lens. Ideal pinhole/thin lens, no distortion.
# Camera frame: Z down the optical axis (camera looks down), X sideways.
# Units: mm for lengths, px for image sizes, degrees for angles.
# Inputs: pixel 2.0 um, 3840 x 2160 (RN-004 F2); f = 12 mm; F1.6 (Evetar M12B1216W,
# Week_1_Progress.md:67). Everything else is a stated example value, not a design choice.
# Run from the repository root: python experiments/demo-pen-geometry/pen_spec_figures.py
import math

PIX = 0.002          # mm per pixel on the sensor
W, H = 3840, 2160
F = 12.0             # focal length, mm
BLUR_LIMIT_PX = 2    # same blur limit as RN-005 D5, for comparison only


def scale(d):
    """mm on the object per pixel at distance d (mm)."""
    return d * PIX / F


print("1. Scale and field of view (one camera)")
for d in (600, 650, 700, 800):
    s = scale(d)
    print(f"   {d} mm: {s:.3f} mm/px; field {W * s:.0f} x {H * s:.0f} mm")

print("\n2. Tag image size (AprilTag 36h11: 8 cells across the black square)")
for t in (15, 20, 25, 30):
    p6, p7 = t / scale(600), t / scale(700)
    print(f"   {t} mm tag: {p6:.0f} px ({p6 / 8:.0f} px/cell) at 600 mm;"
          f" {p7:.0f} px ({p7 / 8:.0f} px/cell) at 700 mm")


def blur_px(u, focus, n):
    """Blur-circle diameter in px for an object at u when focused at focus, f-number n."""
    c = (F * F / n) * abs(u - focus) / (u * (focus - F))
    return c / PIX


print("\n3. Defocus blur (px) when focused at 650 mm")
for n in (1.6, 2.8, 4.0, 8.0):
    row = ", ".join(f"{u}: {blur_px(u, 650, n):.1f}" for u in (550, 600, 700, 750, 800))
    print(f"   f/{n}: {row}")

print(f"\n   Sharp depth (blur <= {BLUR_LIMIT_PX} px) around 650 mm")
c_lim = BLUR_LIMIT_PX * PIX
for n in (1.6, 2.8, 4.0, 8.0):
    hyp = F * F / (n * c_lim) + F
    near = 650 * (hyp - F) / (hyp + 650 - 2 * F)
    far = 650 * (hyp - F) / (hyp - 650)
    print(f"   f/{n}: {near:.0f} to {far:.0f} mm ({far - near:.0f} mm deep);"
          f" light vs f/1.6: 1/{(n / 1.6) ** 2:.1f}")

print("\n4. Upright pen, one camera: image shift of upper plate relative to lower plate"
      " for 1 deg of tilt, at 650 mm")
print("   (RN-005 D2: one flat tag facing the camera changes by 0.034 px per 1 deg)")
for sp in (40, 80, 120):
    print(f"   plates {sp} mm apart: {sp * math.sin(math.radians(1)) / scale(650):.1f} px")

print("\n5. Upright pen: how far the lower plate appears shifted sideways from the upper"
      " plate, seen by a camera offset sideways by e (lower plate at 700 mm)")
for sp in (80, 120):
    vals = ", ".join(f"e={e}: {e * sp / 700:.0f} mm" for e in (0, 50, 100, 150))
    print(f"   plates {sp} mm apart: {vals}")


def tre_ratio(sp, tip_below_lower, a=20.0, t=20.0):
    """Fitzpatrick first-order TRE/FLE (isotropic FLE assumed; RN-005 F11).
    Fiducials: 16 tag corners. Two levels sp apart along the shaft; on each level
    two tags of side t centred at x = +-a. Tip on the shaft axis below the lower level."""
    pts = []
    for z in (0.0, sp):
        for xc in (-a, a):
            for dx in (-t / 2, t / 2):
                for dy in (-t / 2, t / 2):
                    pts.append((xc + dx, dy, z))
    n = len(pts)
    zc = sum(p[2] for p in pts) / n          # centroid; symmetric in x and y
    fx2 = sum(p[1] ** 2 + (p[2] - zc) ** 2 for p in pts) / n   # RMS dist from x axis
    fy2 = sum(p[0] ** 2 + (p[2] - zc) ** 2 for p in pts) / n   # from y axis
    fz2 = sum(p[0] ** 2 + p[1] ** 2 for p in pts) / n          # from z (shaft) axis
    dz = zc + tip_below_lower                 # tip distance from centroid along shaft
    d2 = (dz ** 2, dz ** 2, 0.0)              # tip lies on the shaft axis
    s = d2[0] / fx2 + d2[1] / fy2 + d2[2] / fz2
    return math.sqrt((1 + s / 3) / n)


print("\n6. Tip error / corner error (TRE/FLE), first order, tags 20 mm at +-20 mm")
print("   rows: plate spacing; columns: lower plate to tip")
print("   " + " " * 14 + "".join(f"{L:>8} mm" for L in (50, 100, 150)))
for sp in (40, 80, 120, 160):
    print(f"   {sp:>4} mm apart " + "".join(f"{tre_ratio(sp, L):>11.2f}" for L in (50, 100, 150)))
