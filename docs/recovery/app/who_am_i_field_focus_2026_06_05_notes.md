# Who Am I Field Focus 0x00429a70 Notes

Target: `FUN_00429a70_00029a70`

- Original: `Oregon32.exe` RVA `0x00029a70`, size `0x1e0` / 480 bytes.
- Manifest symbol: `_OtWhoAmIFieldFocus_00029a70_Wip`.
- Source: `src/otwin/_recovery/app/who_am_i_field_focus_20260605_wip.cpp`.
- Gate: `OTWIN_ENABLE_WHO_AM_I_FIELD_FOCUS_20260605_WIP`, default-disabled.

## Probe Results

Build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\who_field_focus_20260605_probe3 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_WHO_AM_I_FIELD_FOCUS_20260605_WIP=1
```

Focused diffs:

```text
_OtWhoAmIFieldFocus_00029a70_20260605_Wip                         336/480
_OtWhoAmIFieldFocus_00029a70_20260605_VolatileMathWip             299/480
_OtWhoAmIFieldFocus_00029a70_20260605_VolatileFieldsDirectPenWip  277/480
```

The first variant matches the `0xac` frame and early paint/palette/backdrop
shape, but diverges through the coordinate math and pen/rectangle tail. The
volatile math variant improves the math schedule but adds an extra stack local
for the indirect `CreatePen` call, changing the frame to `0xb0`. The direct-pen
volatile-fields variant restores the `0xac` frame and is the best retained
shape.

## Status

No promotable candidate was found. The best result is still a broad `277/480`
raw residual with real local scheduling, register-selection, branch, and tail
layout drift. This is not mask-valid.
