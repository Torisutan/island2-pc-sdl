#!/bin/bash
# Runs a build of the game for tests, without a window on the real screen: Windows builds with tools/winerun.sh, those for Linux directly.
# usage: tools/run.sh <build folder> <folder of the game, a copy> <output folder> <seconds> [arguments...]
set -u
tools=$(dirname "$(realpath "$0")")
build=$1 game=$2 out=$(realpath -m "$3") seconds=$4
shift 4
mkdir -p "$out"
if [ -f "$build/island2.exe" ]; then
	cp "$build/island2.exe" "$build/SDL3.dll" "$game/"
	# Only the 64-bit program knows it; the other one ignores it.
	set -- "/size:${SIZE:-1280x1024}" "$@"
	SCREEN=640x480 PICTURES=30 exec "$tools/winerun.sh" "$game" "$out" "$seconds" island2.exe "$@"
fi
cp "$build/island2" "$game/"
cd "$game" || exit 1
# Everything the sanitizers can find, but for memory that is never given back: the game leaves that to the end of the program.
# They go on after a report, so that one run finds them all; test.sh and zones.sh fail if there is one.
rm -f "$out"/sanitizer.*
export ASAN_OPTIONS=${ASAN_OPTIONS:-detect_leaks=0:halt_on_error=0:log_path=$out/sanitizer:detect_stack_use_after_return=1:strict_string_checks=1:check_initialization_order=1:strict_init_order=1:detect_odr_violation=2}
export UBSAN_OPTIONS=${UBSAN_OPTIONS:-print_stacktrace=1:halt_on_error=0:log_path=$out/sanitizer}
# The size is the one that the Windows builds have in Wine, so that the pictures can be compared.
SDL_VIDEO_DRIVER=offscreen timeout -k 3 "$seconds" ./island2 "/size:${SIZE:-1280x1024}" "$@" > "$out/run.log" 2>&1
echo "exit code $?"
