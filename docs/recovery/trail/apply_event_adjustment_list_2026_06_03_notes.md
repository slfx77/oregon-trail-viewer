# OtApplyEventAdjustmentList_0001a430 WIP status, 2026-06-03

## Scope

- Original: `Oregon32.exe` RVA `0x0001a430`, size `0x227`.
- Manifest row remains unchanged: `_OtApplyEventAdjustmentList_0001a430_Wip`.
- Isolated source file:
  `src/otwin/_recovery/trail/apply_event_adjustment_list_20260603_wip.cpp`.
- Guard:
  `/DOTWIN_ENABLE_APPLY_EVENT_ADJUSTMENT_LIST_20260603_WIP=1`.

## Baseline

Current dirty-tree default build completed with the existing unrelated WIP
files. Full manifest summary with `-AllowMismatches` reported the expected
`683/856` matches and `173` deliberate WIP mismatches. The target row is one of
those WIP mismatches.

The existing manifest-selected `_OtApplyEventAdjustmentList_0001a430_Wip` in
`trail_daily_state_semantics_wip.cpp` measured `516/551` raw residual because
it calls clamp/shortage helper functions and the comparison window runs into
following helper code.

## Best candidate in this pass

- Candidate symbol:
  `?OtApplyEventAdjustmentList_0041a430_20260603_Wip@EventAdjustmentListApplier_0041a430@@QAEXXZ`
- Candidate RVA in the define-enabled build: `0x00052d10`.
- Raw residual: `371/551`.
- Mask-closed: no.

The source-shaped thiscall candidate matches the original instruction stream
through the clamp phase except for the expected `g_journeyState_0041a430`
absolute operands. The first defensible prefix mask ranges are:

- Hex: `0x08-0x0b 0x23-0x26 0x3e-0x41 0x59-0x5c 0x74-0x77 0x8f-0x92 0xa9-0xac`
- Decimal: `8-11 35-38 62-65 89-92 116-119 143-146 169-172`

These masks are not sufficient for promotion. Non-maskable structural drift
starts at offset `0x00c7` when applying the oxen/shortage-flag block.

## Blocker

The original keeps the adjustment list in `ecx`, loads the oxen adjustment into
`di`, then uses distinct `eax` and `ebx` journey reloads to set up the count and
flag pointers:

- original: `mov di,[ecx]`, `mov eax,[g_journeyState]`,
  `mov ebx,[g_journeyState]`, `add di,[eax+0x96]`, `add eax,0x96`,
  `lea esi,[ebx+0x5a]`, then tests `bp = flags & 1`.

The best C++ candidate instead keeps the count in `bx`, uses one journey reload
in `edx`, and derives both pointers from it:

- candidate: `mov bx,[ecx]`, `mov edx,[g_journeyState]`,
  `lea edi,[edx+0x96]`, `lea esi,[edx+0x5a]`, `mov bp,[esi]`,
  `add bx,[edi]`, then tests `ax = flags & 1`.

The same register-role and schedule drift continues through the wheel, axle,
and tongue shortage-flag blocks, so the remaining residual includes opcode,
register, branch-distance, and layout differences that are not legal masks.

## Verification commands used

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40 -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map -CandidateLcmtPath artifacts\otmatch\vc40\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath artifacts\otmatch\vc40\otwin-match-candidates-lcmt.map -CandidateDllcrtPath artifacts\otmatch\vc40\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath artifacts\otmatch\vc40\otwin-match-candidates-dllcrt.map -SummaryOnly -AllowMismatches
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0001a430 -Size 0x227 -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map -CandidateSymbol _OtApplyEventAdjustmentList_0001a430_Wip -DumpHex
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_APPLY_EVENT_ADJUSTMENT_LIST_20260603_WIP=1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0001a430 -Size 0x227 -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map -CandidateSymbol "?OtApplyEventAdjustmentList_0041a430_20260603_Wip@EventAdjustmentListApplier_0041a430@@QAEXXZ" -DumpHex
```
