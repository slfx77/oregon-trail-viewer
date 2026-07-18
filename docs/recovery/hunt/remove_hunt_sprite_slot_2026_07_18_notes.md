# OtRemoveHuntSpriteSlot exact Product recovery

Target: `Oregon32.exe` RVA `0x00012ea0`, size `0x3d` (61 bytes,
22 instructions).

The recovered Product method removes one active sprite from the ordered
20-entry hunt table. It shifts every later pointer one slot toward the front,
recycles the removed allocation at slot 19, and clears that sprite's active
state. The method is reachable from the exact hunt-target pathing code.

## Source-shape result

The direct indexed loop is the authentic VC4 source shape:

- `slot` remains the loop-carried index;
- `removed` preserves the recycled sprite pointer;
- each iteration copies `sprite_slots[slot + 1]` into
  `sprite_slots[slot]`; and
- the final slot and state update use those same semantic values.

Ordinary `register` locals are sufficient to reproduce the original register
allocation. The older recovery probe's prohibited `volatile` parameter is not
needed. The accepted source contains no ASM, naked code, `_emit`, volatile
shaping, embedded bytes, dead work, or fake dependencies.

## Exactness evidence

Visual C++ 4.0 produces zero raw and zero hard differences over all 61 bytes,
with no mask. The focused source SHA-256 is
`c181f3b1c6488011d44a7e936d8ff0bafc0588b180f3b0b15374226494398285`.
The source-shape runner also reproduced the baseline source, object, normalized
candidate DLL, and map non-trustingly after the trial.

Evidence is under
`artifacts/otmatch/sessions/55pct-v9/lanes/remove-hunt-slot-indexed/`.
