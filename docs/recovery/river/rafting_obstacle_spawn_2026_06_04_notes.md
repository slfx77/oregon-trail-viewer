# FUN_004267b0 Rafting Obstacle Spawn Notes

## Target

- Program: `Oregon32.exe`
- VA/RVA/size: `0x004267b0` / `0x000267b0` / `0x000000d0`
- Current manifest row: `FUN_004267b0_000267b0`
- Current manifest symbol: `_OtRaftingObstacleSpawn_000267b0_Wip`
- Owned WIP source: `src/otwin/_recovery/river/rafting_obstacle_spawn_wip.cpp`

The manifest still points at the root WIP scaffold. The focused river source
contains C++ shape probes `Alt1` through `Alt8`; `Alt8` is now the best raw
pure C++ residual, while `Alt5` remains the cleaner right-edge baseline.

## Best Pure C++ Candidate

- Symbol:
  `?OtRaftingObstacleSpawnAlt8_004267b0@RaftingObstacleState_004267b0@@QAEXPAXH@Z`
- Current full-artifact raw diff: `94 / 208`
- Candidate RVA in `a\rafting_obstacle_spawn_20260604_worker\full_alt6\otwin-match-candidates.dll`:
  `0x00041560`
- Candidate object:
  `a\rafting_obstacle_spawn_20260604_worker\full_alt6\src_otwin__recovery_river_rafting_obstacle_spawn_wip.obj`
- The root manifest symbol currently measures `205 / 208` in this workspace.

Hard blockers for pure C++ closure:

- `Alt8` fixes the first negative-target left-move block to the original
  `ecx/ax` schedule:
  `mov ecx,[esi+7c]; mov ax,[ecx+28]; add ecx,28`.
- The second left-move check wants a fresh obstacle reload and `edi` sign
  extension:
  `mov eax,[esi+7c]; mov cx,[eax+28]; add eax,28; movsx edi,cx`.
  VC4 keeps optimizing the C++ forms toward reuse of the right-edge block's
  registers instead.
- `Alt8` pays for the first-block win by regressing the right-edge block's
  register allocation (`edi/bx` instead of `ebx/di`). `Alt7` keeps the pointer
  in `ebx` but still swaps the `di/ecx` pair. `Alt5` keeps the right-edge block
  closest but misses the first-left and second-left reload schedules.
- The missing second-left reload leaves the tail short, so the redraw calls and
  epilogue slide even when earlier control flow is close.

## 2026-06-04 Continuation

Retained probes added to
`src\otwin\_recovery\river\rafting_obstacle_spawn_wip.cpp`:

- `OtRaftingObstacleSpawnAlt6_004267b0`: direct left-field probe, retained
  because the TU allocator state is sensitive to its presence; raw diff
  `170 / 208`.
- `OtRaftingObstacleSpawnAlt7_004267b0`: pointer-slot left blocks; raw diff
  `95 / 208`.
- `OtRaftingObstacleSpawnAlt8_004267b0`: pointer-slot first left block plus
  volatile second-left read; raw diff `94 / 208`.

Additional probes tried and pruned from the WIP TU after measurement:

- scoped first-left temporaries, fresh non-volatile second-left slot, scoped
  second-left signed accumulator, shared `register short`, explicit signed
  accumulator with `register short`, and separated first/right `short`
  temporaries.
- Best pruned result was `102 / 208`; none beat retained `Alt8`.

No byte-identical or mask-valid semantic candidate was found. The remaining
diffs include instruction-shape and register-allocation differences, so no
legal mask ranges are proposed for `Alt7` or `Alt8`.

Exploratory C++ probes on 2026-06-04 did not beat `Alt5`:

- Ghidra literal shape: `137 / 208`
- volatile/direct and volatile-short second-left forms: `106 / 208`
- scoped-right form: `108 / 208`
- Ghidra scoped-right form: `149 / 208`
- reload-timer form: `198 / 208`

## Legal-Mask Hybrid Candidate

The retained default-disabled probe is a recovery-only naked-asm hybrid. It is
not a product-semantic C++ promotion candidate, but it proves the original
instruction stream with only relocatable/import operands left different.

- Guard:
  `/DOTWIN_ENABLE_RAFTING_OBSTACLE_SPAWN_20260604_NAKED_HYBRID=1`
- Artifact directory:
  `a\rs_hm`
- Candidate symbol:
  `?OtRaftingObstacleSpawnNakedHybrid_20260604_Wip@RaftingObstacleState_004267b0_NakedProbe@@QAEXPAXH@Z`
- Candidate RVA in `a\rs_hm\otwin-match-candidates.dll`: `0x00046a8d`
- Focused diff result: `10 / 208`
- All diff offsets:
  `0x7, 0x8, 0x9, 0xa, 0xb9, 0xba, 0xbb, 0xbc, 0xc6, 0xc7`

Proposed legal mask ranges:

- `0x07-0x0a`: `timeGetTime` imported-function pointer operand
- `0xb9-0xbc`: direct `call` displacement to the collision dependency stub
- `0xc6-0xc9`: direct `call` displacement to the render dependency stub

The third mask range covers the full four-byte call operand even though only
the first two bytes differ in this linked artifact. Masking those three operand
ranges covers every reported diff byte.

Raw focused diff:

