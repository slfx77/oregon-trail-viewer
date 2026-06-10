# Resolve Raft Obstacle Collision Reccmp WIP - 2026-06-05

Target: `OtResolveRaftObstacleCollision_00026ed0`, `Oregon32.exe` RVA
`0x00026ed0`, VA `0x00426ed0`, size `0x1d6` / 470 bytes.

Manifest row observed only; the shared manifest was not edited. The row still
points at `_OtResolveRaftObstacleCollision_00026ed0_Wip` with no mask ranges.

## Isolated WIP lane

Source lane:
`src/otwin/_recovery/river/resolve_raft_obstacle_collision_20260605_reccmp_wip.cpp`

The source is disabled by default behind
`OTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260605_RECCMP_WIP`. The enabled
probe exports:

`?OtResolveRaftObstacleCollision_20260605_Reccmp@RaftObstacleCollisionState_00426ed0_20260605@@QAEHPAX@Z`

The body is readable VC4 C++ only. It has no naked asm, `_emit`, byte oracle
scaffolding, or exact/generated source dependency.

Build command used for probes:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory <artifact> -DefaultOptimization /Od -SemanticOptimization /O1
```

## Baseline reference

Baseline artifact: `a\command_latch_product_promote_probe1`

- Manifest WIP symbol `_OtResolveRaftObstacleCollision_00026ed0_Wip`:
  `458 / 470` raw byte differences.
- Existing Alt1 symbol
  `?OtResolveRaftObstacleCollisionAlt1_00426ed0@RaftingCollisionState_00426ed0@@QAEHPAX@Z`:
  `392 / 470` raw byte differences.

Saved baseline byte diffs:

- `a\resolve_raft_obstacle_collision_20260605_baseline\baseline_manifest_wip_diff_bytes.txt`
- `a\resolve_raft_obstacle_collision_20260605_baseline\baseline_alt1_diff_bytes.txt`

## Probe series

| Probe | Artifact | Result |
| --- | --- | --- |
| 1 | `a\resolve_raft_obstacle_collision_20260605_probe1` | New isolated Alt1-shaped readable C++ body, `389 / 470` raw differences. |
| 2 | `a\resolve_raft_obstacle_collision_20260605_probe2` | Declaration/assignment reshuffle, byte-identical to probe1, `389 / 470`. |
| 3 | `a\resolve_raft_obstacle_collision_20260605_probe3_volatile_raft_bottom` | `volatile int raft_bottom`, regressed to `448 / 470`; reverted from source. |
| 4 | `a\resolve_raft_obstacle_collision_20260605_probe4_volatile_result` | `volatile int result`, byte-identical to probe1, `389 / 470`; reverted from source. |
| 5 | `a\resolve_raft_obstacle_collision_20260605_probe5_height_first` | Retained best WIP. Height-first `raft_bottom` expression, byte-identical to probe1, `389 / 470`. |

Best artifact:
`a\resolve_raft_obstacle_collision_20260605_probe5_height_first`

Best candidate map entry:

```text
0001:00048930 ?OtResolveRaftObstacleCollision_20260605_Reccmp@RaftObstacleCollisionState_00426ed0_20260605@@QAEHPAX@Z 10049930 f src_otwin__recovery_river_resolve_raft_obstacle_collision_20260605_reccmp_wip.obj
```

Focused diffs saved under the best artifact:

- `a\resolve_raft_obstacle_collision_20260605_probe5_height_first\resolve_raft_obstacle_collision_best_diff_bytes.txt`
- `a\resolve_raft_obstacle_collision_20260605_probe5_height_first\resolve_raft_obstacle_collision_best_diff_disasm.txt`

Raw best result:

```text
Original RVA:  0x00026ed0
Candidate RVA: 0x00049930
Size:          470 bytes
Differences:   389 / 470
```

## Reccmp result

Scratch reccmp lane:
`a\resolve_raft_obstacle_collision_20260605_reccmp_probe5`

Inputs:

- Scratch manifest:
  `a\resolve_raft_obstacle_collision_20260605_reccmp_probe5\scratch_manifest.csv`
- Selection:
  `a\resolve_raft_obstacle_collision_20260605_reccmp_probe5\otmatch-reccmp-selection.csv`
- JSON report:
  `a\resolve_raft_obstacle_collision_20260605_reccmp_probe5\otmatch-reccmp-report.json`
- HTML report:
  `a\resolve_raft_obstacle_collision_20260605_reccmp_probe5\otmatch-reccmp-report.html`

Result:

```json
{"address":"0x426ed0","name":"?OtResolveRaftObstacleCollision_20260605_Reccmp@RaftObstacleCollisionState_00426ed0_20260605@@QAEHPAX@Z","matching":0.5052631578947369,"recomp":"0x10049930","type":1}
```

Effective similarity is `50.53%`; no function reached aligned/match status.

## Non-maskable blockers

The first structural mismatch is at function entry. Original begins:

```asm
00426ED0: sub esp,20h
00426ED3: mov eax,dword ptr [ecx+7Ch]
00426ED6: mov dword ptr [esp+0],ecx
00426EDA: push ebx
00426EDB: mov dword ptr [esp+1Ch],0
00426EE3: movsx ecx,word ptr [eax+2Ah]
00426EE7: mov dword ptr [esp+0Ch],ecx
```

The retained candidate begins:

```asm
00000000: sub esp,24h
00000003: mov eax,dword ptr [ecx+7Ch]
00000006: movsx edx,word ptr [eax+2Ah]
0000000A: mov dword ptr [esp+0],ecx
0000000E: push ebx
0000000F: mov dword ptr [esp+10h],edx
```

That extra local slot shifts the frame by four bytes for the rest of the
function. Original uses `[esp+18h]` for `raft_y`, `[esp+1Ch]` for the slot
counter, `[esp+20h]` for obstacle height, `[esp+24h]` for the obstacle slot
cursor, `[esp+28h]` for the return result, and `[esp+2Ch]` for raft height.
The candidate uses `[esp+1Ch]`, `[esp+20h]`, `[esp+24h]`, `[esp+28h]`,
`[esp+2Ch]`, and `[esp+30h]`, plus scratch locals at `[esp+14h]` and
`[esp+18h]`.

The loop body is also structurally different. The original computes and stores
`raft_bottom` through `ebp` at `[esp+14h]`, then compares `ecx = obstacle_y + 10`
against that stored value. The candidate keeps the bottom in `ecx` longer and
spills horizontal bounds through scratch locals, which changes register choices,
stack operands, and branch displacements through most of the body.

The audio tail has expected relocation-like differences for `g_waveAudioEnabled`,
`g_waveAudioAvailable`, `OtCloseWaveAudioDevice_0040d0a0_RealCpp`, `sndPlaySoundA`,
and the render call. Those are not enough for closure because the preceding
non-maskable frame shape, register allocation, stack offsets, and branch layout
differences dominate the diff.

## Mask audit

No mask ranges are proposed. The remaining differences include opcode bytes,
stack offsets, register operands, branch displacements caused by layout changes,
and frame-size changes. These are not legal relocation/IAT/global/direct-call or
jump-table mask differences.

## Disabled build check

Default-disabled build artifact:
`a\resolve_raft_obstacle_collision_20260605_disabled_check`

Command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\resolve_raft_obstacle_collision_20260605_disabled_check -DefaultOptimization /Od -SemanticOptimization /O1
```

Map check:

```powershell
rg -n "ResolveRaftObstacleCollision_20260605|RaftObstacleCollisionState_00426ed0_20260605" a\resolve_raft_obstacle_collision_20260605_disabled_check\otwin-match-candidates.map
```

Result: no match. The isolated WIP source is compiled in the default build, but
the guarded body and symbol are absent unless the lane macro is enabled.
