# Working on this repository

This is a port of LEGO Island 2 to modern systems. It is based on a byte-matching decompilation, but **matching is not a goal here**: `docs/source-rules.md`,
`docs/matching.md` and the other documents of the decompilation do not apply. The rules are in `CONTRIBUTING.md`, the plan is in `docs/ROADMAP.md`.

- Behave like the original, bugs included, unless `docs/DIVERGENCES.md` says otherwise.
- Keep the `FUN_...` names, the comments with addresses and the places of the files for now, so that changes of the decompilation can be merged.
- `tools/match.py`, `tools/compare.py` and `tools/audit_source.py` check the matching code. Their results mean nothing here.
- Never add game files, executables, Microsoft tools or extracted assets.
- Commit and push only when the owner asks.
