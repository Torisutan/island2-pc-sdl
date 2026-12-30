#!/usr/bin/env python3
"""tools/launcherstart.py UNPACKED-PACKAGE GAME-FOLDER [OPTION...] -- starts a package as RecompLauncher does, with everything from its recomplauncher.json

It makes the folder recompdata in the package and starts the program with the options of the file and those given here. WINE=1 starts the Windows program with
Wine. The code at the end is that of the game.
"""
import json
import os
import pathlib
import subprocess
import sys

install, game = pathlib.Path(sys.argv[1]).resolve(), pathlib.Path(sys.argv[2]).absolute()
profile = json.loads((install / "recomplauncher.json").read_text(encoding="utf-8"))
data = install / "recompdata"
data.mkdir(exist_ok=True)
wine = "WINE" in os.environ
windows = os.name == "nt" or wine


def name(path):
    return "Z:" + str(path).replace("/", "\\") if wine else str(path)


def fill(text):
    return text.replace("{input:game}", name(game)).replace("{data}", name(data)).replace("{install}", name(install))


if not (game / profile["inputs"][0]["check"]["file"]).exists():
    sys.exit("This is not the game")
program = next(p for p in profile["start"]["program"] if p.endswith(".exe") == windows)
program = install / ("AppRun" if program.endswith(".AppImage") else program)
environment = dict(os.environ, RECOMPLAUNCHER="1", RECOMPLAUNCHER_DATA=name(data), RECOMPLAUNCHER_MODE="desktop")
environment.pop("APPIMAGE", None)
if not windows:
    environment.update(APPDIR=str(install), OWD=str(install), ARGV0="AppRun")
command = (["wine"] if wine else []) + [str(program)] + [fill(a) for a in profile["start"]["args"]] + sys.argv[3:]
sys.exit(subprocess.run(command, cwd=program.parent, env=environment, check=False).returncode)
