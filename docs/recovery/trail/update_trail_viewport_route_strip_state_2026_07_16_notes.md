# OtUpdateTrailViewportRouteStripState clean VC4 audit - 2026-07-17

Target: `Oregon32.exe` RVA `0x00006f70`, size `0x87` (135 bytes,
39 instructions).

The Product implementation in
`src/otwin/trail/trail_viewport_route_strip.cpp` has the original function
size, instruction count, ABI, branch topology, object offsets, and arithmetic.
It now embeds the canonical 0x28-byte positioned-bitmap layout at owner offset
`+0x278`, reads its signed width at owner offset `+0x28c`, and calls
`OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp` directly.

That dependency correction removes a synthetic wrapper which previously hid
behind the masked call. Object relocation review proves the candidate rel32 at
function offset `0x18` now names the canonical loader, matching the original
target at `0x0040ba40`. The manifest mask `25-28` covers only the complete
direct-call displacement; its non-import target identity was reviewed
manually.

The canonical source has 17 raw differing bytes. After the four-byte call
mask, 13 hard bytes remain across 131 compared bytes. Four are two ModR/M
displacements caused by VC4 reversing the two commutative foreground-boundary
subtractions after the wrapper was removed. The other nine are the established
independent-instruction scheduling choice:

```asm
; original
mov ecx,[g_journeyState]
sub edx,2
movsx ecx,word ptr [ecx+8Ah]

; policy-clean VC4 candidate
sub edx,2
mov ecx,[g_journeyState]
movsx ecx,word ptr [ecx+8Ah]
```

An official opposite-source-order trial left both subtraction instructions in
the same candidate order, so it did not recover the four added bytes. Earlier
clean probes covered plain and const locals, a const reference, separate
progress and clip values, comma sequencing, placement aggregates, typed global
storage forms, and documented optimizer modes. The only historical spelling
that closed the journey-load schedule used `volatile` solely for code
generation and remains prohibited.

The canonical direct-loader and bitmap-width corrections are retained because
they fix dependency and field identity without fake work. The function remains
WIP and frozen for byte shaping. Revisit only with authentic global-storage,
owner-layout, or higher-level expression evidence that naturally changes both
remaining schedules; do not reintroduce the wrapper or use volatility, dead
operations, dummy dependencies, translation-unit entropy, or assembly.

Focused evidence is under
`artifacts/otmatch/sessions/55pct-v2/lanes/route-strip-canonical-loader`, and
the schema-4 boundary is
`artifacts/otmatch/sessions/55pct-v2/working-wave/vc40/function-match-results-canonical-route.csv`.

## `55pct-v4` linked-provenance refresh

Unrelated semantic store-dialog changes relinked the Product image without
changing this source or its VC4 object (`3ac25778ae593fa3b20c413c8d0b61b479b4d7e085df80b327bdb9acb1181545`).
The hard-offset set remains 13/131 (16/135 raw); only linked operand values
changed. The refreshed candidate PE is
`1b627c36c75942dbd447b32fcce2c2128c2f436ec67eb1bcd62267428c0b7a4d`,
and the mask-aware function SHA-256 is
`5d112dabc36337ab999158859c1a36786f73ba89e183f73088f5e721aaa87c49`.
This is provenance-only rebinding; the freeze disposition is unchanged.
