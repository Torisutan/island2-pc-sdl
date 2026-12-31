# Tests

`ISLAND2_GAME=<folder of the installed game> tools/test.sh` plays the scripts in `tests/` with Wine on a virtual screen and compares the states of the game
with the references beside them. `--update` writes new references: do that only if a change of the behaviour is meant. The references belong to the files
of the German edition; whether other editions give the same states is not known.

They show that the port still behaves as it did, not that it behaves like the original. That needs a run of the retail program for comparison.

## Test mode

`island2.exe /nomutex /nomovies /test:<script>`:

- The clock advances by 1/30 of a second per frame, however long the frame takes.
- The random numbers start anew, with the same seed, in each zone.
- Keyboard, mouse and joystick are ignored, the script presses the keys and moves the mouse.
- The turning picture while loading is left out, and only frames with a picture are shown.

A script has lines `<zone>.<frame> <command>`. Zones are counted as they are entered: 1 is the main menu. The commands:

| Command | |
|---|---|
| `key <name> <frames>` | holds a key; the names are those in `SDPad.cpp` |
| `mouse <right>,<down> <frames>` | moves the mouse by that much in each frame |
| `button <number> <frames>` | holds a button of the mouse: 0 left, 1 right, 2 middle |
| `picture` | saves `test<zone>.<frame>.bmp` |
| `dump` | writes all objects to the log |
| `random` | writes who asks for random numbers in this frame; frame 0 begins with the loading of the zone |
| `scene` | writes the commands of the cutscene that plays |
| `set <variable>,<value>` | sets a variable of the game |
| `place <x>,<y>,<z>` | puts the player there |
| `story <step>` | goes to a step of the story, 0 to 71, as the list of levels in the menu does; the game then changes to its zone. 68 is the end of the story |
| `quit` | ends the program |

`test.log` gets a line for each frame: a hash of the game's variables, the number of objects, a hash of their names, positions and flags, the
position of the player, and the state of the random numbers.

A test shows the game without the restored content ([RESTORED.md](RESTORED.md)), as the references are from the original. `/restored` turns it on; `test.log` then also has the lines that
are said and the messages that are shown.

## All zones

`ISLAND2_GAME=<folder> tools/zones.sh [numbers]` starts each zone with `/zone:<number>`, presses some keys there and reports which crash. It shows nothing
about whether a zone is right; the pictures in `build/tests/zones` are for looking at.

The logs stay there too, as `zone<number>.log`, so two builds can be compared.

## 64-bit Windows

`ISLAND2_BUILD=build/windows-x64` tests that program in Wine, with OpenGL calculated by the processor. State on 2026-12-30: the three tests and all zones have the same states as on
Linux and with DirectX in all frames, the three tests also with `ISLAND2_OPTIONS="/renderer vulkan"`. In the pictures of the tests at most 265 of 1.3 million pixels differ by more than 8 from those of DirectX, in the
zones at most 959. Wine takes a virtual screen for one of 1280 x 1024 whatever its size, so look at full screen with `SCREEN=1280x1024 tools/winerun.sh`.

## Widescreen

A test has a picture of 4:3, whatever the screen. `ISLAND2_OPTIONS=/aspect:16:9` makes it wide. The states then differ from the references, because more is in view
([DIVERGENCES.md](DIVERGENCES.md)); in `island.txt` the player still walks the same way in all frames.
`/pixels:1920x1080` draws a test as for a screen of that size; it must not change the log.

Xvfb tells SDL that its screen has 1280 x 1024 pixels, whatever its size. gamescope has a true one, also for full screen:
`gamescope --backend headless -W 2560 -H 1080 -- ./island2 /nomutex`, with `SDL_VIDEO_DRIVER=x11`; `gamescopectl screenshot <file>` inside takes a picture.

## Pictures in between

`/between:<percent>` draws the pictures of a test that far on the way from the frame before; the log must not change. With 100 they are the same to the last pixel as without the option. With 0 a picture is
that of the frame before, but for textures and sprites that change in steps: a good test of whether everything finds its counterpart. State on 2026-12-31 for six frames of each zone: 93 of 158 pictures are
the same but for at most 300 pixels; the others were looked at in the zones with the largest differences.

