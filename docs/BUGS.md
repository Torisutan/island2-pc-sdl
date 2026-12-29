# Bugs of the original

Found while porting. "Kept" means that the port still has the bug.

| Where | Bug | State |
|---|---|---|
| `FUN_004392c0`, `FUN_00439320` (`unk004391a0.cpp`) | Look at 48 entries of tables that have fewer | Fixed |
| `FUN_006fd1b0` (`Z40APO/Brickbot.c`) | Sets the entries 8 and 9 of an array of 8 | Fixed |
| `SGwalk.c`, `skate.c` | `&normal.y > 0` tests the address, not the value, and is always true. Probably only slopes that face up were meant | Kept, the test is gone |
| `Collision.c`, `length = ... + radius` | `radius` is not set yet | Kept: undefined, has to get the value the original sees |
| `Human1.c`, `apex` and `downTime` | Not set if no jump is high enough | Kept: undefined |
| `Z21FSH/unk0081b930.c`, `dist` | Not set in one branch | Kept: undefined |
| `Z22BIP/csplane.c`, `sprintf(text, "%6.3f", from)` | Passes a whole vector for one number. The text is not used | Kept |
| `CSM/Convert.c` | `sscanf` with `%i` writes four bytes into variables of one and two | Kept: harmless only on little-endian computers and if the bytes behind them are set later |
