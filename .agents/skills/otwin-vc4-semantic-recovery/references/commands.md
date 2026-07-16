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
  -ResultsCsvPath artifacts\otmatch\vc40\function-match-results.csv `
  -SummaryOnly
```

Expected active baseline: `726` pass, `130` allowed WIP, and one uncredited
promotion-ready WIP, with zero regressions or verifier errors. The command exits zero
because every mismatch is explicitly declared `expected_status=wip`; it exits
nonzero if a row expected to match regresses. All passing rows are either
`implementation_kind=cpp` or `implementation_kind=toolchain-lib`; no ASM row
receives progress credit. This baseline is 32,383/64,499 instructions, or
50.21% provisional policy-compliant masked instruction coverage.

The result CSV uses schema version 3 and binds every row to SHA-256 hashes of
the manifest, original PE, selected candidate PE, and candidate map. Re-run the
matcher after any build or manifest change. The metrics reporter checks those
hashes against the files currently on disk and rejects stale results.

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

## Mask Provenance

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\audit-function-masks.ps1 `
  -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -ResultsCsvPath artifacts\otmatch\vc40\mask-audit.csv
```

Review all partial or unexplained ranges. Use `-RequireValidated` only when the
known partial-mask debt has been drained; full-function masks always fail.

## Metrics

Run the mask audit above before reporting metrics. The reporter requires both
machine-readable inputs and verifies that their row metadata exactly matches
the current manifest.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\report-progress-metrics.ps1 `
  -VerifierResultsPath artifacts\otmatch\vc40\function-match-results.csv `
  -MaskAuditResultsPath artifacts\otmatch\vc40\mask-audit.csv
```

Refresh Ghidra denominators only when function discovery changes:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\ghidra\otwin32\run_function_metrics.ps1
```

## Product-WIP and Whole-PE Checks

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otresdump\dump-otwin32.ps1 -PreserveResourceOrder

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-vc4-products.ps1 `
  -Target Oregon32Dll -VcToolsRoot C:\MSDEV

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\compare-pe-images.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -CandidatePath artifacts\otmatch\vc4-products\OREGON32-DLL-product-wip.dll `
  -ResultsJsonPath artifacts\otmatch\vc4-products\oregon32-dll-pe.json `
  -ResultsCsvPath artifacts\otmatch\vc4-products\oregon32-dll-pe.csv

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\audit-vc4-product-sources.ps1 -SummaryOnly

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-vc4-products.ps1 `
  -Target Oregon32Exe -ExeGraph Product -VcToolsRoot C:\MSDEV

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\compare-pe-images.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath artifacts\otmatch\vc4-products\Oregon32-EXE-product-wip.exe `
  -ResultsJsonPath artifacts\otmatch\vc4-products\Oregon32-EXE-product-wip.compare.json `
  -ResultsCsvPath artifacts\otmatch\vc4-products\Oregon32-EXE-product-wip.compare.csv
```

The DLL product-WIP links and currently agrees with the original at
23,599,012/23,601,152 whole-file positions (99.990933%); it is not yet proof
that recovered DLL source is complete. The canonical no-ASM EXE graph links
strictly under VC4 with 225 Product objects plus one synthetic CRT anchor,
zero recovery objects, zero unresolved references, and no `/FORCE`. Its
synthetic `WinMain` immediately returns zero, so the result is a non-runnable
linkability artifact rather than a game reconstruction. The 3,928,064-byte
candidate matches 867,719/3,994,624 whole-file positions (21.722170%) and
6,495/220,672 `.text` bytes (2.943282%); these layout-sensitive diagnostics
do not establish byte identity. Add `-RequireExact` to the comparator only for
the final exact-image gate.
