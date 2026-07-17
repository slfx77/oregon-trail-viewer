# OtAnimateTrailViewportFillPalette final residual audit

Date: 2026-07-16

## Outcome

`OtAnimateTrailViewportFillPalette_000070a0` remains a Product C++ WIP. The
existing source in `src/otwin/trail/trail_viewport_palette_runtime.cpp` was
restored unchanged after this audit. No manifest promotion is justified and no
instructions are added to policy-compliant coverage.

The function is already exact in size (`0x299` bytes) and instruction count
(`189` instructions). Its remaining structural difference is confined to one
frame-3 blue-channel threshold comparison.

## Baseline evidence

Frozen comparison artifact:

- `a/checkpoint50_product_eh_dialog_states_final`
- original RVA/size: `0x000070a0` / `0x299`
- candidate object:
  `src_otwin_trail_trail_viewport_palette_runtime.obj`
- candidate symbol:
  `?OtAnimateTrailViewportFillPalette_004070a0_ProductWip@TrailViewportPaletteState_004070a0_ProductWip@@QAEXH@Z`

The raw comparison has `76/665` differing bytes. The candidate object has 16
ordinary `DIR32` relocations in `.otsem`; the current WIP mask lists 14 of
them. The two omitted, genuine full address operands are:

- decimal offsets `94-97` (`0x5e-0x61`): first `g_gamePalette` load
- decimal offsets `101-104` (`0x65-0x68`): cached `AnimatePalette` IAT load

Those eight bytes explain eight of the currently reported 22 unmasked bytes.
If the structural residual is later closed, the complete honest operand mask
is:

```text
5-8 27-30 34-37 56-59 94-97 101-104 130-133 151-154
166-169 175-178 374-377 395-398 410-413 419-422 605-608 642-645
```

The remaining 14 raw differences are real code bytes at:

```text
0x1b5-0x1b8 0x1ba-0x1c1 0x1c5-0x1c6
```

Original VC4 sequence:

```text
1b5  xor eax,eax
1b7  mov edx,7dh
1bc  mov al,[esp+0eh]
1c0  sub edx,ebx
1c2  add edx,edx
1c4  cmp eax,edx
1c6  jge cap_blue
```

Current Product sequence:

```text
1b5  mov edx,7dh
1ba  xor eax,eax
1bc  sub edx,ebx
1be  mov al,[esp+0eh]
1c2  add edx,edx
1c4  cmp edx,eax
1c6  jle cap_blue
```

The two forms are behaviorally equivalent, but the changed instruction order,
ModRM byte, and branch opcode are not address operands and must not be masked.

## Clean source-shape probes

All probes used regular semantic C++ and were compiled in isolation with VC4
`/O1` plus the source's `/Ot` pragma. No ASM, naked functions, emitted bytes,
`register`, `volatile`, dummy work, fake dependencies, or translation-unit
coloring were used.

The following shapes reproduce the same 14 hard bytes:

- inline comparison versus a separately assigned threshold
- meaningful `blue` and `blue_limit` locals in both declaration orders
- explicit `limit = 0x7d; limit -= step; limit += limit`
- algebraically equivalent `0xfa - step * 2`
- direct `entry.blue` versus `entry_pointer->blue` access
- negated relational spelling and a materialized semantic predicate
- an inline semantic blue-channel helper
- `int` versus `long` threshold typing

Equivalent `<=` forms move the blue load into the original order, but require
an added `inc`, a `249` threshold, or a different conditional opcode. Reversing
the inner or outer branches, ternary/switch forms, and explicit label layouts
regress the surrounding block layout, constant propagation, or total function
size. `/Oa` and `/Ow` reduce the function to `0x289` bytes; the other tested
optimization toggles preserve the current residual.

## Precise blocker

With the readable saturating-blue source shape, this VC4 optimizer canonicalizes
`blue < (125 - step) * 2` as `threshold > blue`. Its scheduler consequently
starts the threshold calculation before zero-extending the palette byte and
emits the reversed but equivalent compare. Source shapes that preserve the
original `blue >= threshold` compare cause VC4 to lay out the cap branch first
and reuse the `0xfa` constant, disturbing otherwise exact surrounding code.

Further work needs evidence of an authentic higher-level control or type shape
that makes VC4 retain `blue` as the left comparison operand without changing
the block layout. The 14 hard bytes cannot be resolved honestly by expanding
the mask.

## `55pct-v4` linked-provenance refresh

Unrelated semantic store-dialog changes relinked the Product image without
changing this source or its VC4 object (`8eb57f18bbc201ba1df7002309c2373247fa124125f31f81a4d5f2677ce98d00`).
The hard-offset set remains 22/609 (78/665 raw); only linked operand values
changed. The refreshed candidate PE is
`1b627c36c75942dbd447b32fcce2c2128c2f436ec67eb1bcd62267428c0b7a4d`,
and the mask-aware function SHA-256 is
`3964ffa4bd716b226b3d04d3e1f4c7ac69b2ecc44df675faeeef527ccc04d60d`.
This is provenance-only rebinding; the freeze disposition is unchanged.
