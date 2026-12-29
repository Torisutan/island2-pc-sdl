# Differences from the retail game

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
| `FUN_0041df20` and others | Ask Windows for the time and the seed | Ask `src/platform`, which asks Windows, or gives fixed values in test mode | No |
| `FUN_008588a1`, `FUN_00859a68`, `FUN_00859b76` | Use the MIDI driver without a test whether it was opened, and crash without a MIDI device | Go on without these sounds | Only without a MIDI device |
| Start | | `/zone:<number>` starts in that zone (the table in `unk00404a40.cpp`) | Only with the option |
| Start | | Writes `crash.log` if the program crashes | No |

## Arithmetic

SSE has to give the results of the original's x87 code, to the last bit.

The game sets no FPU mode and does not pass `DDSCL_FPUPRESERVE` to `SetCooperativeLevel`. According to the documentation Direct3D 7 then sets the x87 FPU to
24 bits, so that every step is rounded to a float. SSE with floats does the same. Under Wine the FPU stays at 53 bits (measured, control word 027f), so
`src/probe` sets the 24 bits for comparisons. Real Windows has not been measured.

- With that, the menu is the same in all frames of `tests/island.txt`, and the island in the first 18.
- The optimizer of Visual C++ changed the order of sums, and the last digit depends on it. Where the original's order is known, the source has it
  (`FUN_004277b0`). Other optimized functions are still to be checked: the objects `SFT0` to `SFT9` differ from frame 19 on.
- Calculations with `double` are rounded to 24 bits in the original as well, here they are exact. Open.
- Before Direct3D starts, the FPU has 53 bits. Open.
