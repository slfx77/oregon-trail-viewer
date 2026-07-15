# Legacy Exact-Match Staging

Files here are historical byte targets for the original `Oregon32.exe` /
`OREGON32.DLL` under VC4 32-bit MSVC. Many predate the no-ASM policy and use
`__declspec(naked)`, inline ASM, or `_emit`; they are compatibility debt, not
finished decompilation and not a pattern for new work.

New recovery work must be pure C++ accepted by Visual C++ 4.0. Keep partial
attempts isolated under `src/otwin/_recovery/`; promote them to the owning
subsystem only after they are readable and byte-close. Do not add new ASM or
emitted-byte scaffolds here. Existing scaffolds should be retired as their
remaining manifest and link-layout dependencies are removed.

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

Generated files under `_exact/generated/` are legacy bootstrap inventory. Do
not extend or regenerate them as part of semantic recovery.
