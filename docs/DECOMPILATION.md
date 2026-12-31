# Findings about the decompilation

Where the source that this port started from (`upstream`, commit f9a9cb3) is not enough to behave like the game. For bugs of the game itself see
[BUGS.md](BUGS.md), for what the port does differently on purpose [DIVERGENCES.md](DIVERGENCES.md).

"Seen" says how it was found: in a comparison with the running retail program, or only by reading its machine code.

## Errors

The source does something else than the original of the same edition.

| Where | Error | Seen | State |
|---|---|---|---|
| `0x883010`, `0x8837e0` (`unk008825b0.cpp`) | The sums of the splines are in another order. Known there: both are marked `STUB` | Comparison: the birds `SFT0` to `SFT9`; machine code | Fixed |

No function that is marked as matching has turned out to be wrong so far.

## Right only with the original's compiler

The source gives the original's bytes with Visual C++ 6, but another result with a compiler that keeps to the rules of C++.

| Where | What the original's compiler does | State |
|---|---|---|
| `FUN_004277b0` (`Collision.c`) | Changes the order of sums | Fixed: written in the order of the machine code |
| `0x8833e0`, `0x883cc0` (`unk008825b0.cpp`), `0x883f70`, `0x884240` (`SplineBase.cpp`) | The same | Fixed |
| The other files compiled with `/O2` (`src/unattributed/opt`, `Collision.c`) | The same | No difference is left in the comparison (all zones and the island); what it does not reach has not been looked at |
| About 40 files with `(float) sin(x) * y` and the like | Goes on with the result of `sin`, `cos`, `atan2`, `acos` and `pow` before it is rounded to a float, in spite of the cast | Fixed where the machine code shows it |
| `FUN_0041df8b` (`unk0041df20.c`) | Rounds the product of an integer and a float once, not the integer before | Fixed |
| `atan2` and `sin` in `scorpion.c`, `SGwalk.c`, `building.c`, `SpeedStr.c`, `Z20DSP/GameLoop.c` | The source rounded the result before the next step, the original does not | Fixed: zones 11 and 13 are the same as in the retail program |
| Calculations with `double` | Rounds each step to 24 bits, because Direct3D sets the FPU so | Fixed with casts |
| Texts in quotes | Lets the program write into them: `FUN_00414d00` does, and opening the list of the keys crashed | Fixed: `-fwritable-strings` |
| `FUN_0086a900` (`unk0086a6b0.cpp`) | Has a pointer behind the array `kinds`, see [BUGS.md](BUGS.md) | Fixed |
| Calls of `sin`, `cos` and others with a float | Takes the function for `double`. The C++ headers of Linux take the one for `float` | Fixed: `src/platform/compat/visualc.h` uses the C headers |
| `sUnk00429720` and `sUnk00426310` | Are two descriptions of the same object, which fit together only while pointers have 4 bytes | Fixed |
| 26 files that include `unset.h`, and those in `BUGS.md` | Fills local variables with 0xcc (`/GZ`), and the game reads some of them | Fixed for those that Clang's analyzer finds |

## Differences between the editions

The decompiled program is another one than that of the German edition, against which the port is compared.

