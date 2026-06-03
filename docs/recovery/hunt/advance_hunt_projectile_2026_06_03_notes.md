# OtAdvanceHuntProjectile 2026-06-03 WIP

Target:
- Manifest row: `OtAdvanceHuntProjectile_00014450`
- Program: `Oregon32.exe`
- Original VA/RVA/size: `0x00414450` / `0x00014450` / `0x1af`
- Current manifest symbol:
  `?OtAdvanceHuntProjectile_00014450_20260603_RealCpp@HuntRuntimeState_00414450_20260603@@QAEXPAX@Z`

References used:
- Ghidra decompile: `tools/ghidra/otwin32/output/onehundredfiftyfirst_hunt_sprite_lifecycle_decompile.c`
- Hunt notes: `docs/recovery/hunt/hunt_sprites_notes.md`
- Earlier shape context: `src/otwin/_recovery/hunt/hunt_loop_projectile_shape_wip.cpp`
- Exact byte anchor: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`

Behavior summary:
- Scans the ordered hunt sprite table at state offset `+0x17c` for the last active projectile sprite (`state == 99`), stopping at an inactive slot or slot index 19.
- Uses `timeGetTime` and the projectile sprite's per-sprite tick interval to gate movement.
- Moves the projectile eight pixels per accepted tick according to trajectory modes `0..4`.
- When the projectile crosses the stored shot target x/y, redraws the scene without the projectile, resolves the shot hit for modes `0..4`, removes the projectile, and returns.
- For an unknown trajectory mode, redraws without the projectile and removes it without resolving a hit.
- Otherwise writes the updated projectile x/y and redraws that sprite slot.

Source-shape notes:
- `trajectory_mode` is an unsigned 16-bit field so VC4 can zero `EAX` and load the mode through `AX`, matching the original unsigned switch dispatch.
- The candidate keeps a `short*` to the projectile x field so `EBX` can hold `&sprite->x` and the final x write can use `[EBX]`.
- Helper calls are local member-shaped dependency stubs so the target can be compared in isolation without touching accepted hunt helpers.

Measurements:
- Baseline before adding this file: full manifest summary reported `175/856` failures, matching the deliberate WIP baseline.
- `_OtAdvanceHuntProjectile_00014450_Wip`: `422/431` raw residual against original RVA `0x00014450`.
- Candidate symbol:
  `?OtAdvanceHuntProjectile_00014450_20260603_RealCpp@HuntRuntimeState_00414450_20260603@@QAEXPAX@Z`
- Candidate RVA in `artifacts/otmatch/vc40/otwin-match-candidates.dll`: `0x00042940`.
- Focused raw diff for candidate vs original `0x00014450`, size `0x1af`: `43/431`.
- Raw diff offsets before masks:
  `0x36, 0x37, 0x38, 0x39, 0x6f, 0x70, 0x71, 0x72, 0x7c, 0x7d, 0x84, 0x85, 0xa7, 0xa8, 0xae, 0xaf, 0xb0, 0xb1, 0xb6, 0xb7, 0xec, 0xf3, 0xf4, 0xf5, 0xf6, 0xfb, 0xfc, 0x132, 0x139, 0x13a, 0x13b, 0x13c, 0x141, 0x142, 0x173, 0x174, 0x17a, 0x17b, 0x17c, 0x17d, 0x182, 0x183, 0x1a5`.
- Proposed mask ranges:
  `0x36-0x39`, `0x6f-0x72`, `0x7c-0x7f`, `0x84-0x87`, `0xa7-0xaa`, `0xae-0xb1`, `0xb6-0xb9`, `0xec-0xef`, `0xf3-0xf6`, `0xfb-0xfe`, `0x132-0x135`, `0x139-0x13c`, `0x141-0x144`, `0x173-0x176`, `0x17a-0x17d`, `0x182-0x185`, `0x1a5-0x1a8`.
- Mask legality:
  - `0x36-0x39` is the imported `timeGetTime` IAT address operand for `FF 15 imm32`; opcode and call schedule match.
  - `0x6f-0x72` is the absolute address operand of the VC4-emitted switch jump table for `jmp dword ptr [eax*4+imm32]`; dispatch opcode, bounds check, and case layout match.
  - The remaining ranges are full `rel32` operands of direct `E8` calls to member-shaped hunt helper dependencies. The call opcodes, argument pushes, `ECX=this` setup, and all branch/register scheduling match; only linked callee addresses differ.
- Focused result: byte-closed after the proposed legal address masks.
- Post-add manifest summary in this shared dirty tree reported `178/856` failures. That is not a promotion verification: several unrelated untracked WIP files from other workers were compiled, and the manifest row still targets `_OtAdvanceHuntProjectile_00014450_Wip`.

Promotion:
- Promoted in `tools/otmatch/functions.vc40-real-cpp.csv` on 2026-06-03.
- Main-agent focused verification reproduced the `43/431` raw address-operand
  diff against `artifacts\otmatch\ahp3`.
