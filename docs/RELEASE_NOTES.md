# island2-pc-sdl

An early version of a port of *LEGO Island 2* for today's systems. It needs the files of an installed copy of the game, which are not part of it.

- **Linux:** put the AppImage into the folder of the game (the one with `_data`), make it executable and start it.
- **Windows, 64 bit:** unpack `island2.exe` and `SDL3.dll` into the folder of the game and start `island2.exe`.
- From elsewhere: `/game:<folder>`. For the movies, copy the folder `Movies` of the disc beside `_data`.
- `/renderer vulkan` draws with Vulkan and not OpenGL, `/nomovies` leaves the movies out and opens a window.

Only the German edition has been tried so far, and nobody has played the game through with it. If it crashes, `crash.log` in the folder of the game says where; please add it
to a report. The files with `symbols` in their names are for reading it and not needed to play.
