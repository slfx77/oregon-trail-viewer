# FUN_004267b0 Rafting Obstacle Spawn Notes

## Target

- Program: `Oregon32.exe`
- VA/RVA/size: `0x004267b0` / `0x000267b0` / `0x000000d0`
- Current manifest row: `FUN_004267b0_000267b0`
- Current manifest symbol: `_OtRaftingObstacleSpawn_000267b0_Wip`
- WIP source: `src/otwin/_recovery/river/rafting_obstacle_spawn_wip.cpp`

Generated a focused local Ghidra decompile for `0x004267b0` with
`OtwinDecompileFunctionsByAddress.java`. The decompile matches the recovered
shape already used in the WIP file: timer gate from `timeGetTime`, horizontal
obstacle movement toward `target_x`, movement-state update, collision resolve,
then sprite-row redraw.

## 2026-06-05 Candidate

Added one source-only WIP probe:

- Symbol:
  `?OtRaftingObstacleSpawnAlt9_20260605@RaftingObstacleState_004267b0@@QAEXPAXH@Z`
- Artifact:
  `a\raftspawn_20260605_alt9_rblock\otwin-match-candidates.dll`
- Map:
  `a\raftspawn_20260605_alt9_rblock\otwin-match-candidates.map`
- Candidate RVA: `0x00049160`
- Raw residual: `28 / 208`

The candidate keeps the full second-left check, hold path, collision call
setup, render call setup, and epilogue byte-shaped with the original. This is a
large improvement over the retained pure C++ probes measured in the same
workspace:

- Manifest placeholder `_OtRaftingObstacleSpawn_000267b0_Wip`: `205 / 208`
- Previous best retained pure C++ probe `Alt8`: `94 / 208` in the baseline
  build, `106 / 208` after adding `Alt9`
- New `Alt9`: `28 / 208`

## Residual Classification

Raw diff offsets:

```text
0x7, 0x8, 0x9, 0xa,
0x26, 0x2a, 0x2d, 0x30, 0x31, 0x32, 0x36, 0x37, 0x38,
0x3b, 0x3d, 0x41, 0x4c, 0x52, 0x56, 0x59, 0x6a, 0x6e,
0xb9, 0xba, 0xbb, 0xbc, 0xc6, 0xc7
```

Legal mask ranges if the instruction shape were otherwise closed:

- `0x07-0x0a`: `timeGetTime` IAT operand
- `0xb9-0xbc`: direct call displacement to the collision dependency
- `0xc6-0xc9`: direct call displacement to the render dependency

The row is not mask-only. Remaining non-mask drift is real instruction/register
shape:

- First negative-target left move uses `eax/cx` where the original uses
  `ecx/ax`.
- Rightward move uses obstacle pointer `edi` and x register `bx` where the
  original uses obstacle pointer `ebx` and x register `di`.

The fresh second-left obstacle reload now matches the original:

```text
mov eax,[esi+7c]
mov cx,[eax+28]
add eax,28
movsx edi,cx
```

## Verification

Focused build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\raftspawn_20260605_alt9_rblock `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Focused diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x000267b0 -Size 0xd0 `
  -CandidatePath a\raftspawn_20260605_alt9_rblock\otwin-match-candidates.dll `
  -CandidateMapPath a\raftspawn_20260605_alt9_rblock\otwin-match-candidates.map `
  -CandidateSymbol "?OtRaftingObstacleSpawnAlt9_20260605@RaftingObstacleState_004267b0@@QAEXPAXH@Z" `
  -DumpHex
```

Result:

```text
Original RVA:  0x000267b0
Candidate RVA: 0x00049160
Size:          208 bytes
Differences:   28 / 208
```

Conclusion: best 2026-06-05 source-only WIP candidate is structurally closer
but still blocked by VC4 register allocation. Do not promote or mask this row
as-is.
