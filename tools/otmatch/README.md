# OTWIN Function Matcher

`match-functions.ps1` compares function byte ranges from an original PE file
against a rebuilt candidate PE file. It is intentionally manifest-driven so the
matching contract is explicit and can grow one function at a time.

## Manifest Format

CSV columns:

- `name`: working function name shown in reports.
- `program`: original image (`Oregon32.exe` or `OREGON32.DLL`).
- `original_va` or `original_rva`: original function start.
- `size`: byte count to compare.
- `candidate_va`, `candidate_rva`, or `candidate_symbol`: rebuilt function start.
- `candidate_dll`: comparison fixture (`libc`, `lcmt`, or `dllcrt`).
- `candidate_object`: optional case-insensitive `Lib:Object` qualifier for an
  ambiguous map symbol. Ambiguous unqualified symbols are verifier errors.
- `expected_status`: `match` for accepted rows or `wip` for an intentional
  semantic-recovery mismatch.
- `implementation_kind`: `cpp`, `asm`, or `toolchain-lib`. Policy progress
  counts C++ and original-toolchain library code, never ASM.
- `mask`: optional byte offsets/ranges to ignore, separated by spaces, commas, or semicolons.
- `notes`: free-form context.

If all candidate location columns are blank, the matcher compares the same RVA
in the candidate PE. That is useful once the rebuilt executable is expected to
have the original layout.

`candidate_symbol` requires an MSVC `.map` file supplied with
`-CandidateMapPath`; the map's `Rva+Base` column is used to resolve the rebuilt
symbol to an RVA.

Masks may cover relocation, IAT, or direct-call address operands only. For a
fully masked PE32 HIGHLOW operand that resolves to an original import-address-
table entry, the matcher also requires the candidate field to be a HIGHLOW
relocation resolving to the same DLL plus symbol or ordinal. A mask covering an
entire function is always a verifier error, even with `-AllowMismatches`.

## Usage

Build the current compiled match-candidate PE:

```powershell
powershell -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1
```

Real C++ candidate files named `semantic_*.cpp` are compiled with size-oriented
x86 MSVC codegen plus `/arch:IA32`. That avoids newer CMOV-style output for
small branch helpers and is closer to the original executable's code shape.

## Legacy MSVC Compiler Trials

The original Win32 binaries currently point to Microsoft Visual C++ 4.0-era
tooling. Do not commit old compiler files into this repo; install a licensed
copy locally or inside a VM and point the matcher at that installation.

If the installation uses a standard `MSDEV`/`VC` layout, build a separate
candidate set with:

```powershell
powershell -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc `
  -VcToolsRoot C:\MSDEV `
  -OutputDirectory artifacts\otmatch\vc40
```

If the layout differs, pass the tools explicitly:

```powershell
powershell -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc `
  -ClPath C:\MSDEV\BIN\CL.EXE `
  -LinkPath C:\MSDEV\BIN\LINK.EXE `
  -IncludePath C:\MSDEV\INCLUDE `
  -LibPath C:\MSDEV\LIB `
  -OutputDirectory artifacts\otmatch\vc40
```

Then compare the VC4-specific real-C++ manifest against the legacy-built
candidate:

```powershell
powershell -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 `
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

The results CSV is the machine-readable source of truth. Expected-WIP
mismatches are reported as `allowed_wip`; an expected-WIP row that closes is
`promotion_ready`. Errors and unexpected regressions fail the normal command.
`-AllowMismatches` remains only for legacy exploratory manifests and never
suppresses verifier errors.

A masked import-identity failure is a real mismatch, not a parser error. Its
diagnostic is recorded in `masked_import_identity_error`, and an accepted row
therefore becomes a failing `regression`; an expected-WIP row remains WIP and
cannot become `promotion_ready` until the import target agrees.

Metadata-aware results use schema version 3. Every row records the SHA-256 of
the manifest, original PE, selected candidate PE, and candidate map, plus the
exact manifest locator/mask metadata used for the comparison. Schema 3 also
requires masked-import identity diagnostics, so pre-hardening schema-2 results
cannot retain coverage credit. Re-run the matcher after rebuilding a fixture
or editing the manifest. The progress
reporter hashes the files currently on disk and rejects stale or inconsistent
results.

Run the self-contained matcher contract regression suite (it uses the current
PowerShell PE plus generated minimal PE32 import fixtures and needs no game
assets):

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\test-verification-contract.ps1
```

Audit every manifest mask against the original PE relocation table and direct
`rel32` control-transfer operands:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\audit-function-masks.ps1 `
  -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -ResultsCsvPath artifacts\otmatch\vc40\mask-audit.csv `
  -RequireValidated
