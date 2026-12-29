#!/usr/bin/env python3
"""Compares the pictures of two runs of a test script. usage: pictures.py <folder> <folder> [<folder for pictures of the differences>]
Those show the first run, the second one and the difference, made brighter, side by side. Needs numpy and Pillow."""
import os, sys
import numpy
from PIL import Image

first, second = sys.argv[1:3]
output = sys.argv[3] if len(sys.argv) > 3 else None
for name in sorted(n for n in os.listdir(first) if n.startswith("test") and n.endswith(".bmp")):
    if not os.path.exists(os.path.join(second, name)):
        print(name, "is missing in", second)
        continue
    a, b = (numpy.asarray(Image.open(os.path.join(folder, name)).convert("RGB")).astype(int) for folder in (first, second))
    if a.shape != b.shape:
        print(name, "has another size")
        continue
    difference = abs(a - b).max(2)
    print(f"{name}: {(difference > 0).sum()} pixels differ, by {difference.max()} at most, {(difference > 8).sum()} by more than 8")
    if output and difference.any():
        os.makedirs(output, exist_ok=True)
        bright = numpy.repeat(numpy.minimum(difference * 8, 255)[:, :, None], 3, 2)
        Image.fromarray(numpy.hstack([a, b, bright]).astype("uint8")).save(os.path.join(output, name[:-4] + ".png"))
