# Trail travel viewport constructor recovery (2026-09-02)

## Scope

- Original identity: `Oregon32.exe|0x000069c0`
- Manifest name: `OtInitTrailTravelViewport_000069c0`
- Product symbol: `??0TrailTravelViewportInitializer_004069c0@@QAE@PAX0PBD@Z`
- Product source: `src/otwin/trail/trail_game_dialog_constructor_dependencies.cpp`
- Product object: `src_otwin_trail_trail_game_dialog_constructor_dependencies.obj`

This lane replaced the old byte-emission WIP with ordinary semantic C++ built
by Visual C++ 4.0.  The recovered constructor now uses the canonical
non-trivial positioned-bitmap members, authentic `/GX` reverse cleanup,
unsigned bitmap resource identifiers, descriptor failure handling, and the
readable route-strip distance calculation.  It is Product-linked, but remains
WIP because nine non-maskable instruction bytes do not match.

## Bound verification result

The restored best source has SHA-256
`1765d08fe83347778b20dcc401c393d1f440a17bc53d53d38648333ac2154644`.
A fresh normal schema-4 verifier run used the 32 complete address/call operand
ranges already recorded in the manifest:

- original file SHA-256: `c81585430a7918f64e4f1af13177c4b533a42179b508c43bb2ab5bcced24c35f`
- candidate file SHA-256: `c5318ebfef44fa6f009263d7ddf1c8fe796dc1f43084c8e51a9003d69a476356`
- candidate object SHA-256: `3d96054555e4458f7eb144534aae61c21b3762193e85458f259dcf21f9943ec0`
- original mask-aware function SHA-256: `c37794171560e0d4e736cf2d61cfb04632f00d29fd8fc9de837cd2f2ac177e42`
- candidate mask-aware function SHA-256: `80beb4a8a7cfd7754008d0415d8d42ff6851fc2d775cb96c6852e7be0b45438b`
- compared bytes: 954 after 128 validated mask bytes
- strict-linked residual: 9 bytes
- hard offsets: `0x10f`, `0x110`, `0x111`, `0x112`, `0x113`,
  `0x11e`, `0x122`, `0x125`, and `0x127`
- mask shape validation: passed
- masked import identity validation: passed

The ignored run artifacts are under
`artifacts/otmatch/sessions/55pct-20260901-v2/lanes/init-trail-travel-viewport/`.
The normal verifier result is
`viewport-freeze-function-match-results.csv`; the final bounded runner result
and restoration evidence are `final-scope-order-results.csv` and
`final-scope-order-results.evidence.json`.

## Stop-loss record

Thirty-two distinct policy-clean variants compiled and produced comparable
results.  One earlier native-`bool` spelling failed under this VC4 environment
and is deliberately not included in that count.  The successful sequence made
two structural improvements:

1. Moving the traveled-distance lifetime ahead of the strip-origin lifetime
   reduced the strict residual from 19 to 14 bytes.
2. Reusing a genuine `segment_span` local for member storage and multiplication
   reduced it from 14 to 9 bytes and made the full route tail exact.

The remaining bytes are register-allocation differences in the initial
viewport-bound calculation.  A separate semantic shape with source SHA-256
`706c5b9c0bd62a4ad04079e5a0d934213e3edb6b9cddfb8915391f156ba9d65f`
made the five-byte right-edge island exact, but reopened the five-byte route
allocator island.  Six compositional variants and the final two distinct
scope/declaration-order probes could not retain both improvements at once.
Simple commutations, casts, `register` hints, short and function-scope bound
locals, and one-use aliases either canonicalized to the same result or
regressed it.

## Freeze decision

The lane is frozen at the readable 9/954 strict-linked result.  Closing the
remaining allocator-only differences would now require speculative shaping
without recovered semantics, so the constructor cannot contribute to exact
coverage.

Reopen only if original source, PDB/type information, an authentic viewport
bounds abstraction, or a controlled VC4 allocator experiment explains how to
retain the exact route-tail allocation while assigning the original registers
to both right and bottom bound calculations.  Do not repeat the documented
local-order, scope, signedness, cast, `register`, or expression-order variants.