```

HIGHLOW entries are authoritative evidence that the original field is a loader
relocation. Direct-call and branch evidence is a conservative byte-pattern
scan, not an instruction decoder, so partial ranges remain review debt and
opcode-looking data can produce false positives. The audit currently examines
the original image only. During byte matching, paired HIGHLOW import operands
receive the additional DLL-and-symbol/ordinal identity check described above;
rel32 targets and non-import data-object identity are not yet proven. The CSV
preserves these limits. `-RequireValidated` turns any partial or unexplained
range into a failing shape check. Full-function masks are rejected by both the
matcher and this audit.

`functions.real-cpp.csv` remains the modern-MSVC focused manifest. Use
`functions.vc40-real-cpp.csv` for accepted matches produced by the Visual C++
4.0-era toolchain.

## Product-WIP images and whole-PE comparison

The function candidate DLL proves individual code shapes, but it is not the
game executable. The VC4 product-WIP targets distinguish a linkable DLL from
the strictly linkable but still-incomplete pure-C++ EXE graph. Their `.res`
inputs must live outside the repository or under an ignored path:

```powershell
# Regenerate ignored resource inputs in original physical payload order.
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otresdump\dump-otwin32.ps1 -PreserveResourceOrder

# Minimal OREGON32.DLL product target.
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-vc4-products.ps1 `
  -Target Oregon32Dll -VcToolsRoot C:\MSDEV

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\compare-pe-images.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -CandidatePath artifacts\otmatch\vc4-products\OREGON32-DLL-product-wip.dll `
  -ResultsJsonPath artifacts\otmatch\vc4-products\oregon32-dll-pe.json `
  -ResultsCsvPath artifacts\otmatch\vc4-products\oregon32-dll-pe.csv

# Strict no-ASM EXE graph check from fresh VC4 candidate objects.
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-vc4-products.ps1 `
  -Target Oregon32Exe -ExeGraph Product -VcToolsRoot C:\MSDEV

# Optional forced-link diagnostic for investigating a future closure regression
# or the non-canonical exhaustive graph. Never run this output.
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-vc4-products.ps1 `
  -Target Oregon32Exe -VcToolsRoot C:\MSDEV `
  -CandidateObjectDirectory artifacts\otmatch\vc40 `
  -AllowUnresolvedDiagnostic
```

The canonical EXE target deliberately uses a synthetic `WinMain` that returns
zero. Its explicit 225-source Product manifest excludes all recovery and
`_exact` translation units, and the source-policy audit rejects `__asm`,
`_asm`, and `_emit` tokens throughout every quoted local-include closure. The
policy audit also rejects null/trivial dependencies, `volatile` shaping, and
compiler-entropy markers such as translation-unit context predecessors or
`/d2` switches. The strict default links without `/FORCE`, removes partial
outputs on failure, and
writes a provenance-rich `.link-closure.json` report beside the image.
`-AllowUnresolvedDiagnostic` remains available for closure regressions and the
non-canonical exhaustive graph; it passes `/FORCE:UNRESOLVED` and writes a
separately named diagnostic that must never be run or treated as a product.
The script also checks that in-repo resources and output directories are
ignored and rejects stale candidate objects.

Measure an emitted image—headers, ordered sections, raw bytes, hashes, and
ordered imports—and write stable machine-readable results:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\compare-pe-images.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath artifacts\otmatch\vc4-products\Oregon32-EXE-product-wip.exe `
  -ResultsJsonPath artifacts\otmatch\vc4-products\Oregon32-EXE-product-wip.compare.json `
  -ResultsCsvPath artifacts\otmatch\vc4-products\Oregon32-EXE-product-wip.compare.csv
```

The report includes whole-file and per-section matching-byte percentages.
Differences are informational by default while recovery is in progress;
`-RequireExact` makes any whole-file difference fail the command.

Current checkpoint outcomes are deliberately asymmetric. The DLL product-WIP
links and has 23,599,012/23,601,152 matching whole-file positions
(99.990933%), though it is resource-dominated and is not a recovered-source
completion claim. The canonical pure-C++/no-ASM EXE graph now links under VC4
without `/FORCE`: 225 Product objects plus one synthetic CRT anchor, zero
recovery objects, and zero unresolved references. It is still not a runnable
game because the synthetic `WinMain` immediately returns zero. The candidate
is 3,928,064 bytes versus the original's 3,994,624 bytes; raw positional
comparison finds 867,719 matching positions (21.722170%) overall and 6,495 of
220,672 bytes (2.943282%) in `.text`. These layout-sensitive figures establish
neither semantic completion nor byte identity. The whole-file count can vary
by a few bytes between fresh links because the VC4 linker stamps the PE.

Generate a `reccmp` sidecar report for the VC4 candidate after the normal
candidate build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\run-reccmp-report.ps1 `
  -ReccmpPath C:\path\to\reccmp-reccmp.exe
