# FUN_00402d50 / current OtHuntResultTextMetrics WIP

Date: 2026-06-04

Owned files for this pass:

- `src/otwin/_recovery/hunt/hunt_result_text_metrics_20260604_wip.cpp`
- `docs/recovery/hunt/hunt_result_text_metrics_2026_06_04_notes.md`

## Scope

Manifest row:

- Source label: `FUN_00402d50_00002d50`
- Original PE: `Oregon32.exe`
- VA/RVA: `0x00402d50` / `0x00002d50`
- Size: `0x138` / 312 bytes
- Current manifest candidate: `_OtHuntResultTextMetrics_00002d50_Wip`
- Current row remains rooted in `src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp`.

The current WIP name is misleading. The recovered behavior is a small dialog
procedure:

- `WM_INITDIALOG` (`0x110`): center the dialog against the desktop using
  `GetWindowRect`, `GetDesktopWindow`, `SetWindowPos`, then focus control
  `0x134` via `GetDlgItem`/`SetFocus`, returning `0`.
- `WM_COMMAND` (`0x111`): close the dialog with `EndDialog(hwnd, wParam)` for
  command IDs `0x12d`, `0x134`, and `0x135`, returning `1`; otherwise return
  `0`.
- `WM_CTLCOLORDLG` (`0x136`) and `WM_CTLCOLORSTATIC` (`0x138`): return
  `GetStockObject(0)`.

Relevant original IAT slots:

- `0x0043d5e0`: `USER32!GetWindowRect`
- `0x0043d5dc`: `USER32!GetDesktopWindow`
- `0x0043d5d4`: `USER32!SetWindowPos`
- `0x0043d5e4`: `USER32!GetDlgItem`
- `0x0043d5a0`: `USER32!SetFocus`
- `0x0043d5bc`: `USER32!EndDialog`
- `0x0043d3c0`: `GDI32!GetStockObject`

## Current Best Candidate

Best symbol:

- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt14@16`
- Source: `src/otwin/_recovery/hunt/hunt_result_text_metrics_20260604_wip.cpp`
- Default-disabled behind `OTWIN_ENABLE_HUNT_RESULT_TEXT_METRICS_20260604_WIP`
- Artifact dir: `a\hunt_result_text_metrics_20260604_worker\b2`
- Artifact DLL: `a\hunt_result_text_metrics_20260604_worker\b2\hunt.dll`
- Artifact map: `a\hunt_result_text_metrics_20260604_worker\b2\hunt.map`
- Artifact object: `a\hunt_result_text_metrics_20260604_worker\b2\hunt.obj`
- Raw diff: `40 / 312`

Raw diff offsets:

`0x17, 0x18, 0x19, 0x1a, 0x1e, 0x1f, 0x20, 0x21, 0x37, 0x38, 0x39, 0x3a, 0x45, 0x46, 0x47, 0x48, 0xaf, 0xb0, 0xb1, 0xb2, 0xbb, 0xbc, 0xbd, 0xbe, 0xc2, 0xc3, 0xc4, 0xc5, 0xfe, 0xff, 0x100, 0x101, 0x117, 0x118, 0x119, 0x11a, 0x12c, 0x12d, 0x12e, 0x12f`

Useful match:

- Prologue, sparse switch dispatch shape, and default return match.
- The full `WM_INITDIALOG` body from offset `0x2c` through `0xce` matches.
- `WM_COMMAND` setup and branch layout match:
  `mov ecx,[esp+34]`, `movzx eax,cx`, `cmp eax,0x12d; je primary`,
  `cmp eax,0x134; jl reject`, `cmp eax,0x135; jle secondary`.
- Both `EndDialog` blocks are duplicated in the same order as the original and
  push `ecx` for the dialog result.

## Legal Mask Analysis

Legal decimal mask ranges for `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt14@16`:

`23-26 30-33 55-58 69-72 175-178 187-190 194-197 254-257 279-282 300-303`

These cover only address operands:

- switch byte-index table address
- switch jump table address
- `GetWindowRect` IAT/load operand
- `GetDesktopWindow` IAT operand
- `SetWindowPos` IAT operand
- `GetDlgItem` IAT operand
- `SetFocus` IAT operand
- first `EndDialog` IAT operand
- second `EndDialog` IAT operand
- `GetStockObject` IAT operand

After those 40 legal bytes, no illegal bytes remain. The candidate is
mask-valid: all instruction opcodes, register choices, stack references, branch
conditions, branch distances, duplicated close blocks, and epilogues match.

Promotion caveats:

- The manifest row name and existing `_OtHuntResultTextMetrics_00002d50_Wip`
  symbol are misleading; recovered behavior is a dialog procedure, not text
  metrics.
- Promotion should keep the nested `switch (control_id)` command spelling from
  `Alt14`; adjacent-looking `if`/`goto` variants regressed either branch layout
  or register allocation.
- The candidate is still isolated and default-disabled. No manifest, backlog,
  exact scaffold, product source, or build script edits were made in this pass.

## Probe Results

- `_OtHuntResultDialogProc_00002d50_20260604_HuntWip@16`: `283 / 312`
- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt1@16`: `238 / 312`
- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt2@16`: `285 / 312`
- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt3@16`: `125 / 312`
- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt4@16`: `126 / 312`
- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt5@16`: `123 / 312`
- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt6@16`: `91 / 312`
- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt7@16`: `95 / 312`
- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt8@16`: `126 / 312`
- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt9@16`: `126 / 312`
- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt10@16`: `122 / 312`
- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt11@16`: `122 / 312`
- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt12@16`: `126 / 312`
- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt13@16`: `126 / 312`
- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt14@16`: `40 / 312`
- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt15@16`: `64 / 312`
- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt16@16`: `126 / 312`

Variant notes:

- `Alt9` got the outer `je` and first `jl`, but reversed the
  `command`/`control_id` register roles.
- `Alt10` and `Alt11` got the `jl`/`jle` range shape but placed the primary
  close block before the range test and compared in `ecx`.
- `Alt14` was the first variant to combine the correct `ecx` command live
  range, `eax` low-word compare, `je`/`jl`/`jle` branch layout, duplicated
  `EndDialog` epilogues, and `GetStockObject(0)` tail placement.

## Commands Run

Continuation focused build from `O:\`:

```powershell
cmd /c "call C:\msdev\bin\vcvars32.bat >nul && cl /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_HUNT_RESULT_TEXT_METRICS_20260604_WIP=1 /Foa\hunt_result_text_metrics_20260604_worker\b2\hunt.obj src\otwin\_recovery\hunt\hunt_result_text_metrics_20260604_wip.cpp && link /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /MAP:a\hunt_result_text_metrics_20260604_worker\b2\hunt.map /PDB:a\hunt_result_text_metrics_20260604_worker\b2\hunt.pdb /OUT:a\hunt_result_text_metrics_20260604_worker\b2\hunt.dll a\hunt_result_text_metrics_20260604_worker\b2\hunt.obj user32.lib gdi32.lib"
```

Mask-clean symbol byte/disasm diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x2d50 -Size 312 `
  -CandidatePath a\hunt_result_text_metrics_20260604_worker\b2\hunt.dll `
  -CandidateMapPath a\hunt_result_text_metrics_20260604_worker\b2\hunt.map `
  -CandidateSymbol _OtHuntResultDialogProc_00002d50_20260604_HuntAlt14@16 `
  -CandidateObjectPath a\hunt_result_text_metrics_20260604_worker\b2\hunt.obj `
  -DumpHex
