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

Expected active baseline: `721` pass and `135` allowed WIP, with zero
regressions, verifier errors, or promotion-ready rows. The command exits zero
because every mismatch is explicitly declared `expected_status=wip`; it exits
nonzero if a row expected to match regresses. All passing rows are either
`implementation_kind=cpp` or `implementation_kind=toolchain-lib`; no ASM row
receives progress credit. This baseline is 25,859/64,236 instructions, or
40.26% provisional policy-compliant masked instruction coverage.

The result CSV uses schema version 2 and binds every row to SHA-256 hashes of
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
  -File tools\otmatch\build-vc4-products.ps1 `
  -Target Oregon32Exe -VcToolsRoot C:\MSDEV `
  -CandidateObjectDirectory artifacts\otmatch\vc40

# The strict command currently fails on 75 unresolved pure-C++ dependencies
# and deliberately leaves no EXE. Emit a separately named, non-runnable image
# only when a static whole-PE diagnostic is needed.
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-vc4-products.ps1 `
  -Target Oregon32Exe -VcToolsRoot C:\MSDEV `
  -CandidateObjectDirectory artifacts\otmatch\vc40 `
  -AllowUnresolvedDiagnostic

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\compare-pe-images.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath artifacts\otmatch\vc4-products\Oregon32-EXE-unresolved-diagnostic.exe `
  -ResultsJsonPath artifacts\otmatch\vc4-products\oregon32-exe-pe.json `
  -ResultsCsvPath artifacts\otmatch\vc4-products\oregon32-exe-pe.csv
```

The DLL product-WIP links and currently agrees with the original at
23,599,012/23,601,152 whole-file positions (99.990933%); it is not yet proof
that recovered DLL source is complete. The strict no-ASM EXE graph is not yet
a complete executable: it fails with 75 unresolved pure-C++ dependencies. The
opt-in diagnostic uses a synthetic `WinMain` plus `/FORCE:UNRESOLVED`, is only
about 21.32% positionally equal to the original, and must never be run or
distributed as a game. Add `-RequireExact` to the comparator only for the final
exact-image gate.
