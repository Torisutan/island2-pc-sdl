LEGO Island 2 (PC, 2001) for the systems of today. **You need your own copy of the game**: these packages contain nothing of it.

| System | File |
|---|---|
| Windows, 64 bit | `Windows-x64.zip` |
| Linux, PC | `Linux-x64.AppImage` |
| Arch Linux | Build a package: [how](https://github.com/Torisutan/island2-pc-sdl#arch-linux) |

Unpack the zip into the folder of the installed game, the one with `_data`, or put the AppImage there and make it executable. It can also be somewhere else:
`island2 "/game:C:\Games\LEGO Island 2"`. Or put the game, or a link to it, into the folder `Game` in `Documents/Games/LEGO Island 2`.
The game itself is not changed. For the movies, copy the folder `Movies` of the disc beside `_data`.

With [RecompLauncher](https://recomplauncher.com) you pick the folder of the installed game once and press Play.

The game starts in full screen. `/nomovies` leaves the movies out and starts it in a window, `/renderer vulkan` draws with Vulkan and not OpenGL.

Saved games, settings, photos and logs are in `Documents/Games/LEGO Island 2`. To go on with a saved game of the original, copy `Save00.lgo` and so on from its `_data` into
`Saved Games` there.

Windows may warn about a program it does not know, because the files are not signed.

## New in this version

Content that was in the files of the game all the time, but that the retail game never uses:

- The room of the developers can be reached: once the story is finished, the portal on the rock in the sea of LEGO Island opens
- A second piece of music on LEGO Island, and an own sound for each trick with the skateboard
- 42 recorded lines and 9 messages in the mini-games, the ages in the information centre, and a dolphin

`/norestored` leaves all of that out. Two more options: `/harder` adds the obstacles that the makers had hidden, `/levels` adds their list of levels to the main menu; nothing can be saved with it.

The sounds and the speech were checked by programs, not by ear. If a line does not fit where it is said, please open an issue.
