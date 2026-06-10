# Startup Window Bounds Parse (`FUN_00401110`) Notes

2026-06-05:

- Promoted `FUN_00401110_00001110` as
  `_OtStartupCommandLineNormalize_20260605_RealCpp` in
  `src/otwin/app/startup_command_line_normalize_20260605.cpp`.
- Behavior: reads the startup window rectangle profile value with
  `GetPrivateProfileStringA`, rejects the default empty value, tokenizes up to
  four space-separated coordinates, rejects an empty rectangle, then accepts
  the persisted bounds only when they sit inside the desktop rectangle.
- Source-shaping details:
  - `#pragma intrinsic(strcmp, strlen)` is required to keep VC4's inline
    string comparisons/length tests.
  - The token cursor is declared as `register char*` so VC4 keeps the nested
    `strchr`/`atoi` parse in the original register shape.
  - The first write to `persisted_rect->left` is intentionally redundant; it
    preserves the original zero-then-`atoi` store sequence.
- Final isolated probe was byte-identical except for legal relocation bytes.
  Manifest masks cover only global/string addresses, USER32/KERNEL32 IAT
  operands, and direct CRT call displacements:
  `4-7 24-27 29-32 36-39 45-48 115-118 132-135 171-174 185-188 220-223 234-237 269-272 282-285 306-309 313-316`.
- Full VC4 verification after rebuild/reanchor reports `716/856` matches and
  `140` deliberate WIP semantic conversion mismatches.
