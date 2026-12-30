#!/bin/bash
# tools/windowspackage.sh VERSION FOLDER -- makes island2-VERSION-Windows-x64.zip and a zip with the symbols in FOLDER, on Linux with llvm-mingw.
set -eu
[ $# = 2 ] || { sed -n 2p "$0"; exit 1; }
version=$1; mkdir -p "$2"; out=$(cd "$2" && pwd); cd "$(dirname "$0")/.."
tools/llvm-mingw.sh
build=$PWD/build/package-windows-x64
cmake --preset windows-x64 -B "$build" -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build "$build"
tools=$PWD/build/llvm-mingw/bin; package=$build/package; name=island2-$version-Windows-x64
rm -rf "$package" "$out/$name.zip" "$out/$name-symbols.zip"; mkdir -p "$package/licenses"
"$tools/llvm-strip" -o "$package/island2.exe" "$build/island2.exe"
cp "$build/SDL3.dll" recomplauncher.json "$package/"      # the latter tells RecompLauncher how to start the game
cp LICENSE "$package/licenses/island2.txt"
cp third_party/README.md "$package/licenses/third_party.txt"
cp "$build/_deps/sdl3-src/LICENSE.txt" "$package/licenses/SDL3.txt"
# Only what every Windows 10 has, and SDL.
if "$tools/llvm-readobj" --coff-imports "$package/island2.exe" | sed -n 's/^  Name: //p' | grep -viE '^(SDL3|KERNEL32|USER32|api-ms-win-crt-[a-z0-9-]+)\.dll$'; then
    echo "The program needs these libraries"; exit 1
fi
(cd "$package" && cmake -E tar cf "$out/$name.zip" --format=zip -- *)
(cd "$build" && cmake -E tar cf "$out/$name-symbols.zip" --format=zip -- island2.exe)
echo "$out/$name.zip: $(stat -c %s "$out/$name.zip") bytes"
