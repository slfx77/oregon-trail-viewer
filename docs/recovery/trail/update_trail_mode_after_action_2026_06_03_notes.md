# OtUpdateTrailModeAfterAction recovery notes, 2026-06-03

Target: `OtUpdateTrailModeAfterAction_0002a790`, original RVA
`0x0002a790`, size `0x106`.

Owned WIP source:
`src/otwin/_recovery/trail/update_trail_mode_after_action_20260603_wip.cpp`.
It is default-disabled behind
`OTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_WIP`.

The manifest row still points at `_OtUpdateTrailModeAfterAction_0002a790_Wip`.
No manifest, backlog, generated exact, or shared product TU edits were made.

## Candidate

Symbol:
`?OtUpdateTrailModeAfterAction_20260603_RealCpp@TrailModeState_0042a790_20260603@@QAEHPAX@Z`

Build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_WIP=1
```

The first attempt used `artifacts\otmatch\agent-update-mode-20260603`, but
the current dirty tree has enough candidate TUs that VC4 `link.exe` exceeded
the Windows command-line/filename limit. The same build succeeded with the
short artifact directory `a`.

Diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002a790 -Size 0x106 `
  -CandidatePath a\otwin-match-candidates.dll `
  -CandidateMapPath a\otwin-match-candidates.map `
  -CandidateSymbol "?OtUpdateTrailModeAfterAction_20260603_RealCpp@TrailModeState_0042a790_20260603@@QAEHPAX@Z" `
  -DumpHex
```

Candidate RVA in `a\otwin-match-candidates.dll`: `0x00069670`.

Result: `74/262` raw residual.

Raw diff offsets:

```text
0x5, 0x6, 0x7, 0x8, 0x13, 0x14, 0x15, 0x16,
0x1b, 0x1c, 0x1d, 0x1e, 0x21, 0x22, 0x23, 0x24,
0x29, 0x2a, 0x2b, 0x2c, 0x2f, 0x30, 0x31, 0x32,
0x37, 0x38, 0x39, 0x3a, 0x3f, 0x4f, 0x50, 0x5b,
0x5c, 0x5d, 0x5e, 0x61, 0x62, 0x63, 0x64, 0x69,
0x6b, 0x6c, 0x6d, 0x6e, 0x79, 0x7a, 0x7f, 0x80,
0x81, 0x82, 0xa0, 0xa1, 0xa8, 0xa9, 0xb9, 0xba,
0xbb, 0xbc, 0xbf, 0xc1, 0xc2, 0xc3, 0xc4, 0xcd,
0xce, 0xcf, 0xd0, 0xdc, 0xdd, 0xe4, 0xe5, 0xe6,
0xe7, 0xef
```

## Mask-Eligible Ranges

These ranges are legal only if the two non-maskable branch bytes close:

```text
5-8      abs32 operand for g_riverTravelMode_0042a790
13-16    abs32 operand for g_midiEnabled_0042a790
1b-1e    rel32 direct call to OtCloseWaveAudioDeviceDependency_20260603
21-24    abs32 operand for g_runtimeFeatureFlag_0042a790
29-2c    rel32 direct call to OtCloseMidiAudioDeviceDependency_20260603
2f-32    abs32 operand for g_runtimeFeatureFlag_0042a790
37-3a    rel32 direct call to OtCloseMidiAudioDeviceDependency_20260603
3e-41    rel32 direct call to OtRecomputeTrailTravelMetricsDependency_20260603
4f-52    rel32 direct call to OtComputeTrailProgressRangeDependency_20260603
5b-5e    rel32 direct call to OtValidateTrailContinueRequestDependency_20260603
61-64    abs32 operand for g_riverTravelMode_0042a790
6b-6e    abs32 operand for g_journeyState
79-7c    rel32 direct call to OtResetTrailActionStateDependency_20260603
7f-82    abs32 operand for g_riverTravelMode_0042a790
9f-a2    rel32 direct call to OtResumeTrailTravelViewDependency_20260603
a8-ab    rel32 direct call to OtRefreshTrailStatusPanelDependency_20260603
b9-bc    abs32 operand for g_riverTravelMode_0042a790
c1-c4    abs32 operand for g_currentTrailStop_0042a790
cd-d0    abs32 operand for g_journeyState
dc-df    rel32 direct call to OtRunRiverCrossingDecisionFlowDependency_20260603
e4-e7    abs32 operand for g_riverTravelMode_0042a790
ef-f2    rel32 direct call to OtResolveActiveTrailOverlayDependency_20260603
```

