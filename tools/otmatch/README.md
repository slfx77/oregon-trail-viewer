# OTWIN Function Matcher

`match-functions.ps1` compares function byte ranges from an original PE file
against a rebuilt candidate PE file. It is intentionally manifest-driven so the
matching contract is explicit and can grow one function at a time.

## Manifest Format

CSV columns:

- `name`: working function name shown in reports.
- `original_va` or `original_rva`: original function start.
- `size`: byte count to compare.
- `candidate_va`, `candidate_rva`, or `candidate_symbol`: rebuilt function start.
- `mask`: optional byte offsets/ranges to ignore, separated by spaces, commas, or semicolons.
- `notes`: free-form context.

If all candidate location columns are blank, the matcher compares the same RVA
in the candidate PE. That is useful once the rebuilt executable is expected to
have the original layout.

`candidate_symbol` requires an MSVC `.map` file supplied with
`-CandidateMapPath`; the map's `Rva+Base` column is used to resolve the rebuilt
symbol to an RVA.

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
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map
```

`functions.real-cpp.csv` remains the modern-MSVC focused manifest. Use
`functions.vc40-real-cpp.csv` for accepted matches produced by the Visual C++
4.0-era toolchain.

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
function count and instruction count:

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra\otwin32\run_function_metrics.ps1
powershell -ExecutionPolicy Bypass -File tools\otmatch\report-progress-metrics.ps1
```

The reporter uses `functions.vc40-real-cpp.csv` as the accepted match manifest
and joins it to the per-binary function metrics CSVs.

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

The script exits non-zero on mismatches unless `-AllowMismatches` is passed.
