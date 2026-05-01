# Exact Match Staging

Files here byte-match the original `Oregon32.exe` / `OREGON32.DLL` under VC4
32-bit MSVC, but they are not meaningful human-written decompilation yet. They
typically use `__declspec(naked)` + `_emit` byte scaffolds, or source that is
shaped only to preserve bytes.

This directory is a staging area, not the destination. Promote a function out
only after writing readable subsystem code in `src/otwin/<subsystem>/` that
still byte-matches the original. A physical file move does not count as
promotion.

## Layout

```
_exact/
├── app/        UI/dialog/window/CRT exact staging
├── audio/      MCI exact staging
├── graphics/   bitmap/sprite/window exact staging
├── hunt/       hunt-cluster exact staging
├── river/      river-crossing exact staging
├── strings/    string-table / charset conversion exact staging
├── trail/      trail map / event / journey exact staging
└── generated/  auto-generated coverage scaffolds + small-stub batches
```

## Promotion Rule

1. Understand the exact function and write a readable version in the owning
   subsystem directory.
2. Verify the readable version with the VC4 otmatch pipeline.
3. Only after it matches, delete or stop referencing the `_exact` body and
   update the manifest row to the meaningful symbol.

Generated files under `_exact/generated/` should not be hand-edited except when
regenerating the bootstrap inventory.
