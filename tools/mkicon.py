#!/usr/bin/env python3
"""Draws the port's icon: a fish of our own, none of the game's pictures.

  python3 tools/mkicon.py        needs Pillow

Writes android/app/src/main/res (the icon in one piece for old versions, the sea and the fish apart for Android 8 and
later, which cut the shape themselves), res/odell.ico (Windows), res/odell.png (Linux) and src/sys/icon.h (the window).
"""
import math
import os
from PIL import Image, ImageDraw, ImageFilter

TOP = os.path.join(os.path.dirname(__file__), "..")
RES = os.path.join(TOP, "android", "app", "src", "main", "res")
DENSITY = {"mdpi": 1, "hdpi": 1.5, "xhdpi": 2, "xxhdpi": 3, "xxxhdpi": 4}
N = 1024    # drawn large, then made smaller
ORANGE, DARK, WHITE = (255, 146, 30, 255), (20, 36, 66, 255), (255, 250, 240, 255)


def branch(d, x, y, angle, length, width, colour):
    """a coral branch and the ones that grow from it"""
    x2, y2 = x + length * math.cos(angle), y - length * math.sin(angle)
    d.line([(x, y), (x2, y2)], fill=colour, width=int(width))
    for px, py in ((x, y), (x2, y2)):
        d.ellipse([px - width / 2, py - width / 2, px + width / 2, py + width / 2], fill=colour)
    if width > 16:
        for turn in (-0.5, 0.42):
            branch(d, x2, y2, angle + turn, length * 0.74, width * 0.76, colour)


def sea():
    im = Image.new("RGBA", (N, N))
    d = ImageDraw.Draw(im)
    for y in range(N):
        t = y / N
        d.line([(0, y), (N, y)], fill=(int(46 - 36 * t), int(184 - 118 * t), int(226 - 92 * t), 255))
    rays = Image.new("RGBA", (N, N))
    r = ImageDraw.Draw(rays)
    for x, w in ((250, 90), (470, 130), (730, 80)):
        r.polygon([(x, -10), (x + w, -10), (x + w * 2.4 - 330, 800), (x - 330, 800)], fill=(255, 255, 255, 38))
    im.alpha_composite(rays.filter(ImageFilter.GaussianBlur(14)))
    d = ImageDraw.Draw(im)
    branch(d, 800, 960, math.pi / 2 + 0.05, 150, 58, (232, 78, 92, 255))
    branch(d, 215, 980, math.pi / 2 - 0.05, 95, 42, (170, 84, 190, 255))
    d.ellipse([-260, 850, 640, 1240], fill=(238, 208, 152, 255))
    d.ellipse([400, 880, 1300, 1260], fill=(224, 190, 132, 255))
    return im


def fish():
    im = Image.new("RGBA", (N, N))
    d = ImageDraw.Draw(im)
    d.polygon([(740, 500), (962, 310), (912, 500), (962, 690)], fill=DARK, outline=DARK, width=30)
    d.polygon([(774, 500), (930, 360), (886, 500), (930, 640)], fill=ORANGE)
    d.polygon([(350, 340), (520, 160), (690, 380)], fill=DARK)
    d.polygon([(400, 340), (524, 208), (650, 370)], fill=ORANGE)
    d.polygon([(420, 680), (520, 820), (620, 660)], fill=DARK)
    d.polygon([(455, 680), (522, 774), (590, 660)], fill=ORANGE)
    d.ellipse([76, 256, 836, 744], fill=DARK)
    inside = Image.new("L", (N, N))
    ImageDraw.Draw(inside).ellipse([102, 282, 810, 718], fill=255)
    skin = Image.new("RGBA", (N, N), ORANGE)
    s = ImageDraw.Draw(skin)
    s.ellipse([40, 560, 880, 1000], fill=(240, 118, 16, 255))       # shade below
    for x in (352, 590):
        s.rectangle([x - 22, 0, x + 112, N], fill=DARK)
        s.rectangle([x, 0, x + 90, N], fill=WHITE)
    im.paste(skin, (0, 0), inside)
    d.ellipse([180, 386, 306, 512], fill=WHITE, outline=DARK, width=12)
    d.ellipse([208, 414, 278, 484], fill=DARK)
    d.ellipse([220, 422, 246, 448], fill=WHITE)
    d.arc([70, 484, 240, 616], 15, 95, fill=DARK, width=20)
    for x, y, r in ((92, 220, 38), (160, 112, 26), (66, 88, 17)):
        d.ellipse([x - r, y - r, x + r, y + r], outline=WHITE, width=11)
    return im


def small_fish(size, middle):
    """the fish, `size` of the picture wide, with its middle there"""
    n = int(N * size)
    im = Image.new("RGBA", (N, N))
    im.alpha_composite(fish().resize((n, n), Image.LANCZOS), (int(N * middle[0] - n / 2), int(N * middle[1] - n / 2)))
    return im


def whole():
    im = sea()
    im.alpha_composite(small_fish(0.92, (0.5, 0.46)))
    mask = Image.new("L", (N, N))
    ImageDraw.Draw(mask).rounded_rectangle([0, 0, N - 1, N - 1], 200, fill=255)
    im.putalpha(mask)
    return im


def save(im, n, *path):
    p = os.path.join(TOP, *path)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    im.resize((n, n), Image.LANCZOS).save(p, optimize=True)


def main():
    icon, back, front = whole(), sea(), small_fish(0.62, (0.5, 0.49))
    for name, k in DENSITY.items():
        folder = os.path.join(os.path.relpath(RES, TOP), "mipmap-" + name)
        save(icon, int(48 * k), folder, "ic_launcher.png")
        save(back.convert("RGB"), int(108 * k), folder, "ic_launcher_background.png")
        save(front, int(108 * k), folder, "ic_launcher_foreground.png")
    save(icon, 256, "res", "odell.png")
    sizes = [16, 20, 24, 32, 40, 48, 64, 128, 256]
    each = [icon.resize((n, n), Image.LANCZOS) for n in sizes]
    each[-1].save(os.path.join(TOP, "res", "odell.ico"), sizes=[(n, n) for n in sizes], append_images=each[:-1])
    n = 64
    raw = icon.resize((n, n), Image.LANCZOS).tobytes()
    with open(os.path.join(TOP, "src", "sys", "icon.h"), "w") as f:
        f.write("/* made by tools/mkicon.py: the window's icon, RGBA */\n#define ICON_SIZE %d\n" % n)
        f.write("static const unsigned char icon_rgba[ICON_SIZE * ICON_SIZE * 4] = {\n")
        for i in range(0, len(raw), 32):
            f.write(",".join(map(str, raw[i:i + 32])) + ",\n")
        f.write("};\n")


if __name__ == "__main__":
    main()
