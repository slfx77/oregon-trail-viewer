# OtShouldRemoveFallingHuntTarget 2026-06-05 reccmp WIP

## Target

- Original program: `Oregon32.exe`
- RVA: `0x000138d0`
- VA: `0x004138d0`
- Exact size from manifest: `0x0000044a` bytes, `1098` decimal
- Current manifest symbol: `_OtShouldRemoveFallingHuntTarget_000138d0_Wip`
- Current manifest note: scaffold-like WIP, previously measured at roughly `1054/1098` residual bytes.

## Local Context

- Ghidra decompile checked in:
  - `tools/ghidra/otwin32/output/fiftyeighth_graphics_decompile.c`
  - `tools/ghidra/otwin32/output/onehundredfiftyfirst_hunt_sprite_lifecycle_decompile.c`
- Nearby hunt notes identify this as the hit/falling target disappearance test for occluded hunt scenery.
- The function does not make direct calls. It reads the active sprite slot, computes a scene id from state offsets `0x160` and `0x164`, reads sprite `x`, `y`, `width`, and `height` at offsets `0x28`, `0x2a`, `0x2c`, and `0x2e`, then tests the sprite right edge and bottom edge against scene-specific bands.

## WIP Source

Created the default-disabled probe translation unit:

- `src/otwin/_recovery/hunt/should_remove_falling_hunt_target_20260605_reccmp_wip.cpp`
- Enable flag: `OTWIN_ENABLE_SHOULD_REMOVE_FALLING_HUNT_TARGET_20260605_RECCMP_WIP`

Probe symbols:

- `?OtShouldRemoveFallingHuntTarget_004138d0_20260605_ReccmpP1@OtHuntState_004138d0_20260605@@QAEHH@Z`
- `?OtShouldRemoveFallingHuntTarget_004138d0_20260605_ReccmpP2@OtHuntState_004138d0_20260605@@QAEHH@Z`
- `?OtShouldRemoveFallingHuntTarget_004138d0_20260605_ReccmpP3@OtHuntState_004138d0_20260605@@QAEHH@Z`

`P3` is the best readable candidate in the file. It keeps the original high-to-low bottom-y band order, uses the canonical `>= 0x4b3c` and `>= 0x4b50` scene guard, and avoids mutating the base `x` value in the final scene group.

## Build And Measurement

Candidate builds were made under:

- `a/should_remove_falling_hunt_target_20260605_reccmp_p1`
- `a/should_remove_falling_hunt_target_20260605_reccmp_p2`
- `a/should_remove_falling_hunt_target_20260605_reccmp_p3`
- `a/should_remove_falling_hunt_target_20260605_reccmp_p4`
- `a/should_remove_falling_hunt_target_20260605_reccmp_final`

Build command shape:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\should_remove_falling_hunt_target_20260605_reccmp_p3 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_SHOULD_REMOVE_FALLING_HUNT_TARGET_20260605_RECCMP_WIP=1') }"
```

Focused byte and disassembly diffs were run with `tools/otmatch/diff-symbol-bytes.ps1` and `tools/otmatch/diff-symbol-disasm.ps1` against `Oregon32.exe`.

Measured results:

- Current scaffold in a focused candidate build: `1053/1098` raw differing bytes.
- `P1`, decompile-literal low-first nested checks: `604/1098` raw differing bytes.
- `P2`, cached `right_x` high-level shape: `997/1098` raw differing bytes.
- Initial `P3`, high-to-low bottom-y bands before final-group fix: `239/1098` raw differing bytes.
- Best `P3`, final-group `right_x` fix: `63/1098` raw differing bytes.
- `P4`, rejected range-spelling experiment with `> 0x4b3b` and `> 0x4b4f`: `67/1098` raw differing bytes.

Scratch reccmp for best `P3`:

- Scratch manifest: `a/should_remove_falling_hunt_target_20260605_reccmp_p3/reccmp-p3-manifest.csv`
- Final report: `a/should_remove_falling_hunt_target_20260605_reccmp_final/reccmp_final/otmatch-reccmp-report.json`
- Earlier P3 report: `a/should_remove_falling_hunt_target_20260605_reccmp_p3/reccmp_p3/otmatch-reccmp-report.json`
- Reported similarity: `84.52%`
- Candidate RVA from map: `0x00048280`

## Blockers

This WIP is not promotable. The remaining bytes are not legal relocation, IAT, global, direct-call, or jump-table operand masks.

The main residual pattern is register allocation, visible from the first basic block and repeated at every right-edge test:

- Original loads `scene_base_resource` first and adds `scene_variant_offset`: `mov esi, [ecx+0x160]`, `add esi, [ecx+0x164]`.
- Candidate `P3` loads them in the opposite order: `mov esi, [ecx+0x164]`, `add esi, [ecx+0x160]`.
- Original keeps the sprite pointer in `ECX` and the base x coordinate in `EDX`.
- Candidate keeps the sprite pointer in `EDX` and the base x coordinate in `ECX`.
- Original right-edge tests encode `mov ax, [ecx+0x2c]` followed by `add eax, edx`.
- Candidate encodes `mov ax, [edx+0x2c]` followed by `add eax, ecx`.

Representative non-maskable mismatches from the focused disassembly:

- `0x4138d6` original scene load order versus candidate at `0x10048286`.
- `0x4138e4` original sprite pointer load into `ECX` versus candidate sprite load into `EDX` at `0x10048292`.
- `0x413937`, `0x413960`, `0x413989`, and later repeated right-edge width loads use `[ecx+0x2c] + edx` in the original versus `[edx+0x2c] + ecx` in the candidate.

Those bytes are ModR/M and register-encoded instruction differences. They are opcode/register scheduling mismatches, not maskable address operands. No masks are proposed.

## Decision

Keep `P3` as the readable WIP and do not promote. The candidate is useful because the control-flow and constants are almost entirely recovered, but the remaining `63/1098` raw byte residual is non-maskable.
