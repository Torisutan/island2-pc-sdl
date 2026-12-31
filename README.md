# island2-pc-sdl

<a href="https://recomplauncher.com"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

A platform independent port of *LEGO Island 2: The Brickster's Revenge* (PC, Silicon Dreams, 2001) for modern compilers, with SDL in place of the Windows and
DirectX 7 parts.

It is a fork of [Island-2](https://github.com/Shank-Mods/Island-2), a byte-matching decompilation by Shank-Mods (the commit is in `UPSTREAM`). That project keeps
the code identical with the original; this one is free to change it.

You need your own copy of the game. This repository contains no game data and no executables.

**[Download](https://github.com/Torisutan/island2-pc-sdl/releases/latest)** for Linux and Windows, or [build the package for Arch Linux](#arch-linux). How to start it is under [Playing](#playing).

![Pepper on LEGO Island](docs/images/island.jpg)

| | |
|---|---|
| ![The joust at the castle](docs/images/castle.jpg) | ![The race through the canyon](docs/images/canyon.jpg) |
| ![The flight in the biplane](docs/images/plane.jpg) | ![The ride on a dinosaur](docs/images/dinosaurs.jpg) |
| ![The asteroids](docs/images/asteroids.jpg) | ![The main menu](docs/images/menu.jpg) |

The same frames in the picture of the original (640 x 480, 4:3) and in that of the port on a wide screen (1920 x 1080, here made smaller):

| As the original | Wide |
|---|---|
| <img src="docs/images/before-island.jpg" alt="The island in 4:3" height="270"> | <img src="docs/images/wide-island.jpg" alt="The island in 16:9" height="270"> |
| <img src="docs/images/before-snakes.jpg" alt="The ride past the snakes in 4:3" height="270"> | <img src="docs/images/wide-snakes.jpg" alt="The ride past the snakes in 16:9" height="270"> |
| <img src="docs/images/before-plane.jpg" alt="The flight in the biplane in 4:3" height="270"> | <img src="docs/images/wide-plane.jpg" alt="The flight in the biplane in 16:9" height="270"> |
| <img src="docs/images/before-castle.jpg" alt="The catapult in 4:3" height="270"> | <img src="docs/images/wide-castle.jpg" alt="The catapult in 16:9" height="270"> |

All pictures are of the port on Linux with OpenGL, from its tests with the German edition. The game in them belongs to its owners.

- `src/`, `include/`: the game's code
- `src/platform/`: what is new: window, input, files, renderers, sound, music and movies
- `packaging/`: the files for Arch Linux
- `cmake/Sources.cmake`: the source files in the order of the original link, which is the order global objects are constructed in

## Building

On 64-bit Linux. Needed: Clang, CMake, Ninja and SDL 3. The preset `linux-gcc` takes GCC instead.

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

On Windows itself there is the preset `windows-msvc` for Visual C++. The CI builds it with strict warnings, but nobody has played with that program yet; the packages come from llvm-mingw.

`tools/appimage.sh` makes a package for Linux, meant for every system since Ubuntu 22.04. `tools/windowspackage.sh` makes the zip for Windows. GitHub Actions does both
for each pull request and keeps the results with the run.

### Arch Linux

`packaging/arch` has two packages. Only one of them can be installed at a time.

| Package | |
|---|---|
| `island2-pc-sdl` | the newest release |
| `island2-pc-sdl-git` | a nightly build: the state of `main` at the moment you build it. It may have faults that a release has not |

```
git clone https://github.com/Torisutan/island2-pc-sdl.git
cd island2-pc-sdl/packaging/arch/island2-pc-sdl      # or island2-pc-sdl-git
makepkg -si
```

They are not in the AUR. Both put `island2` into `/usr/bin` and into the menu. So that it finds the game, link its folder once, as under [Playing](#playing).

### For comparisons

A 32-bit Windows program with the original's DirectX 7, DirectMusic, DirectShow and Miles is there for comparisons. It needs Clang, LLD and the other LLVM tools, Wine
with its headers and 32-bit import libraries (on Arch Linux the packages `clang lld llvm cmake ninja wine`), and the `mss32.dll` of the game beside it:

```
cmake --preset windows-x86-clang
cmake --build --preset windows-x86-clang
```

## Playing

Put `island2` or the AppImage, or on Windows `island2.exe` and `SDL3.dll`, into the folder of the installed game, the one with `_data`, and start it there. If the folder of the
program has none of the game's files, it looks in the current one.

The program can also be in another folder than the game. Then either put the game, or a link to it, into the folder `Game` in `Documents/Games/LEGO Island 2`,

```
mkdir -p "$(xdg-user-dir DOCUMENTS)/Games/LEGO Island 2"
ln -s "/home/me/LEGO Island 2" "$(xdg-user-dir DOCUMENTS)/Games/LEGO Island 2/Game"
```

or name it each time: `island2 "/game:/home/me/LEGO Island 2"`.

For the movies, copy the folder `Movies` of the disc beside `_data`.

| Option | |
|---|---|
| `/game:<folder>` | where the game is |
| `/data:<folder>` | where saved games, settings, photos and logs go |
| `/renderer vulkan` | draws with Vulkan 1.1 and not OpenGL 3.3 |
| `/opengles` | draws with OpenGL ES 3.0 |
| `/aspect:4:3` | the picture of the original. Without it the picture is as wide as the screen; `/aspect:21:9` and the like give any other shape |
| `/nobetween` | shows only the 30 pictures per second that the game calculates |
| `/nomovies` | leaves the movies out and starts in a window |
| `/norestored` | leaves out the content that the makers had left out, see [below](#restored-content) |
| `/harder` | adds the obstacles that the makers had hidden: four more stingrays while diving, one more pterodactyl at the parachute training |
| `/levels` | adds the list of levels of the makers to the main menu, as `Debug`. Nothing can be saved then |

Saved games, settings, photos and logs are in `Documents/Games/LEGO Island 2`, so nothing is written into the folder of the game. `/data:<folder>` puts all of them into
another folder. The environment variable `RECOMPLAUNCHER_DATA` does the same; the option comes first.

The original keeps its saved games in `_data`. To go on with one, copy `Save00.lgo` and so on into `Saved Games` of that folder. It also works the other way round.

[RecompLauncher](https://recomplauncher.com) finds in `recomplauncher.json` how to start the game. The file is in every package. `tools/launchertest.py` checks it,
`tools/launcherstart.py` starts an unpacked package the way the launcher does.

If the game crashes, `crash.log` in the folder `logs` in there says where. Please add it to the issue.

### Restored content

The files of the game have texts, speech, music and objects that the retail game never uses. This program uses some of them, from your own copy of the game:

- The room of the developers. Once the story is finished, the portal on the rock in the sea of LEGO Island opens; the retail game wants a cheat for that.
- A second piece of music on LEGO Island, in turn with the first one, and an own sound for each trick with the skateboard.
- The ages of the people in the information centre.
- Speech: comments on pizzas thrown at the Brickster-Bots, the Brickster's jokes and taunts in the last fight, the radio before the asteroids, more of the mummy queen, and single
  lines while flying the biplane, fishing, whacking snakes and landing on Ogel.
- Messages in the biplane, the snake game and while fishing.
- A dolphin at Adventurers' Island.

`/norestored` turns all of it off. What was found and not used, because it would need new content or a guess about the story, is in [docs/RESTORED.md](docs/RESTORED.md).

Differences from the retail game are listed in [docs/DIVERGENCES.md](docs/DIVERGENCES.md).

## Status

An early version. Finished packages are under [Releases](https://github.com/Torisutan/island2-pc-sdl/releases).

- The game runs on 64-bit Linux and as a 64-bit Windows program, with sound effects, speech, music and movies. On real Windows only its start without the game has been tested; the rest was in Wine.
- The menu, a new game and the first scenes on the island work, and all 30 zones start. It is tested by programs and pictures more than by playing: nobody has played
  a zone through.
- In scripted tests the game does the same as the German retail program (in Wine), to the last bit: for a minute on the island, in the menus, and in the first seconds of each of the 30 zones.
- The renderers with OpenGL and Vulkan look the same as DirectX 7, but for a few pixels.
- Only the German edition has been tried. A joystick has not.
- The game calculates 30 frames per second, as it was made for, and shows as many pictures as the screen can: those in between are drawn from two frames.
- On a wide screen the picture is wide, with as many pixels as the screen has. That, too, has only been tried on virtual screens.
- Other systems come later.

Details: [docs/ROADMAP.md](docs/ROADMAP.md).

## Contributing

One branch for each feature, finished there, then a pull request into `main`: [CONTRIBUTING.md](CONTRIBUTING.md).

Bugs of the original are in [docs/BUGS.md](docs/BUGS.md), errors of the decompilation and differences between the editions in
[docs/DECOMPILATION.md](docs/DECOMPILATION.md). The other files in `docs/`, most of `tools/`, and `reccmp/`, `research/` and `calibration/` are those of the
decompilation. They stay so that its changes can be merged, but they describe the matching code and not this port.

## Tests

How to run them is in [docs/TESTING.md](docs/TESTING.md). The first three need the files of the game.

- `tools/test.sh`: plays the scripts in `tests/` and compares the state of the game in each frame with the references
- `tools/zones.sh`: starts each of the 30 zones, presses some keys and reports which crash
- `tools/pictures.py`: compares the pictures of two runs, such as those of OpenGL and DirectX 7
- `tools/filetest.sh`: files and their names in upper and lower case
- `tools/packagetest.sh FILE`: whether a package is complete, has nothing of the game, and starts
- The preset `linux-sanitize`: the game with the address and undefined behaviour sanitizers of Clang

## Licence

LGPL-3.0, like the decompilation. The code of other projects in `third_party/` has its own licences ([third_party/README.md](third_party/README.md)).
