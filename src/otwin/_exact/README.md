# Exact (byte-matched, unreadable) match candidates

Files here byte-match the original `Oregon32.exe` / `OREGON32.DLL` under VC4
32-bit MSVC, but they are not human-readable. They typically use
`__declspec(naked)` + `_emit` byte scaffolds because the modern toolchain
can't reproduce the original's exact codegen choices (register allocation,
instruction scheduling, peephole branch shape). See
[../../docs/exact-to-semantic-backlog.md](../../../docs/exact-to-semantic-backlog.md)
and the [feedback memory on VC4 register allocator](../../../../.claude/projects/c--Users-mmc99-source-repos-OTWINRe/memory/feedback_vc4_register_allocator_blocker.md).

## Layout

Subsystem-organized, mirroring the parent `src/otwin/<subsystem>/` tree:

```
_exact/
├── app/        UI/dialog/window/CRT exact promotions
├── audio/      MCI exact promotions
├── graphics/   bitmap/sprite/window exact promotions
├── hunt/       hunt-cluster exact promotions
├── river/      river-crossing exact promotions
├── strings/    string-table / charset conversion exact promotions
├── trail/      trail map / event / journey exact promotions
└── generated/  auto-generated coverage scaffolds + small-stub batches
```

## Promoting out of `_exact/`

Goal: every function eventually moves OUT of `_exact/` and into its
subsystem's readable `.cpp` once a real-C++ rewrite also byte-matches.

1. Pick a function from one of the `exact_promotions.cpp` files under
   `_exact/<sub>/`.
2. Write a readable C++ rewrite in `src/otwin/<sub>/<descriptive_name>.cpp`
   under the same `extern "C"` symbol export.
3. Compile via `tools/otmatch/build-match-candidates.ps1` and verify the
   bytes still match via `tools/otmatch/match-functions.ps1`.
4. Once verified, delete the function's body from `_exact/<sub>/exact_promotions.cpp`
   and update the manifest row in `tools/otmatch/functions.vc40-real-cpp.csv`
   to point at the new symbol.

## What does NOT belong here

- Auto-generated stubs that haven't been classified (use `_exact/generated/`)
- Readable C++ that happens to have ugly comments (those go in their normal
  subsystem dir as `<name>.cpp` or `<name>_notes.cpp`)
- New code not derived from the original binary
