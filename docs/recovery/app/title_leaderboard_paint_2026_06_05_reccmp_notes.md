# Title Leaderboard Paint Reccmp WIP Notes

Target:
- Function: `FUN_0041c760_0001c760`.
- Original: `Oregon32.exe` VA `0x0041c760`, RVA `0x0001c760`, size `0x1bc` / 444 bytes.
- Current accepted manifest symbol remains `_OtTitleLeaderboardPaint_0001c760_Wip`.
- Isolated WIP source: `src/otwin/_recovery/app/title_leaderboard_paint_20260605_reccmp_wip.cpp`.
- Retained candidate symbol: `_OtTitleLeaderboardPaint_0001c760_20260605_ReccmpWip`.
- Gate: `OTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_WIP`, default `0`.

Context read:
- Prior WIP source: `src/otwin/_recovery/app/title_leaderboard_paint_20260605_wip.cpp`.
- Prior notes: `docs/recovery/app/title_leaderboard_paint_2026_06_05_notes.md`.
- Related title leaderboard population notes:
  `docs/recovery/app/populate_title_leaderboard_2026_06_05_notes.md` and
  `docs/recovery/app/populate_title_leaderboard_2026_06_05_reccmp_notes.md`.
- Ghidra context: `tools/ghidra/otwin32/output/sixteenth_graphics_decompile.c`
  and older graphics decompile snapshots show the caller dispatching
  `FUN_0041c760(param_1, GetWindowLongA(param_1, 8))`.
- Exact bytes: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`.

Semantics:
- If `GetUpdateRect(dialog, &update_rect, 0)` returns zero, returns without painting.
- Starts painting, selects/realizes `DAT_004390bc`, and branches on
  `DAT_00439e00`.
- Hidden/title-backdrop branch hides `0x3f2`, `0x3f3`, ten rows of
  `0x3fc/0x406/0x410`-style controls, then blits the full backdrop at state
  offset `0x00`.
- Visible/list-backdrop branch blits the list backdrop at state offset `0x28`,
  shows title controls, shows `state->leaderboard_rows` rows, then shows
  `0x406` and `0x410`.
- Both branches fill the rect at state offset `0x232` with `DAT_004390c0` and
  call `EndPaint`.

Retained build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\title_leaderboard_paint_20260605_reccmp_final `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_TITLE_LEADERBOARD_PAINT_20260605_RECCMP_WIP=1
```

Focused diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0001c760 -Size 0x000001bc `
  -CandidatePath a\title_leaderboard_paint_20260605_reccmp_final\otwin-match-candidates.dll `
  -CandidateMapPath a\title_leaderboard_paint_20260605_reccmp_final\otwin-match-candidates.map `
  -CandidateSymbol _OtTitleLeaderboardPaint_0001c760_20260605_ReccmpWip `
  -DumpHex
```

Result:
- Candidate RVA: `0x0003b060`.
- Raw diff: `113 / 444`.
- reccmp: not measured. A temporary artifact-local one-row manifest and
  annotations were generated under `a\title_leaderboard_paint_20260605_reccmp_final_report`,
  but `reccmp-reccmp` was not installed or on `PATH`.

Raw diff offsets from the retained candidate:

```text
0x15, 0x16, 0x17, 0x18, 0x29, 0x2a, 0x2b, 0x2c,
0x31, 0x32, 0x33, 0x34, 0x3d, 0x3e, 0x3f, 0x40,
0x43, 0x44, 0x45, 0x46, 0x4a, 0x4b, 0x4c, 0x4d,
0x55, 0x56, 0x57, 0x58, 0x5b, 0x5c, 0x5d, 0x5e,
0x6e, 0x6f, 0x70, 0x71, 0x72, 0x75, 0x78, 0x79,
0x7a, 0x7b, 0x7c, 0x7e, 0x82, 0x8a, 0x8d, 0x8f,
0x97, 0x9a, 0x9d, 0xa1, 0xa9, 0xac, 0xb0, 0xb8,
0xbb, 0xbd, 0xca, 0xcd, 0xd7, 0xda, 0xe9, 0xea,
0xeb, 0xec, 0x101, 0x102, 0x103, 0x104, 0x108,
0x109, 0x10a, 0x10b, 0x10c, 0x114, 0x117, 0x118,
0x119, 0x11a, 0x11b, 0x11d, 0x121, 0x129, 0x12c,
0x132, 0x13a, 0x142, 0x145, 0x148, 0x14c, 0x154,
0x157, 0x15b, 0x163, 0x166, 0x16c, 0x17c, 0x17f,
0x189, 0x18c, 0x18e, 0x18f, 0x190, 0x191, 0x1a4,
0x1a5, 0x1a6, 0x1a7, 0x1b0, 0x1b1, 0x1b2, 0x1b3
```