```

The helper reads `functions.vc40-real-cpp.csv`, emits temporary
`SYNTHETIC ... symbol` annotations for manifest rows whose candidate symbols
exist in the VC4 `.map`, and writes `otmatch-reccmp-report.html`,
`otmatch-reccmp-report.json`, and a selection CSV under
`artifacts\otmatch\vc40\reccmp\`. `reccmp` is optional analysis tooling; keep
`match-functions.ps1` as the authoritative byte-match result. The JSON report
uses `reccmp`'s compact `--json-diet` mode by default because the HTML carries
the per-function diffs; pass `-FullJson` when a machine-readable full diff is
needed. Use `-OnlyWip` or `-Limit <n>` to produce a smaller diagnostic report
while iterating.

The legacy mode intentionally uses older-compatible compiler flags and omits
modern-only switches such as `/GS-` and `/arch:IA32`. Use
`-DefaultOptimization`, `-SemanticOptimization`, `-ExtraCompileFlags`, and
`-ExtraLinkFlags` for controlled per-trial experiments. Keep match-candidate
source compatible with pre-C++11 MSVC syntax so the same files can be tested
against both modern and legacy compilers.

Regenerate the byte-literal `<=20` instruction bootstrap candidates from the
Ghidra inventory:

```powershell
powershell -ExecutionPolicy Bypass -File tools\otmatch\generate-small-function-candidates.ps1
```

The generated small-function candidates are a mechanical inventory/bootstrap,
not accepted reconstruction source. Real C++ replacements live under
`src/otwin/<subsystem>/` (match-candidate form) and `*_notes.cpp`
(documentation form), with byte-identical-but-ugly staging fallbacks kept in
`src/otwin/_exact/<subsystem>/` until a meaningful rewrite byte-matches.

Match the full generated `<=20` instruction set:

```powershell
powershell -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.small-le20.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath artifacts\otmatch\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\otwin-match-candidates.map `
  -SummaryOnly
```

Compare the tracked matched-function manifest against that candidate:

```powershell
powershell -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath artifacts\otmatch\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\otwin-match-candidates.map
```

Compare only the real-C++ small-function candidates:

```powershell
powershell -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.real-cpp.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath artifacts\otmatch\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\otwin-match-candidates.map
```

Show the byte diff plus `dumpbin` disassembly context for one candidate symbol:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x<rva> -Size <size> `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateSymbol _SymbolName
```

This helper keeps `diff-symbol-bytes.ps1` as the authoritative comparison,
then uses VC4 `dumpbin /DISASM` to print the original PE range and candidate
object function. It auto-resolves the candidate `.obj` from the MSVC map file
when possible.

## WIP Residual Prioritization

After building the VC4 candidates, rank the active WIP semantic rows by byte
residual size and subsystem lane:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\scan-wip-residuals.ps1 `
  -Top 40
```

This writes `artifacts\otmatch\vc40\wip-residual-dashboard.csv` and `.md`.
Use this dashboard to choose the next source-shaping targets; it only scans
manifest rows whose notes match `WIP semantic conversion*` by default.

For repeatable source-shaping trials, write a JSON plan that points at one WIP
source file, the original RVA/size, the candidate symbol, and a set of textual
variants:

```json
{
  "sourcePath": "src/otwin/trail/trail_viewport_route_strip.cpp",
  "originalRva": "0x00006f70",
  "size": "0x00000087",
  "candidateSymbol": "?OtUpdateTrailViewportRouteStripStateAlt14_00406f70_RealCpp@TrailTravelViewport_00406f70@@QAEXPAXH@Z",
  "variants": [
    {
      "name": "Example",
      "replacements": [
        { "old": "existing source text", "new": "trial source text" }
      ]
    }
  ]
}
```

Run the plan with:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\invoke-source-shape-variants.ps1 `
  -PlanPath artifacts\otmatch\vc40\route-strip-variants.json
```

The runner snapshots the source file, applies one variant at a time, rebuilds
the VC4 candidate DLL, diffs the selected symbol, writes a result CSV, and
restores the source snapshot in a `finally` block. Use `-NoRestoreBuild` only
for smoke tests or when the final variant build is intentionally disposable.

## Progress Metrics

After exporting function metrics from Ghidra, report current coverage by
function, instruction, and body-byte count. The report requires the matcher
results CSV and mask-audit CSV and never treats manifest membership as proof of
a match. Generate both files after the current build/manifest changes before
running this command:

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra\otwin32\run_function_metrics.ps1
powershell -ExecutionPolicy Bypass -File tools\otmatch\report-progress-metrics.ps1 `
  -VerifierResultsPath artifacts\otmatch\vc40\function-match-results.csv `
  -MaskAuditResultsPath artifacts\otmatch\vc40\mask-audit.csv `
  -RequireProductReachability
```

The primary five-point cadence uses provisional policy-compliant masked
instruction coverage. The report also shows a mask-shape-audited lower bound,
raw matches, ASM debt, mask debt, program splits, and the next three five-point
thresholds. It validates schema-v3 hashes against the current manifest,
originals, candidates, and maps, and checks that mask-audit metadata exactly
covers the current manifest masks. Only whole-PE exact comparison is the final
identity gate.

The generated mask-audit and Ghidra metric CSVs are not yet independently
hash-bound to their source images or generator revisions. Regenerate them for
every checkpoint; their content and joins are validated, but their provenance
binding remains explicit hardening debt.

Self-check the original binary against itself:

```powershell
powershell -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.example.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe"
```

Compare against a rebuilt PE:

```powershell
powershell -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath build\bin\Oregon32.exe `
  -CandidateMapPath build\bin\Oregon32.map
```

For metadata-aware manifests, the script exits nonzero on verifier errors or
unexpected regressions. Declared WIP mismatches do not require
`-AllowMismatches`.
