#!/bin/bash
# Runs a Windows build of the game with Wine on a virtual screen and saves pictures of it. Nothing appears on the real screen.
# usage: tools/winerun.sh <folder of the game> <output folder> <seconds> [program] [arguments...]
# The game's folder gets files from the game (settings, logs), so use a copy. PICTURES=5 is the seconds between two pictures.
# SCREEN=640x480 is the size of the screen.
# DLLS="dinput8=n" is added to WINEDLLOVERRIDES.
# KEYS="20:Return 25:Up:3" presses keys: at second 20, and at 25 for 3 seconds (see xkeys.py).
set -u
tools=$(dirname "$(realpath "$0")")
game=$1 out=$(realpath -m "$2") seconds=$3 program=${4:-island2.exe}
size=${SCREEN:-1024x768}
shift $(($# < 4 ? $# : 4))
mkdir -p "$out"
export WINEPREFIX=${WINEPREFIX:-$out/prefix} WINEDLLOVERRIDES="mscoree,mshtml=;winemenubuilder.exe=d${DLLS:+;$DLLS}" WINEDEBUG=${WINEDEBUG:--all}
unset WAYLAND_DISPLAY
rm -f "$out/display"
Xvfb -displayfd 3 -screen 0 ${size}x24 +extension GLX > "$out/xvfb.log" 2>&1 3> "$out/display" &
screen=$!
trap 'wineserver -k 2> /dev/null; kill $screen 2> /dev/null' EXIT
until [ -s "$out/display" ]; do sleep 0.1; kill -0 $screen || exit 1; done
export DISPLAY=:$(cat "$out/display") XDG_RUNTIME_DIR="$out" LIBGL_ALWAYS_SOFTWARE=${SOFTWARE:-1}
# No sound on the real sound card.
printf 'pcm.!default { type null }\nctl.!default { type null }\nseq.default { type hw }\n' > "$out/asound.conf"
export ALSA_CONFIG_PATH="$out/asound.conf" PULSE_SERVER=none
[ -d "$WINEPREFIX" ] || wineboot -i > /dev/null 2>&1
# A crash ends the program and leaves the calls in run.log.
wine reg add 'HKCU\Software\Wine\WineDbg' /v ShowCrashDialog /t REG_DWORD /d 0 /f > /dev/null 2>&1
rm -f "$out"/picture*.png
cd "$game" || exit 1
timeout "$seconds" wine "$program" "$@" > "$out/run.log" 2>&1 &
run=$!
read -ra keys <<< "${KEYS:-}"
[ ${#keys[@]} -eq 0 ] || python3 "$tools/xkeys.py" "${keys[@]}" 2> "$out/keys.log" &
every=${PICTURES:-5}
ffmpeg -loglevel error -f x11grab -framerate 5 -video_size $size -i "$DISPLAY" -t "$seconds" -vf "fps=1/$every" "$out/picture%03d.png" < /dev/null 2> "$out/ffmpeg.log" &
recorder=$!
wait $run
echo "exit code $?"
sleep 1
kill -INT $recorder 2> /dev/null
wait $recorder 2> /dev/null
exit 0
