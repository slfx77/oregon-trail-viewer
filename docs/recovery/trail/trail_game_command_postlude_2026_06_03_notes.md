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

## 2026-06-04 Checkpoint

Fresh build artifact:

```text
a/postlude_2fc30_20260604_wrap_o
```

Build command, run from `O:\` to avoid long linker object paths:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\postlude_2fc30_20260604_wrap_o -DefaultOptimization /Od -SemanticOptimization /O1
```

Result: success. A first attempt from `C:\Users\mmc99\source\repos\OTWINRe`
failed at link because the object path list was too long; `O:` is subst'd to the
repo root and resolves that.

Focused diffs from the fresh artifact:

- `?InsertRankedScoreTrailMicro9@TrailGameScoreList_0042fc30@@QAEHHH@Z`: `25 / 232`
- `?InsertRankedScorePreClearValueLocals@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `26 / 232`
- `?InsertRankedScorePointerAlias@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `26 / 232`
- `_OtTrailGameCommandPostlude_0002fc30_Wip`: `220 / 232`

Fresh `TrailMicro9` raw diff offsets:

```text
0x14, 0x15, 0x16, 0x17,
0xab, 0xac, 0xad, 0xae, 0xaf, 0xb0, 0xb1, 0xb2, 0xb3,
0xb6, 0xb7, 0xb8, 0xb9,
0xc1, 0xc7,
0xc9, 0xca, 0xcb, 0xcc,
0xd6, 0xd7
```

The extra fresh-build byte versus the prior saved `24 / 232` result is part of
the `mov edi, [PTR_wsprintfA]` absolute operand (`0xac`), so the mask/legal
classification does not change. Non-mask drift remains:

- `0xaa-0xb3`: candidate emits `mov edi, [PTR_wsprintfA]` before
  `mov eax, [esp+18h]`; original loads the primary score first.
- `0xc0-0xc7`: candidate reloads the second score through `EAX` and pushes
  `EAX`; original uses `ECX`.

Manifest summary against `a/postlude_2fc30_20260604_wrap_o`: `156 / 856`
failures in the current shared WIP workspace, including
`FUN_0042fc30_0002fc30`. This is not a promotion-ready artifact.

One additional source-only variant pass was started with direct `wsprintfA`,
global pointer-call, and primary-slot alias forms in this isolated WIP TU. The
added public C++ symbols made the full candidate DLL link fail with
`LINK : fatal error LNK1141: failure during build of exports file`, so the
variant block was removed rather than leaving the lane unbuildable. The already
existing direct-call cluster form demonstrates the useful negative result: it
gets the argument load order and `ECX` reload shape, but emits direct `call`
instructions instead of the original cached `call edi` form and is far from
byte-close as a whole.

## 2026-06-04 Opt-In Postlude Probe

The isolated postlude TU is now default-disabled behind:

```text
OTWIN_ENABLE_TRAIL_GAME_COMMAND_POSTLUDE_20260603_WIP
```

Enabled build from `O:\`:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\postlude_2fc30_20260604_probe2 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_GAME_COMMAND_POSTLUDE_20260603_WIP=1
```

Result: success.

Disabled/no-macro build from `O:\`:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\postlude_2fc30_20260604_disabled -DefaultOptimization /Od -SemanticOptimization /O1
```

Result: success. The disabled map has no
`TrailGameScoreListPostlude_0042fc30` or `PTR_wsprintfA_postlude_0042fc30`
symbols. The manifest placeholder `_OtTrailGameCommandPostlude_0002fc30_Wip`
still measures `220 / 232` in the disabled artifact.

New retained postlude probes:

- `?InsertRankedScorePreClearLateSecond@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `31 / 232`
- `?InsertRankedScorePreClearRegisterLateSecond@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `24 / 232`
- `?InsertRankedScoreDirectCallControl@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `48 / 232`

Comparison symbols in the same enabled artifact:

- `?InsertRankedScoreTrailMicro9@TrailGameScoreList_0042fc30@@QAEHHH@Z`: `25 / 232`
- `?InsertRankedScorePreClearValueLocals@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `29 / 232`

Best opt-in raw diff offsets for
`?InsertRankedScorePreClearRegisterLateSecond@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`:

```text
0x14, 0x15, 0x16, 0x17,
0xab, 0xac, 0xad, 0xae, 0xaf, 0xb0, 0xb1, 0xb2, 0xb3,
0xb6, 0xb7, 0xb8, 0xb9,
0xc1, 0xc7,
0xc9, 0xca, 0xcb, 0xcc,
0xd6
```

