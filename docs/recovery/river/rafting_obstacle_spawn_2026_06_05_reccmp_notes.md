# FUN_004267b0 Rafting Obstacle Spawn Reccmp Notes

## Target

- Program: `Oregon32.exe`
- VA/RVA/size: `0x004267b0` / `0x000267b0` / `0x000000d0`
- Manifest row: `FUN_004267b0_000267b0`
- Current manifest symbol: `_OtRaftingObstacleSpawn_000267b0_Wip`
- WIP source: `src/otwin/_recovery/river/rafting_obstacle_spawn_wip.cpp`

## 2026-06-05 Probe Result

Best source-only checkpoint from this pass:

- Symbol:
  `?OtRaftingObstacleSpawnAlt19_20260605@RaftingObstacleState_004267b0@@QAEXPAXH@Z`
- Artifact:
  `a\rs26_final_alt19\otwin-match-candidates.dll`
- Map:
  `a\rs26_final_alt19\otwin-match-candidates.map`
- Candidate RVA: `0x00049230`
- Raw residual: `12 / 208`

Alt21 and Alt22 kept the same body shape and also measured `12 / 208`, but did
not improve the compare orientation. Alt19 is the cleaner checkpoint because it
is the first probe in this pass that made the first-left, right-register, and
second-left blocks align simultaneously.

## Residual Classification

Raw diff offsets for Alt19/Alt21/Alt22:

```text
0x7, 0x8, 0x9, 0xa,
0x5e, 0x5f,
0xb9, 0xba, 0xbb, 0xbc,
0xc6, 0xc7
```

Legal mask operands:

- `0x07-0x0a`: `timeGetTime` IAT operand.
- `0xb9-0xbc`: direct call displacement to
  `OtResolveRaftObstacleCollisionDependency_004267b0`.
- `0xc6-0xc9`: direct call displacement to
  `OtRenderRaftSpriteRowDependency_004267b0`; the linked artifact only differs
  at `0xc6-0xc7`, but the whole call displacement is maskable.

Non-maskable blocker:

```text
original:  0x5d: 3b d0    cmp edx,eax
original:  0x5f: 7e 1a    jle right_skip
candidate: 0x5d: 3b c2    cmp eax,edx
candidate: 0x5f: 7d 1a    jge right_skip
```

The branch is semantically equivalent, but the changed ModRM/register byte and
condition opcode are not legal masks. This keeps the row blocked.

## Probe Notes

- Alt19 combines Alt18's exact first-left raw field shape with a separate
  second-left short local. It fixes Alt9's first-left `eax/cx` drift and
  preserves the exact second-left `eax/cx` shape.
- The right block now uses the original obstacle pointer and x registers:
  `ebx` for the sprite, `di` for x, and `eax` for the computed right edge.
- Alt20 forced explicit skip `goto`s and regressed to a shifted block schedule.
- Alt21 used nested right-move tests; Alt22 tried both skip/else and negated
  `<=` source forms. VC4 still canonicalized the compare as `cmp eax,edx; jge`.
- Old Alt10/Alt11 artifacts showed the desired right compare is reachable, but
  that layout is two bytes shorter in the first-left block and regresses the
  rest of the function to about `169 / 208`; it was not re-added.

## Verification Commands

Focused Alt19 build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rs26_final_alt19 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RAFTING_OBSTACLE_SPAWN_20260605_ALT19_PROBE
```

Focused Alt19 diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x000267b0 -Size 0xd0 `
  -CandidatePath a\rs26_final_alt19\otwin-match-candidates.dll `
  -CandidateMapPath a\rs26_final_alt19\otwin-match-candidates.map `
  -CandidateSymbol "?OtRaftingObstacleSpawnAlt19_20260605@RaftingObstacleState_004267b0@@QAEXPAXH@Z" `
  -DumpHex
```

Result:

```text
Original RVA:  0x000267b0
Candidate RVA: 0x00049230
Size:          208 bytes
Differences:   12 / 208
```

Final no-probe verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rs26_final_default `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

The default build succeeded with the normal unrelated WIP warnings. In that
artifact, `OtRaftingObstacleSpawnAlt9_20260605` remains `28 / 208`.
