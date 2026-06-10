# Title Leaderboard Paint (`FUN_0041c760`) Notes

Target:

- Original: `Oregon32.exe` RVA `0x0001c760`, size `0x1bc` / 444 bytes.
- Manifest row: `FUN_0041c760_0001c760`.
- Current manifest symbol: `_OtTitleLeaderboardPaint_0001c760_Wip`.
- Source probe: `src/otwin/_recovery/app/title_leaderboard_paint_20260605_wip.cpp`.
- Gate: `OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_WIP`, default `0`.

## Semantics

The helper repaints the title leaderboard dialog when `GetUpdateRect` reports a
dirty region. It starts painting, selects and realizes the game palette, toggles
the title leaderboard child controls hidden or shown depending on
`DAT_00439e00`, blits either the full backdrop or list backdrop positioned
bitmap, fills the trailing rect at state offset `+0x232`, and ends painting.

IAT mapping used for the first pass:

- `0x0043d580`: `GetUpdateRect`
- `0x0043d578`: `BeginPaint`
- `0x0043d57c`: `EndPaint`
- `0x0043d3c4`: `SelectPalette`
- `0x0043d3dc`: `UnrealizeObject`
- `0x0043d3b4`: `RealizePalette`
- `0x0043d5e4`: `GetDlgItem`
- `0x0043d63c`: `ShowWindow`
- `0x0043d68c`: `FillRect`

## Measurements

Build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\titleleader_20260605_p4 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_WIP=1
```

Focused diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0001c760 -Size 0x000001bc `
  -CandidatePath a\titleleader_20260605_p4\otwin-match-candidates.dll `
  -CandidateMapPath a\titleleader_20260605_p4\otwin-match-candidates.map `
  -CandidateSymbol _OtTitleLeaderboardPaint_0001c760_20260605_Wip
```

Best retained result: `113 / 444` raw residual.

An explicit cached-function-pointer variant regressed to `370 / 444` and
shortened the candidate body, so it was discarded. The packed state layout is
retained because it keeps the final `FillRect` rect at the original `+0x232`
offset.

## Status

Not promotable. The first pass reproduces the high-level control flow and stack
frame, but the best retained candidate still gives VC4 these different register
roles:

- Original caches `GetDlgItem` in `EBP`, `ShowWindow` in `EDI`, and uses `EBX`
  as the row counter.
- The retained candidate caches `GetDlgItem` in `EBX`, `ShowWindow` in `EBP`,
  and uses `EDI` as the row counter.

Those opcode/register differences are real instruction-shape mismatches, not
relocation, IAT, direct-call, or data-address operands.
