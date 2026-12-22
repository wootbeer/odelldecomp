#!/usr/bin/env python3
"""Draws the Android app's icon (android/app/src/main/res/mipmap-*): a fish of our own, none of the game's pictures.

  python3 tools/mkicon.py        needs Pillow
"""
import os
from PIL import Image, ImageDraw

RES = os.path.join(os.path.dirname(__file__), "..", "android", "app", "src", "main", "res")
SIZES = {"mdpi": 48, "hdpi": 72, "xhdpi": 96, "xxhdpi": 144, "xxxhdpi": 192}
N = 768     # drawn large, then made smaller


def draw():
    sea = Image.new("RGBA", (N, N))
    d = ImageDraw.Draw(sea)
    for y in range(N):
        t = y / N
        d.line([(0, y), (N, y)], fill=(int(40 - 30 * t), int(170 - 100 * t), int(215 - 85 * t), 255))
    d.ellipse([-120, 610, 480, 900], fill=(236, 206, 150, 255))
    d.ellipse([330, 640, 960, 940], fill=(222, 188, 130, 255))
    for x, h in ((96, 210), (150, 280), (204, 190)):        # coral
        d.rounded_rectangle([x, 680 - h, x + 36, 700], 18, fill=(232, 78, 92, 255))
    orange, dark, white = (255, 146, 30, 255), (24, 40, 70, 255), (255, 250, 240, 255)
    d.polygon([(560, 370), (724, 240), (690, 370), (724, 500)], fill=dark)
    d.polygon([(576, 370), (704, 268), (672, 370), (704, 472)], fill=orange)
    d.polygon([(290, 250), (400, 140), (520, 270)], fill=dark)
    d.polygon([(316, 254), (402, 170), (494, 270)], fill=orange)
    d.ellipse([118, 206, 602, 534], fill=dark)
    d.ellipse([134, 222, 586, 518], fill=orange)
    body = Image.new("L", (N, N))
    ImageDraw.Draw(body).ellipse([134, 222, 586, 518], fill=255)
    bands = Image.new("RGBA", (N, N))
    b = ImageDraw.Draw(bands)
    for x in (292, 446):
        b.rectangle([x - 12, 200, x + 64, 540], fill=dark)
        b.rectangle([x, 200, x + 52, 540], fill=white)
    sea.paste(bands, (0, 0), Image.composite(bands.getchannel("A"), Image.new("L", (N, N)), body))
    d.ellipse([190, 300, 266, 376], fill=white)
    d.ellipse([204, 316, 246, 358], fill=dark)
    d.arc([112, 372, 212, 452], 20, 100, fill=dark, width=12)
    for x, y, r in ((90, 220, 26), (130, 130, 18), (84, 66, 12)):
        d.ellipse([x - r, y - r, x + r, y + r], outline=white, width=7)
    mask = Image.new("L", (N, N))
    ImageDraw.Draw(mask).rounded_rectangle([0, 0, N - 1, N - 1], 150, fill=255)
    sea.putalpha(mask)
    return sea


def main():
    icon = draw()
    for name, n in SIZES.items():
        os.makedirs(os.path.join(RES, "mipmap-" + name), exist_ok=True)
        icon.resize((n, n), Image.LANCZOS).save(os.path.join(RES, "mipmap-" + name, "ic_launcher.png"), optimize=True)


if __name__ == "__main__":
    main()
