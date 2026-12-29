#!/bin/bash
# Tests the names of files (src/platform/sdl/File.cpp) on this system. Needs SDL 3 and pkg-config.
set -eu
cd "$(dirname "$0")/.."
folder=$(mktemp -d)
trap 'rm -r "$folder"' EXIT
${CXX:-c++} -Wall -Wextra -fsanitize=address,undefined -g -Iinclude tools/filetest/main.cpp src/platform/sdl/File.cpp $(pkg-config --cflags --libs sdl3) -o "$folder/filetest"
mkdir -p "$folder"/game/_data/{Sounds/Speech,fx/more}
cd "$folder/game"
printf one > _data/Sounds/Speech/One.WAV
touch _data/fx/{c.app,B.APP,a.app,a.apple,a.mov,more/d.app}
"$folder/filetest"
[ "$(ls _data | grep -ci '^new.txt$')" = 1 ]
