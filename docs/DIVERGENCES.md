# Differences from the retail game

"Not DirectX" means the 64-bit programs for Linux and Windows; the 32-bit Windows program still has the original's DirectX, Miles, DirectShow and DirectMusic.

| Where | Original | Here | Can it be noticed? |
|---|---|---|---|
| `FUN_00401067`, `FUN_0040108d` | Look for memory leaks with the debug runtime | Empty | No |
| `include/assembly.h` and its users | Assembly for the x87 FPU | C++ with floats, in the same order | No: with the FPU at 24 bits the points, directions, colours and roots of 5 million random inputs are the same bit for bit |
| `FUN_004392c0`, `FUN_00439320` | Search 48 names in tables that have 5, 12 and 45 | Stop at the end of the table | Only if a name was "found" behind a table |
| `FUN_006fd1b0` | Writes two entries behind an array of eight | Does not | No: they fall into the table of asteroids, which is filled afterwards |
| Files compiled with `/GZ` | All local variables start as 0xcc | Only those that Clang's analyzer finds to be read unset, see `include/unset.h` | Only if it missed one |
| `FUN_004083d0` | Waits for the disc in a drive, and finds the movies there | No disc. Movies are in `_data/fmv`, or in `Movies` beside `_data` | Yes |
| `FUN_0041cbef`, `FUN_0041cec4` | Texts are in a folder `English`, in other editions in `Data` (the program differs) | `Data` is tried if there is no `English`, also for speech (`FUN_0085999e`) | No |
| `FUN_004217a0` | The menu asks for the text `OPTIONS`; the texts of the German edition call it `FEOPTION`, and so does its program | `FEOPTION` is tried if there is no `OPTIONS` | No |
| `FUN_00402990` | No option to skip the movies | `/nomovies`. It also selects a window, as the original's variable does | Only with the option |
| `cUnk85a160::FUN_0085aefb` | Crashes if a collection of instruments does not load | Goes on without | With Wine, which cannot read the one of the main menu |
| `g_unk0x00975d38` | The whole path of `_Data` | `_Data\`, relative to the folder of the game | Only where the path was too long |
| `FUN_0041df20` and others | Ask Windows for the time and the seed | Ask `src/platform`, which asks SDL, or gives fixed values in test mode | No |
| `unk00404210.c`, `FUN_004087f0` | One window for the messages and a second one over it for full screen | One window, from SDL. With `/nomovies` it has a border and is in the middle of the screen | Yes, in a window |
| The loops of the zones | A copy of the Windows message loop in each | All call `FUN_00404560` | No |
| While the game is not the active program | The zone asks for messages without a pause | It waits for events | Only by the load of the processor |
| The end of the program (Alt+F4 and the like) | A zone notices it, but it is lost if other code takes the message | It stays until a zone notices it | No |
| `SDPad.cpp` | DirectInput | SDL, with the same numbers of keys, buttons and axes | No |
| Mouse | The pointer is put back to one place in each frame in full screen, and is free in a window | SDL keeps the pointer in the window in both, until another program gets the keys | In a window |
| Alt+Tab | The game looks for the keys itself, because it blocks those of Windows | The system does it | No |
| Joystick | Only one that is there at the start | One that is plugged in later is used too | Yes |
| `FUN_0041e050`, `FUN_0041e636`, `FUN_0041ebc1`, `FUN_0041fde6`, `FUN_00404210`, `FUN_0040425b` | For errors and buffers of DirectInput and for messages; nothing calls the last five | Gone | No |
| `FUN_0081c850` | Waits forever for the end of a movie that cannot be opened | Skips it | Only without the movies |
| `FUN_008588a1`, `FUN_00859a68`, `FUN_00859b76` | Use the MIDI driver without a test whether it was opened, and crash without a MIDI device | Go on without these sounds | Only without a MIDI device |
| `rand` | One state for the whole program | The same (`src/platform/Random.cpp`), not the one of the system's library, which has a state for each thread | No |
| All files | `fopen` and `_findfirst` | `src/platform/sdl/File.cpp`. Outside Windows it accepts `\` and any case. Searches give the names sorted | No |
| Saved games, settings, photos, `Game.log` | In the folder of the game (settings in `c:\windows\temp` if they cannot be written there) | In `Documents/Games/LEGO Island 2`, or the folder of `/data:<folder>` or `RECOMPLAUNCHER_DATA`. If it cannot be made, and in tests, as in the original; the settings then go to the folder of the user. The 32-bit Windows program keeps the places of the original without these options. Nothing is copied | No |
| `unk00402940.c` | Takes the folder of the game from the command line | `/game:<folder>`, or the folder of the AppImage, that of the program or the current one, whichever has the game first. Without the game a message says so | No |
| Times in saves and in `SDMem2.cpp` | `time_t` and `long` of 4 bytes | `int`, so that a save has the same form everywhere | No |
| Saves | Hold pointers, which are of no use after loading | Have the same form on all systems (`include/FileLayout.h`). A pointer in a save is not used: the present one stays | No |
| Brick models in saves (`FUN_0042e8c0`) | Loaded with the whole path in the save, so there are none if the game that saved was in another folder | Looked for in the folder of this game | No |
| `DrawHUD.c`, 60 entries of saves | Pointers to variables of the program | Written with the addresses of the original | No |
| `Z04IFC/Map.c`, variable 250 | Holds the address of an actor | Holds its number | No |
| `rand` | At most 0x7fff | The same everywhere. That of Linux goes further, so `RAND_MAX` is set to 0x7fff | No |
| Not DirectX | DirectX 7 | OpenGL 3.3, OpenGL ES 3.0 (`src/platform/gl`) or Vulkan 1.1 (`src/platform/vulkan`), behind the same interface (`src/platform/direct3d`). Light, fog, blending and filters are calculated as DirectX does it in Wine | Hardly: single pixels at edges, and steps of brightness that depend on the graphics card |
| Not DirectX | `D3DRENDERSTATE_WRAP0`: textures that go round an object the short way | Not there, as in Wine. The game switches it on only for a moment at the start | No |
| Not DirectX, full screen | The screen changes to the size of the game's picture | It keeps its size. The game calculates with its own size, but is drawn with as many pixels as the screen shows (`PicturePixels`); in a window, and with `/size`, with its own | Yes: sharper |
| Not DirectX, on a screen wider than 4:3 | 4:3, stretched by many screens | The world goes on at both sides, in full screen and in a window (`PlatformSide`). `/aspect:4:3` gives the picture of the original, `/aspect:<width>:<height>` any other shape up to 32:9 | Yes |
| The same | An object is "in view" if it is in the picture of 4:3. Some wait for that, or for the opposite, to move or to vanish | What is at the sides counts as in view, or it would freeze or vanish there before everybody's eyes. So more random numbers are used, and people walk other ways. With 4:3 nothing changes | Hardly |
| The same | The display stands at the edges of the picture | Also in the wide one; what stands in the middle stays there, menus and texts too. Numbers that a zone draws itself keep their place (the speed in the training of the astronauts) | Yes |
| The same | The island behind the main menu is only as wide as 4:3 needs | It is shown larger, until it fills the width, and loses its top and bottom | Yes |
| Start, not DirectX | The game is in the current folder | It is looked for beside the program, in the current folder, and in `Documents/Games/LEGO Island 2/Game`; `/game:<folder>` names it | No |
| Start, not DirectX | | `/renderer opengl` (as without it), `vulkan` or `none`, `/opengles`, `/checkvulkan` for the messages of the validation layer, `/size:<width>x<height>` for one of the four sizes of the game (the sides of a wide picture come on top), `/pixels:<width>x<height>` to draw as for a screen of that size | Only with the options |
| Not DirectX | Miles, for sounds with a place in the world through DirectSound | `src/platform/sound`, with the volumes, the pan and the distances measured from Miles in Wine | Hardly, but see the next two |
| Not DirectX | Sounds without a place in the world and speech are mixed at 22050 Hz | All at 44100 Hz | Yes: they are clearer |
| Not DirectX | Asks DirectSound for its filter for headphones ("Full HRTF"), which lets the direction be heard, also behind and above | Only left and right, as DirectSound does it without the filter | With headphones |
| Not DirectX | | `AIL_open_stream` reads the whole file, not parts while it plays | No |
| Not DirectX | DirectShow plays the movies, 640 x 480 pixels in the middle of the screen | `src/platform/movie`. The renderer shows the pictures, in full screen as large as they fit | Yes: larger |
| Not DirectX | A movie on a slow computer | Pictures that are more than 60 ms late are left out, at most five in a row | Hardly |
| Not DirectX, test mode | Plays the movies | Leaves them out, so that a test is the same with and without them | Only in tests |
| Not DirectX | DirectMusic plays the music | `src/platform/sound`, with rules measured from Microsoft's DirectMusic in Wine | Hardly: 36 of 39 pieces have the same notes for two minutes. In `bbotsM` and `bbotsV` eight or nine notes are missing where the loop begins, in `Z01BPK` other variations play after 109 seconds, and fades of the volume have more and smaller steps in `Hotep` and `Z02LGIT` |
| Not DirectX | `Stop` for all music (`FUN_0085b18f`) does nothing in the DirectMusic it was measured with (5.1.2258.400) | Stops the music, as the documentation of DirectMusic says | Perhaps, when a zone ends |
| Not DirectX | If a file of instruments is missing, the loader gives those that every PC has | There are none, so that music is silent | Only with a damaged installation |
| Not DirectX | Miles plays the background sounds that are MIDI files | `src/platform/sound/Sequence.cpp` | Not known in full: volume and pan agree where they could be compared ([TESTING.md](TESTING.md)) |
| Start, not DirectX | | `/recordsound` with `/test:<script>` writes `test.wav` | Only with the option |
| Reads and writes outside of arrays that are "Fixed" in [BUGS.md](BUGS.md) | Get or change what happens to lie there | Do not | Hardly: at most one wrong picture |
| Not DirectX | Calculates as many frames as the screen shows, at most, and what is not multiplied by the length of a frame runs faster on a fast screen | Always 30 frames per second. The pictures between them are drawn from two frames (`Frames.cpp`); `/nobetween` leaves them out. A picture is up to 1/30 of a second late | Yes: the right speed, and smoother |
| Not DirectX, zone 3 (`Z03PPH/GameLoop.c`) | Waits until 1/30 of a second is over | The wait is that of all zones | No |
| Loading | Shows the turning picture after each part it loads, and waits for the screen each time: about a minute for the island at 60 Hz | Shows it at most every 30 milliseconds (`FUN_0042a870`) | Yes: a few seconds |
| Start | | `/zone:<number>` starts in that zone (the table in `unk00404a40.cpp`) | Only with the option |
| No renderer starts | | A message, and the program ends | Yes |
| Start | | `/levels` shows the list of levels in the main menu that the original shows after a cheat (`FUN_0086c017`). `FUN_00412de7` then writes no saves of the player | Only with the option |
| Start | | `/harder`: stingrays 12 to 15 in the diving game (`FUN_0051f400` and after) and pterodactyl 12 at the parachute training (`Bird.c`), which the original hides, are there. The way of the pterodactyl is ours | Only with the option |
| Start | | Writes `crash.log` if the program crashes | No |
| `CSM/Convert.c` | Numbers of commands that do not fit are written over the next variable, which is set afterwards | They are cut off | Not in the tests; whether a script has such a number has not been checked |

## Restored content

Content of the game files that the original never uses. All of it depends on `PlatformRestores()`: `/norestored` turns it off, and in test mode it is off without `/restored`, so that the
tests compare with the original. [RESTORED.md](RESTORED.md) has the reasons and what was left out.

| Where | Original | Here |
|---|---|---|
| `LGI_FSM.c` | Only the cheat `SDREAMS` opens the portal to zone 34, the room of the developers | It also opens from step 68 of the story on, its end |
| `Z50LTC/GameLoop.c` | The room says it is zone 27, so a game saved in it goes on on Ogel Island | It is zone 34 |
| `FUN_00453a08`, `DirectMusic.cpp` | `Z02LGIB` has a wrong file name and is never played | In turn with the first piece of LEGO Island |
| `skate.c` | On the island all tricks have the sound 81 | Each has its own one, from the skate park |
| `Z04IFC/Map.c`, `FUN_004153f4` | The pages of the people begin with the job | They begin with the age |
| `SoundClass.cpp` | `MAN_1c`, `MAN_2c` and `MAN_3c` are not there | `MAN_1b`, `MAN_2b` and `MAN_3b` |
| `Restored.cpp` and its callers | 42 recorded lines and 9 messages are never used | They are. A line is only said if nobody speaks, and stops if the original wants to say something |
| `Z14OSD` | Object 62, a dolphin, is hidden | It swims round its place. The way is ours |

## Arithmetic

SSE has to give the results of the original's x87 code, to the last bit.

The game sets no FPU mode and does not pass `DDSCL_FPUPRESERVE` to `SetCooperativeLevel`. According to the documentation Direct3D 7 then sets the x87 FPU to
24 bits, so that every step is rounded to a float. SSE with floats does the same. Under Wine the FPU stays at 53 bits (measured, control word 027f), so
`src/probe` sets the 24 bits for comparisons. Real Windows has not been measured.

- With that, all variables, random numbers and objects of `tests/island.txt` are the same as in the retail program, to the last bit and in all frames of
  the menu and of the island.
- `asin`, `acos` and `atan2` of the original's library give other results than those of today: the first two round the steps inside to 24 bits, and `atan2`
  gives 0 and not -0 for a y of -0. `include/original_math.h` has them and is included before every file.
- The functions `sin`, `cos`, `atan2`, `acos` and `pow` of the original's library give more digits than a float has, and the original goes on with all of
  them. So a cast to `float` belongs round the next operation: `(float) (sin(x) * y)`. `sqrt` is rounded to 24 bits.
- In a calculation with `double` each step has a cast to `float`, because the original's FPU rounds each step.
- The optimizer of Visual C++ changed the order of sums, and the last digit depends on it. [DECOMPILATION.md](DECOMPILATION.md) lists the places.
- Before Direct3D starts, the FPU has 53 bits. Open.
