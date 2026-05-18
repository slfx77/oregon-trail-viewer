# Commands

Run these from the repository root.

## Baseline Build

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

## Full Manifest Match

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateLcmtPath artifacts\otmatch\vc40\otwin-match-candidates-lcmt.dll `
  -CandidateLcmtMapPath artifacts\otmatch\vc40\otwin-match-candidates-lcmt.map `
  -CandidateDllcrtPath artifacts\otmatch\vc40\otwin-match-candidates-dllcrt.dll `
  -CandidateDllcrtMapPath artifacts\otmatch\vc40\otwin-match-candidates-dllcrt.map `
  -SummaryOnly
```

Expected baseline: all `856` manifest rows match.

## One-Symbol Diff

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x<rva> -Size <size> `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateSymbol _SymbolName `
  -DumpHex
```

`diff-symbol-bytes.ps1` does not apply manifest masks. Use it to identify raw byte drift, then decide whether remaining differences are real codegen issues or legitimate relocation bytes.

## One-Symbol Diff With Disassembly

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x<rva> -Size <size> `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateSymbol _SymbolName
```

This wraps the byte diff and adds `dumpbin /DISASM` context for the original PE range and candidate object symbol. Use it while shaping semantic C++; keep `match-functions.ps1` as the final authority.

## Metrics

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\report-progress-metrics.ps1
```

Refresh Ghidra denominators only when function discovery changes:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\ghidra\otwin32\run_function_metrics.ps1
```
