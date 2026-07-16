# OtAdvanceHuntTargetPathing 0x00413030 Recovery Notes

Target:

- Original: `Oregon32.exe` VA `0x00413030`, RVA `0x00013030`, size
  `0x898` / 2200 bytes / 647 instructions.
- Manifest row: `OtAdvanceHuntTargetPathing_00013030`.
- Product symbol:
  `?OtAdvanceHuntTargetPathing_00413030_Product@HuntRuntimeState_004122b0_Product@@QAEHH@Z`.
- Product source: `src/otwin/hunt/advance_hunt_target_pathing.cpp`.
- Ghidra source:
  `tools/ghidra/otwin32/output/onehundredfiftyfirst_hunt_sprite_lifecycle_decompile.c`.

## Recovered behavior

The method reads the current scene resource id and advances one hunt target
through the scene-specific lane rules. Depending on the scene, vertical band,
travel direction, and sprite bounds, it turns the target around, removes it,
or leaves it active. A final outer-boundary check removes targets that have
fully left the playable area.

The only called dependency is the real Product implementation of
`OtRemoveHuntSpriteSlot_Product`. No null, trivial, or recovery-only dependency
is required.

## Source-shape findings

- Repeated `sprite_slots[slot_index]` expressions reproduce VC4's original
  pointer reload and register allocation; keeping one long-lived slot-pointer
  local does not.
- Vertical lane bands must be expressed from the highest threshold downward.
- Directional interval checks preserve the original upper-bound-then-lower-
  bound ordering.
- Right edges use a distinct `right_x` value rather than changing the saved
  left edge.
- The final outer bounds are the inclusive source conditions `x >= -0x50`
  and `x <= 0x294`.

These are ordinary semantic C++ expressions. The Product source contains no
assembly, register declarations, volatile shaping, dead code, or dummy work.

## Exactness evidence

The VC4 candidate has the same `0x898` size and the same 647 normalized
instructions as the original. The normalized SHA-256 on both sides is:

```text
966a4ea95e5b953bacdb1334ac79e8d2d2b6ba4c56a35b55e92baffaa3aace22
```

There are 40 raw differing bytes, all belonging to ten complete REL32 operands
for calls to `OtRemoveHuntSpriteSlot_Product`:

```text
173-176 252-255 417-420 500-503 583-586
748-751 1299-1302 1389-1392 1479-1482 2169-2172
```

The manifest mask audit classifies every range as a complete known address
operand. It reports zero partial or unexplained ranges and zero mask debt.
After those linker-owned operands are masked, 2160 / 2160 compared bytes pass.

Verification artifacts:

- `a/wave50_hunt_pathing_p4/function-match-results.csv`
- `a/wave50_hunt_pathing_p4/mask-audit.csv`
- `a/wave50_hunt_pathing_p4/product-source-audit.json`
