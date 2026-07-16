# Dialog bitmap-state EH recovery (2026-07-16)

## Scope

This tranche replaces generic recovery-owner RVA anchors with four genuine
Product dialog-state classes compiled by Visual C++ 4.0 with `/GX`:

- Guide Book: 12 positioned bitmaps in a `0x1e0`-byte state, with members at
  offsets `0x000` through `0x1b8`.
- Talk: 8 positioned bitmaps followed by the talk variant in a `0x144`-byte
  state, with bitmap members at offsets `0x000` through `0x118`.
- Start Date: 19 positioned bitmaps in a `0x2f8`-byte state, with members at
  offsets `0x000` through `0x2d0`.
- River Crossing Choice: a selected-choice pointer followed by 14 positioned
  bitmaps in a `0x234`-byte state, with bitmap members at offsets `0x004`
  through `0x20c`.

The canonical Product sources and owner symbols are:

- `src/otwin/trail/construct_guide_book_dialog_state.cpp`:
  `??0GuideBookDialogState_00409e50_Product@@QAE@XZ`
- `src/otwin/trail/construct_talk_dialog_state.cpp`:
  `??0TalkDialogState_00421020_Product@@QAE@XZ`
- `src/otwin/trail/construct_start_date_dialog_state.cpp`:
  `??0StartDateDialogState_00423da0_Product@@QAE@XZ`
- `src/otwin/river/construct_river_crossing_choice_dialog_state.cpp`:
  `??0RiverCrossingChoiceDialogState_004229e0_Product@@QAE@XZ`

Named members and compile-time layout checks preserve the recovered state
sizes, first/last bitmap offsets, construction order, and VC4 cleanup graph.

## Original evidence

The original dialog procedures allocate the exact state sizes above, invoke
the positioned-bitmap constructor once per member in ascending address order,
and destroy those same members in reverse order. The promoted cleanup ranges
are:

- Guide Book: RVA `0x0000a000` through `0x0000a098` (12 funclets)
- Talk: RVA `0x00021168` through `0x000211c8` (8 funclets)
- River Crossing Choice: RVA `0x00022b47` through `0x00022bfe`
  (14 funclets)
- Start Date: RVA `0x00023f30` through `0x00024034` (19 funclets)

This establishes the owners independently of the former generic
`PositionedBitmapEhOwner*` recovery scaffolds.

## Match and audit result

All 53 owner-relative funclet candidates match and pass. They contribute 156
original instructions and 685 original bytes. Each mask covers only the
complete generated `jmp rel32` operand to the Product positioned-bitmap
destructor; member-offset and frame-access bytes remain unmasked.

Final artifacts:

- Candidate directory: `a/checkpoint50_product_eh_dialog_states_final`
- Matcher result: 53/53 tranche rows match/pass; 625 manifest rows pass,
  230 remain allowed WIP, and there are no verifier errors.
- Mask audit: 686/686 masked rows fully validated; zero partial,
  unexplained, debt, or full-function masks.
- Product source-policy audit: 213 roots and 236 quoted-include-closure
  sources; zero recovery includes, ASM/volatile/compiler-entropy markers,
  or dependency-policy findings.

The strict Product EXE link also succeeds from the final candidate object
directory with 213 Product objects plus one anchor, zero recovery objects,
and no ASM-bearing sources. Its SHA-256 is
`9E4239160A0904DF9B43DB36F55D2C80D96307AF7BD47C40EED33D44FB30BC79`.
As documented by the Product build, that image remains a linkability artifact
with a synthetic `WinMain`; the successful link proves pure-C++ symbol closure,
not runtime completeness.
