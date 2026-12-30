#!/bin/bash
# Starts each zone on its own, presses the keys of tools/zones.txt there, and reports which crash or do not end.
# usage: ISLAND2_GAME=<folder of the installed game> tools/zones.sh [numbers of zones...]
# WORKERS=4 run at the same time, each with a copy of the game and of WINEPREFIX_TEMPLATE (optional), in ${TEST_OUTPUT:-build/tests}/zones.
# ISLAND2_BUILD=build/linux-clang tests another build than build/windows-x86-clang.
# ISLAND2_OPTIONS="/renderer vulkan" gives the game more options.
set -u
cd "$(dirname "$0")/.." || exit 1
: "${ISLAND2_GAME:?set it to the folder of the installed game}"
output=$(realpath -m "${TEST_OUTPUT:-build/tests}")/zones
build=${ISLAND2_BUILD:-build/windows-x86-clang}
workers=${WORKERS:-4}
# 22 and 23 are empty; 31 to 33 are the same as 2.
[ $# -gt 0 ] || set -- $(seq 0 21) $(seq 24 30) 34
mkdir -p "$output"
rm -f "$output"/zone*

work() {
	local worker=$1 folder=$output/game$1 zone log
	shift
	# Under another name first: half a copy, if this is stopped, would be missing files without anybody noticing.
	[ -d "$folder" ] || { rm -rf "$folder.part" && cp -r --reflink=auto "$ISLAND2_GAME" "$folder.part" && mv "$folder.part" "$folder"; } || return
	mkdir -p "$output/wine$worker"
	[ -z "${WINEPREFIX_TEMPLATE:-}" ] || [ -d "$output/wine$worker/prefix" ] || cp -r "$WINEPREFIX_TEMPLATE" "$output/wine$worker/prefix"
	cp tools/zones.txt "$folder/"
	for zone; do
		find "$folder" -maxdepth 1 \( -name 'test*.bmp' -o -name test.log -o -name crash.log \) -delete
		log=$folder/test.log
		tools/run.sh "$build" "$folder" "$output/wine$worker" "${SECONDS_LIMIT:-60}" /nomutex /nomovies ${ISLAND2_OPTIONS:-} "/zone:$zone" /test:zones.txt > /dev/null 2>&1
		{
			if [ -f "$folder/crash.log" ]; then
				echo "zone $zone: CRASHED after $(tail -n 1 "$log" | cut -d' ' -f1)"
				tools/crashlog.sh "$folder/crash.log" "$build" | head -9
			elif compgen -G "$output/wine$worker/sanitizer.*" > /dev/null; then
				echo "zone $zone: SANITIZER, $(grep -hE 'runtime error|ERROR: AddressSanitizer' "$output/wine$worker"/sanitizer.* | wc -l) reports"
				for report in "$output/wine$worker"/sanitizer.*; do cp "$report" "$output/zone$(printf %02d "$zone").$(basename "$report")"; done
			elif [ "$(tail -n 1 "$log" | tr -d '\r')" = end ]; then
				echo "zone $zone: ok$(grep -q "^2\." "$log" && echo ", went on to another zone")"
			else
				echo "zone $zone: DID NOT END, last frame: $(tail -n 1 "$log" | cut -c1-90)"
			fi
		} > "$output/zone$(printf %02d "$zone").txt"
		cp "$log" "$output/zone$(printf %02d "$zone").log"
		for picture in "$folder"/test*.bmp; do
			[ -f "$picture" ] && mv "$picture" "$output/zone$(printf %02d "$zone").$(basename "$picture")"
		done
	done
}

for ((worker = 0; worker < workers; worker++)); do
	mine=()
	for ((i = worker + 1; i <= $#; i += workers)); do
		mine+=("${!i}")
	done
	work $worker "${mine[@]}" &
done
wait
cat "$output"/zone??.txt
# Fails if a zone did.
! grep -qE "^zone [0-9]+: (CRASHED|DID NOT END|SANITIZER)" "$output"/zone??.txt
