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
| `0x8833e0`, `0x883cc0` (`unk008825b0.cpp`), `0x884240` (`SplineBase.cpp`) | The same | Fixed |
| The other files compiled with `/O2` (`src/unattributed/opt`, `Collision.c`) | The same | Open: looked at where the comparison shows a difference |
| About 40 files with `(float) sin(x) * y` and the like | Goes on with the result of `sin`, `cos`, `atan2`, `acos` and `pow` before it is rounded to a float, in spite of the cast | Fixed where the machine code shows it |
| Calculations with `double` | Rounds each step to 24 bits, because Direct3D sets the FPU so | Fixed with casts |
| 26 files that include `unset.h`, and those in `BUGS.md` | Fills local variables with 0xcc (`/GZ`), and the game reads some of them | Fixed for those that Clang's analyzer finds |

## Differences between the editions

The decompiled program is another one than that of the German edition, against which the port is compared.

| Where | Decompiled program | German program | Here |
|---|---|---|---|
| `FUN_0041dd4e` (`0x42ff8e` in the German one) | Starts speech at once | The first speech after the start of the program waits for six frames | As in the edition whose files are there |
| `FUN_004d5453` (`0x4eb403`), states 8, 11 and 12 (`SupaStat.c`) | What carries the player up moves in steps of 0.8 and stops above the height it aims at | Ends at that height | The same |
| `FUN_00522eaf` (`0x538d8f`, `CannBeh.c`) | The cannon fires at a target on both sides | Only if the target is not on its left, and angles above 0 are turned round | The same. Read from the machine code, not seen in the game |
| `FUN_005ba6d0` (`0x5d05e0`, `Trophy.c`) | Writes `HiScore: ` and the number | Writes the text `HISCORE` of its language, and the number in the next line | The same. Read from the machine code, not seen in the game |
| `FUN_0041cbef`, `FUN_0041cec4`, `FUN_0085999e` | Folder `English` | Folder `Data` | The one that is there |
| `FUN_004217a0` | Text `OPTIONS` | Text `FEOPTION` | The one that is there |

The sizes of the functions of both programs were compared: 3939 of 4620 are the same in the same order, so they are most likely the same functions. A
change that keeps the size does not show. These have another size and are still to be read (addresses of the decompiled program):

- Pictures and window: `0x402bac`, `0x4042b3`, `0x405640`, `0x4060b0`, `0x4061e0`, `0x408120`, `0x4083d0`, `0x4085f0`, `0x4087b0`, `0x40a930`, `0x42e8c0`
- Letters and texts: `0x40ed70`, `0x40f5e0`, `0x4218b9`, `0x421cc4`
- Input: `0x4204e2`, `0x420610`
- Files, objects: `0x414819`, `0x414ccb`, `0x41a64e`, `0x41a928`
- Zones: `0x44da05` (`unk0044b7b0.c`), `0x453987` (`Music.c`), `0x51e218` (`z08BKD/GameLoop.c`), `0x77ad91` (`Z40OGL`), `0x7e6941` (`Z01BPK/GameLoop.c`)
- Sound: `0x429e30` to `0x42a230`, `0x85abb6`, `0x85b470`
- In another order in the German program, so not compared yet: `SGGen`, `skate.c`, `0x4431f0` to `0x444410`, `unk0042b6c0.cpp` and the splines
