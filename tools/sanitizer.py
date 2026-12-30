#!/usr/bin/env python3
"""Counts the reports of the sanitizers by their place in the sources.

usage: tools/sanitizer.py <output folder of a test>
"""
import collections
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.realpath(__file__))) + "/"


def main():
    counts = collections.Counter()
    for name in glob.glob(sys.argv[1] + "/**/*sanitizer.*", recursive=True):
        with open(name, errors="replace") as file:
            text = file.read()
        for place, what in re.findall(r"^(\S+?:\d+):\d+: runtime error: (.*)$", text, re.M):
            what = re.sub(r"-?\d{3,}", "N", re.sub(r"0x[0-9a-f]+", "ADDRESS", what))
            counts[place.replace(ROOT, ""), what[:110]] += 1
        for report in re.finditer(r"ERROR: AddressSanitizer: (\S+).*?(?=^=====|\Z)", text, re.M | re.S):
            calls = [call for call in re.findall(r"#\d+ \S+ in (\S+).*? (" + re.escape(ROOT) + r"\S+)", report[0]) if "/linux/Runtime" not in call[1]]
            where = calls[0][0] + " " + calls[0][1].replace(ROOT, "") if calls else report[0][:150]
            located = re.search(r"is located .*", report[0])
            counts[report[1], where + (" | " + located[0][:130] if located else "")] += 1
    for (place, what), count in sorted(counts.items()):
        print(count, place, what)


if __name__ == "__main__":
    main()
