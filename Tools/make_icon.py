"""Draws the Modular Stations Dock Fix icon: a station roof over rails with a locomotive docked under it, and a green
tick for the restored dock.

  python Tools/make_icon.py

Writes Docs/Images/icon-1080.png, Docs/Images/icon-512.png and Resources/Icon128.png through iconkit.
"""
import sys

sys.path.insert(0, r"D:\SFMod\Tools\Icons")
import iconkit  # noqa: E402
from iconkit import box, s  # noqa: E402

BACKGROUND_TOP = (30, 40, 56)
BACKGROUND_BOTTOM = (12, 16, 26)
RAIL = (120, 128, 142)
SLEEPER = (74, 62, 52)
STEEL = (250, 149, 73)
STEEL_DARK = (190, 102, 40)
LOCO = (214, 222, 232)
LOCO_DARK = (140, 150, 166)
WINDOW = (52, 74, 104)
TICK = (88, 214, 120)
TICK_EDGE = (30, 110, 56)


def main():
    image, draw = iconkit.canvas(BACKGROUND_TOP, BACKGROUND_BOTTOM)

    # Track: sleepers and two rails along the bottom.
    for x in range(40, 480, 44):
        draw.rounded_rectangle(box(x, 404, x + 26, 452), radius=s(4), fill=SLEEPER)
    for y in (412, 436):
        draw.rectangle(box(24, y, 488, y + 9), fill=RAIL)

    # Station: two posts and a roof.
    for x in (60, 424):
        draw.rectangle(box(x, 150, x + 28, 404), fill=STEEL)
        draw.rectangle(box(x + 18, 150, x + 28, 404), fill=STEEL_DARK)
    draw.polygon([(s(40), s(150)), (s(256), s(84)), (s(472), s(150))], fill=STEEL)
    draw.rectangle(box(40, 150, 472, 170), fill=STEEL_DARK)

    # Locomotive under the roof, nose to the right.
    draw.rounded_rectangle(box(110, 236, 380, 396), radius=s(14), fill=LOCO)
    draw.polygon([(s(380), s(236)), (s(410), s(300)), (s(410), s(396)), (s(380), s(396))], fill=LOCO_DARK)
    draw.rectangle(box(110, 372, 410, 396), fill=LOCO_DARK)
    for x in (140, 210, 280):
        draw.rounded_rectangle(box(x, 262, x + 50, 308), radius=s(6), fill=WINDOW)
    for x in (150, 230, 310, 380):
        iconkit.ellipse(draw, x, 400, 16, fill=LOCO_DARK)

    # Green tick in a disc, top right of the locomotive.
    iconkit.ellipse(draw, 372, 218, 70, fill=TICK, outline=TICK_EDGE, width=int(s(6)))
    draw.line([(s(336), s(220)), (s(362), s(248)), (s(410), s(188))], fill=(255, 255, 255), width=int(s(18)), joint="curve")

    iconkit.save(image, __file__)


if __name__ == "__main__":
    main()
