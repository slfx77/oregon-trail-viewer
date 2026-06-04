# OtResumeTrailTravelView recovery notes, 2026-06-03

Target: `OtResumeTrailTravelView_0002a950`, original VA `0x0042a950`,
RVA `0x0002a950`, size `0x169`.

Owned WIP source:
`src/otwin/_recovery/trail/resume_trail_travel_view_20260603_wip.cpp`.
It remains default-disabled behind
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
- Ghidra context:
  `tools/ghidra/otwin32/output/thirtyseventh_graphics_decompile.c`,
  `tools/ghidra/otwin32/output/function_neighborhood_10.txt`, and
  `tools/ghidra/otwin32/output/onehundredthirtyfirst_instruction_windows.txt`.

## Retained Candidate

The 2026-06-03 retained source is the prior readable member-body shape with
one important import-shape change: `SelectPalette` is now declared as a direct
`__declspec(dllimport)` Win32 import instead of a synthetic
`PTR_SelectPalette_0042a950_20260603` function-pointer global.

This closes the former hard drift at original offsets `0x1a-0x23`. VC4 now
emits:

```text
8b 2d <SelectPalette IAT> 50 53 ff d5
```

matching the original instruction shape and function length.

Symbol:
`?OtResumeTrailTravelView_20260603_RealCpp@TrailResumeState_0042a950_20260603@@QAEHPAXHH@Z`

## Build Notes

The shared candidate build is currently blocked outside this lane. Both a
default build to `a\rttv0` and a retained-source WIP-enabled build to
`a\rttv3` compiled the objects but failed during the final link with:

```text
LINK : fatal error LNK1141: failure during build of exports file
```

To keep this probe measurable without editing unrelated build inputs, I linked
a minimal artifact from the WIP object plus artifact-only stubs:

```powershell
& C:\msdev\bin\cl.exe /nologo /c /TP /Gd /Zl /O1 `
  /DOTWIN_ENABLE_RESUME_TRAIL_TRAVEL_VIEW_20260603_WIP=1 `
  /Foa\rttv2\resume_direct.obj `
  src\otwin\_recovery\trail\resume_trail_travel_view_20260603_wip.cpp

& C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /Foa\rttv2\stubs.obj a\rttv2\stubs.cpp

& C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF `
  /DEBUG /MAP:a\rttv2\probe.map /OUT:a\rttv2\probe.dll `
  a\rttv2\resume_direct.obj a\rttv2\stubs.obj user32.lib gdi32.lib
```

Artifact DLL/map:
`a\rttv2\probe.dll`, `a\rttv2\probe.map`.

## Diff Result

Raw byte diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002a950 -Size 0x169 `
  -CandidatePath a\rttv2\probe.dll `
  -CandidateMapPath a\rttv2\probe.map `
  -CandidateSymbol "?OtResumeTrailTravelView_20260603_RealCpp@TrailResumeState_0042a950_20260603@@QAEHPAXHH@Z" `
  -DumpHex
```

Result: `92/361` differing bytes.

Mask validation:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\match-functions.ps1 `
  -ManifestPath a\rttv2\probe_manifest.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath a\rttv2\probe.dll `
  -CandidateMapPath a\rttv2\probe.map `
  -SummaryOnly
```

Result:

```text
All function ranges matched: 1/1
  match: 1
```

## Legal Mask Ranges

All raw differences in `a\rttv2\probe.dll` are mask-eligible relocation,
absolute data, or direct-call displacement bytes:

```text
0x0d-0x10  GetDC IAT operand
0x16-0x19  g_gamePalette absolute data operand
0x1c-0x1f  SelectPalette IAT operand
0x27-0x2a  RealizePalette IAT operand
0x43-0x46  trail-scene caption global operand
0x80-0x83  direct call to render-scene dependency
0x92-0x95  direct call to reset-progress dependency
0x9f-0xa2  direct call to advance-progress dependency
0xa9-0xac  ReleaseDC IAT operand
0xc9-0xcc  direct call to sync-controls dependency
0xcf-0xd2  g_midiAudioEnabled absolute data operand
0xd7-0xda  g_midiPlaybackActive absolute data operand
0xdf-0xe2  g_waveAudioAvailable absolute data operand
0xe6-0xe9  direct call to close-MIDI dependency
0xee-0xf1  direct call to play-pace-theme dependency
0xf3-0xf6  g_journeyState absolute data operand
0xfe-0x101 direct call to close-WAVE dependency
0x104-0x107 direct call to play-MIDI dependency
0x115-0x118 g_journeyState absolute data operand
0x121-0x124 direct call to close-WAVE dependency
0x128-0x12b direct call to play-MIDI dependency
0x13a-0x13d g_midiAudioEnabled absolute data operand
0x143-0x146 g_midiPlaybackActive absolute data operand
0x14b-0x14e direct call to close-MIDI dependency
0x15c-0x15f direct call to pause-travel dependency
```

## Status

Readable mask-only-valid candidate found. No non-maskable instruction-shape
blockers remain in the direct-import probe.

Promoted in main as product-tree source:
`src/otwin/trail/resume_trail_travel_view_20260603.cpp`. The manifest row now
uses the product symbol and the decimal form of the mask ranges listed above.
