# Bugs of the original

Found while porting. "Kept" means that the port still has the bug.

| Where | Bug | State |
|---|---|---|
| `FUN_004392c0`, `FUN_00439320` (`unk004391a0.cpp`) | Look at 48 entries of tables that have fewer | Fixed |
| `FUN_006fd1b0` (`Z40APO/Brickbot.c`) | Sets the entries 8 and 9 of an array of 8 | Fixed |
| `SGwalk.c`, `skate.c` | `&normal.y > 0` tests the address, not the value, and is always true. Probably only slopes that face up were meant | Kept, the test is gone |
| `FUN_00428ab0` (`Collision.c`), `hit.unk0x2c` and `radius` | Not set, the original takes what is left on the stack. If `unk0x2c` happens to be 1 or 2 there, the height of the ground is off by the height of the model: the car of zone 16 went another way with each compiler | Fixed: 0 and the larger radius, as in the function above it |
| `Human1.c`, `apex` and `downTime` | Not set if no jump is high enough | Kept, with the value of the original (`include/unset.h`) |
| `Z21FSH/unk0081b930.c`, `dist` | Not set in one branch | Kept, with the value of the original |
| `FUN_00601bb8` (`Z14OSD/unk006011e0.c`) | Does not set whether the seagulls keep their height | Kept, with the value of the original |
| More files that include `unset.h` | Read local variables that were never set | Kept, with the value of the original |
| `FUN_006a7e4e` (`trex.c`) | Looks for something in the way of the dinosaur after the finish from a place that was not set, so it depended on the compiler | Kept, with the value of the original: far off the track, nothing is ever in the way |
| `FUN_007d3ee4` (`zonebrp.c`) | Reads a height that was not set and writes it back; no caller uses it | Kept, with the value of the original |
| `/size:` with a size the game does not have | Crash at the start, because no size was left | Fixed: ignored, with a message |
| `cUnk85a160::FUN_0085aefb` (`DirectMusic.cpp`) | Uses a collection of instruments without a test whether it was loaded | Fixed |
| `Z22BIP/csplane.c`, `sprintf(text, "%6.3f", from)` | Passes a whole vector for one number. The text is not used | Fixed: its first number |
| `CSM/Convert.c` | `sscanf` with `%i` writes four bytes into variables of one and two | Fixed: reads numbers of the right size (`%hi`, `%hhi`) |
| `FUN_0044120a` (`CSM/Loader.c`), `fullPath[80]` | Has no room for the path of a spline if the folder of the game has a long name | Fixed: paths are relative to that folder |
| `FUN_008588a1` (`SoundClass.cpp`) | Uses a MIDI driver that could not be opened | Fixed |
| `FUN_00859a68`, `FUN_00859b76` (`SoundClass.cpp`) | Ask for the size of a file called `midiList[i].midiName`: the name in the source stands in quotes | Kept: Miles does not need the size |
| `FUN_00859cda` (`SoundClass.cpp`) | Frees the MIDI file, but keeps the pointers and would free them again if no other file is loaded before | Fixed |
| `g_unk0x0096ed68` (`unk00959030.c`), `Z02LGIB` | Asks for `Lego Town Bridge.sgt`, but the file is called `Town Bridge.sgt`. Nothing plays the piece either. By its instruments it is the bridge between two parts of the music of the town, not music for a place | The piece is played in turn with the first one; as in the original with `/norestored` |
| `WakaSnake1.sgt` | The part that is repeated has no notes: the music plays once, then it is silent | Kept with the files of the game |
| German program only, `0x42ff8e` | The first speech after the start waits for six frames, but the cutscene takes that for its end: the mouth does not move during the first line | Kept with the files of that edition |
| `FUN_004438d0` (`CSM`) | Without a free way it writes in front of the array of the ways | Fixed, as in the German program |
| `FUN_004d5453` (`SupaStat.c`) | What carries the player up overshoots its height by up to 0.8 | As in the edition: the German program has it fixed |
| `cUnk8620c0::FUN_0086a900` (`unk0086a6b0.cpp`) | Reads `kinds[2]` of an array of 2. The original finds a pointer there, which is never equal; another compiler can draw parts of a model twice, and the shadow of the skateboard was too dark | Fixed |
| German program only, `FUN_004205c1` | Takes the first character off every name of a button for the hints, for the `!` before it. `MOUSE1` and `JOY:1` have none and lose a letter | Kept with the files of that edition |
| German program only, `0x432742` | Takes the names of the French keyboard if it does not know the language | Kept with the files of that edition |
| `FUN_007a87f3` (`z60FRE/GameLoop.c`), `nextLevel` and `prevStatus` | Not set if a save made in the main menu itself (zone 0) is loaded: the port ends, the German program goes to zone 1. The game writes such a file only as `SaveDef.lgo`, not into a slot | Open, does not happen in play |
| `FUN_0041487e` (`unk00412d60.c`) | Is meant to delete a save, but calls `_rmdir` on a file | Kept |
| `FUN_0042aa40` (`unk0042a870.cpp`) | The length of a frame may only grow by a factor, so after a frame of length 0 the game stands still for good. After a load there is no protection from it | Kept: no real frame takes no time |
| German program only, `0x40b47d` | Gives the place of the text for loading in pixels to a function that wants it for a width of 640, so the text is below the picture at high resolutions | Kept with the files of that edition |
| `FUN_0040aa70` (`TextureManager.cpp`) | Copies the text for loading into 4 bytes (`g_unk0x0097a0ec`) and writes over the two variables behind them. Nobody reads the copy | Fixed |
| `FUN_004161f5` (`unk00414d00.c`) | Asks what eight lines of a page do, also of pages with three or four, and reads the tables behind them | Fixed, with the values the original finds |
| `FUN_00417c11` (`unk00414d00.c`) | Looks up the line under the mouse before it tests whether there is one | Fixed |
| `FUN_00434190` (`unk00434190.cpp`) | The angle of a particle can be below 0, and then the sine and cosine are read in front of their tables | Fixed |
| `FUN_0042367a`, `FUN_004239bd` (`SDAnim.c`) | An animation that does not repeat stops one behind its last frame, and the pose is read from what lies there | Fixed: the last frame |
| `FUN_00859482`, `FUN_008594e9` (`SoundClass.cpp`) | Set the entry -1 of the voices if the sound does not play: a voice of the other kind counts as free | Fixed |
| `FUN_00857f76` (`SoundClass.cpp`) | Frees the sound effects without stopping them, so Miles can go on reading them | Kept; on Linux they are stopped then (`VoiceForget`) |
| `FUN_00859559`, `FUN_008595a9` (`SoundClass.cpp`) | Ask for the state of the voice -1 | Kept, read what lies in front by its name |
| `FUN_004b9235` (`Z02LGI/StartCSM.c`) | Clears the entry -1 of a table (it counts from 0 instead of 1), and with it `g_unk0x05d4a34c` and `g_unk0x05d4a350` | Fixed, clears those two by their names |
| `FUN_007a9f20` (`z60FRE/Walk.c`) | The figure that walks through the main menu: reads one entry in front of the table of its animations when it turns around during one, and one behind it and behind the table of the figures if a random number is the largest there is | Fixed, with the values the original finds |
| `FUN_00867bd0` (`Effects.c`) | Reads the colour -1 in front of the table. A part of a path of a file lies there, so a texture coordinate is 3e29 | Fixed: 0 |
| `FUN_00863440` (`unk00862050.cpp`) | Copies 32 bytes for each corner from an array of 12 bytes for each, and so reads behind it | Fixed |
| `SGwalk.c`, `g_unk0x05de1e7c` | Zone 21 has no such actor (-1), and the flag is cleared in the memory in front of the actors, also in saves | Fixed |
| `FUN_00444c21` (`unk00444330.cpp`) | Gives back the name of a text that does not exist, from a local variable that is gone by then | Fixed: the name is shown |
| `FUN_0041eabf`, `FUN_0041e534`, `FUN_0041f155` (`SDPad.cpp`) | Clear the states of the frame before, so `FUN_0041f4ba`, which asks whether a key was just pressed, is true as long as it is held | Kept |
| `FUN_004d4541` (`SupaStat.c`) | Divides by zero: the angle was set to its target the line before. The result is infinite | Kept |
| `DrawHUD.c`, `unk0x00 \| 0x200000` and `\| 0x100000` | Always true: probably `&` was meant | Kept |
| `skate.c`, `a < 30 \|\| a > -30` | Always true: probably `&&` was meant | Kept |
| `ModelMess.cpp`, `unk0x03 == 0xff` | Never true, as the variable goes from -128 to 127. The test beside it is the right one | Kept |
| `SGMFIG.c`, `bestWay >= 0` | Always true, as the variable has no sign: without a way in reach the number -1 is asked for | Kept |
| `unk0040e1c0.cpp`, `memset(line, size, 0)` | The last two arguments are swapped, so nothing is cleared | Kept |
| `FUN_00414d00` (`unk00414d00.c`) | Writes into a text of the program | Fixed, with the same result |
| `cUnk887180`, `cUnk88da78` | Deletes objects by a class whose destructor is not virtual | Fixed. No other class of them has a destructor, so nothing changes |
| About 20 calls such as `sprintf(text, name)` | Take a name or a line of the game files for a format: a `%` in it would read what is not there | Fixed (`"%s"`) |
