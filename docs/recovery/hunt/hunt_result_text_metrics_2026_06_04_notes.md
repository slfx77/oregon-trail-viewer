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

- `_OtHuntResultDialogProc_00002d50_20260604_HuntAlt6@16`
- Source: `src/otwin/_recovery/hunt/hunt_result_text_metrics_20260604_wip.cpp`
- Default-disabled behind `OTWIN_ENABLE_HUNT_RESULT_TEXT_METRICS_20260604_WIP`
- Artifact dir: `a\huntmetrics_codex_20260604_probe6`
- Raw diff: `91 / 312`

Raw diff offsets:

`0x17, 0x18, 0x19, 0x1a, 0x1e, 0x1f, 0x20, 0x21, 0x37, 0x38, 0x39, 0x3a, 0x45, 0x46, 0x47, 0x48, 0xaf, 0xb0, 0xb1, 0xb2, 0xbb, 0xbc, 0xbd, 0xbe, 0xc2, 0xc3, 0xc4, 0xc5, 0xdd, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xeb, 0xec, 0xed, 0xee, 0xef, 0xf0, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xfe, 0xff, 0x100, 0x101, 0x10f, 0x110, 0x111, 0x112, 0x113, 0x114, 0x115, 0x116, 0x117, 0x118, 0x119, 0x11a, 0x11b, 0x11c, 0x11d, 0x11e, 0x11f, 0x120, 0x121, 0x122, 0x123, 0x124, 0x125, 0x126, 0x128, 0x12a, 0x12b, 0x12c, 0x12d, 0x12e, 0x12f, 0x130, 0x131, 0x132, 0x133, 0x134, 0x135, 0x136, 0x137`

Useful match:

- Prologue, sparse switch dispatch shape, and default return match.
- The full `WM_INITDIALOG` body from offset `0x2c` through `0xce` matches
  instruction-for-instruction after legal table/IAT operands are ignored.
- `WM_COMMAND` setup now matches through `mov ecx,[esp+34]`,
  `movzx eax,cx`, and `cmp eax,0x12d`.

## Legal Mask Analysis

Legal decimal mask ranges for the best candidate:

`23-26 30-33 55-58 69-72 175-178 187-190 194-197`

These cover only address operands:

- switch byte-index table address
- switch jump table address
- `GetWindowRect` IAT/load operand
- `GetDesktopWindow` IAT operand
- `SetWindowPos` IAT operand
- `GetDlgItem` IAT operand
- `SetFocus` IAT operand

After those 28 legal bytes, 63 illegal bytes remain. The blockers are in
`WM_COMMAND` and the later tail placement:

- The original uses `cmp eax,0x134; jl reject; cmp eax,0x135; jle close_secondary`.
- `Alt6` keeps the correct `ECX`/`EAX` roles, but VC4 emits the range as
  `jge`/fall-through with a different reject/close layout.
- Because the command block is shorter and ordered differently, the second
  `EndDialog` block, the `GetStockObject(0)` block, and the final epilogues are
  shifted. Those bytes cannot be masked as relocations.

Conclusion: behavior is recovered and the init-dialog path is mask-clean, but
the function is not promotable under legal masks.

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

## Commands Run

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
