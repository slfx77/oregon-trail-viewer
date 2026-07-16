# OtPaintHuntResultsText Product recovery - 2026-07-16

Target: `Oregon32.exe` RVA `0x000027b0`, size `0x594` (1428 bytes,
483 instructions).

`src/otwin/hunt/paint_hunt_results_text.cpp` is now the canonical readable
Product implementation. It reconstructs the complete Win32 paint path and the
three result-text paragraphs: hunted-meat totals and pluralization, carried or
discarded meat, shots fired, and the nonzero-meat warning. The recovered data
literal at original VA `0x0043919c` is the sentence period `"."`.

The result record is a four-integer ABI-compatible type containing shots fired,
total pounds, carrying capacity, and kept pounds. Its const
`KeptAllPounds(int)` and `HasDiscardedPounds(int)` accessors are semantic source
shape, not byte scaffolding: passing the already-read total preserves VC4's
original total-then-kept load order and both original compare encodings. The
function otherwise uses ordinary local buffers, Win32 imports, `_itoa`, string
operations, the resource module, journey state, and the living-party helper.

VC4 `/O1` emits the original `0x594`-byte body. The linked candidate has 120 raw
different bytes, all contained within 31 full four-byte address or `rel32`
operands. The manifest masks all 124 bytes occupied by those operands, including
four operand bytes that happen to agree in the linked images. The remaining
1304 compared bytes have identical SHA-256 values, and the function verifier
reports `expected_status=match`, `actual_status=match`, and
`verification_status=pass`.

Verification artifacts are under
`a/wave50_paint_hunt_results_exact_final`:

- `function-match-results.csv` records the exact masked function match.
- `mask-audit.csv` validates every range as a complete known address operand.
- `product-source-audit.json` reports no ASM, volatile, compiler-entropy,
  recovery-include, empty-dependency, trivial-dependency, or sink-only debt.
- `vc4-products/Oregon32-EXE-product-wip.exe` is the successful strict no-ASM
  Product-link artifact. As documented by the build pipeline, its synthetic
  `WinMain` makes it a linkability artifact rather than a runnable game build.

The canonical source is registered in
`tools/otmatch/vc4-exe-product-sources.txt`. The manifest row now selects
`_OtPaintHuntResultsText_000027b0_Product` from
`src_otwin_hunt_paint_hunt_results_text.obj` with status `match`. No original
game asset was added, and the implementation contains no assembly, `register`,
`volatile`, fake dependency, absolute code pointer, or register-forcing marker.
