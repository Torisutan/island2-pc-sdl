# Roadmap

| Step | State |
|---|---|
| 1. The whole game builds with CMake and a current compiler | done: 32-bit Windows, with Clang on Linux |
| 2. Reference build: that program runs with the original's DirectX parts and reaches the first island | done with Wine and the files of the German edition: menu, new game, first scenes on the island. Walking and jumping work. All 30 zones start and run for 900 frames with some keys pressed (`tools/zones.sh`); none is played through |
| 3. Tests: fixed random numbers, scripted input, a hash of the game's state per frame, pictures; compared with the original | works with three scripts, for the island, the menus and the mouse ([TESTING.md](TESTING.md)), also in the retail program: the variables of the game are the same in all frames, and so are all objects, to the last bit, on the island and in the first 380 frames of each zone. The pictures are the same but for a few hundred of 1.3 million pixels, nearly all by one step of brightness |
| 4. Platform layer with SDL3: window, events, time, files, settings, input | done; DirectX 7 draws into the window of SDL. Names of files are found whatever their case, also on Linux (`tools/filetest.sh`). A game saved in the port loads in the retail program and the other way round. Files that Miles, DirectMusic and DirectShow open themselves wait for step 7. Not tried: a joystick, switching to another program, and the movement of a real mouse (Wine passes none on from the virtual screen, neither to SDL nor to DirectInput) |
| 5. 64-bit Linux without picture and sound; files read field by field; sanitizers | done: the three tests give the same states as on Windows, and so do all 30 zones for 900 frames. A save made on either system goes on in the same way on both. The address and undefined sanitizers report nothing in any of these runs |
| 6. Renderer: OpenGL 3.3 and ES 3, then Vulkan | OpenGL and Vulkan work on Linux and 64-bit Windows, see below. The 32-bit Windows program still draws with DirectX 7, which the pictures are compared with |
| 7. Sound (instead of Miles), movies (DirectShow), music (DirectMusic: `.sgt` with `.dls`) | all three work on Linux and 64-bit Windows, see below. The 32-bit Windows program still uses Miles, DirectShow and DirectMusic |
| 8. First playable release for Linux and Windows | `v0.1.0`, then `v0.2.0`: an AppImage, a zip for 64-bit Windows and packages for Arch Linux (`packaging/arch`), with support for RecompLauncher. Clang, GCC and Visual C++ compile everything with strict warnings as errors, and the strict sanitizers find nothing in the tests. The game itself has run only in Wine, not on real Windows. Open: a try on real Windows |
| 9. Widescreen, more than 30 frames per second, other systems | widescreen and more pictures per second work, see below |

## Renderer (step 6)