```

Default-disabled check after adding `Alt9`-`Alt16`:

```powershell
cmd /c "call C:\msdev\bin\vcvars32.bat >nul && cl /nologo /c /Gd /Zl /O1 /Foa\hunt_result_text_metrics_20260604_worker\disabled\hunt_disabled.obj src\otwin\_recovery\hunt\hunt_result_text_metrics_20260604_wip.cpp"
```

Result: `dumpbin /SYMBOLS` found no `OtHuntResultDialogProc`, `HuntAlt14`, or
`HuntResult` symbols in the disabled object.

Focused probe build pattern:

```powershell
cmd /c "call C:\msdev\bin\vcvars32.bat >nul && cl /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_HUNT_RESULT_TEXT_METRICS_20260604_WIP=1 /Foa\huntmetrics_codex_20260604_probe6\hunt.obj src\otwin\_recovery\hunt\hunt_result_text_metrics_20260604_wip.cpp && link /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /MAP:a\huntmetrics_codex_20260604_probe6\hunt.map /PDB:a\huntmetrics_codex_20260604_probe6\hunt.pdb /OUT:a\huntmetrics_codex_20260604_probe6\hunt.dll a\huntmetrics_codex_20260604_probe6\hunt.obj user32.lib gdi32.lib"
```

Best-symbol byte/disasm diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x2d50 -Size 312 `
  -CandidatePath a\huntmetrics_codex_20260604_probe6\hunt.dll `
  -CandidateMapPath a\huntmetrics_codex_20260604_probe6\hunt.map `
  -CandidateSymbol _OtHuntResultDialogProc_00002d50_20260604_HuntAlt6@16 `
  -CandidateObjectPath a\huntmetrics_codex_20260604_probe6\hunt.obj `
  -DumpHex
```

Default-disabled check:

```powershell
cmd /c "call C:\msdev\bin\vcvars32.bat >nul && cl /nologo /c /Gd /Zl /O1 /Foa\huntmetrics_codex_20260604_disabled_tu\hunt_disabled.obj src\otwin\_recovery\hunt\hunt_result_text_metrics_20260604_wip.cpp && dumpbin /SYMBOLS a\huntmetrics_codex_20260604_disabled_tu\hunt_disabled.obj"
```

Result: no `OtHuntResultDialogProc_*` probe symbols were emitted without the
enable macro.

Full default build attempts:

- From the long `C:\Users\...\OTWINRe` path into
  `a\huntmetrics_codex_20260604_default`: failed before link with the existing
  VC4 `link.exe` filename/extension length issue.
- Retried from `O:\` into `a\huntmetrics_codex_20260604_default_o`: got past
  command-line length but failed with `LINK : fatal error LNK1141: failure
  during build of exports file`.