Legal-mask candidates for the best opt-in symbol:

- `0x14-0x17`: direct parser-helper call displacement.
- `0xb6-0xb9`: first `"%d"` format-string address.
- `0xc9-0xcc`: second `"%d"` format-string address.
- `0xd6-0xd9`: repaint-helper direct-call displacement; only `0xd6` differs in this artifact.

Not mask-valid:

- `0xab-0xb3`: original emits `mov eax, [esp+18h]` before
  `mov edi, [PTR_wsprintfA]`; the candidate still emits the cached
  `PTR_wsprintfA` load first.
- `0xc1` and `0xc7`: original reloads and pushes the second score through
  `ECX`; the candidate still uses `EAX`.

The local helper-layout adjustment is why the opt-in postlude symbol is now
`24 / 232`: placing the local `RemoveScoreAt` immediately after the best probe
makes that direct helper-call displacement byte-identical. This improves the
fresh local/cluster measurement but does not solve the remaining wsprintf
argument/register-order blocker.

## Status

Not byte-closed. Best residual in the opt-in postlude file is now
`?InsertRankedScorePreClearRegisterLateSecond@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`
at `24 / 232` in `a/postlude_2fc30_20260604_probe2`. The real blocker remains
the `wsprintfA` setup schedule: source forms either preserve cached `call edi`
and miss the primary/secondary reload order, or get the reload order with direct
calls and lose the original call shape. No promotion candidate was found.

## 2026-06-04 Codex Continuation

Baseline at start of continuation:

- `git status --short --branch`: clean `main`.
- No existing `a\postlude_2fc30_20260604*` scratch artifacts were present in
  this checkout, so measurements below were regenerated.

Enabled rebuild from `O:\`:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\postlude_codex_20260604_base -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_GAME_COMMAND_POSTLUDE_20260603_WIP=1
```

Result: success.

Focused diffs from `a\postlude_codex_20260604_base`:

- `?InsertRankedScorePreClearRegisterLateSecond@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `24 / 232`
- `?InsertRankedScoreTrailMicro9@TrailGameScoreList_0042fc30@@QAEHHH@Z`: `25 / 232`
- `_OtTrailGameCommandPostlude_0002fc30_Wip`: `220 / 232`

Best regenerated raw diff offsets:

```text
0x14, 0x15, 0x16, 0x17,
0xab, 0xac, 0xad, 0xae, 0xaf, 0xb0, 0xb1, 0xb2, 0xb3,
0xb6, 0xb7, 0xb8, 0xb9,
0xc1, 0xc7,
0xc9, 0xca, 0xcb, 0xcc,
0xd6
```

Legal-mask candidates are unchanged:

- `0x14-0x17`: direct parser-helper call displacement.
- `0xb6-0xb9`: first format-string address.
- `0xc9-0xcc`: second format-string address.
- `0xd6-0xd9`: repaint-helper direct-call displacement; only `0xd6` differs
  in this artifact.

Non-maskable blockers are unchanged:

- `0xab-0xb3`: original emits `mov eax, [esp+18h]` before
  `mov edi, [PTR_wsprintfA]`; the candidate emits the cached
  `PTR_wsprintfA` load first.
- `0xc1` and `0xc7`: original reloads and pushes the second score through
  `ECX`; the candidate reloads and pushes through `EAX`.

Additional source-shape probes tried during this continuation:

- Temporary `__declspec(dllimport)` cached-pointer forms, built in
  `a\postlude_codex_20260604_dllimport`, did not improve the tail:
  - `?InsertRankedScoreDllImportCached@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `31 / 232`
  - `?InsertRankedScoreDllImportCachedRegisterValues@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `28 / 232`
  - `?InsertRankedScoreDllImportCachedLatePointer@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `30 / 232`
- The `dllimport` declaration was not retained. In this TU it also disturbed
  the previously aligned shift-loop compare in the best retained symbol,
  moving it to `27 / 232`.
- A temporary direct global-pointer call through
  `PTR_wsprintfA_postlude_0042fc30`, built in
  `a\postlude_codex_20260604_ptrglobal`, gave the desired primary/secondary
  argument reload order but emitted `call dword ptr [global]` (`ff 15`) instead
  of the original cached `call edi` shape. The scratch
  `?InsertRankedScoreDirectCallControl@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`
  measured `70 / 232`.
- A temporary register-pointer form of the best source, built in
  `a\postlude_codex_20260604_regptr`, measured `24 / 232` with the same raw
  offsets as the regenerated best. It was not retained because it did not move
  the non-mask tail bytes.