As in [racers2-pc-sdl](https://github.com/Torisutan/racers2-pc-sdl): no SDL_GPU, renderers of our own. SDL only gives the window and the context.

- `src/platform/direct3d` has the interfaces of DirectDraw 7 and Direct3D 7 that the game calls. It keeps the states, the state blocks and the memory of the
  textures, and hands each drawing with all its states to a `Renderer` (`src/platform/Renderer.h`). It knows nothing of OpenGL.
- `src/platform/gl` is one with OpenGL 3.3; the same code and shaders run with OpenGL ES 3.0. `/renderer none` draws nothing.
- `src/platform/vulkan` is another, with Vulkan 1.1, for `/renderer vulkan`. It writes all commands into one list, in the order of the game, so textures can
  change in the middle of a picture. After changes of its shaders `tools/shaders.py` has to compile them.
- [x] OpenGL 3.3, ES 3.0 and Vulkan 1.1 on Linux: the states of the game stay the same, and the pictures are those of DirectX ([TESTING.md](TESTING.md))
- [ ] Full screen, other sizes from the menu, and the photo of the game, tried on a real screen
- [ ] Vulkan in a window on a real graphics card; so far with one only without a window, and in a window with a processor that draws
- [x] OpenGL and Vulkan for Windows, in a 64-bit program of its own; the 32-bit one stays with DirectX for comparisons
- The game draws only with one texture at a time and calculates its lights itself, so a renderer needs neither more stages nor lights.

## Sound (step 7)

- `src/platform/sound/Miles.cpp` has the functions of the Miles Sound System that the game calls, `Voice.cpp` mixes. SDL only takes the finished sound.
- Volume and pan are those that the `mss32.dll` of the game gives for a sound of a constant value, and the distances those it tells DirectSound. Speech is
  MP3, decoded by minimp3 while it plays.
- [x] Sound effects, sounds with a place in the world, speech
- [ ] Listened to on real speakers, and a movie watched in full screen
- [x] Movies: `src/platform/movie`. pl_mpeg decodes the pictures, the mixer the sound
- [x] Music: `src/ms/Sound/c_src/DirectMusic.cpp` runs unchanged with the objects of `src/platform/sound/DirectMusic.cpp`. `Performer.cpp` makes notes of the
  segments and styles, `Synth.cpp` plays them with the DLS files. Both know only what the files of the game have ([TESTING.md](TESTING.md))
- [x] The background sounds that play as MIDI: `Sequence.cpp`, with the same synthesizer
- [x] The same in the 64-bit Windows program

## Widescreen (step 9)

- The game keeps its screen of 4:3 and calculates with it. `src/platform/direct3d` makes the picture wider and moves that screen into its middle; `PlatformSide` says by how
  much. Only what has to know the sides asks for it: what is in view, sea and sky, the edges where sprites and letters are cut, the bars of the cutscenes, and the display.
- [x] 16:9 and 21:9 with OpenGL and Vulkan, in full screen on virtual screens, where the shape comes from the screen; 5:4 shows 4:3. All zones at 16:9 without reports of the sanitizers
- [x] With 4:3 all states are the same as before, in the three tests and all zones, and so is each pixel of the three tests
- [ ] Tried on a real screen, and zones played through: something may stand at the sides that was never meant to be seen
- [x] In full screen as many pixels as the screen has. The states are the same with and without it (`/pixels`)

## More than 30 frames per second (step 9)

- The game calculates 30 frames per second, whatever the screen shows. Most movement is multiplied by the length of a frame (`PER_FRAME`), but not all of it: at 60 and 120 frames per second scorpions,
  sledges and others ran two and four times as fast.
- `src/platform/direct3d/Frames.cpp` keeps what a frame draws and shows it several times, with the camera, the objects, their vertices, colours and moving textures on their way from the frame before.
  Where the picture jumps to another place, or something appears, nothing is in between. What the game shows is thereby up to one of its frames later.
- [x] 30.00 steps per second at 60, 75 and 144 Hz, in zones 2 and 3, with OpenGL and Vulkan; as many pictures as the screen has
- [x] Zone 3 no longer waits by itself
- [x] Loading no longer waits for the screen after each part
- [x] All zones: at the beginning of the way each picture is the one before, but for what the game changes in steps: animated textures and sprites
- [ ] Looked at on a real screen

## Known obstacles

- The loops of the zones are copies of each other, some with a wait for 30 frames per second of their own. Only their events are in one place.
- Reads of variables that were never set ([BUGS.md](BUGS.md)). The original has fixed values there because it was built for debugging; on Linux new memory
  is filled with 0xcd for that.
- The sanitizers see only what the three tests and the first 900 frames of each zone reach.
- An assert of the original stops the program (`DEBUG_BREAK`).
- The retail program runs with Wine and serves for comparison if it gets what it needs: Microsoft's DirectMusic from the folder `directx8` of the disc
  (`dxnt.cab`: dmband, dmcompos, dmime, dmloader, dmstyle, dmsynth, dmusic and dswave, as native DLLs in its own Wine folder), a CD drive with the disc,
  a MIDI port, and a short path. Its first scenes look the same as ours, with the same dark light.
- Wine on the development computer plays no MPEG-1 video, so the movies are black there until a key is pressed.
- The German program is another build than the one that was decompiled: its functions have other addresses, and some differ ([DECOMPILATION.md](DECOMPILATION.md)).
  The functions of another size are listed there and still to be read.
- Languages: the port takes the texts and the speech of the edition it finds, German now. An English edition (folders `English`) is still to be tried; so
  is a choice between several languages.

## Trying it out

`tools/winerun.sh` runs the game on a virtual screen, presses keys and takes pictures; `tools/crashlog.sh` names the functions in a `crash.log`.
This starts a new game: `KEYS="14:Return 17:Return 20:Return" tools/winerun.sh <copy of the game> <output> 75 island2.exe /nomutex /nomovies`
