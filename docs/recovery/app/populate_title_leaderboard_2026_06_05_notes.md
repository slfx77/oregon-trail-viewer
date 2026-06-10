# OtPopulateTitleLeaderboard_0001c210 2026-06-05 WIP Notes

Target:
- Oregon32.exe VA `0x0041c210`, RVA `0x0001c210`, size `0x200`.
- Current manifest row still points at `_OtPopulateTitleLeaderboard_0001c210_Wip`.
- Active dashboard baseline in `artifacts/otmatch/vc40/wip-residuals-current-20260605-c880/wip-residual-dashboard.csv`: `_OtPopulateTitleLeaderboard_0001c210_Wip`, candidate RVA `0x51670`, raw `504 / 512`.

Owned WIP:
- `src/otwin/_recovery/app/populate_title_leaderboard_20260605_wip.cpp`
- Default-disabled behind `OTWIN_ENABLE_POPULATE_TITLE_LEADERBOARD_20260605_WIP`.
- Candidate symbol: `_OtPopulateTitleLeaderboard_0001c210_20260605_Wip`.

Build and diff:
- Best artifact dir: `a\populate_title_leaderboard_20260605_probe3`
- Build:
  `powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\populate_title_leaderboard_20260605_probe3 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_POPULATE_TITLE_LEADERBOARD_20260605_WIP=1`
- Diff:
  `powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0001c210 -Size 0x200 -CandidatePath a\populate_title_leaderboard_20260605_probe3\otwin-match-candidates.dll -CandidateMapPath a\populate_title_leaderboard_20260605_probe3\otwin-match-candidates.map -CandidateSymbol _OtPopulateTitleLeaderboard_0001c210_20260605_Wip -DumpHex`
- Candidate RVA: `0x00039d60`.
- Raw result: `90 / 512` byte differences.
- This improves the prior 2026-06-03 semantic WIP (`149 / 512` on a fresh 2026-06-05 probe, previously documented as `147 / 512`) and the active scaffold row (`504 / 512`).

Raw diff offsets from best pass:

```text
0x17, 0x18, 0x19, 0x55, 0x56, 0x57, 0x58, 0x5c,
0x5d, 0x5e, 0x5f, 0x6f, 0x70, 0x71, 0x81, 0x82,
0x83, 0x84, 0x88, 0x89, 0x8a, 0x8b, 0xac, 0xad,
0xae, 0xaf, 0xb5, 0xb6, 0xb7, 0xb8, 0xbc, 0xbd,
0xbe, 0xbf, 0xef, 0xf0, 0xf1, 0x10d, 0x10e, 0x10f,
0x130, 0x131, 0x132, 0x133, 0x13b, 0x13c, 0x13d,
0x13e, 0x14e, 0x14f, 0x150, 0x151, 0x155, 0x156,
0x157, 0x158, 0x15a, 0x15e, 0x177, 0x178, 0x179,
0x17a, 0x180, 0x181, 0x182, 0x183, 0x187, 0x188,
0x189, 0x18a, 0x1b6, 0x1b7, 0x1b8, 0x1b9, 0x1bd,
0x1be, 0x1bf, 0x1c0, 0x1db, 0x1dc, 0x1dd, 0x1de,
0x1e4, 0x1e5, 0x1e6, 0x1e7, 0x1eb, 0x1ec, 0x1ed,
0x1ee
```

Recovered behavior notes:
- Treats parameter 2 as a title dialog state with `TrailGameScoreList_0042fc30` at offset `0xf0`.
- Calls `TrailGameScoreList_0042fc30::LoadScoreListTrailMicro6()` before populating controls.
- Populates three groups of ten controls:
  - `0x3fc..0x405`: rank prefix plus primary score-list text.
  - `0x406..0x40f`: classification string loaded from resource `0x208`, `0x209`, or `0x20a` based on parsed secondary text.
  - `0x410..0x419`: secondary score-list text.
- Clears unused controls with the empty string.
- The first-column append/display source-shape now uses the scratch base (`scratch.rank_prefix`), matching the original `lea [esp+20h]` schedule after the `wsprintfA` argument cleanup. The earlier 2026-06-03 note treated `scratch + 12` as the displayed buffer; probe 3 shows that was wrong for byte shape.

Non-maskable blocker:
- Not promotable. The second populated loop still reloads the score-list local through `ecx` at the loop-bottom compare, while the original reloads through `eax`:
  - Original at offsets `0x159..0x15e`: `8b 44 24 10; 39 28`
  - Candidate at offsets `0x159..0x15e`: `8b 4c 24 10; 39 29`
- Raw hard bytes: `0x15a`, `0x15e`.
- A probe using `*(int*)score_list > row` for that loop did not change codegen (`a\populate_title_leaderboard_20260605_probe4`, still `90 / 512`).

Mask notes:
- No mask list should be applied while the hard `eax`/`ecx` reload mismatch remains.
- If that register reload closes, the remaining diff offsets are consistent with legal direct-call displacements, IAT operands, and relocated data/string operands for `LoadScoreListTrailMicro6`, `wsprintfA`, `strncat`, `_atol`, `LoadStringA`, `GetDlgItem`, `SetWindowTextA`, `g_resourceModule`, the rank format, and the empty string.
