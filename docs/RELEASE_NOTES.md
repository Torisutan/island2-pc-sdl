LEGO Island 2 (PC, 2001) for the systems of today. **You need your own copy of the game**: these packages contain nothing of it.

| System | File |
|---|---|
| Windows, 64 bit | `Windows-x64.zip` |
| Linux, PC | `Linux-x64.AppImage` |

Unpack the zip into the folder of the installed game, the one with `_data`, or put the AppImage there and make it executable. It can also be somewhere else:
`island2 "/game:C:\Games\LEGO Island 2"`. The game itself is not changed. For the movies, copy the folder `Movies` of the disc beside `_data`.

With [RecompLauncher](https://recomplauncher.com) you pick the folder of the installed game once and press Play.

The game starts in full screen. `/nomovies` leaves the movies out and starts it in a window, `/renderer vulkan` draws with Vulkan and not OpenGL.

Saved games, settings, photos and logs are in `Documents/Games/LEGO Island 2`. To go on with a saved game of the original, copy `Save00.lgo` and so on from its `_data` into
`Saved Games` there.

Windows may warn about a program it does not know, because the files are not signed.

## What works

- The menu, a new game, the first scenes on the island, saving and loading, sound, speech, music and movies
- All 30 zones start, and run for half a minute in the tests
- In a scripted test the game does the same as the original program, to the last bit, in the menu and nearly all of a minute on the island

## What is hardly tested

- **This is a first version that is tested by programs. Nobody has played a zone through with it yet**, so expect faults later in the game
- The Windows program with the game has only run in Wine. On real Windows only its start has been tested
- Only the German edition has been tried
- Joysticks have not been tried

What is different from the original is in [docs/DIVERGENCES.md](https://github.com/Torisutan/island2-pc-sdl/blob/main/docs/DIVERGENCES.md).

## If something goes wrong

Please open an [issue](https://github.com/Torisutan/island2-pc-sdl/issues) and add `crash.log` from `Documents/Games/LEGO Island 2/logs`, if there is one. The files with `symbols` in
their names are for reading it and not needed to play.
