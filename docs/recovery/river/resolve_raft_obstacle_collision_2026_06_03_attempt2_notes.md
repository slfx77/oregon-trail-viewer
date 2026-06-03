# OtResolveRaftObstacleCollision_00026ed0 Attempt 2 Notes

## Target

- Function: `OtResolveRaftObstacleCollision_00026ed0`
- Original: `Oregon32.exe` VA `0x00426ed0`, RVA `0x00026ed0`
- Size: `0x000001d6`
- Current manifest symbol: `_OtResolveRaftObstacleCollision_00026ed0_Wip`
- WIP source: `src/otwin/_recovery/river/resolve_raft_obstacle_collision_20260603_attempt2_wip.cpp`
- Guard: `OTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260603_ATTEMPT2_WIP`
- Candidate symbol:
  `?OtResolveRaftObstacleCollision_20260603_Attempt2@RaftObstacleCollisionState_00426ed0_Attempt2@@QAEHPAX@Z`

## Source Shape

This attempt keeps the function readable and default-disabled. It follows the
Ghidra-labeled behavior: scan three active obstacle sprites, apply the narrowed
raft/obstacle hitbox checks, set raft reaction state `3` or `5`, redraw layer
`0`, stop/restart async crash sound when wave audio is enabled, and return the
1-based obstacle slot.

The best measured source shape in this attempt keeps explicit speed pragmas:

```cpp
#pragma optimize("s", off)
#pragma optimize("t", on)
```

Removing those pragmas produced an EBP-framed function and regressed to
`460/470` byte differences.

## Verification

Focused build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rroc5 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260603_ATTEMPT2_WIP=1
```

Focused diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00026ed0 -Size 0x1d6 `
  -CandidatePath a\rroc5\otwin-match-candidates.dll `
  -CandidateMapPath a\rroc5\otwin-match-candidates.map `
  -CandidateSymbol "?OtResolveRaftObstacleCollision_20260603_Attempt2@RaftObstacleCollisionState_00426ed0_Attempt2@@QAEHPAX@Z" `
  -DumpHex
```

Result:

- Candidate RVA: `0x00046a70`
- Raw byte diff: `415 / 470`

Default-disabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rrocdisabled `
  -DefaultOptimization /Od -SemanticOptimization /O1

rg "ResolveRaftObstacleCollision_20260603_Attempt2|RaftObstacleCollisionState_00426ed0_Attempt2" `
  a\rrocdisabled\otwin-match-candidates.map
```

The map check produced no matches, confirming the attempt TU contributes no
symbol unless the guard is explicitly enabled.

Earlier measured variants:

- Existing `resolve_raft_obstacle_collision_20260603_wip.cpp` candidate:
  `447 / 470` in `a\rrocbase`
- Attempt 2 first register/local shape: `415 / 470` in `a\rroc2`
- Attempt 2 tightened-frame shape: `432 / 470` in `a\rroc3`
- Attempt 2 without local optimize pragmas: `460 / 470` in `a\rroc4`

## Non-maskable Blockers

Not promotable. The remaining differences are structural and cannot be covered
by legal masks:

- Prologue/frame shape is wrong: original starts with `sub esp,20h`, stores
  `this` at `[esp+0]`, then pushes callee-saved registers. Best attempt uses
  `sub esp,28h` and shifted locals.
- Register allocation diverges throughout the loop. Original keeps raft width
  in `edi`, raft x in `esi`, raft height in `ecx`, obstacle width in `eax`,
  obstacle x in `ebx`, obstacle y in `edx`, and uses `ebp` for height/bounds.
  The attempt repeatedly spills/reloads and swaps these roles.
- Several branch displacements and compare operands differ because the body is
  scheduled differently, not merely because of relocated addresses.
- The audio/call tail has relocatable operands for globals/imports/direct calls,
  but those are embedded in a function whose stack slots, opcodes, and register
  operands are still different.

Legal masks would only apply to direct-call targets and absolute global/IAT
address operands after instruction shape matches. This candidate is far before
that point.