Justification: every listed range is either a 32-bit relocated absolute data
operand or a 32-bit direct-call displacement. No opcode, register, stack,
condition-code, or branch-displacement bytes are included.

## Non-Maskable Blockers

The candidate is not promotable. After legal masks, two branch displacement
bytes remain:

```text
0x69: original `74 78`, candidate `74 13`
0xbf: original `74 bd`, candidate `74 c6`
```

Both are short conditional branch targets. The original routes the first
zero-river path through the later overlay check block and routes the second
zero-river path back through the shared post-river check. VC4 continues to
fold both candidate branches directly to the resume/post body because the
preceding global compare proves the zero value.

Tried here and not retained as an improvement:

- Cloned the 2026-06-02 best method into an isolated 2026-06-03 TU.
- Reshaped the river handling as independent top-level river-mode blocks.
- Reshaped it as an explicit initial river block plus separate overlay block.
- Switched the structured river tests between volatile lvalue reads and normal
  global reads.

All pure C++ branch-shape variants compiled back to the same `74/262` object.
The preserved WIP source keeps the most readable structured form found in this
pass while leaving the candidate disabled by default.

## 2026-06-03 Follow-up

Rebuilt the isolated candidate in a shared dirty tree with a short output
directory:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory u `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_WIP=1
```

Focused diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002a790 -Size 0x106 `
  -CandidatePath u\otwin-match-candidates.dll `
  -CandidateMapPath u\otwin-match-candidates.map `
  -CandidateSymbol "?OtUpdateTrailModeAfterAction_20260603_RealCpp@TrailModeState_0042a790_20260603@@QAEHPAX@Z" `
  -DumpHex
```

Result remained `74/262` raw residual. Candidate RVA in this build was
`0x0006b850`; all differing offsets were unchanged from the list above.

Full manifest summary against this dirty tree reported `407/856` failures.
This includes many unrelated active WIP rows and newly added recovery files in
the shared workspace; no manifest or backlog edits were made for this target.

Additional source-only attempt tried an explicit-label layout for the river
branch cluster so the first zero-river branch would target the late overlay
check and the second would target the redundant post-river check. VC4 preserved
different source block order instead and regressed the candidate to `175/262`.
That experiment was not retained; the WIP source was restored to the prior
`74/262` structured form.

## 2026-06-04 Continuation

Added four default-disabled probes to the owned isolated WIP TU. They are
active only when `OTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_WIP=1`
and the specific probe macro is also set:

```text
OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_VOLATILE_RIVER_PROBE
OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_ALIAS_RIVER_PROBE
OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_EMPTY_ASM_BARRIER_PROBE
OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_SWITCH_RIVER_PROBE
```

Probe intent:

- `VOLATILE_RIVER_PROBE`: redeclare the river-mode global as volatile and use
  explicit `resolve_overlay`/`post_river_mode` labels.
- `ALIAS_RIVER_PROBE`: read the same river-mode storage through a `char[]`
  alias cast while preserving direct absolute compare syntax.
- `EMPTY_ASM_BARRIER_PROBE`: place empty inline-asm barriers at the two labels
  that VC4 keeps retargeting.
- `SWITCH_RIVER_PROBE`: lower the two zero-river tests through one-case
  `switch` statements instead of direct `if` tests.

All four probes compiled back to the same `74/262` byte residual as the normal
candidate. They did not improve the two non-maskable branch displacement bytes:

```text
0x69: original `74 78`, candidate `74 13`
0xbf: original `74 bd`, candidate `74 c6`
```

The normal WIP path was rebuilt after adding the disabled probes, with all
probe flags off:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory q `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_WIP=1
```

Focused diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002a790 -Size 0x106 `
  -CandidatePath q\otwin-match-candidates.dll `
  -CandidateMapPath q\otwin-match-candidates.map `
  -CandidateSymbol "?OtUpdateTrailModeAfterAction_20260603_RealCpp@TrailModeState_0042a790_20260603@@QAEHPAX@Z" `
  -DumpHex
```

