# OtResolveHuntShotHit_00014860 Reccmp Notes

## Scope

- Target: `OtResolveHuntShotHit_00014860`
- Binary: `Oregon32.exe`
- VA/RVA/size: `0x00414860` / `0x00014860` / `0x335`
- Current manifest symbol: `_OtResolveHuntShotHit_00014860_Wip`
- Local WIP source:
  `src/otwin/_recovery/hunt/resolve_hunt_shot_hit_20260605_reccmp_wip.cpp`

## Best Probe

Default-disabled enable flag:

```powershell
/DOTWIN_ENABLE_RESOLVE_HUNT_SHOT_HIT_20260605_RECCMP_WIP=1
```

Best artifact:

```text
a\resolve_hunt_shot_hit_20260605_reccmp_p2
```

Best symbol:

```text
?OtResolveHuntShotHit_00414860_20260605_ReccmpP1@HuntRuntimeState_00414860_20260605@@QAEXXZ
```

Focused diff:

```text
Original RVA:  0x00014860
Candidate RVA: 0x00047030
Size:          821 bytes
Differences:   708 / 821
```

Diff outputs:

```text
a\resolve_hunt_shot_hit_20260605_reccmp_p2\resolve_hunt_shot_hit_p2_bytes.txt
a\resolve_hunt_shot_hit_20260605_reccmp_p2\resolve_hunt_shot_hit_p2_disasm.txt
```

## Recovered Behavior

- Locates the active projectile sprite by scanning the 20 hunt sprite slots for state `99`.
- Walks backward through prior sprite slots looking for a target whose bounding box contains the shot point.
- Samples the target sprite at `(shot_x - sprite_x + 2, shot_y - sprite_y + 2)` through the existing sprite-buffer pixel sampler.
- Ignores transparent pixels and target type `2`.
- For hittable target states `1`, `4`, and `6`, changes the sprite to hit state `5`, selects an animation frame from the first local table, updates draw/remove Y fields from the target-type table, adds randomized meat pounds, and plays hit or kill audio when sound is enabled.

## Non-Maskable Blockers

- The source now gets the large stack frame right (`sub esp, 0xb4`) and uses the correct target-type offset at `+0x1c`, but the prologue and first table initialization are still scheduled differently.
- The loop carries the slot counter through a stack local rather than matching the original `ecx`/`edx` register plan, which shifts most branch targets in the first half of the body.
- The sprite sample call argument setup uses 16-bit arithmetic and a member-call relocation shape, while the original emits 32-bit subtract/add setup before the direct `00410cf0` call.
- The second local table and audio block are semantically aligned, but the compiler schedules immediate stores and branch targets differently enough that the body length drifts.
- Remaining differences are opcode, register-allocation, branch-distance, and scheduling bytes, not legal relocation/IAT/global/direct-call/jump-table operand drift. No masks are proposed.

## Promotion Status

Blocked. Preserve the WIP as readable context only; do not switch the manifest row.
