# Trail Game Command Postlude 0x2fc30 Notes - 2026-06-04

## Target

- Manifest row: `FUN_0042fc30_0002fc30`
- Binary/RVA/size: `Oregon32.exe` / `0x0002fc30` / `0xe8`
- Manifest candidate: `_OtTrailGameCommandPostlude_0002fc30_Wip`
- Isolated WIP TU: `src/otwin/_recovery/trail/trail_game_command_postlude_20260603_wip.cpp`

## Workspace

- The shared worktree was already dirty in unrelated manifest, docs, build-script, and WIP files at the start of this pass.
- This pass used scratch only under `a\trail_game_command_postlude_20260604_worker`.
- The long scratch path exceeded the legacy linker command/path limit when used directly. The directory's short alias is `a\TRAIL_~1`, which resolves inside the requested scratch tree.
- Temporary source-shape probes were built and then removed from the WIP TU. No source changes were retained in the WIP file.

## Restored Baseline

Enabled opt-in build from `O:\`:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\TRAIL_~1\final -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_GAME_COMMAND_POSTLUDE_20260603_WIP=1
```

Result: success.

Final artifact paths:

```text
a\TRAIL_~1\final\otwin-match-candidates.dll
a\TRAIL_~1\final\otwin-match-candidates.map
a\TRAIL_~1\final\src_otwin__recovery_trail_trail_game_command_postlude_20260603_wip.obj
```

Focused diffs from the restored artifact:

- `?InsertRankedScorePreClearRegisterLateSecond@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `24 / 232`
- `_OtTrailGameCommandPostlude_0002fc30_Wip`: `220 / 232`

Best retained raw diff offsets:

```text
0x14, 0x15, 0x16, 0x17,
0xab, 0xac, 0xad, 0xae, 0xaf, 0xb0, 0xb1, 0xb2, 0xb3,
0xb6, 0xb7, 0xb8, 0xb9,
0xc1, 0xc7,
0xc9, 0xca, 0xcb, 0xcc,
0xd6
```

Legal mask candidates in decimal offsets:

- `20-23`: direct parser-helper call displacement.
- `182-185`: first format-string address.
- `201-204`: second format-string address.
- `214-217`: direct repaint-helper call displacement; only byte `214` differs in this artifact.

Still not mask-valid:

- `171-179`: instruction-order and operand-shape mismatch. Original loads the primary score as `mov eax, [esp+18h]` before `mov edi, [PTR_wsprintfA]`; the retained candidate emits the cached pointer load first.
- `193` and `199`: register mismatch. Original reloads and pushes the second score through `ecx`; retained cached-pointer forms use `eax`.

## Probes Tried

All probes were temporary WIP methods in `trail_game_command_postlude_20260603_wip.cpp` and were removed after measurement.

- `a\TRAIL_~1\v1`: conditional pointer-selection dependency.
  - `?InsertRankedScoreConditionalPointerAssignArg@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `61 / 232`
  - It achieved the primary-score load before the pointer load, but VC4 emitted a real `test eax,eax`, shifting the tail and leaving the second score in `eax`.
- `a\TRAIL_~1\v2`: volatile global pointer cache.
  - `?InsertRankedScoreVolatilePointerCache@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `24 / 232`
  - Same hard tail as the retained best.
- `a\TRAIL_~1\v3`: volatile parameter-slot reads.
  - `?InsertRankedScoreVolatileParamSlots@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `24 / 232`
  - Same hard tail as the retained best.
- `a\TRAIL_~1\v4`: direct parameter cached pointer.
  - `?InsertRankedScoreDirectParamsCachedPointer@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `24 / 232`
  - Removing explicit first/second locals did not change the cached-pointer schedule.
  - In the same artifact, `?InsertRankedScoreDirectCallControl@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z` measured `44 / 232`; it gets the desired primary/secondary reload order but emits direct `call` instructions instead of `call edi`.
- `a\TRAIL_~1\v5`: pointer arithmetic dependency on the primary assignment.
  - `?InsertRankedScorePointerArithmeticDependency@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `24 / 232`
  - VC4 optimized/scheduled it back to the same hard tail.
- `a\TRAIL_~1\og`: `/Og-` opt-in build.
  - Retained best regressed to `31 / 232` through unrelated compare/call displacement changes.
  - The arithmetic-dependency variant stayed `24 / 232` with the same hard tail.
- `a\TRAIL_~1\v6`: volatile local function pointer.
  - `?InsertRankedScoreVolatileLocalPointer@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `68 / 232`
  - VC4 increased the frame to 8 bytes, spilled the pointer to the stack, and changed calls to `call dword ptr [esp+20h]`.

## Status

No byte-identical or legal-mask-only semantic candidate was found in this pass. The best retained opt-in symbol remains:

```text
?InsertRankedScorePreClearRegisterLateSecond@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z
```

at `24 / 232` in `a\TRAIL_~1\final`. The remaining blocker is still the mutually exclusive source-shape choice between the original cached `call edi` form and the original `wsprintfA` argument/register schedule.

## 2026-06-05 Reccmp Continuation

Current command-latch baseline artifact:

```text
a\command_latch_product_promote_probe1
```

The broad alternate scan still finds the shared cluster symbol
`?InsertRankedScoreTrailMicro9@TrailGameScoreList_0042fc30@@QAEHHH@Z` at
`25 / 232` in the current artifact. Its remaining hard tail is unchanged:
the candidate loads `PTR_wsprintfA_0042fc30` into `edi` before reloading the
primary score, and reloads the secondary score through `eax` instead of the
original `ecx`.

One retained opt-in probe was added to
`src/otwin/_recovery/trail/trail_game_command_postlude_20260603_wip.cpp`:

```text
?InsertRankedScoreVolatileParamReloadProbe@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z
```

Build:

```text
a\postlude_2fc30_20260605_local_vparam
```

Focused diff:

```text
26 / 232
```

The volatile parameter reads did not produce a mask-valid finish. They kept the
cached `call edi` form and did not fix the pointer-load-before-primary-load
schedule; they also introduced a new non-maskable compare/branch shape at
`0x69-0x6a` (`cmp ebp,edx` / `jge` instead of original `cmp edx,ebp` / `jle`).
No manifest mask is proposed.