Result: `74/262` raw residual, candidate RVA `0x0006ae90`, unchanged diff
offset set. Probe artifacts:

```text
w  VOLATILE_RIVER_PROBE       74/262
x  ALIAS_RIVER_PROBE          74/262
y  EMPTY_ASM_BARRIER_PROBE    74/262
z  SWITCH_RIVER_PROBE         74/262
```

The longer artifact path `a\umaa-20260604-baseline` failed at link time with
the known VC4 command-line/filename-length limit; one-letter output directories
were used for successful measurements. No manifest, backlog, product source,
exact scaffold, or generated scaffold edits were made.

## 2026-06-04 Checkpoint

`O:` was already mounted as a real drive, so it was not remapped. A temporary
`subst P: C:\Users\mmc99\source\repos\OTWINRe` was used for builds to keep
VC4 source/object paths short while still writing artifacts under the repo's
`a\update_mode_20260604_*` directories.

The requested relative artifact shape failed from the full `C:\Users\...`
path:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\update_mode_20260604_base `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_WIP=1
```

Result: link failed with `Program 'link.exe' failed to run: The filename or
extension is too long`.

The same normal candidate build succeeded from `P:\`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\update_mode_20260604_pbase `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_WIP=1
```

Focused byte/disasm diff commands:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002a790 -Size 0x106 `
  -CandidatePath a\update_mode_20260604_pbase\otwin-match-candidates.dll `
  -CandidateMapPath a\update_mode_20260604_pbase\otwin-match-candidates.map `
  -CandidateSymbol "?OtUpdateTrailModeAfterAction_20260603_RealCpp@TrailModeState_0042a790_20260603@@QAEHPAX@Z" `
  -DumpHex

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002a790 -Size 0x106 `
  -CandidatePath a\update_mode_20260604_pbase\otwin-match-candidates.dll `
  -CandidateMapPath a\update_mode_20260604_pbase\otwin-match-candidates.map `
  -CandidateSymbol "?OtUpdateTrailModeAfterAction_20260603_RealCpp@TrailModeState_0042a790_20260603@@QAEHPAX@Z"
