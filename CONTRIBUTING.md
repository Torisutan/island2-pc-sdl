# Contributing

`main` always builds. One branch for each feature (`feature/short-name`, `fix/short-name`), finished there, then a pull request into `main`.

## Rules for the code

- **No game data, no executables, no Microsoft SDK files** in the repository.
- **Portable:** 64-bit Linux is the first goal. No new assembly, no pointers stored in ints, no new structures read raw from files. Windows, SDL and graphics
  APIs belong behind small headers of our own, not in game code.
- **Same results** as the original, in everything that decides how the game plays. That includes the order of additions.
- **Every difference from the retail game** gets a line in [docs/DIVERGENCES.md](docs/DIVERGENCES.md) in the same pull request. Bugs of the original go into
  [docs/BUGS.md](docs/BUGS.md), errors of the decompilation into [docs/DECOMPILATION.md](docs/DECOMPILATION.md).

## Merging the decompilation

```
git fetch upstream
git merge upstream/main
```

Then write the merged commit into `UPSTREAM`. If `sources.txt` has changed, change `cmake/Sources.cmake` in the same way: it holds the same files in the same order.
