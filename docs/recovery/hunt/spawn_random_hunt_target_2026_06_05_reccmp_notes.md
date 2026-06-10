# OtSpawnRandomHuntTarget 2026-06-05 reccmp WIP

## Target

- Manifest row: `OtSpawnRandomHuntTarget_000129d0`
- Original: `Oregon32.exe` VA `0x004129d0`, RVA `0x000129d0`,
  size `0x3fb` (`1019` bytes)
- Current shared manifest symbol:
  `_OtSpawnRandomHuntTarget_000129d0_Wip`
- Isolated WIP TU:
  `src/otwin/_recovery/hunt/spawn_random_hunt_target_20260605_reccmp_wip.cpp`
- Retained opt-in symbol:
  `?OtSpawnRandomHuntTarget_000129d0_20260605_ReccmpP1@HuntRuntimeState_004129d0_20260605@@QAEXXZ`
- Enable macro:
  `OTWIN_ENABLE_SPAWN_RANDOM_HUNT_TARGET_20260605_RECCMP_WIP=1`

The shared manifest and product/exact/generated sources were not edited.

## Dossier

The original is a `thiscall` hunt runtime method. It selects one of four
configured target slots, randomly chooses the left/right art variant, throttles
spawns to at least `300` ms, rolls the target-type spawn chance, computes the
sprite y coordinate, allocates an ordered sprite slot, fills sprite fields, and
resets the sprite blitter info.

Recovered state layout used by the WIP:

- `target_pixels` at `+0x38`
- `target_types` at `+0x60`
- `hunt_scene_flip` at `+0x70`
- `last_spawn_tick` at `+0x7c`
- `sprite_slots` at `+0x17c`

Recovered local tables:

- left heights: `17, 13, 25, 26, 2f, 2b, 32, 1a, 26, 1e`
- right heights: `14, 12, 25, 22, 2a, 28, 2f, 16, 20, 1a`
- left widths: `25, 27, 27, 3a, 38, 34, 3a, 34, 21, 19`
- right widths: `20, 24, 27, 34, 32, 30, 36, 2c, 1c, 16`
- frame counts: `5, 5, 6, 9, 9, 8, 9, 10, 12, 12`
- tick intervals: `4b, 5a, 5a, c8, 96, 55, af, 7d, 5a, 50`

## Builds

Baseline requested artifact:

```text
Artifact: a\command_latch_product_promote_probe1
Symbol: _OtSpawnRandomHuntTarget_000129d0_Wip
Candidate RVA: 0x00050c80
Raw diff: 976 / 1019
Focused diff: a\spawn_random_hunt_target_20260605_baseline\baseline_wip_byte_diff.txt
```

Build command shape for probes:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\spawn_random_hunt_target_20260605_probe1 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_SPAWN_RANDOM_HUNT_TARGET_20260605_RECCMP_WIP=1') }"
```

Measured probe results:

- `probe1`: `a\spawn_random_hunt_target_20260605_probe1`,
  candidate RVA `0x00047a50`, raw diff `854 / 1019`.
- `probe2`: `a\spawn_random_hunt_target_20260605_probe2`, raw diff
  `881 / 1019`; rejected, struct-packed local table moved the prologue.
- `probe3`: `a\spawn_random_hunt_target_20260605_probe3`, raw diff
  `883 / 1019`; rejected, hybrid table shape still regressed.
- `probe5_direct`: `a\spawn_random_hunt_target_20260605_probe5_direct`,
  raw diff `882 / 1019`; this is the current disabled source rebuild.
- `probe6_noglobal`: `a\spawn_random_hunt_target_20260605_probe6_noglobal`,
  raw diff `931 / 1019`; rejected, disabling global optimization introduced an
  EBP frame and much larger body.

`probe1` is the best preserved measured artifact. The retained source is kept
default-disabled and readable; after the cleanup pass it rebuilds as
`probe5_direct` at `882 / 1019`.

## reccmp

Scratch reccmp inputs were generated without touching the shared manifest:

- Scratch manifest:
  `a\spawn_random_hunt_target_20260605_reccmp\scratch_manifest_probe1.csv`
- Selection CSV:
  `a\spawn_random_hunt_target_20260605_reccmp\probe1_report\otmatch-reccmp-selection.csv`
- Annotation file:
  `a\spawn_random_hunt_target_20260605_reccmp\probe1_report\annotations\otmatch-reccmp-annotations.cpp`
- Attempt log:
  `a\spawn_random_hunt_target_20260605_reccmp\probe1_reccmp_attempt.txt`

`tools\otmatch\run-reccmp-report.ps1` selected the isolated symbol and emitted
the annotation/selection files, but full reccmp comparison did not run in this
environment because `reccmp-reccmp` was not found on `PATH`, `RECCMP_RECCMP`
was not set, and no `-ReccmpPath` was supplied. No JSON or HTML comparison
report was produced.

## Blockers

This WIP is not byte-identical and is not legal-mask-only.

Mask-like differences are present for direct helper calls and the synthetic
`timeGetTime` function-pointer global. Those are not enough for promotion.

Non-maskable residuals dominate:

- Early local-table initialization is still scheduled differently. The best
  artifact matches the callee-save setup, but its register choice differs
  immediately after the first constants; the current source rebuild hoists two
  constants before the saved-register prologue.
- The original keeps `target_type` in `EBX` and y in `EBP`; the readable probes
  tend to keep `target_type` in `EDI` and y in `EBX`.
- The original keeps a sprite-slot cell pointer in `EDI` and repeatedly reloads
  `*cell`; the current readable source caches the sprite pointer in `EBP`.
- Store scheduling across draw-order, source-pixels, dimensions, frame count,
  tick interval, x, and horizontal-flip fields differs in register-encoded
  instructions and branch spans.

These are opcode, ModR/M, local-slot, branch-span, and register-allocation
differences. They are not relocation, IAT, global, direct-call, or jump-table
operand masks. No masks are proposed.

## Status

Blocked for promotion. Keep the default-disabled readable WIP and the scratch
artifacts. Best raw artifact remains `probe1` at `854 / 1019`; current source
rebuild is `probe5_direct` at `882 / 1019`.
