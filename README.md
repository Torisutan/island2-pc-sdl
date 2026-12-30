# island2-pc-sdl

The beginning of a platform independent port of *LEGO Island 2: The Brickster's Revenge* (PC, Silicon Dreams, 2001) for modern compilers, with SDL in
place of the Windows and DirectX parts.

It is a fork of [Island-2](https://github.com/Shank-Mods/Island-2), a byte-matching decompilation by Shank-Mods. That project keeps the code
identical with the original; this one is free to change it. The commit it is based on is in `UPSTREAM`.

You need your own copy of the game. This repository contains no game data and no executables.

## Status

**Not playable yet.** The whole game builds as a 32-bit Windows program that still uses the original's DirectX 7, DirectMusic, DirectShow
and Miles, and as a 64-bit Linux program that draws with OpenGL or Vulkan and has sound effects, speech and movies, but no music yet. Window, time and input come from SDL 3. With the files of the German edition it runs in Wine: menu, new game and the first scenes on the island work, and all 30 zones start. None has been
played through. In a scripted test the game does the same as the retail program, to the last bit, for the menu and nearly all of a minute on the island. Other
editions have not been tried. What comes next is in [docs/ROADMAP.md](docs/ROADMAP.md).

## Building

On Linux, for 32-bit Windows. Needed: Clang, LLD and the other LLVM tools, CMake, Ninja, and Wine with its headers and 32-bit import libraries (on Arch Linux
the packages `clang lld llvm cmake ninja wine`).

```
cmake --preset windows-x86-clang
cmake --build --preset windows-x86-clang
```

CMake downloads SDL 3. `island2.exe` and `SDL3.dll` in `build/windows-x86-clang` belong in the folder of the game, whose `mss32.dll` they need.

For 64-bit Linux, with OpenGL 3.3 or OpenGL ES 3.0, without music:

```
cmake --preset linux-clang
cmake --build --preset linux-clang
```

`island2` in `build/linux-clang` belongs in the folder of the game; the movies are found in the folder `Movies` of the disc, if that is copied beside `_data`. `/nomovies` starts it in a window, `/renderer vulkan` draws with Vulkan 1.1. The preset `linux-sanitize` adds the sanitizers of Clang.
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