```

Result: `74/262` raw residual, candidate RVA `0x0006b060`, unchanged diff
offset set. After legal relocation and direct-call masks, the same two branch
displacements remain non-maskable:

```text
0x69: original `74 78`, candidate `74 13`
0xbf: original `74 bd`, candidate `74 c6`
```

Additional combination probes were built from `P:\` with short artifact names
because longer names such as `a\update_mode_20260604_c01b_volatile_empty`
failed at link with `LNK1141`.

```text
a\update_mode_20260604_v1  VOLATILE_RIVER_PROBE + EMPTY_ASM_BARRIER_PROBE       74/262
a\update_mode_20260604_v2  ALIAS_RIVER_PROBE + EMPTY_ASM_BARRIER_PROBE          74/262
a\update_mode_20260604_v3  SWITCH_RIVER_PROBE + EMPTY_ASM_BARRIER_PROBE         74/262
a\update_mode_20260604_v4  SWITCH_RIVER_PROBE + VOLATILE_RIVER_PROBE + EMPTY    74/262
a\update_mode_20260604_v5  SWITCH_RIVER_PROBE + ALIAS_RIVER_PROBE + EMPTY       74/262
```

All successful combination builds used candidate RVA `0x0006b330` and retained
the same raw diff offset set as the normal candidate. No source-shape
improvement was found; the current best readable candidate remains not
promotable and not mask-only-valid.

## 2026-06-04 Codex Continuation

Built from `O:\` using the requested short artifact prefix
`a\trailmode_codex_20260604_*`.

Baseline/default probe-off candidate:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\trailmode_codex_20260604_base `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_WIP=1
```

Focused byte and disasm diffs against
`?OtUpdateTrailModeAfterAction_20260603_RealCpp@TrailModeState_0042a790_20260603@@QAEHPAX@Z`
reported `74/262`, candidate RVA `0x0006aab0`, and the same raw diff offset
set as the previous checkpoints. After legal relocation/direct-call masks,
the only non-maskable bytes are still:

```text
0x69: original `74 78`, candidate `74 13`
0xbf: original `74 bd`, candidate `74 c6`
```

Tried one no-source backend diagnostic:

```text
a\trailmode_codex_20260604_d2nj2  /d2nojmp  74/262
```

The first `/d2nojmp` attempt at `a\trailmode_codex_20260604_d2nojmp` is not a
valid measurement because the extra flags were passed as one comma-joined
argument, causing CL to treat `/d2nojmp` as part of the WIP-enable macro
definition and warn near the pragma block. The corrected `d2nj2` run above
compiled cleanly and did not move the branch bytes.

Added two more default-disabled probes to the owned isolated WIP TU:

```text
OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_LOOP_EXIT_PROBE
OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_BRANCH_ASM_PROBE
```

Probe results:

```text
a\trailmode_codex_20260604_after  normal probe-off rebuild             74/262
a\trailmode_codex_20260604_loop   LOOP_EXIT_PROBE                      74/262
a\trailmode_codex_20260604_basm   BRANCH_ASM_PROBE                     74/262
```

`LOOP_EXIT_PROBE` rewrites the river path as a `do { ... } while (0)` exit
shape so the first zero-river test exits toward the overlay section in source.
VC4 still folds the first branch to the post-river block and the second branch
to the resume block.

`BRANCH_ASM_PROBE` places empty inline-asm blocks inside the two zero-river
source arms before the gotos. The emitted object is byte-identical to the
normal candidate around the branch cluster, so empty inline asm is not a CFG
barrier for this C2 fold.

No manifest, backlog, product source, exact scaffold, or generated scaffold
edits were made. The best readable source remains the default 20260603
candidate, but it remains not promotable because the two branch displacement
bytes are true instruction-shape residuals, not legal masks.

Final default-disabled manifest verification rebuilt without the WIP-enable
macro:

```text
a\trailmode_codex_20260604_manifest  full manifest summary 155/856 failures
```

That matches the clean-branch baseline WIP count. A full summary against the
WIP-enabled `a\trailmode_codex_20260604_after` artifact reported `157/856`
failures because compiling the isolated probe TU perturbs extra WIP/blank-anchor
rows; it was not used as the default-baseline verification.

## 2026-06-04 Worker Continuation

Starting baseline supplied for this pass: `O:\a\baseline153o` full manifest
summary `703/856`, with `153` deliberate WIP mismatches. No manifest, backlog,
product-tree, exact scaffold, or generated scaffold edits were made.

The stable focused-build artifact path for this worker was the scratch root
itself:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\update_mode_20260604_worker `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_WIP=1
```

Deeper per-probe subdirectories under
`a\update_mode_20260604_worker\*` intermittently failed during VC4 `link.exe`
Pass1 after the first successful `b0` build. Building directly to
`a\update_mode_20260604_worker` linked reliably.

Focused diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002a790 -Size 0x106 `
  -CandidatePath a\update_mode_20260604_worker\otwin-match-candidates.dll `
  -CandidateMapPath a\update_mode_20260604_worker\otwin-match-candidates.map `
  -CandidateSymbol "?OtUpdateTrailModeAfterAction_20260603_RealCpp@TrailModeState_0042a790_20260603@@QAEHPAX@Z" `
  -DumpHex
```

Normal readable candidate result: `74/262` raw residual, candidate RVA
`0x0006add0`, unchanged raw diff offset set. The legal mask-eligible ranges
remain the relocation/direct-call ranges listed above, but the candidate is
still not mask-valid because the same two hard branch-displacement bytes remain:

