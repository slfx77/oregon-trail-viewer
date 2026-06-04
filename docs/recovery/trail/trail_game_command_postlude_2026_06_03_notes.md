# Trail Game Command Postlude 0x2fc30 Notes - 2026-06-03

## Target

- Manifest row: `FUN_0042fc30_0002fc30`
- Binary/RVA/size: `Oregon32.exe` / `0x0002fc30` / `0xe8`
- Current manifest candidate: `_OtTrailGameCommandPostlude_0002fc30_Wip`
- Current manifest note: drain-to-0 WIP, `220/232` residual as of 2026-05-21.
- Exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`, symbol `FUN_0042fc30_0002fc30_Exact_RealCpp`.

## Dossier

Ghidra source: `tools/ghidra/otwin32/output/wip_cluster_decompile.c`.

Ghidra signature:

```c
int __thiscall FUN_0042fc30(int *param_1, undefined4 param_2, int param_3)
```

Behavior:

- Treats `param_1` as a trail score list: `count` at offset `0`, entries at offset `4`, entry size `0x1f`.
- Scans each entry's score text at entry offset `0x18` with `_atol`/parse helper.
- Marks insertion when the new score is greater than an existing score, or when `count < 9`.
- If full at `count == 10`, removes index `9` through the sibling helper at `0x0042fd20`.
- Increments count, shifts trailing entries with inline `rep movs`, clears the selected slot with inline `rep stos`, writes two formatted fields through `wsprintfA`, then repaints through the sibling helper at `0x0042ff00`.

Nearby/caller pattern:

- `tools/ghidra/otwin32/output/fourteenth_graphics_decompile.c`, `twelfth_graphics_decompile.c`, and `onehundredfortythird_graphics_decompile.c` all show the same finish-score path: compute a score, call `FUN_0042fda0()` to load the list, call `FUN_0042fc30(DAT_00439d58 + 0xc0, local_84)`, and hide control `0x1b5a` if insertion returns `0`.
- The nearby accepted row `FUN_0042fda0_0002fda0` maps to `TrailGameScoreList_0042fc30::LoadScoreListTrailMicro6()` with masks only for globals, strings, `GetPrivateProfileStringA`, and direct helper-call displacements.
- Existing trial source in `src/otwin/_recovery/trail/trail_game_command_timer_cluster_wip.cpp` correctly models this as `TrailGameScoreList_0042fc30::InsertRankedScoreTrailMicro9`, not as a trail command postlude.

## Attempts

Baseline build:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40 -DefaultOptimization /Od -SemanticOptimization /O1
```

Result: failed before edits at link with `LINK : fatal error LNK1141: failure during build of exports file`. The workspace already had many active WIP files and dirty manifest/build-script state, so this is treated as a shared baseline blocker.

Prior best saved artifact:

```text
artifacts/otmatch/agent-trail-2fc30
?InsertRankedScoreTrailMicro9@TrailGameScoreList_0042fc30@@QAEHHH@Z
```

`diff-symbol-bytes.ps1` result: `24 / 232`.

Raw diff offsets:

```text
0x14, 0x15, 0x16, 0x17,
0xab, 0xad, 0xae, 0xaf, 0xb0, 0xb1, 0xb2, 0xb3,
0xb6, 0xb7, 0xb8, 0xb9,
0xc1, 0xc7,
0xc9, 0xca, 0xcb, 0xcc,
0xd6, 0xd7
```

Legal-mask candidates in that prior best:

- `0x14-0x17`: direct call displacement to the score parser.
- `0xb6-0xb9`: first format-string address.
- `0xc9-0xcc`: second format-string address.
- `0xd6-0xd9`: direct call displacement to repaint helper; only `0xd6-0xd7` differ in the saved artifact.

Remaining non-mask blocker:

- Original emits `mov eax, [esp+18h]` before `mov edi, [PTR_wsprintfA]`; VC4 source forms tried so far emit the `PTR_wsprintfA` load first when preserving the cached `call edi` shape.
- Original reloads the second score as `mov ecx, [esp+28h]` and `push ecx`; current source shapes use `eax`.
- These are opcode/register/order mismatches, not legal relocation differences.

Isolated WIP added:

```text
src/otwin/_recovery/trail/trail_game_command_postlude_20260603_wip.cpp
artifacts/otmatch/trail-game-command-postlude-20260603
```

Symbols tested:

- `?InsertRankedScoreBaseline@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `27 / 232`
- `?InsertRankedScoreCommaPointer@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `28 / 232`
- `?InsertRankedScoreCommaPointerSecondRegister@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `29 / 232`

The isolated baseline has three extra raw diffs versus the saved cluster because the local remove-helper call target is in a different TU layout. Those are direct-call displacement bytes, not new semantic drift. The two comma-expression variants did not move the `wsprintfA` pointer load after the primary argument load, and one also disturbed earlier helper-call displacements.

Additional local postlude variants from `a\postlude-probe1`:

- `?InsertRankedScoreValueLocalsFirst@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `29 / 232`
- `?InsertRankedScoreRegisterValuesFirst@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `31 / 232`
- `?InsertRankedScorePreClearValueLocals@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `26 / 232`
- `?InsertRankedScorePointerAlias@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `26 / 232`

These variants only moved local value declaration and function-pointer aliasing
around the already-aligned tail. None fixed the hard bytes: VC4 still emits the
`PTR_wsprintfA` load before the primary-score load and still reloads the second
score through `EAX` instead of the original `ECX`.

## Status

Not byte-closed. Best residual remains the saved cluster candidate at `24 / 232`, with the real blocker limited to the `wsprintfA` call setup schedule. The assigned WIP TU preserves a readable, isolated source shape and the failed targeted variants without touching the manifest, exact scaffold, backlog, product source, or shared trial file.
