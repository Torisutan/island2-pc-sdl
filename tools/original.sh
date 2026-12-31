#!/bin/bash
# Runs the retail program in test mode, with the DLL of src/probe beside it. docs/TESTING.md says what the folder and the prefix need.
# usage: WINEPREFIX=<prefix> tools/original.sh <folder of the retail game> <'I:\LEGO Insel 2.exe'> <script of tests/> <output folder>
# ORIGINAL_OPTIONS=/zone:<number> starts in that zone.
set -e
if [ $# -ne 4 ]; then sed -n 2,4p "$0"; exit 2; fi
tools=$(cd "$(dirname "$0")" && pwd)
probe=$tools/../build/windows-x86-clang/dinput8.dll
if [ ! -f "$probe" ]; then echo "build the target probe first"; exit 2; fi
mkdir -p "$4"
cp "$probe" "$1/dinput8.dll"
cp "$3" "$1/script.txt"
DLLS="dinput8=n" PICTURES=1 WINEDEBUG=${WINEDEBUG:--all} "$tools/winerun.sh" "$1" "$4" "${SECONDS_LIMIT:-75}" "$2" /nomutex ${ORIGINAL_OPTIONS:-} /test:script.txt
sed 's/\r$//' "$1/test.log" > "$4/original.log"
tail -1 "$4/original.log" | grep -q '^end'
