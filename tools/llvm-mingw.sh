#!/bin/bash
# Downloads llvm-mingw, which builds the 64-bit Windows program on Linux (cmake/windows-x64.cmake), into build/llvm-mingw.
set -eu
cd "$(dirname "$0")/.."
version=20261215
sum=7f4e94c4c3a22644d55d161c15c3c0cb4aae2373a83af87e460bb8c0af7058be
name=llvm-mingw-$version-ucrt-ubuntu-22.04-x86_64
[ "$(cat build/llvm-mingw/version 2> /dev/null)" = "$version" ] && exit
mkdir -p build/download
file=build/download/$name.tar.xz
[ -f "$file" ] || { curl -sSfL --retry 3 -o "$file.part" "https://github.com/mstorsjo/llvm-mingw/releases/download/$version/$name.tar.xz" && mv "$file.part" "$file"; }
echo "$sum  $file" | sha256sum -c --quiet
rm -rf build/llvm-mingw
mkdir -p build/llvm-mingw
tar xf "$file" -C build/llvm-mingw --strip-components=1
echo "$version" > build/llvm-mingw/version
