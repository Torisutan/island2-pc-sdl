# island2-pc-sdl

The beginning of a platform independent port of *LEGO Island 2: The Brickster's Revenge* (PC, Silicon Dreams, 2001) for modern compilers, with SDL in
place of the Windows and DirectX parts.

It is a fork of [Island-2](https://github.com/Shank-Mods/Island-2), a byte-matching decompilation by Shank-Mods. That project keeps the code
identical with the original; this one is free to change it. The commit it is based on is in `UPSTREAM`.

You need your own copy of the game. This repository contains no game data and no executables.

## Status

**Not finished yet.** The game builds as a 64-bit program for Linux and Windows that draws with OpenGL or Vulkan and has sound effects, speech, music and movies.
Window, time and input come from SDL 3. A 32-bit Windows program still uses the original's DirectX 7, DirectMusic, DirectShow and Miles; the others are compared with it.
With the files of the German edition the menu, a new game and the first scenes on the island work, and all 30 zones start. The Windows programs have only run in Wine so far. No zone has been
played through. In a scripted test the game does the same as the retail program, to the last bit, for the menu and nearly all of a minute on the island. Other
editions have not been tried. What comes next is in [docs/ROADMAP.md](docs/ROADMAP.md).

## Building

For 64-bit Linux, with Clang, CMake, Ninja and SDL 3 (`linux-gcc` takes GCC instead):

```
cmake --preset linux-clang
cmake --build --preset linux-clang
```

For 64-bit Windows, on Linux with llvm-mingw, which the first line downloads:

```
tools/llvm-mingw.sh
cmake --preset windows-x64
cmake --build --preset windows-x64
```

On Windows itself the preset `windows-msvc` is for Visual C++. So far it is only tried in the CI.

`island2` from `build/linux-clang`, or `island2.exe` and `SDL3.dll` from `build/windows-x64`, belong in the folder of the installed game, the one with `_data`; an AppImage too. Elsewhere, `/game:<folder>` says where the game is. The movies are found in the folder `Movies` of the disc,
if that is copied beside `_data`. `/nomovies` starts it in a window, `/renderer vulkan` draws with Vulkan 1.1 and not OpenGL 3.3 or ES 3.0. The preset `linux-sanitize` adds the sanitizers of Clang.

`tools/appimage.sh` and `tools/windowspackage.sh` make the packages of a release.

The 32-bit Windows program for comparisons needs Clang, LLD and the other LLVM tools, and Wine with its headers and 32-bit import libraries (on Arch Linux the packages
`clang lld llvm cmake ninja wine`). It needs the `mss32.dll` of the game beside it:

```
cmake --preset windows-x86-clang
cmake --build --preset windows-x86-clang
```

[docs/TESTING.md](docs/TESTING.md) tells how to run it.

## Documents

- [docs/ROADMAP.md](docs/ROADMAP.md): the steps and their state
- [docs/DIVERGENCES.md](docs/DIVERGENCES.md): every difference from the retail game
- [docs/BUGS.md](docs/BUGS.md): bugs of the original
- [docs/DECOMPILATION.md](docs/DECOMPILATION.md): errors of the decompilation, and differences between the editions
- [CONTRIBUTING.md](CONTRIBUTING.md): rules for the code

The other files in `docs/`, and `tools/`, `reccmp/`, `research/` and `calibration/`, are those of the decompilation. They stay so that its changes can be merged, but
they describe the matching code and not this port.

LGPL-3.0, like the decompilation.
