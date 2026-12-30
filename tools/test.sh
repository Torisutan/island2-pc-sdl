#!/bin/bash
# Runs the scripts in tests/ with a copy of the game each, all at the same time, and compares the states of the game with the references.
# usage: ISLAND2_GAME=<folder of the installed game> tools/test.sh [--update] [names of tests...]
# ISLAND2_BUILD=build/linux-clang tests another build than build/windows-x86-clang.
# ISLAND2_OPTIONS="/renderer vulkan" gives the game more options.
# Pictures, logs and copies stay in ${TEST_OUTPUT:-build/tests}. docs/TESTING.md has the details.
set -u
cd "$(dirname "$0")/.." || exit 1
: "${ISLAND2_GAME:?set it to the folder of the installed game}"
update=0
[ "${1:-}" = --update ] && update=1 && shift
output=$(realpath -m "${TEST_OUTPUT:-build/tests}")
build=${ISLAND2_BUILD:-build/windows-x86-clang}
[ $# -gt 0 ] || set -- $(basename -s .txt tests/*.txt)

run() {
	local name=$1 folder=$output/$1/game log=$output/$1/game/test.log
	mkdir -p "$output/$name"
	[ -d "$folder" ] || cp -r --reflink=auto "$ISLAND2_GAME" "$folder"
	find "$folder" -maxdepth 1 \( -name 'test*.bmp' -o -name test.log -o -name crash.log \) -delete
	cp "tests/$name.txt" "$folder/"
	tools/run.sh "$build" "$folder" "$output/$name" "${SECONDS_LIMIT:-80}" /nomutex /nomovies ${ISLAND2_OPTIONS:-} "/test:$name.txt" > /dev/null
	if [ -f "$folder/crash.log" ]; then
		echo "$name: CRASHED"
		tools/crashlog.sh "$folder/crash.log" "$build" | head -12
		return 1
	fi
	if compgen -G "$output/$name/sanitizer.*" > /dev/null; then
		echo "$name: SANITIZER, $(grep -hE 'runtime error|ERROR: AddressSanitizer' "$output/$name"/sanitizer.* | wc -l) reports, see tools/sanitizer.py $output/$name"
		return 1
	fi
	sed -i 's/\r$//' "$log"
	if [ "$(tail -n 1 "$log")" != end ]; then
		echo "$name: NOT FINISHED, last: $(tail -n 1 "$log")"
		return 1
	fi
	# Every 25th frame is enough to see where two runs part.
	grep -E '^[0-9]+\.[0-9]*(00|25|50|75) ' "$log" > "$output/$name/states"
	if [ $update = 1 ]; then
		cp "$output/$name/states" "tests/$name.states"
		echo "$name: reference written"
	elif cmp -s "$output/$name/states" "tests/$name.states"; then
		echo "$name: same ($(wc -l < "$log") lines of log)"
	else
		echo "$name: DIFFERENT, first:"
		diff "tests/$name.states" "$output/$name/states" | grep '^[<>]' | sort -s -t' ' -k2,2V | head -2
		return 1
	fi
}

running=()
for name; do
	run "$name" &
	running+=($!)
done
failed=0
for process in "${running[@]}"; do
	wait "$process" || failed=1
done
exit $failed
