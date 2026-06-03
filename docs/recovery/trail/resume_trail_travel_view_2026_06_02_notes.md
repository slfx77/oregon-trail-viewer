# OtResumeTrailTravelView recovery notes, 2026-06-02

Target: `OtResumeTrailTravelView_0002a950`, original RVA `0x0002a950`,
size `0x169`.

Allowed WIP source:
`src/otwin/_recovery/trail/resume_trail_travel_view_20260602_wip.cpp`.
The candidate is default-disabled behind
`OTWIN_ENABLE_RESUME_TRAIL_TRAVEL_VIEW_20260602_WIP`.

## Dossier

- Manifest row: `OtResumeTrailTravelView_0002a950`, `Oregon32.exe`,
  VA `0x0042a950`, RVA `0x0002a950`, size `0x169`, current symbol
  `_OtResumeTrailTravelView_0002a950_Wip`.
- Current manifest note: WIP semantic conversion replacing the `_emit`
  scaffold; prior drain-to-100 measurement was `353/361` raw residual on
  2026-05-21.
- Current scaffold owner:
  `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`.
  The scaffold body is only a placeholder that sets the trail UI mode,
  starts the trail timer, enables controls, and returns zero.
- Generated exact owner:
  `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`,
  `OtResumeTrailTravelView_0002a950_Exact_RealCpp`.
- Ghidra sources:
  `tools/ghidra/otwin32/output/thirtyseventh_graphics_decompile.c`,
  `tools/ghidra/otwin32/output/function_neighborhood_10.txt`,
  `tools/ghidra/otwin32/output/function_metrics_oregon32_exe.csv`.
- Existing related notes: no target-owned prior note file existed. The
  caller notes in
  `docs/recovery/trail/update_trail_mode_after_action_2026_06_02_notes.md`
  identify this function as the resume-view dependency at call offsets
  `0x9f-0xa2` in that candidate.

## Recovered Shape

- The exact prologue is a `__thiscall` member: `this` is copied from `ecx`
  to `edi`, the owner window argument is copied to `esi`, and `GetDC(owner)`
  returns the render DC in `ebx`.
- The first palette setup selects `g_gamePalette`, caches the `SelectPalette`
  import pointer in `ebp`, calls through `ebp`, then calls `RealizePalette`.
- Rendering dispatches through the state-owned travel-scene object at
  `this + 0xa10`; the owner forwarded to the render scene comes from
  `this + 0xa30`.
- If `this + 0xa24` is nonzero, the final render-scene argument is the signed
  short at global `0x0043b650`; otherwise it is zero. The other render-scene
  arguments are `this + 0xa48`, `this + 0xa4c`, and `this + 0xa54`.
- After rendering, the progress-meter object at `this + 0x78c` receives
  `ResetTrailMapProgressLine(owner, dc, progress_end)` and then
  `AdvanceTrailMapProgressLine(owner, progress_end)`.
- The function calls `ReleaseDC(owner, dc)`, zeroes `ebx`, and uses that zero
  for the continue-state compare, the two trail-state stores at `0xa1c` and
  `0xa20`, and later audio flag comparisons.
- When `continue_state == 0`, it calls `OtPauseTrailTravel(owner)` and exits.
  Otherwise it clears the two travel state fields, syncs controls enabled,
  and resumes/stops MIDI/WAVE playback depending on globals at `0x00439108`,
  `0x004390ec`, `0x0043b4b0`, and journey flags at `g_journeyState + 0x5a`.

## Validation

Build used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-resume-travel `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESUME_TRAIL_TRAVEL_VIEW_20260602_WIP=1
```

Best retained symbol:
`?OtResumeTrailTravelView_20260602_RealCpp@TrailResumeState_0042a950_20260602@@QAEHPAXHH@Z`

Artifact:
`artifacts\otmatch\agent-resume-travel\otwin-match-candidates.dll`

Diff used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002a950 -Size 0x169 `
  -CandidatePath artifacts\otmatch\agent-resume-travel\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\agent-resume-travel\otwin-match-candidates.map `
  -CandidateSymbol "?OtResumeTrailTravelView_20260602_RealCpp@TrailResumeState_0042a950_20260602@@QAEHPAXHH@Z"
```

Retained candidate result: `340/361` raw residual.

Current scaffold result in the same artifact:
`_OtResumeTrailTravelView_0002a950_Wip` = `353/361` raw residual.

An earlier source shape without the tail pause layout measured `336/361`, but
it put the `continue_state == 0` pause branch in an early-return block and
lost the original `xor ebx,ebx` before `ReleaseDC`. The retained shape is the
better semantic/code-shape base even though the raw residual is four bytes
higher.

## Mask-Eligible Ranges

These original-offset ranges are legal only after the non-mask instruction
shape bytes below close:

```text
0d-10    GetDC IAT operand
16-19    g_gamePalette absolute data operand
1c-1f    SelectPalette pointer operand only; surrounding instruction shape is not closed
27-2a    RealizePalette IAT operand
42-45    trail-scene caption global operand
80-83    direct call to OtRenderTrailTravelSceneDependency_20260602
91-94    direct call to OtResetTrailMapProgressLineDependency_20260602
9d-a0    direct call to OtAdvanceTrailMapProgressLineDependency_20260602
a9-ac    ReleaseDC IAT operand
c9-cc    direct call to OtSyncTrailActionControlsDependency_20260602
cf-d2    g_midiAudioEnabled absolute data operand
d7-da    g_midiPlaybackActive absolute data operand
df-e2    g_waveAudioAvailable absolute data operand
e6-e9    direct call to OtCloseMidiAudioDeviceNoAsm_0040ccf0_RealCpp
ef-f2    direct call to OtPlayTrailPaceThemeDependency_20260602
f4-f7    g_journeyState absolute data operand
fe-101   direct call to OtCloseWaveAudioDevice_0040d0a0_RealCpp
103-106  direct call to OtPlayMidiAudio_0000ced0_RealCpp(0)
115-118  g_journeyState absolute data operand
121-124  direct call to OtCloseWaveAudioDevice_0040d0a0_RealCpp
128-12b  direct call to OtPlayMidiAudio_0000ced0_RealCpp(-1)
13a-13d  g_midiAudioEnabled absolute data operand
143-146  g_midiPlaybackActive absolute data operand
14b-14e  direct call to OtCloseMidiAudioDeviceNoAsm_0040ccf0_RealCpp
15c-15f  direct call to OtPauseTrailTravelDependency_20260602
```

## Remaining Blockers

- `SelectPalette` schedule is the hard blocker. Original bytes at
  `0x1a-0x23` are:

```text
8b 2d <SelectPalette ptr> 50 53 ff d5
```

  The retained candidate emits:

```text
50 53 ff 15 <PTR_SelectPalette_0042a950_20260602>
```

  The address operand is maskable, but the missing `mov ebp,[ptr]` and the
  `call [ptr]` versus `call ebp` instruction form are not. This also leaves
  the retained function four bytes short, so the final comparison includes
  `0xcc` padding at raw offsets `0x165-0x168`.
- Tried and retained where useful: tail-positioned pause branch, method
  dependency for `OtPlayTrailPaceTheme` to recover `mov ecx,edi`, and explicit
  zero register before `ReleaseDC`.
- Tried and not helpful: typing the `SelectPalette` source as `void*` and
  then making it `volatile`; VC4 still emitted a direct memory call instead of
  materializing the pointer in `ebp`.
