# `OtFormatGameMessageText_0001ac80` VC4 Tail-Merge Audit

## Result

The current Product implementation remains the best policy-clean semantic
candidate, but it is not byte-identical and must remain `expected_status=wip`.
It compiles to the original 669-byte function size under VC4 `/O1`, and all
code before offset `0x1c1` and from offset `0x201` through the return is exact
after validated address-operand normalization.

The focused matcher reports one allowed WIP mismatch, zero verifier errors,
and a first unmasked difference at `0x1c1`. The original contains 208
instructions, so this row receives no instruction credit while it is WIP.

## Exact Residual

The only hard differences are 63 bytes in `0x1c1-0x200` (every byte except
`0x1ff`). They are one VC4 switch-tail selection:

- The original emits the `@H` (`reflexive_text`) case as a complete indexed
  store, and merges the `@O` (`object_text`) case with the final `@n`
  (`active_name_pointer`) indexed-store tail.
- The clean Product source emits the semantically equivalent inverse layout:
  VC4 merges `@H` with `@n`, while emitting `@O` as a complete indexed store.
- Both layouts reconverge at the `@S` case at offset `0x201`; later formatting,
  capitalization, loop, epilogue, and return bytes are exact.

This is opcode/control-flow drift and cannot be masked.

## Mask Provenance

The existing 15 ranges cover 60 bytes:

```text
14-17 52-55 90-93 106-109 116-119 123-126 222-225
315-318 321-324 327-330 335-338 384-387 391-394
606-609 632-635
```

`audit-function-masks.ps1 -RequireValidated` validates all 15 ranges as full
address operands, with zero partial or unexplained ranges and no full-function
mask. The raw comparison has 120 differing bytes; removing the address
operands leaves exactly the 63-byte switch residual above.

## Clean Source Forms Tested

The following genuine source alternatives were compiled in isolation with
VC4. None selected the original tail pair while preserving the already-exact
body:

- `const char*`, mutable `char*`, and 32-bit integer vararg-slot arrays;
- direct member, byte-address, indexed, pointer-slot, array-reference, and
  inlined accessor forms for `reflexive_text`;
- direct, case-local, and live temporary forms for `object_text`;
- a common `@O`/`@n` pointer/store path;
- split assignment/increment and meaningful local-index forms; and
- an explicit signed-character or direct switch expression.

Case-local variants fold back to the same 63-byte residual. A live object-text
temporary changes the dispatch register schedule. An explicit shared pointer
path makes VC4 over-merge most switch cases and shortens the function. Turning
off global optimization changes the complete function and is not evidence for
the original build.

No `register`, `volatile`, inline assembly, naked body, emitted bytes, dead or
dummy operation, translation-unit entropy, or widened mask was used. Further
closure would require new evidence about the original source/compile context;
the current readable Product source and manifest WIP status are retained.

## Verification Artifacts

- Isolated final object/disassembly: `a/wave50_game_message_text/final_wip.*`
- Focused matcher: `a/wave50_game_message_text/focused-results.csv`
- Focused mask audit: `a/wave50_game_message_text/focused-mask-audit.csv`
- Stable linked candidate used for the focused check:
  `a/checkpoint50_product_eh_dialog_states_final`

## `55pct-v4` linked-provenance refresh

Unrelated semantic store-dialog changes relinked the Product image without
changing this source or its VC4 object (`057fb61f30ced06cd61b582620c96a6002e4f33bc1bdac98766847c7b1b5d653`).
The hard-offset set remains 63/609 (121/669 raw); only linked operand values
changed. The refreshed candidate PE is
`1b627c36c75942dbd447b32fcce2c2128c2f436ec67eb1bcd62267428c0b7a4d`,
and the mask-aware function SHA-256 is
`4c86deb97257473d5d8d72c506d5c4de18dacfcba1c9611f5d7261d435cae3ee`.
This is provenance-only rebinding; the freeze disposition is unchanged.
