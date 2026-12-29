# Roadmap

| Step | State |
|---|---|
| 1. The whole game builds with CMake and a current compiler | done: 32-bit Windows, with Clang on Linux |
| 2. Reference build: that program runs with the original's DirectX parts and reaches the first island | the main menu runs with the files of the German edition; the island is next |
| 3. Tests: fixed random numbers, scripted input, a hash of the game's state per frame, pictures; compared with the original | |
| 4. Platform layer with SDL3: window, events, time, files, settings, input | |
| 5. 64-bit Linux without picture and sound; files read field by field; sanitizers | |
| 6. Renderer: OpenGL 3.3 and ES 3, then Vulkan | |
| 7. Sound (instead of Miles), movies (DirectShow), music (DirectMusic: `.sgt` with `.dls`) | |
| 8. First playable release for Linux and Windows | |
| 9. Widescreen, more than 30 frames per second, other systems | |

## Known obstacles

- Clang finds 142 casts between pointers and ints that 64-bit cannot have, 63 of them in `Z04IFC/Map.c`. Handles of files are ints.
- `SDAnim.c` and `PCDBG_File.c` read structures with pointers in them straight from files.
- The loops of the zones are copies of each other, some with a wait for 30 frames per second of their own.
- Reads of variables that were never set ([BUGS.md](BUGS.md)). The original has fixed values there because it was built for debugging.
- An assert of the original stops the program (`DEBUG_BREAK`).
