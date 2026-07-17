# OtAdvanceTrailViewportStripScroll isolated VC4 audit

Target: `Oregon32.exe` RVA `0x00007000`, size `0x9d` (157 bytes,
42 instructions).

The retained Product implementation is
`src/otwin/trail/trail_viewport_strip_scroll.cpp`, compiled with Visual C++
4.0 `/O1`.  The current linked verifier result is 62/157 differing bytes with
no mask.  Four trailing bytes in the manifest window are alignment padding
after the candidate's 153-byte body.

Historical recovery TUs explored Product alternatives 1-14, cursor and
register-allocation families 8/16/21/24 and 57-115, alias families 120-129,
and reccmp families 130-149.  The best recorded Wip132 result was 41/157, but
it lived in a multi-function probe TU whose neighboring functions changed VC4
code generation.

The 2026-07-17 audit copied only Wip132's semantic body into the default-off,
one-function TU
`src/otwin/_recovery/trail/trail_viewport_strip_scroll_20260717_lane_wip.cpp`.
All four policy-clean matrix cells--direct member versus typed field pointer,
and natural versus reversed clamp comparison--compiled to identical code:

- 153 bytes and 42 instructions;
- `.text` SHA-256
  `af31193eeec202b7bcb1ea9e12bef08c957089c107d5b49191759c4941e7792d`;
- 64/157 object-level differences, or 61/153 after excluding the complete
  `g_journeyState` DIR32 operand at `+0x02..+0x05` and padding.

Two repeat compiles were stable.  The original loads the viewport width,
stores the span, multiplies it, and then loads the origin.  VC4 instead
multiplies, loads the origin, stores the span, and then loads the width.  The
candidate also retains the clip in `eax` instead of reloading the clip member
for the clamp, which shortens the tail by four bytes.

The isolated audit proves that the historical 41/157 result was TU-context
shaping, not stable promotion evidence.  Revisit only if new field-layout or
source-level alias evidence naturally changes the width/span/multiply/origin
schedule and the final memory-reload clamp.

## `55pct-v4` linked-provenance refresh

Unrelated semantic store-dialog changes relinked the Product image without
changing this source or its VC4 object (`b321068e1dd0edd7689a421fe039ed733de0fbb5ec8558e5bb49007dbc8df24f`).
The hard-offset set remains 62/157; only linked operand values changed. The
refreshed candidate PE is
`1b627c36c75942dbd447b32fcce2c2128c2f436ec67eb1bcd62267428c0b7a4d`,
and the mask-aware function SHA-256 is
`1f12c1e39cb641bee39381f5925b65cdefc7fd40fe9be2b59e4e688e0757f5d6`.
This is provenance-only rebinding; the freeze disposition is unchanged.
