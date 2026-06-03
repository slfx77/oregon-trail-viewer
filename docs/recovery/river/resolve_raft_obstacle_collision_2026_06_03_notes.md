# OtResolveRaftObstacleCollision_00026ed0 WIP Notes

## Target

- Function: `OtResolveRaftObstacleCollision_00026ed0`
- Original: `Oregon32.exe` VA `0x00426ed0`, RVA `0x00026ed0`
- Size: `0x1d6` bytes
- Current manifest symbol: `_OtResolveRaftObstacleCollision_00026ed0_Wip`
- Owned WIP source:
  `src/otwin/_recovery/river/resolve_raft_obstacle_collision_20260603_wip.cpp`

## Candidate

- Guard:
  `/DOTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260603_WIP=1`
- Symbol:
  `?OtResolveRaftObstacleCollision_20260603@RaftObstacleCollisionState_00426ed0_20260603@@QAEHPAX@Z`

The retained source scans obstacle slots 1 through 3, applies the narrowed
raft/obstacle silhouette checks from the decompile, updates the raft reaction
frame to `3` or `5`, redraws sprite layer `0`, and stops/restarts async crash
sound playback when wave audio is enabled.

## Verification Commands

Focused enabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-resolve-raft-obstacle-20260603 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260603_WIP=1
```

Focused diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00026ed0 -Size 0x1d6 `
  -CandidatePath artifacts\otmatch\vc40-resolve-raft-obstacle-20260603\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40-resolve-raft-obstacle-20260603\otwin-match-candidates.map `
  -CandidateSymbol "?OtResolveRaftObstacleCollision_20260603@RaftObstacleCollisionState_00426ed0_20260603@@QAEHPAX@Z" `
  -DumpHex
```

Default-disabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-resolve-raft-obstacle-disabled-20260603 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Default-disabled map check:

```powershell
rg "ResolveRaftObstacleCollision_20260603" `
  artifacts/otmatch/vc40-resolve-raft-obstacle-disabled-20260603/otwin-match-candidates.map
```
