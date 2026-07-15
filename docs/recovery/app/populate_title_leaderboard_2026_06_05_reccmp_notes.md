# OtPopulateTitleLeaderboard_0001c210 Reccmp WIP Notes

Target:
- Oregon32.exe VA `0x0041c210`, RVA `0x0001c210`, size `0x200`.
- Current accepted manifest symbol remains `_OtPopulateTitleLeaderboard_0001c210_Wip`.
- User-provided baseline for this lane: `728/856`, `128` WIP mismatches after command-latch promotion.

Context read:
- Ghidra decompile: `tools/ghidra/otwin32/output/seventeenth_graphics_decompile.c`, function `OtPopulateTitleLeaderboard @ 0041c210`.
- Prior WIP source and notes: `src/otwin/_recovery/app/populate_title_leaderboard_20260605_wip.cpp`, `docs/recovery/app/populate_title_leaderboard_2026_06_05_notes.md`.
- Related helper row: `TrailGameScoreList_0042fc30::LoadScoreListTrailMicro6`, reached through the existing decorated class name `TrailGameScoreList_0042fc30`.

Owned WIP:
- `src/otwin/_recovery/app/populate_title_leaderboard_20260605_reccmp_wip.cpp`
- Default-disabled behind `OTWIN_ENABLE_POPULATE_TITLE_LEADERBOARD_20260605_RECCMP_WIP`.
- Candidate symbol: `_OtPopulateTitleLeaderboard_0001c210_20260605_ReccmpWip`.

Final build and diff:
- Artifact dir: `a\populate_leaderboard_20260605_final`
- Build:
  `powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\populate_leaderboard_20260605_final -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_POPULATE_TITLE_LEADERBOARD_20260605_RECCMP_WIP=1`
- Diff:
  `powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0001c210 -Size 0x200 -CandidatePath a\populate_leaderboard_20260605_final\otwin-match-candidates.dll -CandidateMapPath a\populate_leaderboard_20260605_final\otwin-match-candidates.map -CandidateSymbol _OtPopulateTitleLeaderboard_0001c210_20260605_ReccmpWip -DumpHex`
- Candidate RVA: `0x00039d60`.
- Raw result: `90 / 512` byte differences.
- reccmp report: `a\populate_leaderboard_20260605_reccmp`.
- reccmp similarity: `93.25%` (`0.9325153374233128`).

Probe summary:
- `cond_order`: changed only the second populated loop condition to `row < score_list->count`; still `90 / 512`.
- `volatile_bottom`: used a volatile count read at the second loop bottom; still `90 / 512`.
- `register_score_list`: marked the top-level `score_list` local `register`; still `90 / 512`.
- `break_bottom`: rewrote the second loop as `for(;;)` plus bottom `if/break`; still `90 / 512`.
- `next_row`: tried the Ghidra-literal `next_row` temporary; widened to `265 / 512`, not kept.
- `second_owner`: introduced a second-loop `owner` local for `dialog`; still `90 / 512`.
- `indirect_score_list`: used `(*(TrailGameScoreList_0042fc30**)&score_list)->count` at the second loop bottom; still `90 / 512`.
- `count_pointer`: used a separate `int*` count pointer for the second loop bottom compare; still `90 / 512`.

Recovered behavior:
- Treats parameter 2 as title dialog state with `TrailGameScoreList_0042fc30` at offset `0xf0`.
- Calls `LoadScoreListTrailMicro6()` first.
- Populates three title leaderboard control groups:
  - `0x3fc..0x405`: rank prefix plus primary score-list text.
  - `0x406..0x40f`: classification string loaded from resource `0x208`, `0x209`, or `0x20a` based on `_atol()` of secondary score text.
  - `0x410..0x419`: secondary score-list text.
- Clears unused rows with the empty string.

Non-maskable blocker:
- The only hard residual is the second populated loop's bottom count reload after `SetWindowTextA`.
- Original at VA `0x0041c369` / offset `0x159`: `8b 44 24 10` (`mov eax, dword ptr [esp+10h]`).
- Candidate at RVA `0x00039eb9` / offset `0x159`: `8b 4c 24 10` (`mov ecx, dword ptr [esp+10h]`).
- Original at VA `0x0041c36d` / offset `0x15d`: `39 28` (`cmp dword ptr [eax], ebp`).
- Candidate at RVA `0x00039ebd` / offset `0x15d`: `39 29` (`cmp dword ptr [ecx], ebp`).
- Hard bytes: offset `0x15a` / decimal `346` and offset `0x15e` / decimal `350`.
- These are register-selection ModRM bytes in real instructions, not relocation, IAT, direct-call displacement, or data-address bytes. They cannot be legally masked.

Mask notes:
- No mask list should be applied while the `eax`/`ecx` reload mismatch remains.
- All other raw differences in the final artifact are consistent with legal relocation classes: direct calls (`LoadScoreListTrailMicro6`, `strncat`, `_atol`), imported call operands (`wsprintfA`, `GetDlgItem`, `SetWindowTextA`, `LoadStringA`), and relocated data/string operands (`g_resourceModule`, rank format, empty string).

## 2026-06-10 probe battery, verified 2026-07-14

The follow-up source is
`src/otwin/_recovery/app/populate_title_leaderboard_20260610_probes_wip.cpp`.
It is default-disabled, contains only VC4-compatible C++, and adds 12 isolated
node-order/register-pressure variants. An enabled VC4 build completed for every
variant. Raw 512-byte results were:

- `ProbeV0`, `ProbeV1`, `ProbeV4`, `ProbeV6`, `ProbeW1`, `ProbeW2`,
  `ProbeW4`, and `ProbeW5`: `90/512` differences, including the same two hard
  bytes at `0x15a` and `0x15e`.
- `ProbeV2` and `ProbeW3`: `99/512`.
- `ProbeV3`: `101/512`.
- `ProbeV5`: `102/512`.

No variant is promotable. Keep the manifest row on
`_OtPopulateTitleLeaderboard_0001c210_Wip`; the June 10 file records exhausted
allocator-shaping directions without introducing ASM.
