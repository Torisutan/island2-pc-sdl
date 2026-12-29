# Tests

`ISLAND2_GAME=<folder of the installed game> tools/test.sh` plays the scripts in `tests/` with Wine on a virtual screen and compares the states of the game
with the references beside them. `--update` writes new references: do that only if a change of the behaviour is meant. The references belong to the files
of the German edition; whether other editions give the same states is not known.

They show that the port still behaves as it did, not that it behaves like the original. That needs a run of the retail program for comparison.

## Test mode

`island2.exe /nomutex /nomovies /test:<script>`:

- The clock advances by 1/30 of a second per frame, however long the frame takes.
- The random numbers start anew, with the same seed, in each zone.
- Keyboard, mouse and joystick are ignored, the script presses the keys.
- The turning picture while loading is left out, and only frames with a picture are shown.

A script has lines `<zone>.<frame> <command>`. Zones are counted as they are entered: 1 is the main menu. The commands:

| Command | |
|---|---|
| `key <name> <frames>` | holds a key; the names are those in `SDPad.cpp` |
| `picture` | saves `test<zone>.<frame>.bmp` |
| `dump` | writes all objects to the log |
| `quit` | ends the program |

`test.log` gets a line for each frame: a hash of the game's variables, the number of objects, a hash of their names, positions and flags, and the
position of the player.

## All zones

`ISLAND2_GAME=<folder> tools/zones.sh [numbers]` starts each zone with `/zone:<number>`, presses some keys there and reports which crash. It shows nothing
about whether a zone is right; the pictures in `build/tests/zones` are for looking at.
