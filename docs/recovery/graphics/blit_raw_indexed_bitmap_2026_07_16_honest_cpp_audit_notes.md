# OtBlitRawIndexedBitmap honest-C++ audit, 2026-07-16

Target: `OtBlitRawIndexedBitmap`, `Oregon32.exe` RVA `0x000105a0`,
size `0xbb` (`187` bytes, `67` Ghidra instructions).

## Frozen baseline

- Product source:
  `src/otwin/graphics/load_raw_indexed_bitmap.cpp`
- Source SHA-256:
  `f1ae1ee019ae830816977a8ebe5e67851453fa424b7ab15990c3000ae01c7367`
- Candidate symbol:
  `?OtBlitRawIndexedBitmap_Product_004105a0@RawIndexedBitmap_00410490_Product@@QAEXPAXHH@Z`
- Candidate object:
  `src_otwin_graphics_load_raw_indexed_bitmap.obj`
- Baseline artifact:
  `a/wave50_blit_raw_baseline`
- Frozen manifest SHA-256:
  `8520266e604d60c6164c4bb45c1cdc261bb18ff01ff338dfc83afd35241c9b0f`
- Full matcher snapshot: `720` pass, `135` allowed WIP, zero verifier
  errors, and two unrelated promotion-ready WIP rows.

The focused baseline has `40/187` raw byte differences. The manifest's only
mask is `171-174` (`0xab-0xae`), the validated absolute IAT operand of the
final `StretchDIBits` call. After excluding that operand, `36` real code bytes
still differ and the row remains `allowed_wip`.

The body is byte-identical through offset `0x82`. The residual begins in the
final call setup. The original compiler preloads the four reused values before
the first push:

```text
mov edx, [esi+10h]      ; height
mov ecx, [esi+14h]      ; width
mov ebx, [esp+18h]      ; y
mov edi, [esp+14h]      ; x
push 0CC0020h
```

The direct readable Product source loads `height` and `width` first, but delays
the `y` and `x` loads until argument pushes are already in progress. The call
arguments and the post-call `last_x`/`last_y` stores are semantically correct;
only VC4 scheduling differs.

## Policy-compliant source-shape trials

All trials used Visual C++ 4.0 with `/Gd /Zl /O1`. They contained no ASM,
`__declspec(naked)`, `_emit`, `volatile`, `register`, dead reads, dummy values,
or fabricated dependencies.

- Plain and `const` snapshots of `height`, `width`, `y`, and `x` did not
  preload the coordinates. The four-scalar form also reversed the dimension
  registers and measured `43/187` raw differences.
- Plain `x`/`y` snapshots declared before the palette loop optimized back to
  the `40/187` direct baseline.
- A named destination structure, alternate field/initialization order, and a
  two-element destination array all optimized back to the direct baseline.
- An inline, readable raw-bitmap drawing wrapper was fully inlined, but either
  reproduced the baseline or reversed the dimension register assignment.
- A single comma-sequenced call-and-coordinate update reproduced the baseline.
- `/G3`, `/G4`, `/GB`, `/O2`, `/Ob0`, and `/Oi-` retained the same scheduling.
  `/G5` and `/Oy-` changed earlier function layout and are not viable matches.

The prior probe matrix was also recompiled for comparison. Its ordinary direct
C++, plain local copies, and simple scalar aggregates all reproduce the
delayed-load tail. The previously recorded mask-only closure obtains the four
desired early loads by combining `register` hints with irrelevant addresses of
the by-value `x` and `y` parameters. That formulation is deliberately excluded:
the local-address round trips have no program meaning and violate the current
source policy.

## Decision

No honest source-only closure was found. The Product source was restored to the
frozen SHA-256 above, and the manifest row remains `expected_status=wip` with
only the legitimate `171-174` IAT mask. No partial code mask or promotion is
proposed. A future retry needs new evidence about the original high-level
coordinate abstraction or a policy-compliant VC4 allocation mechanism; cycling
more scalar declaration orders is unlikely to improve this row.

## `55pct-v4` linked-provenance refresh

Unrelated semantic store-dialog changes relinked the Product image without
changing this source or its VC4 object (`6437887d0b6f241c9c966686cf09e95c2d2a6a091293514acbde436b2fe41c7a`).
The hard-offset set remains 36/183 (40/187 raw); only linked operand values
changed. The refreshed candidate PE is
`1b627c36c75942dbd447b32fcce2c2128c2f436ec67eb1bcd62267428c0b7a4d`,
and the mask-aware function SHA-256 is
`b61c9f18c63d59df3714d70a71d9aabc7c3d808533f9bc9cb2082db072d7ca34`.
This is provenance-only rebinding; the freeze disposition is unchanged.
