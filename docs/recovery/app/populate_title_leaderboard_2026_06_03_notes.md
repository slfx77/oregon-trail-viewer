# OtPopulateTitleLeaderboard_0001c210 WIP Notes

Target:
- Oregon32.exe VA `0x0041c210`, RVA `0x0001c210`, size `0x200`.
- Manifest row still points at `_OtPopulateTitleLeaderboard_0001c210_Wip`.

Owned WIP:
- `src/otwin/_recovery/app/populate_title_leaderboard_20260603_wip.cpp`
- Default-disabled behind `OTWIN_ENABLE_POPULATE_TITLE_LEADERBOARD_20260603_WIP`.
- Candidate symbol: `_OtPopulateTitleLeaderboard_0001c210_20260603_Wip`.

Build and diff:
- Artifact dir: `a\ptlb1`
- Build:
  `powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\ptlb1 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_POPULATE_TITLE_LEADERBOARD_20260603_WIP=1`
- Diff:
  `powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0001c210 -Size 0x200 -CandidatePath a\ptlb1\otwin-match-candidates.dll -CandidateMapPath a\ptlb1\otwin-match-candidates.map -CandidateSymbol _OtPopulateTitleLeaderboard_0001c210_20260603_Wip -DumpHex`
- Candidate RVA: `0x000397c0`
- Raw result: `147 / 512` byte differences.

Raw diff offsets from best pass:

```text
0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x22, 0x26, 0x31,
0x42, 0x4a, 0x55, 0x56, 0x57, 0x58, 0x5c, 0x5d,
0x5e, 0x5f, 0x63, 0x69, 0x6c, 0x6f, 0x70, 0x71,
0x76, 0x7b, 0x7e, 0x81, 0x82, 0x83, 0x84, 0x88,
0x89, 0x8a, 0x8b, 0xad, 0xae, 0xaf, 0xb5, 0xb6,
0xb7, 0xb8, 0xbc, 0xbd, 0xbe, 0xbf, 0xc6, 0xcc,
0xd4, 0xdb, 0xeb, 0xef, 0xf0, 0xf1, 0x10b, 0x10d,
0x10e, 0x10f, 0x130, 0x131, 0x132, 0x133, 0x134,
0x135, 0x136, 0x137, 0x138, 0x13b, 0x13c, 0x13d,
0x13e, 0x144, 0x14e, 0x14f, 0x150, 0x151, 0x155,
0x156, 0x157, 0x158, 0x15a, 0x15e, 0x178, 0x179,
0x17a, 0x180, 0x181, 0x182, 0x183, 0x187, 0x188,
0x189, 0x18a, 0x190, 0x191, 0x192, 0x193, 0x194,
0x195, 0x196, 0x197, 0x198, 0x199, 0x19a, 0x19b,
0x19c, 0x19d, 0x19f, 0x1a0, 0x1a1, 0x1a2, 0x1a3,
0x1a4, 0x1a5, 0x1a6, 0x1af, 0x1b0, 0x1b1, 0x1b2,
0x1b3, 0x1b6, 0x1b7, 0x1b8, 0x1b9, 0x1bd, 0x1be,
0x1bf, 0x1c0, 0x1dc, 0x1dd, 0x1de, 0x1e4, 0x1e5,
0x1e6, 0x1e7, 0x1eb, 0x1ec, 0x1ed, 0x1ee
```

Recovered behavior:
- Treats the second parameter as a title dialog state whose `TrailGameScoreList_0042fc30` begins at offset `0xf0`.
- Calls `TrailGameScoreList_0042fc30::LoadScoreListTrailMicro6()` first.
- Populates up to ten rows across three control-id ranges:
  - `0x3fc..0x405`: primary score-list text at entry offset `+0`.
  - `0x406..0x40f`: classification resource string chosen from the secondary text parsed with `_atol`.
  - `0x410..0x419`: secondary score-list text at entry offset `+0x14`.
- Clears unused rows with the empty string literal.
- `0x00439e10` is the rank format string `"%2d. "`. The original writes it into a 12-byte prefix portion of the 100-byte local scratch; the displayed first-column text starts at scratch `+12`.
- `0x004395ac` is the empty string.

Non-maskable blockers:
- Prologue/register schedule differs at `0x10-0x1c`: original stores the `score_list` local before pushing `edi/ebp`, calls the loader, then zeros `ebp`; candidate pushes `edi`, zeros `ebx`, stores the local at a different stack offset, then calls. This is opcode/register/stack-offset drift.
- First populated loop uses `ebp` for the entry pointer and `ebx` for the row/control accumulator. Original uses `ebx` for the entry pointer and `ebp` for the row/control accumulator. Representative non-maskable offsets: `0x22`, `0x26`, `0x31`, `0x42`, `0x4a`, `0x69`, `0x7b`, `0x7e`.
- Second populated loop has the same `ebx`/`ebp` inversion and a different post-`LoadStringA` schedule: candidate increments the row before adding `0x1f` to the entry pointer, while original adds to the pointer, pushes the module, then increments the row. Representative non-maskable offsets: `0xc6`, `0xcc`, `0xd4`, `0xdb`, `0x130-0x138`, `0x144`, `0x15a`, `0x15e`.
- Third populated loop sets up the secondary pointer before the count check and uses a slightly different branch body order (`inc ebx` before `push esi`, then pointer increment). Original zeros `ebx`, checks count, loads `state + 0x108` into `edi`, then loops. Representative non-maskable offsets: `0x190-0x1a6`, `0x1af-0x1b3`.

Mask notes:
- Not promotable, so no mask list should be applied.
- If the register/schedule drift were closed, the remaining legal mask candidates would be limited to direct-call displacements and relocated operands for `LoadScoreListTrailMicro6`, `strncat`, `_atol`, `g_resourceModule`, `wsprintfA`, `GetDlgItem`, `SetWindowTextA`, `LoadStringA`, and the two string literals. Current residual includes opcode/register/stack-offset mismatches and cannot be made valid by masking.
