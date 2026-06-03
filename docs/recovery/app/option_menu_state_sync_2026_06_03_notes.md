# FUN_00405320 / Option Menu State Sync WIP Notes

Target:

- Original: `Oregon32.exe`, RVA `0x00005320`, size `0x000000ec`.
- Exact scaffold symbol: `_FUN_00405320_00005320_Exact_RealCpp`.
- Current manifest symbol: `_OtOptionMenuStateSync_00005320_Wip`.
- Candidate symbol: `?OtOptionMenuStateSyncAlt1_00005320@ApplicationOptionMenuStateSync_00005320@@QAEXXZ`.

Result:

- The isolated candidate byte-closes under legal relocation/import/data masks.
- The manifest row was not promoted because this task only allowed edits to the WIP source and this notes file.

Recovered behavior:

- Builds two `LOGFONTA` records on the stack.
- Copies the face name through `OtCoverageFn_00430c50` with count `0x1f`.
- Creates and stores two fonts at the target's original globals corresponding to `DAT_004390d4` and `DAT_004390d8`.
- Gets the main-window DC, selects the first font, reads `TEXTMETRICA`, and warns with `MessageBoxA` if `tmHeight != 20`.
- Releases the main-window DC before returning.

Verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\oms3 -DefaultOptimization /Od -SemanticOptimization /O1
```

Result: succeeded. VC4 emitted existing unrelated warnings in other WIP files.

```powershell
rg -n "OptionMenuStateSync|OtCoverageFn_00430c50" a/oms3/otwin-match-candidates.map
```

Relevant map entries:

```text
154:  0001:00001660 _OtCoverageFn_00430c50
1411: 0001:000387c0 ?OtOptionMenuStateSyncAlt1_00005320@ApplicationOptionMenuStateSync_00005320@@QAEXXZ
1996: 0001:0004c45e _OtOptionMenuStateSync_00005320_Wip
```

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00005320 -Size 0x000000ec -CandidatePath a\oms3\otwin-match-candidates.dll -CandidateMapPath a\oms3\otwin-match-candidates.map -CandidateSymbol "?OtOptionMenuStateSyncAlt1_00005320@ApplicationOptionMenuStateSync_00005320@@QAEXXZ" -DumpHex
```

Result: `Differences: 52 / 236`.

Legal mask ranges:

```text
87-90
93-96
106-109
114-117
147-150
152-155
166-169
171-174
187-190
201-204
206-209
213-216
224-227
```

Mask rationale:

- `87-90`: face-name data absolute address.
- `93-96`: direct `rel32` call to bounded-copy helper.
- `106-109`: `CreateFontIndirectA` import/global operand.
- `114-117`: store to original font global.
- `147-150`: `GetDC` import/global operand.
- `152-155`: store to second original font global.
- `166-169`: `SelectObject` import/global operand.
- `171-174`: load from original font global.
- `187-190`: `GetTextMetricsA` import/global operand.
- `201-204`: warning caption data absolute address.
- `206-209`: warning text data absolute address.
- `213-216`: `MessageBoxA` import/global operand.
- `224-227`: `ReleaseDC` import/global operand.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00005320 -Size 0x000000ec -CandidatePath a\oms3\otwin-match-candidates.dll -CandidateMapPath a\oms3\otwin-match-candidates.map -CandidateSymbol "?OtOptionMenuStateSyncAlt1_00005320@ApplicationOptionMenuStateSync_00005320@@QAEXXZ"
```

Result: `Differences: 52 / 236`; the object disassembly is instruction-identical apart from relocation/import/data address bytes.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath a\oms3\otwin-match-candidates.dll -CandidateMapPath a\oms3\otwin-match-candidates.map -CandidateLcmtPath a\oms3\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath a\oms3\otwin-match-candidates-lcmt.map -CandidateDllcrtPath a\oms3\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath a\oms3\otwin-match-candidates-dllcrt.map -SummaryOnly -AllowMismatches
```

Result: `Matched 445 / 856; mismatched 411 / 856`. This full-manifest run was not used as the target closure criterion because the manifest still points this row at `_OtOptionMenuStateSync_00005320_Wip`, and the current dirty workspace/link layout contains unrelated WIP perturbations.

Promotion notes:

- Promote by changing only the manifest row to the candidate symbol and the legal mask ranges above.
- The source candidate is preserved in `src/otwin/_recovery/app/option_menu_state_sync_20260603_wip.cpp` behind `OTWIN_ENABLE_OPTION_MENU_STATE_SYNC_20260603_WIP`.
