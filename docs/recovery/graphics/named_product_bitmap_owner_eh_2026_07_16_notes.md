# Named Product bitmap-owner EH recovery (2026-07-16)

## Scope

This tranche recovers 52 positioned-bitmap cleanup funclets from eight genuine
Product owners compiled by Visual C++ 4.0 with `/GX`:

- `MainWindowRuntimeObject_00405a40` destructor: four bitmap members at
  offsets `0x8c`, `0x64`, `0x3c`, and `0x14`.
- `GeneralStoreDialogState_00407340_Product` constructor: seven bitmap
  members at offsets `0x00` through `0xf0`, followed by the raw indexed
  backdrop state at `0x118` in a `0x128`-byte allocation.
- `StoreExtensionDialogState_004096b0_Product` constructor: six bitmap
  members at offsets `0x00` through `0xc8` in a `0xf0`-byte allocation.
- `TradeOfferDialogState_0040d580_Product` constructor: eight bitmap members
  at offsets `0x00`, `0x28`, and `0x54` through `0x11c`, with the result
  pointer at `0x50`, in a `0x144`-byte allocation.
- `DeathDialogState_00410d90_Product` constructor: seven bitmap members at
  offsets `0x00` through `0xf0` in a `0x118`-byte allocation.
- `RestDialogState_0041e3d0_Product` constructor: four bitmap members at
  offsets `0x00` through `0x78` in a `0xa0`-byte allocation.
- `ChangeRationsDialogState_0041fd20_Product` constructor: a leading
  selection value followed by eight bitmap members at offsets `0x04` through
  `0x11c` in a `0x144`-byte allocation.
- `ChangePaceDialogState_004206a0_Product` constructor: the same recovered
  selection-and-eight-bitmap layout as Change Rations.

The canonical Product sources are:

- `src/otwin/app/application_runtime_lifecycle.cpp`
- `src/otwin/trade/construct_store_dialog_states.cpp`
- `src/otwin/trail/construct_death_dialog_state.cpp`
- `src/otwin/trail/construct_rest_dialog_state.cpp`
- `src/otwin/trail/construct_change_rations_dialog_state.cpp`
- `src/otwin/trail/construct_change_pace_dialog_state.cpp`

Named members and compile-time layout checks preserve the recovered allocation
sizes, member offsets, construction order, and reverse cleanup graph. No ASM,
recovery-only source, generic surrogate owner, volatile scheduling device, or
compiler-entropy source shaping is used.

## Original evidence

The original constructors allocate the state sizes listed above, construct one
positioned bitmap at each recovered member offset in ascending address order,
and destroy those already-constructed members in reverse order on exceptional
exit. The original main-window destructor destroys the four real owned bitmap
members in descending offset order. Ghidra decompilation and original
disassembly agree on these owner layouts and cleanup sequences.

All candidate locators are qualified by the Product object and expressed as a
stable parent-symbol-relative offset. The existing masks cover only the four
bytes of each compiler-generated `jmp rel32` operand to the positioned-bitmap
destructor; frame/member offsets and all other instruction bytes remain hard.

## Match and audit result

All 52 targeted rows match and pass. They contribute 151 original instructions
and 620 original bytes.

Final validation artifacts:

- Candidate directory:
  `a/checkpoint50_product_eh_named_owners_final_probe`
- Matcher result:
  `a/checkpoint50_product_eh_named_owners_final_probe/function-match-results.csv`
- Targeted result: 52/52 rows have `actual_status=match` and
  `verification_status=pass`.
- Full matcher result: 685 rows pass, 169 remain allowed WIP, two are
  promotion-ready WIP, and the only verifier error is the unrelated
  `OtInitRiverSpriteLayerFromResource` candidate-symbol drift in an object
  being edited by the parallel route-scene tranche.
- Mask audit:
  `a/checkpoint50_product_eh_named_owners_final_probe/mask-audit.csv`; all
  686 masked rows are fully validated, with zero partial, unexplained, debt,
  or full-function masks.
- Product source-policy audit: 219 roots and 242 quoted-include-closure
  sources; zero recovery includes, ASM-like policy findings, volatile or
  compiler-entropy findings, and zero dependency-policy findings.

The strict Product EXE link was intentionally deferred to the combined root
checkpoint: a parallel Hunt edit made its candidate object newer than this
frozen directory, so the Product build stopped at its object-freshness guard
before linking. This is not a link failure attributable to these owners.
