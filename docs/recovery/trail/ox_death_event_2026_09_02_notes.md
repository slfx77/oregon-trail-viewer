# OtRunOxDeathEvent semantic closure

Date: 2026-09-02

## Result

`OtRunOxDeathEvent_000164f0` is now a strict Product C++ match. The retained
implementation in `src/otwin/trail/ox_death_event_20260716.cpp` has the
original 202-byte, 56-instruction VC4 body. Schema-4 verification reports zero
hard differences after twelve validated full address operands are excluded.

The function primes the active event, formats the ox-death message, clears the
sick-ox state, removes the dead team, updates the route-stop bit, and posts the
message while either a living party member or the queued message remains.

## Closing source evidence

The former readable implementation was already instruction-identical through
offset `0x51`, but its combined condition let VC4 remove the original branch at
offset `0x52`. The original stream tests the saved no-oxen bit, tests remaining
oxen, and then tests the saved bit again before clearing it. Expressing those
three genuine source decisions as nested guards restores the two-byte branch
and every downstream instruction boundary. Removing the old `register` hints
does not alter the recovered allocation.

The final operand was also changed from a legacy function-pointer alias to a
canonical `__declspec(dllimport)` declaration of `SendMessageA`. This preserves
the original `FF 15` shape and makes schema-4 prove the same
`USER32.dll!SendMessageA` import identity rather than accepting only coincident
bytes.

The final source SHA-256 is
`6e9da24c7348e9ecc0525b878e6124ff5a3e1aaba9edcdec0761a40b470bec06`.
No ASM, `_emit`, naked body, `volatile`, register hint, dead operation, fake
dependency, translation-unit coloring, or widened semantic mask is retained.

## Mask review

The manifest mask contains twelve decimal ranges and 48 bytes:

```text
7-10 17-20 22-25 27-30 42-45 48-51
126-129 146-149 151-154 168-171 180-183 193-196
```

Every range is a complete, same-offset four-byte address operand. Manual
original/candidate map and disassembly review identified the non-import targets
as the event-context call, event-text owner and formatter, five Journey-state
loads, living-party counter, event message buffer, and dialog window. The last
range is the identity-checked `SendMessageA` IAT operand. No opcode, register,
branch displacement, field offset, or other semantic instruction byte is
masked.

## Evidence

- Nested-guard trial: `artifacts/otmatch/sessions/55pct-20260901-v2/lanes/ox-death-clean-closing/focused-results.evidence.json`
- Canonical-import closing trial: `artifacts/otmatch/sessions/55pct-20260901-v2/lanes/ox-death-direct-import/focused-results.evidence.json`
- Retained schema-4 verifier: `artifacts/otmatch/sessions/55pct-20260901-v2/lanes/ox-death-retained-final/retained-function-match-results.csv`
- Validated mask audit: `artifacts/otmatch/sessions/55pct-20260901-v2/lanes/ox-death-retained-final/retained-mask-audit.csv`
- Reviewed dossier: `artifacts/otmatch/sessions/55pct-20260901-v2/dossiers/ox-death-closing/Oregon32.exe-OtRunOxDeathEvent_000164f0-dossier.json`

The retained full verifier reports 746 passes, 111 allowed WIP rows, and zero
errors. Provisional strict coverage is 35,266/64,499 instructions (54.68%), a
56-instruction gain over the preceding passed checkpoint.
