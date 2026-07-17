# OtBlitSpriteBuffer policy-clean Product audit

Target: `Oregon32.exe` RVA `0x000106e0`, size `0xc7` (199 bytes,
73 instructions).

The strict Product source is
`src/otwin/graphics/sprite_blitter_runtime.cpp`, candidate
`SpriteBlitter_00410660_Product::OtBlitSpriteBuffer_Product_004106e0`.
The current verifier reports 39/199 raw differences, all of which are hard.
The candidate's final `StretchDIBits` IAT operand is real, but it moved away
from original offsets `188-191`; paired operand validation therefore rejects
that historical mask.

The older TailG/TailQ exact result is deliberately not credited: it existed
only in a multi-variant recovery TU and depended on that translation-unit
context.  The isolated Product body is the canonical comparison.

Policy-clean TailA-Q and direct-Product trials covered direct expressions,
named coordinate and dimension locals, scalar aggregates, destination
structures and arrays, inline wrappers, addend order, and `/G3` through `/G5`,
`/GB`, `/O2`, `/Ob0`, `/Oi-`, and `/Oy-`.  Honest forms either reproduce the
current tail or change earlier matching code.  Volatile variants regressed,
and the prior exact-looking register/address probe used irrelevant parameter
address round trips and is prohibited artificial shaping.

The stable residual is the final call schedule.  The original pushes the
source and destination dimensions before loading destination coordinates;
VC4's readable Product lowering interleaves those loads and reloads the device
context from a different stack offset.  This shifts the import call and
epilogue, so the structural bytes cannot be masked.

One final authentic compile-context hypothesis was also tested. The original
places the live bitmap-info cleanup between the sprite constructor and blit,
so the already-accepted cleanup was moved from `utility_stubs.cpp` into the
sprite owner TU without wrappers, dummy code, or padding. The cleanup remained
exact after its two import masks, but the blit remained byte-for-byte at
39/199. Both source files were restored exactly. This raises the supported
meaningful-variant count to 18 and closes the owner-TU revisit condition.

Revisit only with new evidence for an authentic coordinate abstraction or
API-level type that naturally produces the original argument lifetime graph;
do not retry function-order changes or use unrelated TU context.

## `55pct-v4` linked-provenance refresh

Unrelated semantic store-dialog changes relinked the Product image without
changing this source or its VC4 object (`cd56fa66a98b1462f9297ca4a5037edc77818b4deea01ceef630309c4db5574c`).
The hard-offset set remains 39/199; only linked operand values changed. The
refreshed candidate PE is
`1b627c36c75942dbd447b32fcce2c2128c2f436ec67eb1bcd62267428c0b7a4d`,
and the mask-aware function SHA-256 is
`329f80180eedf7aff187b4ede8d88a0f0f28146f0aff82ed267ece1087992cb6`.
This is provenance-only rebinding; the freeze disposition is unchanged.
