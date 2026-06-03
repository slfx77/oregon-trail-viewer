# OtUpdateTrailModeAfterAction recovery notes, 2026-06-02

Target: `OtUpdateTrailModeAfterAction_0002a790`, original RVA `0x0002a790`,
size `0x106`.

Allowed WIP source:
`src/otwin/_recovery/trail/update_trail_mode_after_action_20260602_wip.cpp`.
The candidate is default-disabled behind
`OTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260602_WIP`.

## Baseline

- Current manifest row still points at
  `_OtUpdateTrailModeAfterAction_0002a790_Wip` in
  `src/otwin/_recovery/trail/trail_state_scaffold_semantics_wip.cpp`.
- Local manifest summary before this candidate was `183/856` failures in the
  dirty tree. This includes unrelated existing WIP rows and was not edited.
- Focused diff of the shared WIP:
  `_OtUpdateTrailModeAfterAction_0002a790_Wip` = `247/262` raw residual.

## Best Candidate

Symbol:
`?OtUpdateTrailModeAfterAction_20260602_RealCpp@TrailModeState_0042a790_20260602@@QAEHPAX@Z`

Build used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-update-mode `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_UPDATE_TRAIL_MODE_AFTER_ACTION_20260602_WIP=1
```

Diff used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002a790 -Size 0x106 `
  -CandidatePath artifacts\otmatch\agent-update-mode\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\agent-update-mode\otwin-match-candidates.map `
  -CandidateSymbol "?OtUpdateTrailModeAfterAction_20260602_RealCpp@TrailModeState_0042a790_20260602@@QAEHPAX@Z"
```

Candidate RVA in this artifact: `0x00069900`.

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

This is not closed. After masking legal relocation and direct-call operands,
the true code-shape residual is 2 bytes:

```text
0x69, 0xbf
```

## Mask-Eligible Ranges

These ranges are legal only if this candidate is revisited and the non-mask
bytes close:

```text
5-8      g_riverTravelMode_0042a790 abs32 relocation
13-16    g_midiEnabled_0042a790 abs32 relocation
1b-1e    direct call to OtCloseWaveAudioDeviceDependency_20260602
21-24    g_runtimeFeatureFlag_0042a790 abs32 relocation
29-2c    direct call to OtCloseMidiAudioDeviceDependency_20260602
2f-32    g_runtimeFeatureFlag_0042a790 abs32 relocation
37-3a    direct call to OtCloseMidiAudioDeviceDependency_20260602
3e-41    direct call to OtRecomputeTrailTravelMetricsDependency_20260602
4f-52    direct call to OtComputeTrailProgressRangeDependency_20260602
5b-5e    direct call to OtValidateTrailContinueRequestDependency_20260602
61-64    g_riverTravelMode_0042a790 abs32 relocation
6b-6e    g_journeyState abs32 relocation
79-7c    direct call to OtResetTrailActionStateDependency_20260602
7f-82    g_riverTravelMode_0042a790 abs32 relocation
9f-a2    direct call to OtResumeTrailTravelViewDependency_20260602
a8-ab    direct call to OtRefreshTrailStatusPanelDependency_20260602
b9-bc    g_riverTravelMode_0042a790 abs32 relocation
c1-c4    g_currentTrailStop_0042a790 abs32 relocation
cd-d0    g_journeyState abs32 relocation
dc-df    direct call to OtRunRiverCrossingDecisionFlowDependency_20260602
e4-e7    g_riverTravelMode_0042a790 abs32 relocation
ef-f2    direct call to OtResolveActiveTrailOverlayDependency_20260602
```

## Recovered Shape

The readable form now matches these original structural constraints:

- `__thiscall` method form, with `this` copied from `ecx` into `esi`.
- `sub esp,8`, then `push ebx; push esi; push edi`, then `ret 4`.
- The audio gate intentionally double-calls the MIDI close helper when
  `g_runtimeFeatureFlag_0042a790 == 0`, matching the decompiled fallthrough.
- `OtComputeTrailProgressRange` uses the original local address order:
  `[esp+0c]`, `[esp+10]`.
- Delayed declaration of the owner-window and continue-state registers after
  the progress-range call recovers the original `edi = window` and
  `ebx = continue_state` register roles:
  `register int owner_window = (int)window; register int continue_state = ...`.
- The route-stop block starts after the first epilogue and uses the original
  direct flag-test and reload pattern:
  `test byte ptr [eax+5Ah],10h`, then later reloads both the current stop and
  journey-state globals.

## Remaining Blockers

- Branch folding: VC4 still folds two `g_riverTravelMode_0042a790 == 0` paths
  directly to the resume block. The original routes them through the late
  overlay-check/post-river labels, leaving non-maskable branch displacement
  mismatches at `0x69` and `0xbf`.
- Tried and not retained: early owner-window declaration with initializer
  (`120/262`, loads `edi` before the audio gate), owner-window late assignment
  without declaration-site initialization (`83/262`, old register swap),
  char-pointer alias reads for the river-mode global (`74/262`, no branch
  movement), volatile river-mode global (`74/262`, no branch movement),
  inverted `else goto` source for both zero-tests (`74/262`, no movement),
  `/d2norecy` (`74/262`, no movement), and scoped
  `#pragma optimize("g", off)` (`246/262`, full prologue/control-flow
  regression). Field-level volatile journey flags still regress to the larger
  branch/flag-address shape. Volatile journey-state pointer was retained
  because it recovers the original reload/test shape.

No manifest or backlog edits were made.
