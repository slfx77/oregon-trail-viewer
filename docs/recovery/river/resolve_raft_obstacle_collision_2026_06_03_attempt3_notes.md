# OtResolveRaftObstacleCollision attempt3 notes

Target:
- Original RVA: `0x00026ed0`
- Original size: `0x1d6` bytes
- Manifest symbol: `_OtResolveRaftObstacleCollision_00026ed0_Wip`
- Attempt3 source: `src/otwin/_recovery/river/resolve_raft_obstacle_collision_20260603_attempt3_wip.cpp`
- Attempt3 guard: `OTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260603_ATTEMPT3_WIP`
- Attempt3 candidate symbol:
  `?OtResolveRaftObstacleCollision_20260603_Attempt3@RaftObstacleCollisionState_00426ed0_Attempt3@@QAEHPAX@Z`

This lane continues from attempt2 and keeps the source readable/no-ASM. It uses
explicit `self = (int)this`, Ghidra-like short-circuit collision predicates, and
an explicit-self render dependency call. The explicit-self render call was the
only source-shape change that materially improved the frame layout.

## Build lane

All VC4 builds below were run from `O:\` because the old linker is sensitive to
long paths. The `OutputDirectory` argument is repo-relative.

Attempt2 baseline reproduction:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\rroc_a2o -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260603_ATTEMPT2_WIP=1

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00026ed0 -Size 0x1d6 -CandidatePath a\rroc_a2o\otwin-match-candidates.dll -CandidateMapPath a\rroc_a2o\otwin-match-candidates.map -CandidateSymbol "?OtResolveRaftObstacleCollision_20260603_Attempt2@RaftObstacleCollisionState_00426ed0_Attempt2@@QAEHPAX@Z" -DumpHex
```

Result: `415 / 470` bytes differed.

Attempt3 variants:

```text
a\rroc_a3_1  big short-circuit, implicit member render call: 418 / 470
a\rroc_a3_2  explicit-self render dependency call:            396 / 470
a\rroc_a3_3  direct *obstacle_slot active-obstacle test:       396 / 470
a\rroc_a3_4  attempt2-style branch ladder plus explicit self:  434 / 470
a\rroc_a3_5  ordinary obstacle local instead of register:      396 / 470
a\rroc_a3_6  slot <= 3 loop tail compare:                      396 / 470
```

Final focused build/diff:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\rroc_a3_6 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260603_ATTEMPT3_WIP=1

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00026ed0 -Size 0x1d6 -CandidatePath a\rroc_a3_6\otwin-match-candidates.dll -CandidateMapPath a\rroc_a3_6\otwin-match-candidates.map -CandidateSymbol "?OtResolveRaftObstacleCollision_20260603_Attempt3@RaftObstacleCollisionState_00426ed0_Attempt3@@QAEHPAX@Z" -DumpHex
```

Result: `396 / 470` bytes differed. Candidate RVA was `0x00046fb0`.

Default-disabled check:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\rroc_a3_disabled -DefaultOptimization /Od -SemanticOptimization /O1

rg "ResolveRaftObstacleCollision_20260603_Attempt3|RaftObstacleCollisionState_00426ed0_Attempt3" a\rroc_a3_disabled\otwin-match-candidates.map
```

The map grep returned no matches, so the attempt3 lane stays absent unless the
guard is explicitly enabled.

## Current blocker

No byte-identical or mask-only-valid candidate was found. No decimal mask ranges
are proposed for attempt3.

The first blocker is structural and non-maskable in the prologue/frame:

```text
original:
00426ED0: 83 EC 20                 sub esp,20h
00426ED3: 8B 41 7C                 mov eax,[ecx+7Ch]
00426ED6: 89 4C 24 00              mov [esp],ecx
00426EDA: 53                       push ebx
00426EDB: C7 44 24 1C 00 00 00 00  mov [esp+1Ch],0
00426EE3: 0F BF 48 2A              movsx ecx,word ptr [eax+2Ah]
00426EE7: 89 4C 24 0C              mov [esp+0Ch],ecx
00426EEB: 56                       push esi
00426EEC: 57                       push edi
00426EED: 55                       push ebp

attempt3:
00000000: 83 EC 24                 sub esp,24h
00000003: 8B 41 7C                 mov eax,[ecx+7Ch]
00000006: 89 4C 24 04              mov [esp+4],ecx
0000000A: 53                       push ebx
0000000B: C7 44 24 20 00 00 00 00  mov [esp+20h],0
00000013: C7 44 24 14 01 00 00 00  mov [esp+14h],1
0000001B: 56                       push esi
0000001C: 57                       push edi
0000001D: 55                       push ebp
```

The candidate still reserves one extra dword (`sub esp,24h` instead of
`sub esp,20h`) and shifts the early self/result/slot locals by four bytes. Those
bytes are opcode immediates and ModR/M displacement bytes, not relocations or
link-time addresses, so they are not legal masks.

The active-obstacle loop remains on the wrong register schedule:

```text
original loop entry:
mov eax,[esp+24h]
mov ecx,[eax]
cmp word ptr [ecx+1Eh],0

attempt3 loop entry:
mov eax,[esp+28h]
mov eax,[eax]
cmp word ptr [eax+1Eh],0
```

Original code keeps the obstacle pointer in `ecx`, obstacle width in `eax`,
obstacle x in `ebx`, obstacle y in `edx`, and obstacle height in `ebp` before
spilling height at `[esp+20h]`. Attempt3 keeps the obstacle pointer in `eax`,
then rotates the obstacle fields through `ecx`, `edx`, and `ebx` while also
using extra stack temporaries at `[esp+10h]` and `[esp+18h]`. The later compare
and branch displacements derive from that different schedule.

The audio tail contains normal maskable-looking operands for globals, imports,
and the direct close-device call, but the surrounding instruction stream is
already structurally different. Because the non-maskable frame, stack offset,
register, and branch-schedule mismatches remain, this attempt is not promotable.