| Where | Decompiled program | German program | Here |
|---|---|---|---|
| `FUN_0041dd4e` (`0x42ff8e` in the German one) | Starts speech at once | The first speech after the start of the program waits for six frames | As in the edition whose files are there |
| `FUN_004d5453` (`0x4eb403`), states 8, 11 and 12 (`SupaStat.c`) | What carries the player up moves in steps of 0.8 and stops above the height it aims at | Ends at that height | The same |
| `FUN_00522eaf` (`0x538d8f`, `CannBeh.c`) | The cannon fires at a target on both sides | Only if the target is not on its left, and angles above 0 are turned round | The same. Read from the machine code, not seen in the game |
| `FUN_005ba6d0` (`0x5d05e0`, `Trophy.c`) | Writes `HiScore: ` and the number | Writes the text `HISCORE` of its language, and the number in the next line | The same. Read from the machine code, not seen in the game |
| `NewFont.c` (`0x40f270` to `0x40fcf0`) | Both fonts in their full size | The large font has 0.9 of its size, `FUN_00421cc4` puts more letters in a line for it. The letter 0x9c is written as O and E | The same |
| `FUN_004218b9` (`0x433ce9`) | `%0` in a text stands for the first value | One more character, which is not used, before the number | The same. No text of the German edition has one |
| `FUN_004204e2` (`0x4328c4`), `FUN_004205c1` | Names of the keys of an American keyboard | Names by the language, which it knows by the word for erasing, and translated by the texts | The same |
| `FUN_004060b0` (`0x4060f0`) | `640x480 Res=Hi` | `640x480` and the text `FEHIGH` or `FELOW` | The same |
| Menus (`SGPauseM.c`, `unk00414d00.c`, `FUN_00414b24`) | `!ON`, `!OFF`, `<Disabled>`, `<unused>` | `!FEON`, `!FEOFF`, `<-------->` | The same |
| Title of the window | `Lego Island (c)2001 LEGO Company` | The name comes from the texts | The same, a moment later |
| `FUN_007e6941` (`0x7fc8e1`, `Z01BPK/GameLoop.c`) | | Stops the sound of the board when the score is shown | The same. Read from the machine code, not seen in the game |
| `FUN_0042e8c0` (`0x444110`, `BrickFX_Manager.c`) | Builds the bricks anew if their step has changed | Also if `unk0x1724` is set | The same. Read from the machine code, not seen in the game |
| `FUN_0077ad91` (`0x790cb1`, `Z40OGL`) | The hologram `HOLO` stands beside its place | Walks | The same. In zone 27 all objects are the same as in the retail program then |
| `FUN_00414819` (`0x414e69`, `unk00412d60.c`) | | Forgets what the objects of the game before looked like when a save is loaded | The same. Read from the machine code, not seen in the game |
| `FUN_0041a64e` (`0x41c12e`, `unk00418c80.c`) | Hangs one model on a figure | Also a second one, as `FUN_00419854` does in both | The same. Read from the machine code, not seen in the game |
| `FUN_0044da05` (`0x463a35`, `Z02LGI/unk0044b7b0.c`) | | Clears `g_unk0x05de1e50`, the places that the helicopter passes over | The same. Read from the machine code, not seen in the game |
| `FUN_00453987` (`0x4699a4`, `Z02LGI/Music.c`) | Switches the sounds of the birds and the gulls | Empty | The same |
| `FUN_00429e70` (`0x43d760`, `unk004296d0.cpp`) | Starts the MIDI file at once | Starts it with the seventh call after it was loaded, 0.2 seconds later | The same |
| `FUN_004438d0` (`0x457080`, a command of the cutscenes) | Follows a figure even if there is no way for it | Ends then | As the German program, see [BUGS.md](BUGS.md) |
| `FUN_0040aa70` (`0x40adbe`, `TextureManager.cpp`) | Writes the text for loading itself, centred, 40 pixels above the edge | Uses `FUN_00421cc4`, 100 above the edge, and then writes all waiting texts | The same |
| `FUN_004061e0` (`0x406260`) | | Frees four objects more when the mode of the screen changes | As in the decompiled program; the renderer is to be replaced |
| `FUN_0041cbef`, `FUN_0041cec4`, `FUN_0085999e` | Folder `English` | Folder `Data` | The one that is there |
| `FUN_004217a0` | Text `OPTIONS` | Text `FEOPTION` | The one that is there |

All texts in the source were compared with those in the German program: apart from the ones above and the paths of the movies they are the same.

The sizes of the functions of both programs were compared: 3939 of 4620 are the same in the same order, so they are most likely the same functions. A
change that keeps the size does not show. The others were read or paired by their sizes, up to 2026-12-31. Differences without a line above:

- `0x405640`: the German program ends if there is no mode of 640x480 with 16 bits. `0x408120`: it frees three buffers more. `0x4083d0`: it looks for the
  movies on all drives. `0x4087b0`: it does not make its window a second time. The port has its own renderer, window and search for the movies.
- `0x85abb6`: takes the sound from DirectMusic instead of freeing all of it, only at the end.
- `0x871db4` (`SGwalk.c`) is 19 bytes longer, but has the same calls, constants and comparisons.
- `0x414ccb`, `0x41a928`, `0x51e218`, `0x42a230` and `0x40a930`: the same, apart from texts for debugging and checks of the disc.
