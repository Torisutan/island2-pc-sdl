# island2-pc-sdl

The beginning of a platform independent port of *LEGO Island 2: The Brickster's Revenge* (PC, Silicon Dreams, 2001) for modern compilers, with SDL in
place of the Windows and DirectX parts.

It is a fork of [Island-2](https://github.com/Shank-Mods/Island-2), a byte-matching decompilation by Shank-Mods. That project keeps the code
identical with the original; this one is free to change it. The commit it is based on is in `UPSTREAM`.

You need your own copy of the game. This repository contains no game data and no executables.

## Status

**Not playable yet.** The whole game compiles and links as a 32-bit Windows program that still uses the original's DirectX 7, DirectInput, DirectMusic
and Miles. It has not been run with the game's files. What comes next is in [docs/ROADMAP.md](docs/ROADMAP.md).

## Building

On Linux, for 32-bit Windows. Needed: Clang, LLD and the other LLVM tools, CMake, Ninja, and Wine with its headers and 32-bit import libraries (on Arch Linux
the packages `clang lld llvm cmake ninja wine`).

```
cmake --preset windows-x86-clang
cmake --build --preset windows-x86-clang
```

`build/windows-x86-clang/island2.exe` belongs in the folder of the game, whose `mss32.dll` it needs.

## Documents

- [docs/ROADMAP.md](docs/ROADMAP.md): the steps and their state
- [docs/DIVERGENCES.md](docs/DIVERGENCES.md): every difference from the retail game
- [docs/BUGS.md](docs/BUGS.md): bugs of the original
- [CONTRIBUTING.md](CONTRIBUTING.md): rules for the code

The other files in `docs/`, and `tools/`, `reccmp/`, `research/` and `calibration/`, are those of the decompilation. They stay so that its changes can be merged, but
they describe the matching code and not this port.

LGPL-3.0, like the decompilation.
