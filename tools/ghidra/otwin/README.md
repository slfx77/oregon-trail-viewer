# OTWIN (16-bit NE) Ghidra Workflow

Parallel to `tools/ghidra/otwin32/`, this pipeline imports the 1993-era 16-bit
NE binaries into Ghidra so their resource-loading code can be decompiled and
cross-referenced against the NE resource table read by
`src/OregonTrailViewer/Core/NeResources.cs`.

- `Sample/Oregon Trail CD/OTWIN/OREGON.EXE` (4.6 MB, 1995) — the main 16-bit
  executable. Lean on code; heavy on embedded WAVs and custom-format
  descriptors.
- `Sample/Oregon Trail CD/OTWIN/OREGONSP.DLL` (23.7 MB, 1993) — the original
  game's asset DLL. 395 RT_RCDATA entries, most of which are the original
  paletted bitmaps the viewer's raw-bitmap registry needs accurate
  dimensions for.

`LoadLibraryExW` on 64-bit Windows cannot load NE modules, so the viewer
already parses the NE resource table directly. Ghidra's built-in NE loader
handles the code section; this workflow wraps `analyzeHeadless` the same way
the 32-bit pipeline does.

## Script source

The Java post-scripts live in `tools/ghidra/otwin32/scripts/` and are shared
with the 32-bit project. `sync_scripts.ps1` pulls from that directory first
and then from a local `tools/ghidra/otwin/scripts/` overlay if one exists
(NE-specific overrides).

## First Pass

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra\otwin\run_import.ps1
```

Imports both NE binaries into a fresh `Otwin16` project under
`tools/ghidra/otwin/output/ghidra_project/`. Use `-ExeOnly` or `-DllOnly` to
import just one.

## Small Function Inventory

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra\otwin\run_small_function_inventory.ps1 `
  -Target OREGONSP.DLL -MaxInstructions 20 -TextOnly
```

Writes `output/small_functions_oregonsp_le20_text.csv`. Pass
`-Target OREGON.EXE` to inventory the executable instead.

## Function Match Manifests

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra\otwin\run_function_match_manifest.ps1 `
  -Target OREGONSP.DLL -Addresses 0001:1234,0001:5678
```

NE addresses are segment:offset pairs, not linear RVAs. Writes
`output/function_match_manifest_oregonsp.csv`.

## Resource Reference Audit

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra\otwin\run_resource_reference_audit.ps1 `
  -Target OREGONSP.DLL -Decompile
```

By default this reads the current asset-audit review CSVs, scans instruction
scalar operands and named resource string references, and writes
`output/resource_reference_audit_<target>.csv`. Treat no-hit rows as review
evidence only; the NE decompiler is weaker and computed resource ids still
need targeted follow-up. Exact scalar scans skip numeric ids below `0x0100` by
default; pass `-IncludeSmallScalars` only for a targeted low-id check.

## Output Layout

- `output/ghidra_project/`: Ghidra project files
- `output/import_*.log`: import/analysis logs for each binary
- `output/small_functions_*.csv`: function-size inventory per binary
- `output/function_match_manifest_*.csv`: verified function manifests per binary
- `output/resource_reference_audit_*.csv`: direct resource-id/name reference
  scans for review-candidate assets
- `output/<category>_asset_dump/`: asset extraction (filled in by
  `tools/otnedump/` and future Ghidra asset dumps)

All of `output/` is gitignored by the existing `tools/ghidra/**/output/`
rule in `.gitignore`.

## Risks / Caveats

- Ghidra's NE decomp quality is weaker than the 32-bit flat-memory case.
  Expect segment:offset artifacts and occasional mis-identified calling
  conventions (16-bit Pascal vs C).
- Hand-written asm blit inner loops are likely in the 1993 DLL. Read
  width/height from the outer caller, not the inner loop.
- NE imports are ordinal-based (`KERNEL.1`, `GDI.5`, etc.). Existing scripts
  that assume named imports may need an ordinal-to-name mapping; if so,
  that lives as a local overlay under `tools/ghidra/otwin/scripts/`.