`/rate:<frames per second>` lets a test calculate more frames than 30, to find what does not depend on their length. The game itself never does.

## Linux and the sanitizers

`ISLAND2_BUILD=build/linux-clang` tests another build, and `TEST_OUTPUT=build/tests-linux` keeps its copies of the game apart. The references are the same as
for Windows. The game draws with OpenGL without a window (the driver `offscreen` of SDL), 1280 x 1024 pixels as the Windows build does in Wine; `SIZE` changes that.
`tools/pictures.py build/tests/island/game build/tests-linux/island/game` compares its pictures with those of DirectX.

Pictures are never the same to the last digit: graphics cards filter textures a little differently. With 1.3 million pixels per picture, the ones that differ by
more than 8 of 255 count. On 2026-12-30, with Mesa on a Radeon, that was at most 262 in the three tests with OpenGL and 301 with Vulkan. In the zones it was at most 5708: the dust in zone 12, where many
faint layers lie on each other. A few hundred at the edges of things are normal; a whole object that is missing or in front of the wrong one is a mistake.

`ISLAND2_OPTIONS="/renderer vulkan /checkvulkan" tools/zones.sh` plays the zones with Vulkan and prints what its validation layer says (the package
vulkan-validation-layers) into `run.log`. It has to say nothing, also with `VK_LAYER_VALIDATE_SYNC=1`.

A test shows only the frames that it takes pictures of, and those are read before they get into the window. For the window itself, start the game without `/test`.

    cmake --preset linux-sanitize && cmake --build --preset linux-sanitize
    ISLAND2_GAME=<folder> ISLAND2_BUILD=build/linux-sanitize TEST_OUTPUT=build/tests-linux tools/test.sh

That build looks for wrong uses of memory and undefined behaviour with everything that Clang can check: also numbers that become too large, division of
floats by zero, floats that do not fit into an int, addresses that are not aligned, and variables of functions that have ended. It goes on after a report, so that
one run finds them all, but `tools/test.sh` and `tools/zones.sh` fail if there is one. The reports are in files `sanitizer.<number>` in the output folder;
`tools/sanitizer.py <folder>` counts them by their place in the sources. Memory that is never given back is not reported: the game leaves that to the end of the program.

Neither the sanitizers nor the compilers see every variable that is read before it is set, such as a struct that a function fills in only in part. Two builds that fill
all variables of functions differently show them: `cmake --preset linux-clang -B build/fill-zero -DCMAKE_CXX_FLAGS=-ftrivial-auto-var-init=zero`, the same with `pattern`,
and then `tools/test.sh` and `tools/zones.sh` with both. Their logs have to be the same as those of the usual build.

## Strict compilers

Every build has the strict warnings of its compiler, as errors (`cmake/Strict.cmake`, off with `-DISLAND2_STRICT=OFF`): Clang and GCC on Linux
(`linux-clang`, `linux-gcc`) Clang for both Windows programs, and Visual C++ in the CI (`windows-msvc`). Our own code in `src/platform` has all of them. The decompiled code goes without those that
would change its look for no gain:

- Conversions between numbers, and variables that are not used: the original is full of them. The sanitizers look at the numbers while the game runs.
- Alignment of pointers and the sizes of texts: the sanitizers look at both.
- Warnings about mistakes of the original that stay as they are ([BUGS.md](BUGS.md)).

## Packages

`tools/packagetest.sh <file>` looks whether a package is complete and has nothing of the game, and starts its program without the game. The workflow `packages.yml` does
that for the AppImage and, on Windows, for the zip. A tag such as `v0.1.0` also makes a draft of a release, which only the owners see (`tools/release.sh`).
The packages for Arch Linux build with `makepkg -f` in their folders in `packaging/arch`; `check()` starts the program without the game.
[RELEASING.md](RELEASING.md) says what to do for a release.

`tools/launchertest.py` checks `recomplauncher.json` and `.recomp.json` against the schemas of RecompLauncher and recomp.fyi and against the options the game knows.
`tools/launcherstart.py <unpacked package> <folder of the game>` starts a package as the launcher does; with `WINE=1` that for Windows.

A test keeps saved games, settings and logs in the copy of the game, not in the documents. `/data:<folder>` works in a test, too.

## Sound

