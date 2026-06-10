# Rafting Obstacle Advance 0x00426880 Notes

## Result

Promoted `FUN_00426880_00026880` on 2026-06-05 as
`RaftingObstacleAdvanceState_00426880::OtRaftingObstacleAdvance_00426880_RealCpp`
in `src/otwin/river/rafting_obstacle_advance_20260605.cpp`.

The closing source detail was using a normal source-order local initializer for
the 60-entry x-coordinate table. Hand-writing the Ghidra/optimized store order
left VC4 free to choose different constant registers, while the initializer made
VC4 reproduce the original grouped table-store schedule.

## Mask Audit

Raw residual against `a\raft26880_product_probe1` was `13/585`:

- `452-455`: `timeGetTime` imported-function pointer operand.
- `515-518`: direct call displacement to the sprite-region extraction helper.
- `532-535`: direct call displacement to the sprite compositing helper.
- `556-559`: direct call displacement to the final blit helper.

No instruction-shape, register-role, or scheduling drift remains outside those
relocation/direct-call operands.

## Verification

Full manifest verification against `a\raft26880_product_probe1` after
re-anchoring the layout-sensitive `write_char` and
`OtMfcSehUnwindFunclet_00422080` candidate RVAs:

- `match: 721`
- `mismatch: 135`