```text
0x69: original `74 78`, candidate `74 13`
0xbf: original `74 bd`, candidate `74 c6`
```

Additional probes tried in this pass:

```text
VOLATILE_RIVER_PROBE, temporarily default-enabled for a one-macro build  74/262
/d2norange backend diagnostic                                            74/262
/d2nojsched backend diagnostic                                           74/262
```

The volatile probe was restored to default-disabled after measurement. Both
backend diagnostics used the same focused diff command and did not move either
branch displacement byte.

Also tried a literal Ghidra-label source shape as an unretained experiment:
the zero-river arm entered an overlay label matching the decompile structure.
The full candidate link failed before producing a DLL, and object disassembly
showed it was not promising: VC4 reordered the cluster, inserted an extra river
compare before the stop-kind check, and moved the first zero branch only to the
post-river block (`je 0000009E`) rather than the original late overlay block.
That source was removed and is not present in the WIP TU.

Best measured candidate remains the normal
`?OtUpdateTrailModeAfterAction_20260603_RealCpp@TrailModeState_0042a790_20260603@@QAEHPAX@Z`
at `74/262`, not promotable.

## 2026-06-04 Next Worker

Worked only in the owned isolated TU and this notes file. Scratch artifacts
were written under `O:\a\update_mode_20260604_next_worker`.

Baseline/default probe-off rebuild from `O:\`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\update_mode_20260604_next_worker `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_WIP=1
```

Focused diff of
`?OtUpdateTrailModeAfterAction_20260603_RealCpp@TrailModeState_0042a790_20260603@@QAEHPAX@Z`
remained `74/262`, candidate RVA `0x0006b0e0`. The two hard bytes were
unchanged:

```text
0x69: original 74 78, candidate 74 13
0xbf: original 74 bd, candidate 74 c6
```

Added default-disabled source probes:

```text
OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_THREAD_LABELS_PROBE
OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_ELSE_LABELS_PROBE
OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_SPLIT_OVERLAY_PROBE
OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_MIXED_VOLATILE_PROBE
OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_MIXED_ALIAS_PROBE
OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_VOLATILE_TEST_PROBE
OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_ALIAS_TEST_PROBE
OTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_OR_ZERO_TEST_PROBE
```

Object-only screening without backend flags:

```text
normal probe-off                  same 0x68 -> 0000007d, 0xbe -> 00000086
THREAD_LABELS_PROBE               regressed block order, 0x68 -> 000000a7
ELSE_LABELS_PROBE                 0x68 -> 00000086, 0xbe -> 00000086
SPLIT_OVERLAY_PROBE               regressed block order and tail layout
MIXED_VOLATILE_PROBE              0x68 -> 00000086, 0xbe -> 00000086
MIXED_ALIAS_PROBE                 0x68 -> 00000086, 0xbe -> 00000086
VOLATILE_TEST_PROBE               0x68 -> 00000086, 0xbe -> 00000086
ALIAS_TEST_PROBE                  0x68 -> 00000086, 0xbe -> 00000086
OR_ZERO_TEST_PROBE                0x68 -> 00000086, 0xbe -> 00000086
```

No pure source-only probe improved the prior hard branch displacement bytes.

Diagnostic object-only `/d2nojmp` on the normal source fixed the two prior hard
bytes, but changed the overlay zero branch at `0xe9` from the original
`74 9b` to `74 92`. Combining `/d2nojmp` with probes that have an explicit
resume label fixed all three branch targets in object form. The linked
measurement below used `MIXED_VOLATILE_PROBE`.

Mask-valid focused candidate build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { `
  .\tools\otmatch\build-match-candidates.ps1 `
    -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
    -OutputDirectory a\update_mode_20260604_next_worker `
    -DefaultOptimization /Od -SemanticOptimization /O1 `
    -ExtraCompileFlags @(
      '/DOTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_WIP=1',
      '/DOTWIN_UPDATE_TRAIL_MODE_AFTER_ACTION_20260603_MIXED_VOLATILE_PROBE=1',
      '/d2nojmp') }"
```

Artifact:

