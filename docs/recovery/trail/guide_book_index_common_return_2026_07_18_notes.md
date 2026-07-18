# Guide Book index common-return tail (`0x0040b4a8`)

## Semantic identity

The historical manifest name `OtMfcSehUnwindFunclet_0040b4a8` describes a
Ghidra-split 24-byte region immediately after the reported `0x658`-byte Guide
Book index callback at `0x0040ae50`. It is not an independently callable game
routine. It is the callback's compiler-generated success-return path: place
`1` in the `long` return register, restore the VC4 exception-registration
record and callee-saved registers, release the frame, and return while popping
the four 32-bit `__stdcall` arguments.

The semantic Product source is
`src/otwin/trail/guide_book_dialog_runtime.cpp`. Its parent callback is declared
`extern "C" long __stdcall` with handle, unsigned message, unsigned `wparam`,
and signed long `lparam` parameters. The TU is compiled at the semantic `/O1`
boundary with the reviewed `/GX` exception flag from
`tools/otmatch/vc4-tu-metadata.csv`. The source contains ordinary VC4-compatible
C++ only; the Product audit found no ASM, naked functions, emitted bytes,
`volatile` shaping, fake dependencies, or recovery-source inclusion.

## Type, layout, and ABI review

- The `ret 0x10` shape agrees with four 4-byte `__stdcall` arguments, and the
  constant return agrees with the callback's 32-bit signed `long` result.
- The saved exception record is restored through `fs:[0]`; EDI, ESI, EBX, EBP,
  and ESP are restored in the natural VC4 epilogue. There are no hidden
  parameters, calls, data reads, or independently observable side effects in
  this split tail.
- The parent owns four `PositionedBitmapDescriptorState_0040ba40` members. Its
  compile-time checks retain the descriptor size at `0x28` and the index-dialog
  state size at `0xa0`. This tail does not directly address the aggregate, but
  the owning callback's authentic construction/destruction model is why `/GX`
  and the exception frame exist.
- The original parent ends at this split entry (`0xae50 + 0x658 = 0xb4a8`). The
  still-WIP candidate parent has different internal layout, so the accepted
  row deliberately uses the natural Product symbol plus `0x641`; it does not
  use a recovery-image RVA or a generated scaffold.

## Match and promotion evidence

- Focused source-shape proof:
  `artifacts/otmatch/sessions/55pct-v5/lanes/a005-guidebook-epilogue/focused-results.evidence.json`.
  The meaningful explicit-`long` return spelling produced zero raw and hard
  differences across all 24 bytes, then the runner restored source SHA-256
  `2fc01d4477c903b9bb40c34eb996f3c7fc2b937085c58cf4986e85c2d0759a26`
  and object SHA-256
  `c06a122dec98b9a2a2daf059ad1b090a43ea0ad26717683b232b37fed455594f`
  with a non-trusting focused rebuild.
- The accepted schema-4 verifier row has identical original and candidate
  function hashes
  `ce25bbf0bd2a67abb1269ed91cf0931c46438e59ef4acc636584f80a53e8fb37`,
  zero verifier errors, and 24 compared bytes.
- The row is maskless. It contains no relocation, import, direct-call, or data
  address operand requiring target review; the literal `fs:[0]` slot is part of
  the exception ABI, not a relocatable address.
- The full post-promotion verification retained 728 policy-accepted rows, 128
  deliberate WIP rows, one unrelated promotion-ready WIP row, and zero errors.
  The row contributes 9 instructions and 24 body bytes. The parent Guide Book
  callback remains WIP and receives no additional credit from this promotion.

No Ghidra decompile text exists for the split tail. The hash-bound Ghidra
metrics inventory still identifies it as 9 instructions / 24 `.text` bytes,
and the exact focused bytes plus the ABI decode above are sufficient for this
non-calling compiler epilogue.
