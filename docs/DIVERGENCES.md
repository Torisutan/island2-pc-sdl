# Differences from the retail game

| Where | Original | Here | Can it be noticed? |
|---|---|---|---|
| `FUN_00401067`, `FUN_0040108d` | Look for memory leaks with the debug runtime | Empty | No |
| `include/assembly.h` and its users | Assembly for the x87 FPU | C++ with floats, in the same order | No: with the FPU at 24 bits the points, directions, colours and roots of 5 million random inputs are the same bit for bit |
| `FUN_004392c0`, `FUN_00439320` | Search 48 names in tables that have 5, 12 and 45 | Stop at the end of the table | Only if a name was "found" behind a table |
| `FUN_006fd1b0` | Writes two entries behind an array of eight | Does not | No: they fall into the table of asteroids, which is filled afterwards |
| Everything | Local variables start as 0xcc in the files compiled with `/GZ`, new memory as 0xcd | Whatever is there | Wherever the original reads what it never set, see [BUGS.md](BUGS.md) |

## Arithmetic

The game sets no FPU mode and does not pass `DDSCL_FPUPRESERVE` to `SetCooperativeLevel`. According to the documentation Direct3D 7 then sets the x87 FPU to
24 bits, so that every step is rounded to a float. SSE with floats does the same. Two things differ and are open:

- Calculations with `double` are rounded to 24 bits in the original as well, here they are exact.
- Before Direct3D starts, the FPU has 53 bits.

The mode has not been measured in the running original yet.
