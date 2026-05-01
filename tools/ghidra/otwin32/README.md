# OTWIN32 Ghidra Workflow

Use Ghidra headless to create the initial analyzed project, then switch to the interactive UI for renaming, datatype recovery, and subsystem mapping.

## Why Start Here

- `Sample/Oregon Trail CD/OTWIN32/Oregon32.exe` is the main Win32 code target.
- `Sample/Oregon Trail CD/OTWIN32/OREGON32.DLL` appears to be mostly resources with very little code.
- The rendering and palette path likely crosses both PE analysis and resource inspection, so import both into the same project.

## First Pass

Run the import script from the repo root:

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra\otwin32\run_import.ps1
```

Generated artifacts go under `tools/ghidra/otwin32/output/`.

## Script Sync

If a headless post-script only behaves correctly after being copied into a Ghidra-known script directory, keep the script source in `tools/ghidra/otwin32/scripts/` and sync it before running:

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra\otwin32\sync_scripts.ps1
```

By default this mirrors scripts into `%USERPROFILE%\ghidra_scripts`, which is already on Ghidra's script search path. If needed, you can also mirror them into the Ghidra install tree:

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra\otwin32\sync_scripts.ps1 -InstallIntoGhidraHome
```

`run_import.ps1` calls the sync helper automatically unless `-SkipScriptSync` is passed.

## Function Triage

To get from "project imported" to "shortlist of functions to inspect," run the graphics/resource API triage pass:

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra\otwin32\run_graphics_api_triage.ps1
```

That generates `output/graphics_api_callers.txt`, which groups caller functions around the imported resource-loading and palette/blit APIs.

## Function Match Manifests

When a function is ready to become compiled reconstruction work, export its
original range into a matcher manifest:

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra\otwin32\run_function_match_manifest.ps1 `
  -Addresses 0x0040b690,0x0040b720
```

That writes `output/function_match_manifest.csv`. Copy the rows that are being
actively reconstructed into a tracked manifest under `tools/otmatch/`, then use
`tools/otmatch/match-functions.ps1` to compare original bytes against a rebuilt
candidate PE.

Use `-AllFunctions` only when intentionally creating a full-program inventory;
the normal workflow is to track verified functions one subsystem at a time.

## Small Function Inventory

To find low-risk matching candidates by instruction count:

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra\otwin32\run_small_function_inventory.ps1 `
  -MaxInstructions 20 `
  -TextOnly
```

That writes `output/small_functions_le20_text.csv`, sorted by instruction count,
byte size, and address. The tracked pass summary lives in
`docs/small-functions-pass.md`.

## Function Metrics

To refresh the instruction-count denominator for both Win32 PE targets:

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra\otwin32\run_function_metrics.ps1
```

That writes `output/function_metrics_oregon32_exe.csv` and
`output/function_metrics_oregon32_dll.csv`. The otmatch-side progress reporter
joins those files against the accepted VC4 manifest:

```powershell
powershell -ExecutionPolicy Bypass -File tools\otmatch\report-progress-metrics.ps1
```

## Resource Reference Audit

To test review-candidate assets against direct Ghidra evidence:

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra\otwin32\run_resource_reference_audit.ps1 `
  -Target Oregon32.exe -Decompile
```

By default this reads `artifacts/asset-audit-2026-04-27/full/unreferenced_assets.csv`
and `named_assets_for_review.csv`, scans instruction scalar operands and named
resource string references, and writes
`output/resource_reference_audit_<target>.csv`. Use `-Resources` to pass an
explicit comma-separated list such as `0x4B5E,BMP_SNAKE_RIVERSNOW`. Exact
scalar scans skip numeric ids below `0x0100` by default to avoid ordinary
control-flow constants; pass `-IncludeSmallScalars` only for a targeted
low-id check.

## Recommended Interactive Focus

Start with `Oregon32.exe` and work outward from imported Win32 APIs:

- resource loading: `FindResourceA`, `LoadResource`, `LockResource`, `SizeofResource`
- bitmap/palette path: `CreatePalette`, `AnimatePalette`, `RealizePalette`, `SelectPalette`, `StretchDIBits`
- window/UI flow: `RegisterClassA`, `CreateWindowExA`, `DialogBoxParamA`, `CreateDialogParamA`, `DefWindowProcA`
- timing/audio: `timeGetTime`, `timeBeginPeriod`, `mciSendCommandA`, `sndPlaySoundA`

Treat `OREGON32.DLL` as a likely data/resource container first. Its resource tree is probably more important than its code section during the first graphics investigation pass.

## Output Layout

- `output/ghidra_project/`: Ghidra project files
- `output/import_*.log`: import/analysis logs for each binary
- `output/resource_reference_audit_*.csv`: direct resource-id/name reference
  scans for review-candidate assets
