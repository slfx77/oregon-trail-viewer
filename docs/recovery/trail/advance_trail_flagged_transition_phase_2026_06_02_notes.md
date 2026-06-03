# OtAdvanceTrailFlaggedTransitionPhase_0002de80 Notes

Date: 2026-06-02

Target:
- Original: `Oregon32.exe` RVA `0x0002de80`, size `0x113`.
- Current manifest row: `_OtAdvanceTrailFlaggedTransitionPhase_0002de80_Wip`.
- Isolated candidate:
  `?OtAdvanceTrailFlaggedTransitionPhase_20260602_Candidate@TrailFlaggedTransitionState_0002de80@@QAEHPAX@Z`.
- Source:
  `src/otwin/_recovery/trail/advance_trail_flagged_transition_phase_20260602_wip.cpp`.

## Status

Closed modulo relocation/IAT/direct-call operands.

The isolated candidate is default-disabled behind
`OTWIN_ENABLE_ADVANCE_TRAIL_FLAGGED_TRANSITION_PHASE_20260602` so ordinary
match-candidate builds do not add the non-promoted symbol or move link layout.

## Build And Diff

Enabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_ADVANCE_TRAIL_FLAGGED_TRANSITION_PHASE_20260602=1
```

Diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002de80 -Size 0x113 `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateSymbol "?OtAdvanceTrailFlaggedTransitionPhase_20260602_Candidate@TrailFlaggedTransitionState_0002de80@@QAEHPAX@Z" `
  -DumpHex
```

Raw diff: `57 / 275`.

The default build without the enable macro also succeeded, and the
`AdvanceTrailFlaggedTransitionPhase_20260602` symbol was absent from the map.

## Proposed Masks

Hex offsets, inclusive:

`0x27-0x2a 0x32-0x35 0x4c-0x4f 0x58-0x5b 0x60-0x63 0x69-0x6c 0x7b-0x7e 0x87-0x8a 0x8f-0x92 0xad-0xb0 0xba-0xbd 0xcf-0xd2 0xd7-0xda 0xe0-0xe3 0xe9-0xec 0xf5-0xf8 0xfc-0xff 0x107-0x10a`

Decimal offsets, inclusive:

`39-42 50-53 76-79 88-91 96-99 105-108 123-126 135-138 143-146 173-176 186-189 207-210 215-218 224-227 233-236 245-248 252-255 263-266`

## Mask Rationale

Every proposed range is a 4-byte operand, not an opcode or instruction-shape
difference:

- `0x27-0x2a`: `E8 rel32`, phase callback dispatch for phase `1`.
- `0x32-0x35`: `E8 rel32`, phase callback dispatch for phase `3`.
- `0x4c-0x4f`: absolute global operand for `g_journeyState`.
- `0x58-0x5b`: `E8 rel32`, journey progress-effects member call.
- `0x60-0x63`: `E8 rel32`, phase callback dispatch for phase `0`.
- `0x69-0x6c`: absolute global operand for `g_currentTrailStop_0042a790`.
- `0x7b-0x7e`: `E8 rel32`, route/location bitmap selector call.
- `0x87-0x8a`: `E8 rel32`, labeled-bitmap display update member call.
- `0x8f-0x92`: `E8 rel32`, trail travel-view refresh member call.
- `0xad-0xb0`: absolute global operand for the second `g_journeyState` load.
- `0xba-0xbd`: absolute global operand for `g_riverTravelMode_0042a790`.
- `0xcf-0xd2`: `E8 rel32`, pause-trail-travel member call.
- `0xd7-0xda`: absolute global operand for `g_runtimeFeatureFlag_0042a790`.
- `0xe0-0xe3`: absolute global operand for `g_midiEnabled_0042a790`.
- `0xe9-0xec`: absolute global operand for `g_activeTrailScene_0042a790`.
- `0xf5-0xf8`: `E8 rel32`, close-wave-audio helper call.
- `0xfc-0xff`: `E8 rel32`, play-MIDI helper call.
- `0x107-0x10a`: `E8 rel32`, trail status-panel refresh member call.

The candidate and original have identical non-operand bytes, including:
prologue, unsigned `div` setup, branch offsets, `this` register ownership
(`EDI`), owner-window ownership (`ESI`), `EBX = 1`, state-field store order,
and `ret 4`.

## Source Shape Notes

- The original is a `__thiscall` member, not the shared WIP's free `__cdecl`
  form.
- The first timing gate uses `state + 0xa30` divided by `state + 0xa3c`.
- Travel progress uses `(completed_step_ticks * 100) / step_tick_count`, with
  `completed_step_ticks` at `+0xa48` and `step_tick_count` at `+0xa4c`.
- The trail-stop image handoff keeps `g_currentTrailStop` in `ECX`, pushes the
  labeled-display arguments, calls the fastcall route/location bitmap selector,
  then pushes the returned bitmap pointer for the display member call. Treating
  that callee as a two-argument loader regressed the stack shape.
- The audio branch must test active scene with the nonzero case first so VC4
  emits `push -1; jmp common_call`, leaving the zero case as
  `close-wave; push 0; common_call`.