Probe summary:
- `_OtTitleLeaderboardPaint_0001c760_20260605_ReccmpWip`:
  `113 / 444`, best retained readable candidate.
- `_OtTitleLeaderboardPaint_0001c760_20260605_ReccmpSharedRowProbe`:
  `113 / 444`; rotating `row` to function scope changed register assignment to
  `GetDlgItem=EDI`, `ShowWindow=EBX`, `row=EBP`.
- `_OtTitleLeaderboardPaint_0001c760_20260605_ReccmpRowIdProbe`:
  `346 / 444`; using `row + 0x3f3` shifted the branch schedule.
- `_OtTitleLeaderboardPaint_0001c760_20260605_ReccmpGetPtrProbe`:
  `265 / 444`; explicit `GetDlgItem` gave `row=EBX` but changed schedule and
  left `GetDlgItem=EDI`, `ShowWindow=EBP`.
- `_OtTitleLeaderboardPaint_0001c760_20260605_ReccmpPtrOrderProbe`:
  `276 / 444`; explicit pointer order shifted the branch schedule and did not
  keep the original loop shape.
- `_OtTitleLeaderboardPaint_0001c760_20260605_ReccmpShowPtrProbe`:
  `256 / 444`; reached the desired loop register roles
  `GetDlgItem=EBP`, `ShowWindow=EDI`, `row=EBX`, but only by loading
  `ShowWindow` before the original branch-local argument schedule. That is a
  real instruction-order mismatch.

Non-maskable blockers:
- The retained candidate is not promotable. The best body has the same stack
  frame, branch layout, calls, and sizes as the original, but VC4 assigns the
  loop registers as `GetDlgItem=EBX`, `ShowWindow=EBP`, `row=EDI`.
- The original uses `GetDlgItem=EBP`, `ShowWindow=EDI`, `row=EBX` in both the
  hidden and visible branches.
- Hard offsets in the retained body include register/opcode ModRM bytes, not
  relocation operands:
  `0x6e`, `0x75`, `0x78`, `0x7e`, `0x82`, `0x8a`, `0x8d`, `0x8f`,
  `0x97`, `0x9a`, `0x9d`, `0xa1`, `0xa9`, `0xac`, `0xb0`, `0xb8`,
  `0xbb`, `0xbd`, `0xca`, `0xcd`, `0xd7`, `0xda`, `0x108`, `0x114`,
  `0x117`, `0x11d`, `0x121`, `0x129`, `0x12c`, `0x132`, `0x13a`,
  `0x142`, `0x145`, `0x148`, `0x14c`, `0x154`, `0x157`, `0x15b`,
  `0x163`, `0x166`, `0x16c`, `0x17c`, `0x17f`, `0x189`, `0x18c`.
- Example original sequence at offset `0x6d`:
  `8b 2d <GetDlgItem IAT>; ... ff d5; 8b 3d <ShowWindow IAT>; ff d7; 33 db`.
- Retained candidate sequence at offset `0x6d`:
  `8b 1d <GetDlgItem IAT>; ... ff d3; 8b 2d <ShowWindow IAT>; ff d5; 33 ff`.
- Those differences are register selection and call-register bytes. They are
  not legal relocation, IAT, global, direct-call, or jump-table masks.

Mask notes:
- Do not add masks while the register assignment remains open.
- If a future source shape closes the register bytes, the remaining differences
  are expected to be legal IAT/global/direct-call operands for `GetUpdateRect`,
  `BeginPaint`, `SelectPalette`, `UnrealizeObject`, `RealizePalette`,
  `GetDlgItem`, `ShowWindow`, `FillRect`, `EndPaint`, `DAT_004390bc`,
  `DAT_00439e00`, `DAT_004390c0`, and the two direct calls to
  `OtBlitWrappedPositionedBitmap_0040b7b0_Semantic`.
