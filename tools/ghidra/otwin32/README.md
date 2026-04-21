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