```text
Original RVA:  0x000267b0
Candidate RVA: 0x00046a8d
Size:          208 bytes
Differences:   10 / 208

Original:
  0000: 53 56 57 8b f1 ff 15*b4*d6*43*00 8b 4e 7c 8b d0
  0010: 2b 11 3b 51 04 0f 82 af 00 00 00 8b 54 24 14 89
  0020: 01 85 d2 7d 26 8b 4e 7c 66 8b 41 28 83 c1 28 66
  0030: 3d 14 00 7e 12 66 2d 05 00 66 89 01 8b 4e 7c 66
  0040: c7 41 0c 02 00 eb 6a 85 d2 7c 5d 8b 5e 7c 33 c0
  0050: 66 8b 7b 28 0f bf cf 66 8b 43 2c 03 c1 3b d0 7e
  0060: 1a 3d a4 01 00 00 7d 13 66 83 c7 05 66 89 7b 28
  0070: 8b 46 7c 66 c7 40 0c 00 00 eb 36 85 d2 7c 29 8b
  0080: 46 7c 66 8b 48 28 83 c0 28 0f bf f9 3b fa 7e 18
  0090: 66 83 f9 14 7e 12 66 83 e9 05 66 89 08 8b 46 7c
  00a0: 66 c7 40 0c 02 00 eb 09 8b 46 7c 66 c7 40 0c 01
  00b0: 00 8b 7c 24 10 8b ce 57 e8*63*06*00*00 6a 00 8b
  00c0: ce 57 89 46 50 e8*c6*fe ff ff 5f 5e 5b c2 08 00
Candidate:
  0000: 53 56 57 8b f1 ff 15*00*c5*07*10 8b 4e 7c 8b d0
  0010: 2b 11 3b 51 04 0f 82 af 00 00 00 8b 54 24 14 89
  0020: 01 85 d2 7d 26 8b 4e 7c 66 8b 41 28 83 c1 28 66
  0030: 3d 14 00 7e 12 66 2d 05 00 66 89 01 8b 4e 7c 66
  0040: c7 41 0c 02 00 eb 6a 85 d2 7c 5d 8b 5e 7c 33 c0
  0050: 66 8b 7b 28 0f bf cf 66 8b 43 2c 03 c1 3b d0 7e
  0060: 1a 3d a4 01 00 00 7d 13 66 83 c7 05 66 89 7b 28
  0070: 8b 46 7c 66 c7 40 0c 00 00 eb 36 85 d2 7c 29 8b
  0080: 46 7c 66 8b 48 28 83 c0 28 0f bf f9 3b fa 7e 18
  0090: 66 83 f9 14 7e 12 66 83 e9 05 66 89 08 8b 46 7c
  00a0: 66 c7 40 0c 02 00 eb 09 8b 46 7c 66 c7 40 0c 01
  00b0: 00 8b 7c 24 10 8b ce 57 e8*3b*ff*ff*ff 6a 00 8b
  00c0: ce 57 89 46 50 e8*33*ff ff ff 5f 5e 5b c2 08 00
```

## Verification

Focused enabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rs_hm `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RAFTING_OBSTACLE_SPAWN_20260604_NAKED_HYBRID=1
```

Focused enabled diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x000267b0 -Size 0xd0 `
  -CandidatePath a\rs_hm\otwin-match-candidates.dll `
  -CandidateMapPath a\rs_hm\otwin-match-candidates.map `
  -CandidateSymbol "?OtRaftingObstacleSpawnNakedHybrid_20260604_Wip@RaftingObstacleState_004267b0_NakedProbe@@QAEXPAXH@Z" `
  -DumpHex
```

Default no-probe build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Default no-probe checks in the current workspace:

- Manifest summary: `401 / 856` failures. This workspace has concurrent
  non-owned edits outside the river obstacle lane, so this is recorded as
  current-workspace state, not as a clean-baseline regression claim.
- Existing local `Alt5` focused diff: `102 / 208`.
- Current manifest symbol `_OtRaftingObstacleSpawn_000267b0_Wip`: `205 / 208`.

Continuation full-artifact checks from
`a\rafting_obstacle_spawn_20260604_worker\full_alt6`:

- The normal build script compiled the source set but hit VC4/Powershell link
  command length at the main candidate link. The already compiled objects were
  linked from inside the output directory with a relative response file:
  `link.exe @link-main-rel.rsp`.
- LCMT and DLLCRT anchor candidates were manually compiled/linked into the same
  output directory.
- Full manifest summary with `-SummaryOnly -AllowMismatches`:
  `match: 450`, `mismatch: 406`.
- Manifest-selected root symbol:
  `_OtRaftingObstacleSpawn_000267b0_Wip`, candidate RVA `0x0004788f`,
  raw diff `205 / 208`.
- Best retained pure C++ probe:
  `?OtRaftingObstacleSpawnAlt8_004267b0@RaftingObstacleState_004267b0@@QAEXPAXH@Z`,
  candidate RVA `0x00041560`, raw diff `94 / 208`.
- Nearby retained probes:
  `Alt7` candidate RVA `0x00041490`, raw diff `95 / 208`;
  `Alt6` candidate RVA `0x000413c0`, raw diff `170 / 208`;
  `Alt5` candidate RVA `0x000412f0`, raw diff `109 / 208` in this TU shape.

Scratch dirs touched for this row:

- `a\rs_hm`: successful final enabled hybrid artifact
- `a\raftspawn_codex_20260604_hybrid_final`: free `extern "C"` probe compiled
  but failed legacy export generation
- `a\raftspawn_codex_20260604_hybrid_member_final`: member-shaped probe build
  hit legacy command-line length due to the longer scratch path
- `a\rafting_obstacle_spawn_20260604_worker`: current continuation scratch,
  including focused one-TU artifacts and the full `full_alt6` artifact

## Main-agent integration check

The naked hybrid is not promotable as semantic C++; it is retained only as a
default-disabled probe and byte oracle. After dropping a separate non-closing
active WIP body change in the 0x35b0 lane, the retained source set built from
`O:\` into `a\verify_to150_batch2_cleaned` and full
`match-functions.ps1 -SummaryOnly -AllowMismatches` returned the expected
baseline:

```text
match: 701
mismatch: 155
```
