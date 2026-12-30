#!/usr/bin/env python3
"""Compares the pictures of two runs of a test script. usage: pictures.py <folder> <folder> [<folder for pictures of the differences>]
Those show the first run, the second one and the difference, made brighter, side by side. Needs numpy and Pillow."""
import os, sys
from multiprocessing import Pool
import numpy
from PIL import Image

first, second = sys.argv[1:3]
output = sys.argv[3] if len(sys.argv) > 3 else None

def compare(name):
    if not os.path.exists(os.path.join(second, name)):
        return f"{name} is missing in {second}"
    a, b = (numpy.asarray(Image.open(os.path.join(folder, name)).convert("RGB")).astype(int) for folder in (first, second))
    if a.shape != b.shape:
        return f"{name} has another size"
    difference = abs(a - b).max(2)
    result = f"{name}: {(difference > 0).sum()} pixels differ, by {difference.max()} at most, {(difference > 8).sum()} by more than 8"
    if output and difference.any():
        os.makedirs(output, exist_ok=True)
        bright = numpy.repeat(numpy.minimum(difference * 8, 255)[:, :, None], 3, 2)
        Image.fromarray(numpy.hstack([a, b, bright]).astype("uint8")).save(os.path.join(output, name[:-4] + ".png"))
    return result

if __name__ == "__main__":
    names = sorted(n for n in os.listdir(first) if n.startswith(("test", "zone")) and n.endswith(".bmp"))
    with Pool(min(8, os.cpu_count() or 1)) as pool:
        for line in pool.imap(compare, names):
            print(line)
