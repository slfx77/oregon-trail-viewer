# OtUpdateTrailViewportRouteStripState clean VC4 audit - 2026-07-16

Target: `Oregon32.exe` RVA `0x00006f70`, size `0x87` (135 bytes,
39 instructions).

The current Product implementation in
`src/otwin/trail/trail_viewport_route_strip.cpp` remains the best policy-clean
VC4 `/O1` candidate. It preserves the original function size and instruction
count. A linked comparison reports 12 raw differing bytes. The direct loader
call remains a same-offset operand at `25-28`, but the journey-state operand
moved in the candidate and cannot be normalized at original offsets `79-82`.
After the one paired operand mask, nine hard bytes remain across 131 compared
bytes.

The residual is one independent-instruction scheduling choice:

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

The rest of the 135-byte body is aligned. Because the reordered opcodes are
real code bytes rather than relocatable operands, the row must remain WIP.

Archived source variants explain the historical exact schedule: the global
pointer object was declared `volatile`. That forces the load ahead of the
subtraction, but volatility used only to constrain code generation is outside
the current semantic-source policy and was not restored.

Clean probes included a plain and const journey local, a const reference,
separate progress-value and multiplication statements, an adjusted-clip
value, comma-expression sequencing, meaningful placement-input aggregates,
typed one-pointer global storage with member/dereference/subscript accessors,
and documented VC4 optimizer toggles. The optimizer either folded these back
to the five-byte plateau or changed already-matching arithmetic scheduling.
No `register`, `volatile`, inline assembly, dummy dependency, dead operation,
or translation-unit entropy was retained.

The source was left unchanged. The manifest later removed `79-82` when paired
candidate-side operand validation exposed that stale mask. Isolated probe
objects and the baseline disassembly are under
`a/route_strip_clean_lifetime`; the linked comparison used
`a/wave50_hunt_spawn/product`.
