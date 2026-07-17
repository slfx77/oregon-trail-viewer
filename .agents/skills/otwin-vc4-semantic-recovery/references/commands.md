# Commands

Run these from the repository root.

## Baseline Build

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -Rebuild
```

`-Rebuild` bypasses object and link reuse for this invocation, recompiles the
complete candidate graph, and refreshes cache/state entries; it does not delete
the shared cache. Use this for baseline and final gates. `-OutputDirectory`
must be beneath a Git-ignored repository `a/` or `artifacts/` root and may not
traverse an existing reparse point.

Subsequent lane builds are content-addressed. Force the edited TU while still
allowing every other source/header/flag/toolchain change to invalidate normally:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ChangedSource src\otwin\<subsystem>\<candidate>.cpp
```

`-ChangedSource` must name a TU in the candidate graph. It forces that TU even
when its content key is unchanged, while every other TU still invalidates from
its source/include closure, effective flags/environment, and toolchain content.
Linking is skipped only when the ordered link inputs and every recorded output
hash still agree.

Use `-CleanObjectCache` only for an intentional reset: it removes a
marker-owned repository cache and implies a rebuild. `-DisableIncrementalCache`
bypasses both object/link reuse and publication without deleting the cache. Run
the asset-free cache/variant contract with
`tools\otmatch\test-build-cache-contract.ps1`.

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

## Ranked WIP Portfolio

After the full matcher, use the exact same candidate/map and verifier results:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\scan-wip-residuals.ps1 `
  -CandidatePath artifacts\otmatch\sessions\55pct\checkpoints\baseline\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\sessions\55pct\checkpoints\baseline\vc40\otwin-match-candidates.map `
  -VerifierResultsPath artifacts\otmatch\sessions\55pct\checkpoints\baseline\vc40\function-match-results.csv `
  -OutputDirectory artifacts\otmatch\sessions\55pct\checkpoints\baseline\vc40 `
  -Top 40
```

The queue includes every `expected_status=wip` row, joins Ghidra instruction
yield to current schema-3 verifier provenance and the checkpoint's schema-1
metrics summary, excludes frozen rows from selection, and requires a default
portfolio worth 150% of the next five-point instruction deficit.
Product-unreachable, verifier-blocked, non-policy, and zero-yield rows also
cannot contribute. It fails with a retained diagnostic dashboard if the viable
queue is too small. The frozen ledger is required unless explicitly disabled
for a diagnostic. Frozen entries record a freeze date and bind evidence/source
paths/hashes, the original hash, the schema-3 mask-aware per-function candidate
hash (`baseline_candidate_function_sha256`), `strict-linked`
hard-difference/compared-byte counts, and at least eight meaningful variants.
Evidence/source, original, function-hash, or residual drift--or a
promotion-ready row--fails closed. `baseline_candidate_sha256` is retained only
as historical whole-file provenance and may change as other functions are
promoted. Weakening the five-point/1.5x floor requires an
explicit diagnostic-only override. Dashboard output must stay beneath a
Git-ignored, non-reparse `a/` or `artifacts/` path. Run
`tools\otmatch\test-wip-queue-contract.ps1` after scanner changes.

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
  -MaskAuditResultsPath artifacts\otmatch\vc40\mask-audit.csv `
  -RequireProductReachability `
  -SummaryJsonPath artifacts\otmatch\vc40\progress-metrics-summary.json
```

Add `-RequireInstructionPercent <checkpoint>` for a promotion/final milestone
gate. The atomically replaced schema-1 summary binds the manifest, verifier,
mask audit, Product source list, Ghidra metrics, and reporter contents. It also
records the ordinal accepted-identity set and strict instruction/body-byte
totals against a hash-bound denominator. Its destination must be a Git-ignored,
non-reparse `a/` or `artifacts/` path. After destination safety/alias checks,
the reporter removes any old summary before report validation, parses immutable
byte snapshots, and rehashes every consumed input before publishing. A later
failure therefore leaves no old success at that path.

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

## Session Gate Orchestrator

The orchestrator is plan-only unless `-Execute` is present. Run it only from a
clean committed tooling checkpoint:

```powershell
# Full clean baseline and cache population.
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\invoke-recovery-wave.ps1 `
  -Phase baseline -SessionId 55pct -Execute

# Internal reviewed wave; use a distinct durable checkpoint id.
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\invoke-recovery-wave.ps1 `
  -Phase promotion-wave -SessionId 55pct -CheckpointId wave-1000 -Execute

# Final gate cannot pass below the requested five-point milestone.
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\invoke-recovery-wave.ps1 `
  -Phase final -SessionId 55pct -CheckpointId final `
  -MinimumInstructionPercent 55 -Execute
```

Use the one-symbol diff for each variant before a wave. Baseline/final rebuild
the complete graph with `-Rebuild`; promotion waves may reuse cached objects.
An executed baseline refuses a dirty worktree. Promotion/final executions
require a passed baseline whose commit is an ancestor of current `HEAD`, the
same hash-bound gate semantics, and no accepted-coverage regression relative
to the baseline or latest passed ancestral checkpoint. An exclusive per-session
lock serializes ledger/checkpoint activity. A would-be successful execution
recomputes and compares its ending Git content state and gate/input snapshot
with the start.
The schema-3 ledger hashes gate scripts, the runner, originals and metrics,
manifest/Product list, VC4 `BIN`/`INCLUDE`/`LIB` plus available ATL/MFC trees,
and the ignored Product-resource tree. Output must remain below a Git-ignored,
non-reparse `a/` or `artifacts/` root. These hashes are evidence, not assets to
commit. Validate orchestration with
`tools\otmatch\test-recovery-wave-contract.ps1`.
