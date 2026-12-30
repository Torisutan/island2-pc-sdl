#!/usr/bin/env python3
"""Draws the icon of the port: icon.png, and src/platform/windows64/island2.ico of it. A brick on an island, nothing from the game.

Both files are in the repository. Needs Pillow: tools/icon.py
"""
from pathlib import Path
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parent.parent
SCALE = 4
SIZE = 256 * SCALE


def box(*corners):
    return [corner * SCALE for corner in corners]


picture = Image.new("RGBA", (SIZE, SIZE))
draw = ImageDraw.Draw(picture)
draw.rounded_rectangle(box(8, 8, 247, 247), 48 * SCALE, fill="#3aa0dc")
draw.ellipse(box(34, 168, 222, 232), fill="#f2d27a")
draw.ellipse(box(54, 164, 202, 212), fill="#4caf50")
for x in (78, 136):
    draw.rectangle(box(x, 80, x + 42, 100), fill="#b71c1c")
    draw.ellipse(box(x, 70, x + 42, 90), fill="#ef5350")
draw.rounded_rectangle(box(60, 96, 196, 186), 6 * SCALE, fill="#d32f2f")
draw.rectangle(box(66, 100, 190, 108), fill="#ef5350")
picture = picture.resize((256, 256), Image.Resampling.LANCZOS)
picture.save(ROOT / "icon.png", optimize=True)
picture.save(ROOT / "src/platform/windows64/island2.ico", sizes=[(n, n) for n in (16, 24, 32, 48, 64, 256)])
