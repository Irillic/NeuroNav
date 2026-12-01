# Defocus blur at the fixed F1.6 aperture for the demo pen (D-27) and the working
# distance (D-28). Thin-lens model, ideal lens; the blur figure describes the image
# and is not a pass criterion.
# Inputs: 2.0 um pixels (RN-004 F2); 12 mm lens at F1.6, aperture fixed
# (Week_1_Progress.md:67; user, 2026-12-01). Units: mm and px; distances are from
# the camera along its viewing axis.
# Run from the repository root: python experiments/demo-pen-geometry/working_distance_blur.py

F, N, PIX = 12.0, 1.6, 0.002
LOW, UP = 80, 160      # D-27: lower tag level 80 mm, upper level 160 mm above the tip


def worst_blur(near, far):
    """Worst blur-circle diameter (px) over near..far with the focus that balances both ends."""
    focus = 2 * near * far / (near + far)
    return (F * F / N) * (focus - near) / (near * (focus - F)) / PIX, focus


def case(label, near, far):
    blur, focus = worst_blur(near, far)
    print(f"  {label:<44} tags at {near:.0f}-{far:.0f} mm ({far - near:.0f} mm deep): "
          f"focus {focus:.0f}, worst blur {blur:.1f} px; {near * PIX / F:.3f}-{far * PIX / F:.3f} mm/px; "
          f"20 mm tag {20 / (far * PIX / F):.0f}-{20 / (near * PIX / F):.0f} px")


print("1. Spacing between the levels: upper level 600-700 mm, lower level s farther")
for s in (0, 40, 80, 120):
    case(f"s = {s} mm", 600, 700 + s)

print("2. Reading A: the pen moves through the range during use (levels 80 mm apart)")
for d1, d2 in ((600, 700), (600, 800)):
    print(f" {d1 / 10:.0f}-{d2 / 10:.0f} cm measured to:")
    case("the upper level", d1, d2 + (UP - LOW))
    case("the lower level", d1 - (UP - LOW), d2)
    case("the tip", d1 - UP, d2 - LOW)

print("3. Reading B (assumed, D-28): mount fixed, upper level at 650 mm, small pen travel")
for travel in (0, 20, 50):
    case(f"pen travel {travel} mm", 650, 650 + travel + (UP - LOW))
