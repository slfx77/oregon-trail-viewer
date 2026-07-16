# TrailGame dialog-state constructor recovery (2026-07-16)

## Scope

- Original owner: `OtConstructTrailGameDialogState` at Oregon32.exe RVA
  `0x0002efa0`, size `0x346`, 178 instructions.
- Product source:
  `src/otwin/trail/construct_trail_game_dialog_state.cpp`.
- VC4 symbol:
  `??0TrailGameDialogState_0042efa0_Product@@QAE@XZ`.
- Canonical Product object:
  `src_otwin_trail_construct_trail_game_dialog_state.obj`.

The recovered `0xa58`-byte owner has 48 individually named positioned-bitmap
members, the rectangle at `0x790`, a 12-element positioned-bitmap array at
`0x7a0`, the overlay at `0x980`, and the route-audio bitmap at `0x9e0`.
Compile-time layout checks protect the offsets that determine VC4's member
construction and exception-cleanup order.

## Match result

The constructor and all 50 individual positioned-bitmap unwind funclets match.
The constructor mask contains complete four-byte address operands only: the
VC4 exception-handler reference, constructor/destructor calls and pointers,
and the vector-constructor-iterator call. The direct-jump masks on the 50
funclets likewise cover only their complete `rel32` operands.

The accepted tranche contributes 328 original instructions: 178 from the
constructor and 150 from its 50 individual cleanup funclets.

## Deliberate WIP residual

`OtMfcCxxFrameRegister_0042e341`, the 24-byte vector-array cleanup helper,
remains WIP. Its owner-relative candidate at constructor offset `+0x362` is
structurally identical except at byte `0x10`:

- original: `push 0x28` (positioned-bitmap element size)
- VC4 candidate: `push 0x0c` (array count repeated as the size)

That byte is semantic and is deliberately unmasked. The existing two masks on
the row cover only the pushed destructor address and the vector-destructor
iterator's direct-call operand.

Source-shape probes using default versus packed layout, a typedef array, an
opaque 40-byte bitmap payload, and different VC4 optimization settings all
retained the `0x0c` residual. A wrapper owner changed the unwind graph and was
therefore not a valid replacement. Future work should retain the genuine
Product owner and solve the compiler shape rather than mask this immediate.

## Product-graph context

The constructor is a canonical Product source and replaces the former generic
WIP manifest owner. The original allocating caller,
`OtSetupTrailGameDialogWindow` at RVA `0x0002ee60`, is still recovery-only; its
absence from the accepted manifest does not change this constructor's Product
source-closure classification.