The WIP source was restored after the temporary probes; this continuation leaves
no retained source change in
`src/otwin/_recovery/trail/trail_game_command_postlude_20260603_wip.cpp`.
Because the retained source is unchanged and the only lasting edit is this note,
no default no-probe rebuild was needed for default-build safety.

Status after continuation: no byte-identical or legal-mask-only semantic
candidate found. Best remains
`?InsertRankedScorePreClearRegisterLateSecond@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`
at `24 / 232`; the remaining blocker is still the mutually exclusive choice
between cached `call edi` shape and the original `wsprintfA` argument/register
schedule.

## 2026-06-04 Command Postlude Worker Continuation

Workspace state at start of this pass was no longer clean because other workers
had dirty trail/manifest files. This pass only touched the command-postlude WIP
temporarily and restored it before exit; the only retained edit is this note.

Scratch directory:

```text
a\command_postlude_20260604_worker
```

The first enabled build to
`a\command_postlude_20260604_worker\base` hit the VC4 linker/export-file path
limit:

```text
LINK : fatal error LNK1141: failure during build of exports file
```

The same scratch directory has DOS short alias `a\COMMAN~1`, which kept the
artifacts under the allowed worker directory while shortening linker-visible
paths. Enabled baseline command:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\COMMAN~1\b -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_GAME_COMMAND_POSTLUDE_20260603_WIP=1
```

Focused baseline diffs from `a\command_postlude_20260604_worker\b`:

- `?InsertRankedScorePreClearRegisterLateSecond@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `24 / 232`
- `?InsertRankedScoreTrailMicro9@TrailGameScoreList_0042fc30@@QAEHHH@Z`: `25 / 232`

Best raw diff offsets were unchanged:

```text
0x14, 0x15, 0x16, 0x17,
0xab, 0xac, 0xad, 0xae, 0xaf, 0xb0, 0xb1, 0xb2, 0xb3,
0xb6, 0xb7, 0xb8, 0xb9,
0xc1, 0xc7,
0xc9, 0xca, 0xcb, 0xcc,
0xd6
```

Legal-mask candidates for the best retained symbol remain:

- `0x14-0x17`: direct parser-helper call displacement.
- `0xb6-0xb9`: first format-string address.
- `0xc9-0xcc`: second format-string address.
- `0xd6-0xd9`: repaint-helper direct-call displacement; only `0xd6` differs
  in this artifact.

Non-maskable hard bytes remain:

- `0xab-0xb3`: original emits `mov eax, [esp+18h]` before
  `mov edi, [PTR_wsprintfA]`; the candidate still emits the cached pointer load
  first.
- `0xc1` and `0xc7`: original reloads and pushes the second score through
  `ECX`; the candidate still uses `EAX`.

Additional probes in this pass:

- `/d2norecy`, built in `a\command_postlude_20260604_worker\nr`, measured
  `24 / 232` with the same raw offsets as baseline.
- `/d2nosched`, built in `a\command_postlude_20260604_worker\ns`, regressed the
  best retained symbol to `108 / 232`.
- `/d2norisc`, built in `a\command_postlude_20260604_worker\ri`, measured
  `24 / 232` with the same raw offsets as baseline.
- Temporary call-expression pointer assignment forms, built in
  `a\command_postlude_20260604_worker\v1`, did not improve the hard tail:
  - `?InsertRankedScoreCallExpressionPointer@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `35 / 232`
  - `?InsertRankedScoreCallExpressionDirectArgs@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `33 / 232`
  - `?InsertRankedScoreRegisterPointerLocal@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `33 / 232`
- The temporary extra methods also perturbed the retained best symbol to
  `26 / 232` by changing the aligned shift-loop compare at `0x69-0x6a`, so they
  were removed.
- Temporary volatile-parameter forms, built in
  `a\command_postlude_20260604_worker\v2`, were worse:
  - `?InsertRankedScoreVolatilePrimaryValue@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `62 / 232`
  - `?InsertRankedScoreVolatileBothValues@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`: `65 / 232`
  - Disassembly showed the primary value load moved before the clear loop and
    was pushed early, so this is structurally incompatible with the original
    tail.

Status after this pass: no byte-identical or legal-mask-only semantic candidate
found. The best retained candidate remains
`?InsertRankedScorePreClearRegisterLateSecond@TrailGameScoreListPostlude_0042fc30@@QAEHHH@Z`
at `24 / 232` in `a\command_postlude_20260604_worker\b`; the hard blocker is
still the `wsprintfA` setup schedule/register choice.
