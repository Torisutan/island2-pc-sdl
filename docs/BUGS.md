# Bugs of the original

Found while porting. "Kept" means that the port still has the bug.

| Where | Bug | State |
|---|---|---|
| `FUN_004392c0`, `FUN_00439320` (`unk004391a0.cpp`) | Look at 48 entries of tables that have fewer | Fixed |
| `FUN_006fd1b0` (`Z40APO/Brickbot.c`) | Sets the entries 8 and 9 of an array of 8 | Fixed |
| `SGwalk.c`, `skate.c` | `&normal.y > 0` tests the address, not the value, and is always true. Probably only slopes that face up were meant | Kept, the test is gone |
| `Collision.c`, `length = ... + radius` | `radius` is not set yet | Kept: undefined, has to get the value the original sees |
| `Human1.c`, `apex` and `downTime` | Not set if no jump is high enough | Kept, with the value of the original (`include/unset.h`) |
| `Z21FSH/unk0081b930.c`, `dist` | Not set in one branch | Kept, with the value of the original |
| 24 more files that include `unset.h` | Read local variables that were never set | Kept, with the value of the original |
| `trex.c:389`, `zonebrp.c:201` | Read values behind a pointer that may not be set | Open |
| `cUnk85a160::FUN_0085aefb` (`DirectMusic.cpp`) | Uses a collection of instruments without a test whether it was loaded | Fixed |
| `Z22BIP/csplane.c`, `sprintf(text, "%6.3f", from)` | Passes a whole vector for one number. The text is not used | Kept |
| `CSM/Convert.c` | `sscanf` with `%i` writes four bytes into variables of one and two | Kept: harmless only on little-endian computers and if the bytes behind them are set later |
| `FUN_0044120a` (`CSM/Loader.c`), `fullPath[80]` | Has no room for the path of a spline if the folder of the game has a long name | Fixed: paths are relative to that folder |
| `FUN_008588a1` (`SoundClass.cpp`) | Uses a MIDI driver that could not be opened | Fixed |
| `FUN_00859a68`, `FUN_00859b76` (`SoundClass.cpp`) | Ask for the size of a file called `midiList[i].midiName`: the name in the source stands in quotes | Kept |
| German program only, `0x42ff8e` | The first speech after the start waits for six frames, but the cutscene takes that for its end: the mouth does not move during the first line | Kept with the files of that edition |
| `FUN_004d5453` (`SupaStat.c`) | What carries the player up overshoots its height by up to 0.8 | As in the edition: the German program has it fixed |
| `cUnk8620c0::FUN_0086a900` (`unk0086a6b0.cpp`) | Reads `kinds[2]` of an array of 2. The original finds a pointer there, which is never equal; another compiler can draw parts of a model twice, and the shadow of the skateboard was too dark | Fixed |
| German program only, `FUN_004205c1` | Takes the first character off every name of a button for the hints, for the `!` before it. `MOUSE1` and `JOY:1` have none and lose a letter | Kept with the files of that edition |
| German program only, `0x432742` | Takes the names of the French keyboard if it does not know the language | Kept with the files of that edition |
| `FUN_0041eabf`, `FUN_0041e534`, `FUN_0041f155` (`SDPad.cpp`) | Clear the states of the frame before, so `FUN_0041f4ba`, which asks whether a key was just pressed, is true as long as it is held | Kept |
