#!/bin/bash
# tools/packagetest.sh FILE -- a package for Linux (.AppImage) or Windows (.zip, in Git Bash or with Wine): is it complete, without anything of the game,
# and does it start and say what is missing?
set -eu
file=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT; mkdir "$work/start"; cd "$work"
wine=
case $file in
    *.AppImage)
        "$file" --appimage-extract > /dev/null; mv squashfs-root package
        program=AppRun licenses=usr/share/licenses others="usr/bin/island2 island2.desktop island2.png .DirIcon" foreign='exe|dll';;
    *.zip)
        mkdir package; (cd package; cmake -E tar xf "$file")
        export MSYS_NO_PATHCONV=1       # options such as /renderer are not paths
        [ "$(uname -s)" != Linux ] || wine=wine
        program=island2.exe licenses=licenses others=SDL3.dll foreign='pdb|lib';;
    *) echo "What is $file?"; exit 1;;
esac
(cd package; find . | sort)
for name in $program $licenses/island2.txt $licenses/third_party.txt $licenses/SDL3.txt $others; do
    [ -s "package/$name" ] || { echo "$name is missing"; exit 1; }
done
if find package | grep -iE "(\.(bob|bod|msh|tga|mpg|wav|sgt|dls|$foreign)|mss32\.dll)\$"; then echo "These do not belong into the package"; exit 1; fi

# Without the game it says so and ends with 1, and leaves nothing behind.
start() { # folder to start in, text to find, options
    local folder=$1 text=$2 result=0; shift 2
    (cd "$folder"; env -u APPIMAGE SDL_VIDEO_DRIVER=dummy SDL_AUDIO_DRIVER=dummy timeout 60 $wine "$work/package/$program" "$@") > output.txt 2>&1 || result=$?
    [ $result = 1 ] && grep -q "$text" output.txt || { cat output.txt; echo "It ended with $result"; exit 1; }
}
start start "files of LEGO Island 2 are missing" /test:none
[ -z "$(ls -A start)" ] || { echo "It wrote something into the current folder:"; ls -A start; exit 1; }
start start "not the folder of LEGO Island 2" /test:none "/game:no such folder"
echo "package: ok"