```text
O:\a\update_mode_20260604_next_worker\otwin-match-candidates.dll
O:\a\update_mode_20260604_next_worker\otwin-match-candidates.map
```

Focused diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002a790 -Size 0x106 `
  -CandidatePath a\update_mode_20260604_next_worker\otwin-match-candidates.dll `
  -CandidateMapPath a\update_mode_20260604_next_worker\otwin-match-candidates.map `
  -CandidateSymbol "?OtUpdateTrailModeAfterAction_20260603_RealCpp@TrailModeState_0042a790_20260603@@QAEHPAX@Z" `
  -DumpHex
```

Result: `72/262` raw residual, candidate RVA `0x0006b0e0`.

All remaining differing bytes are in legal relocation/direct-call operand
ranges:

```text
5-8      abs32 operand for g_riverTravelMode_0042a790
13-16    abs32 operand for g_midiEnabled_0042a790
1b-1e    rel32 direct call to OtCloseWaveAudioDeviceDependency_20260603
21-24    abs32 operand for g_runtimeFeatureFlag_0042a790
29-2c    rel32 direct call to OtCloseMidiAudioDeviceDependency_20260603
2f-32    abs32 operand for g_runtimeFeatureFlag_0042a790
37-3a    rel32 direct call to OtCloseMidiAudioDeviceDependency_20260603
3e-41    rel32 direct call to OtRecomputeTrailTravelMetricsDependency_20260603
4f-52    rel32 direct call to OtComputeTrailProgressRangeDependency_20260603
5b-5e    rel32 direct call to OtValidateTrailContinueRequestDependency_20260603
61-64    abs32 operand for g_riverTravelMode_0042a790
6b-6e    abs32 operand for g_journeyState
79-7c    rel32 direct call to OtResetTrailActionStateDependency_20260603
7f-82    abs32 operand for g_riverTravelMode_0042a790
9f-a2    rel32 direct call to OtResumeTrailTravelViewDependency_20260603
a8-ab    rel32 direct call to OtRefreshTrailStatusPanelDependency_20260603
b9-bc    abs32 operand for g_riverTravelMode_0042a790
c1-c4    abs32 operand for g_currentTrailStop_0042a790
cd-d0    abs32 operand for g_journeyState
dc-df    rel32 direct call to OtRunRiverCrossingDecisionFlowDependency_20260603
e4-e7    abs32 operand for g_riverTravelMode_0042a790
ef-f2    rel32 direct call to OtResolveActiveTrailOverlayDependency_20260603
```

Justification: every remaining diff range is either a 32-bit relocated
absolute data operand or a 32-bit direct-call displacement. No opcode,
register, stack-layout, condition-code, or branch-displacement byte remains
different in the measured `/d2nojmp` + `MIXED_VOLATILE_PROBE` artifact.

No manifest, backlog, product source, exact scaffold, generated scaffold, or
build-script edit was made. Promotion would need an owner to decide whether a
per-file `/d2nojmp` lever is acceptable for this isolated recovery TU and then
serialize the manifest/mask update outside this worker lane.

## Product promotion 2026-06-04

Promoted the `/d2nojmp` plus mixed volatile recheck shape into
`src/otwin/trail/update_trail_mode_after_action_20260604.cpp`. The product TU
keeps only the closed semantic control flow and omits the default-disabled probe
macros and inline-ASM experiments from the recovery file.

Product diff against `a\update_mode_promote_probe1`:

```text
Symbol: ?OtUpdateTrailModeAfterAction_20260603_RealCpp@TrailModeState_0042a790_20260603@@QAEHPAX@Z
Raw residual: 72/262
Manifest mask ranges (decimal): 5-8 19-22 27-30 33-36 41-44 47-50 55-58 62-65 79-82 91-94 97-100 107-110 121-124 127-130 159-162 168-171 185-188 193-196 205-208 220-223 228-231 239-242
```

All masked bytes are global data operands or direct helper-call displacements.
The formerly hard branch spans at `0x69` and `0xbf` match with the isolated
per-file `/d2nojmp` build-script rule.