In test mode nothing is heard, but the sounds take as long as they would by the clock of the test. On Linux `/recordsound` writes all of it to `test.wav`,
44100 Hz: `ffmpeg -i test.wav -lavfi showspectrumpic picture.png` shows it. Without a test, `SDL_AUDIO_DRIVER=disk SDL_AUDIO_DISK_OUTPUT_FILE=<file>` makes SDL
write what it would play.

## Music

The rules in `src/platform/sound/Performer.cpp` and `Synth.cpp` are measured. A program of our own played all pieces of the game in Wine with Microsoft's
DirectMusic (from the DirectX of the disc) and wrote down each event with its time, and the sound of the synthesizer. The same pieces were then played by ours:

- Of 39 pieces 36 have the same notes at the same times for two minutes; [DIVERGENCES.md](DIVERGENCES.md) names the others. `Z02LGIB` had no file, see [RESTORED.md](RESTORED.md).
- With the same events the sound differs from Microsoft's by -30 to -47 dB for whole pieces, and about -50 dB for single notes.
- For the MIDI files the `mss32.dll` of the game played into a sound card that only records. The recordings have gaps, so only the loudness and the pan
  of some parts could be compared. At the start of the seagulls, the fishing, the T. rex and the asteroids both agree within 0.2 dB; the castle could
  not be matched (its start is about 1 dB louder in Miles). The moments of the notes have not been compared.

In `test.wav` of the island the music is there with a correlation of 0.999, one second after the game asks for it, and as loud as the game sets it.

## Movies

They are left out in test mode. Without `/nomovies` the game shows them at the start, in full screen, from `_data/fmv` or `Movies` beside `_data`. Any key ends
the second and third one.

## Names of files

`tools/filetest.sh` builds `src/platform/sdl/File.cpp` for Linux with the address and undefined sanitizers and tries names in the wrong case, `\`, searches and
the folder of the user. It needs no game.

## Comparing with the retail program

`cmake --build --preset windows-x86-clang --target probe` makes a `dinput8.dll`. Beside the retail program it gives that the clock, the random numbers and
the keys of the test mode, and writes the same log and pictures. It changes the running program in memory, not its file. The addresses in it are those of the
German edition (`LEGO Insel 2.exe`, 6406196 bytes); it refuses other programs.

    WINEPREFIX=<prefix> tools/original.sh <folder> 'I:\LEGO Insel 2.exe' tests/island.txt <output>
    ORIGINAL_OPTIONS=/zone:27 WINEPREFIX=<prefix> tools/original.sh ... (one zone on its own)
    tools/states.py <output>/original.log <log of the port>
    tools/pictures.py <folder of the retail game> <folder of the port> [<folder for the differences>]

The Wine prefix needs Microsoft's DirectMusic (from the DirectX of the disc) in place of Wine's, the disc as a drive of the type cdrom, and the folder of the
game as a drive of its own, because the program has too little room for long paths.

Speech lasts as many frames as its file is long in test mode, because the story waits for its end. Two runs of the original are the same then.

State on 2026-12-29 with `tests/island.txt`: all variables of the game are the same in all 1884 frames. All objects are the same to the last bit in the menu
and in 1608 of 1802 frames on the island. Since 2026-12-31 they are the same in all frames.
With `tests/menu.txt` and `tests/mouse.txt` everything is the same in all frames. In the pictures of all three at most 0.13 % of the pixels differ, nearly all by 1 of 255.

State on 2026-12-30 for Linux: the three tests and all zones have the same states as the Windows build in all frames. Saves of both were loaded in both,
with the same 550 lines of log. The retail program loads both too, and all objects, variables and random numbers are the same as in the port for all
371 frames after it.

State on 2026-12-30 for saves: each program loaded a save that the other one had made on the island. In the 371 frames after it all variables, random numbers
and positions are the same. For 21 frames the flag 0x4000 of two objects (`BML1`, `BML3`)
differed, because the brick models were looked for in the folder of the other program. Since 2026-12-31 everything is the same.

State on 2026-12-31 for the zones: each of the 30 was started on its own in both programs, with the keys of `tools/zones.txt`, up to frame 380 or the next
zone. The random numbers are the same in all of them, and so are the variables, except that zone 4 keeps an address of the original in number 250. All objects
are the same, too, in all frames of all zones.
