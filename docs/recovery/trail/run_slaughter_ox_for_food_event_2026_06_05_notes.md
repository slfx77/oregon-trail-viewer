# OtRunSlaughterOxForFoodEvent WIP - 2026-06-05

## Target

- Function: `OtRunSlaughterOxForFoodEvent_00016680`
- Original: `Oregon32.exe` VA `0x00416680`, RVA `0x00016680`
- Size: `0x21e` bytes / 542 bytes
- Manifest candidate: `_OtRunSlaughterOxForFoodEvent_00016680_Wip`
- Focused semantic WIP symbol:
  `?OtRunSlaughterOxForFoodEvent_20260603_Wip@TrailEventRunner_00416680_20260603@@QAEXXZ`
- WIP TU:
  `src/otwin/_recovery/trail/run_slaughter_ox_for_food_event_20260603_wip.cpp`

## Scope

- Kept the WIP candidate default-disabled behind
  `OTWIN_ENABLE_RUN_SLAUGHTER_OX_FOR_FOOD_EVENT_20260603_WIP`.
- Changed only the isolated WIP TU and this note.
- Scratch/build artifacts used:
  `a\slaughter_ox_20260605_b0`, `a\slaughter_ox_20260605_b1`,
  `a\slaughter_ox_20260605_f0`, `a\slaughter_ox_20260605_p1` through
  `a\slaughter_ox_20260605_p4`, and
  `a\slaughter_ox_20260605_disabled`.
- No manifest, backlog, product source, exact scaffold, or generated exact
  source edits.

## Source Change

- Updated the isolated dependency declaration from:
  `extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);`
  to:
  `extern "C" short __cdecl OtRandomBelow_RealCpp(int upper_bound);`
- This matches the Ghidra/decompiled use and the original post-call schedule,
  which consumes `ax` as a 16-bit random result.
- This was a byte no-op versus the 2026-06-04 best focused candidate, but is a
  small semantic correction in the default-disabled WIP.

## Validation Commands

Repo build, before source probe:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\slaughter_ox_20260605_b0 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Repo build, final source:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\slaughter_ox_20260605_b1 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Final manifest summary for the inherited dirty tree:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -CandidatePath a\slaughter_ox_20260605_b1\otwin-match-candidates.dll `
  -CandidateMapPath a\slaughter_ox_20260605_b1\otwin-match-candidates.map `
  -CandidateLcmtPath a\slaughter_ox_20260605_b1\otwin-match-candidates-lcmt.dll `
  -CandidateLcmtMapPath a\slaughter_ox_20260605_b1\otwin-match-candidates-lcmt.map `
  -CandidateDllcrtPath a\slaughter_ox_20260605_b1\otwin-match-candidates-dllcrt.dll `
  -CandidateDllcrtMapPath a\slaughter_ox_20260605_b1\otwin-match-candidates-dllcrt.map `
  -SummaryOnly
```

Focused enabled final build/diff:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /DOTWIN_ENABLE_RUN_SLAUGHTER_OX_FOR_FOOD_EVENT_20260603_WIP=1 `
  /Foa\slaughter_ox_20260605_p4\run_slaughter_ox_for_food_event_20260603_wip.obj `
  src\otwin\_recovery\trail\run_slaughter_ox_for_food_event_20260603_wip.cpp

C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF `
  /DEBUG /FORCE:UNRESOLVED `
  /MAP:a\slaughter_ox_20260605_p4\probe.map `
  /PDB:a\slaughter_ox_20260605_p4\probe.pdb `
  /IMPLIB:a\slaughter_ox_20260605_p4\probe.lib `
  /OUT:a\slaughter_ox_20260605_p4\probe.dll `
  a\slaughter_ox_20260605_p4\run_slaughter_ox_for_food_event_20260603_wip.obj

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00016680 -Size 0x21e `
  -CandidatePath a\slaughter_ox_20260605_p4\probe.dll `
  -CandidateMapPath a\slaughter_ox_20260605_p4\probe.map `
  -CandidateSymbol "?OtRunSlaughterOxForFoodEvent_20260603_Wip@TrailEventRunner_00416680_20260603@@QAEXXZ" `
  -DumpHex
```

Default-disabled compile check:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /Foa\slaughter_ox_20260605_disabled\run_slaughter_ox_for_food_event_20260603_wip.obj `
  src\otwin\_recovery\trail\run_slaughter_ox_for_food_event_20260603_wip.cpp
```

## Results

- Final repo build: passed in `a\slaughter_ox_20260605_b1`.
- Final dirty-tree manifest summary: `721/856` matched, `135/856` failures.
  `OtRunSlaughterOxForFoodEvent_00016680` remains one of the deliberate WIP
  failures.
- Final focused candidate:
  `a\slaughter_ox_20260605_p4\probe.dll` /
  `a\slaughter_ox_20260605_p4\probe.map`.
- Focused candidate RVA: `0x00001000`.
- Final focused raw residual: `319/542`.
- Candidate body length remains `0x21a`; original size is `0x21e`.
- Default-disabled compile: passed in `a\slaughter_ox_20260605_disabled`.

## Probes

- `p1`: declared `food_journey` before `recovered_food_for_text` in the
  recovered-food block. Result: byte no-op at `319/542`.
- `p2`: split the food cap into explicit `current_food` and `capped_food`
  locals. Result: byte no-op at `319/542`.
- `p3`: rewrote the ox decrement block using Ghidra-literal aliases
  (`saved_journey`, `oxen_before`, global count pointer, and global flag
  reads). Result: worsened to `330/542` and was reverted.
- `p4`: changed the `OtRandomBelow_RealCpp` dependency return type to `short`.
  Result: byte no-op at `319/542`; kept as a semantic correction.

## Legal Mask Audit

- No mask ranges are proposed.
- The early diffs before the recovered-food block are mostly relocation,
  global, IAT, and direct-call displacement bytes in the focused
  `/FORCE:UNRESOLVED` DLL, but the symbol is not mask-close because hard
  instruction-shape drift starts at original offset `0x117`.
- Non-maskable residuals include register allocation (`ebx`/`edi`/`ebp` in the
  original versus `ecx`/`edx` and alias coalescing in the candidate), branch
  displacement drift from body length changes, and the final body-length
  mismatch (`0x21a` candidate bytes versus `0x21e` original bytes).

## Current Blockers

- The first remaining hard mismatch is still the recovered-food cap block:
  original uses `movsx ebx, ax`, reloads journey into `edi`, spills `ebx` at
  `[esp+0x10]`, reads current food into `dx`, widens into `ecx`, and compares
  `ecx` against `0x7d0`. The candidate keeps the text value in `ecx`, uses
  `edx` for journey/current-food work, and reloads journey for the store.
- The ox decrement block remains alias-coalesced. The original reloads journey
  into `ebp` and `ebx`, advances `ebp` to the ox-count field, uses `edx` as the
  flag pointer, and keeps `cx`/`ax` for the flag mask. Source attempts to force
  this schedule either compiled to the same bytes or worsened the frame/body.
- Since remaining differences are opcode/register/branch/body-layout issues,
  the candidate is not byte-identical and not legal-mask-valid.
