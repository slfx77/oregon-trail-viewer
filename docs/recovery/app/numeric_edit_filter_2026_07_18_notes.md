# Numeric edit filter recovery — 2026-07-18

Target: `FUN_00401000_00001000`, `Oregon32.exe` RVA `0x00001000`, 261 bytes / 102 instructions.

The retained Product implementation in `src/otwin/app/numeric_edit_filter.cpp` now reproduces the complete VC4 instruction shape. It remains ordinary VC4-compatible C++ and contains no assembly, embedded bytes, fake dependencies, or compiler-entropy scaffolding.

## Source-shape results

- The prior explicit three-store buffer clear differed in 64 of 261 bytes.
- Expressing the ten-byte clear as intrinsic `memset` reduced the residual to 55 bytes while preserving the intended packed scratch layout.
- Removing the explicit `GetDlgItem` function-pointer cache and writing the three calls directly let VC4 perform the original import caching itself. That reduced the residual to 16 bytes.
- The final structural diagnostic aligns all 102 instructions without drift: 98 are byte-exact and four differ only in their complete four-byte USER32 import-address operands.

The four manifest masks are limited to offsets `29-32`, `58-61`, `225-228`, and `249-252`. Schema-4 verification validates the paired operand shape and import identities as `GetDlgItem`, `GetWindowTextA`, `SetWindowTextA`, and `PostMessageA` respectively.

## Semantic correction

The first masked verification intentionally failed closed because the retained source called `SendMessageA` at the final site while the original import is `PostMessageA`. Correcting that declaration and call preserves instruction shape and restores the original asynchronous notification behavior. This also corrects the older bootstrap note that described the tail as `PostMessageA` while the then-current Product source still used `SendMessageA`.

## Evidence

- Source-shape plan/results: `artifacts/otmatch/sessions/55pct-v5/lanes/a007-numeric-filter/`
- Final structural diagnostic: `structural-direct.json` (`16/261` raw, `0` structural mismatches)
- Schema-4 verifier: `masked-verifier.csv` (`0` verifier errors; this row is promotion-ready with `245/245` compared bytes exact)

The row remains WIP only until its reviewed dossier and focused zero-hard-result evidence are assembled for a promotion wave.
