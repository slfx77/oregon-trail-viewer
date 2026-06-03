# OtResumeTrailTravelView recovery notes, 2026-06-03

Target: `OtResumeTrailTravelView_0002a950`, original VA `0x0042a950`,
RVA `0x0002a950`, size `0x169`.

Owned WIP source:
`src/otwin/_recovery/trail/resume_trail_travel_view_20260603_wip.cpp`.
It is default-disabled behind
`OTWIN_ENABLE_RESUME_TRAIL_TRAVEL_VIEW_20260603_WIP`.

## Dossier

- Manifest row remains `OtResumeTrailTravelView_0002a950`,
  `Oregon32.exe`, current symbol `_OtResumeTrailTravelView_0002a950_Wip`,
  with WIP semantic-conversion note.
- The accepted byte source is still the generated exact function
  `OtResumeTrailTravelView_0002a950_Exact_RealCpp` in
  `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`.
- The current scaffold row target remains
  `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`.
- Starting context was the 2026-06-02 WIP and notes. This 2026-06-03 pass
  intentionally wrote only a new WIP TU and this note file.

## Retained Candidate

The retained source keeps the 2026-06-02 readable shape with fresh 2026-06-03
symbols. The function is a `__thiscall` member: `this` is retained as the
trail resume state, the owner window is used for `GetDC`, the travel scene is
rendered with either the global caption id or zero, progress-meter reset and
advance are called, then the function resumes or pauses trail travel and
handles MIDI/WAVE state.

Build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rtv6 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESUME_TRAIL_TRAVEL_VIEW_20260603_WIP=1
```

Symbol:
`?OtResumeTrailTravelView_20260603_RealCpp@TrailResumeState_0042a950_20260603@@QAEHPAXHH@Z`

Artifact: `a\rtv6\otwin-match-candidates.dll`

Candidate RVA: `0x0005f010`

Diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002a950 -Size 0x169 `
  -CandidatePath a\rtv6\otwin-match-candidates.dll `
  -CandidateMapPath a\rtv6\otwin-match-candidates.map `
  -CandidateSymbol "?OtResumeTrailTravelView_20260603_RealCpp@TrailResumeState_0042a950_20260603@@QAEHPAXHH@Z" `
  -DumpHex
```

Raw result: `340/361` differing bytes.

The first non-maskable drift is still the `SelectPalette` schedule:

```text
Original  1a-23: 8b 2d <SelectPalette ptr> 50 53 ff d5
Candidate 1a-23: 50 53 ff 15 <PTR_SelectPalette_0042a950_20260603>
```

The address operand is maskable, but the missing `mov ebp,[ptr]` and the
`call [ptr]` versus `call ebp` instruction form are not. This also keeps the
candidate two bytes shorter, so the final raw diff includes `0xcc` padding at
offsets `0x167-0x168`.

## Experiments

- `a\rtv1`: typed the pointer global as
  `SelectPaletteFn_0042a950_20260603 volatile`; VC4 still emitted
  `call dword ptr [...]`. Result stayed at `340/361`.
- `a\rtv2` and `a\rtv3`: a narrow inline-asm island forced
  `mov ebp,[ptr]; call ebp`, but VC4 introduced a frame-pointer prologue and
  changed allocator roles from original `EDI=this, EBX=dc` to
  `EBX=this, EDI=dc`. The source was not retained because the asm also
  clobbered the frame register in compiler-managed code.
- `a\rtv5`: default C++ source with `/d2norisc /d2norecy /d2cost1` built, but
  it still emitted `call dword ptr [...]` and changed the render-argument
  branch shape. It measured `326/361` raw only because the function shrank and
  aligned different bytes; the result is less semantically useful.

## Legal Mask Ranges

These ranges are mask-eligible only after the non-maskable instruction-shape
and length drift closes:

```text
0d-10    GetDC IAT operand
16-19    g_gamePalette absolute data operand
1c-1f    SelectPalette pointer operand only; instruction shape is not closed
27-2a    RealizePalette IAT operand
42-45    trail-scene caption global operand
80-83    direct call to render-scene dependency
91-94    direct call to reset-progress dependency
9d-a0    direct call to advance-progress dependency
a9-ac    ReleaseDC IAT operand
c9-cc    direct call to sync-controls dependency
cf-d2    g_midiAudioEnabled absolute data operand
d7-da    g_midiPlaybackActive absolute data operand
df-e2    g_waveAudioAvailable absolute data operand
e6-e9    direct call to close-MIDI dependency
ef-f2    direct call to play-pace-theme dependency
f4-f7    g_journeyState absolute data operand
fe-101   direct call to close-WAVE dependency
103-106  direct call to play-MIDI dependency
115-118  g_journeyState absolute data operand
121-124  direct call to close-WAVE dependency
128-12b  direct call to play-MIDI dependency
13a-13d  g_midiAudioEnabled absolute data operand
143-146  g_midiPlaybackActive absolute data operand
14b-14e  direct call to close-MIDI dependency
15c-15f  direct call to pause-travel dependency
```

## Blockers

Not promotable. The readable C++ candidate preserves the recovered behavior and
the original prologue/major control flow, but the `SelectPalette` import-call
lowering remains non-maskable. The only attempt that produced `ff d5` did so
by making the rest of the function allocator/frame shape wrong, so it is not a
valid closure path as retained source.
