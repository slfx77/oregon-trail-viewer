# OtSetupInitHuntDialog 0x00415380 Notes

Target: `OtSetupInitHuntDialog_00015380`

- Original: `Oregon32.exe` RVA `0x00015380`, size `0x218` / 536 bytes.
- Manifest symbol: `_OtSetupInitHuntDialog_00015380_Wip`.
- Source: `src/otwin/_recovery/hunt/setup_init_hunt_dialog_20260605_wip.cpp`.
- Gate: `OTWIN_ENABLE_SETUP_INIT_HUNT_DIALOG_20260605_WIP`, default-disabled.

## Measurement

Build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\setup_hunt_dialog_20260605_probe1 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_SETUP_INIT_HUNT_DIALOG_20260605_WIP=1
```

Focused diff:

```text
_OtSetupInitHuntDialog_00015380_20260605_Wip: 184/536
```

The candidate reproduces the EH prologue, cursor setup, dialog-base-unit
layout, allocation state slot, bitmap descriptor loads, palette selection,
`SetWindowLongA`, child resize calls, and old-cursor restore.

## Status

Not promotable. The residual is still broad and includes real instruction
shape/register drift in the parent/client-rect setup, allocation/constructor
state block, imported-call scheduling, and final resize-control argument setup.
Only some import, string, global, EH-handler, and helper-call operands would be
legal masks after closure; the current function is not mask-valid.
