# OtSetupInitHuntDialog 0x00415380 reccmp notes

Target:

- Manifest row: `OtSetupInitHuntDialog_00015380`
- Original: `Oregon32.exe` VA `0x00415380`, RVA `0x00015380`, size `0x218`
- Manifest candidate: `_OtSetupInitHuntDialog_00015380_Wip`
- Owned WIP TU:
  `src/otwin/_recovery/hunt/setup_init_hunt_dialog_20260605_wip.cpp`
- Opt-in symbol:
  `_OtSetupInitHuntDialog_00015380_20260605_Wip`

## reccmp Baseline

The current reccmp report at
`artifacts\otmatch\vc40\reccmp-wip-current-20260605-run-theft` selects the
manifest placeholder symbol `_OtSetupInitHuntDialog_00015380_Wip`, not the
opt-in 2026-06-05 WIP symbol. Its JSON reports `matching: 0.0` for
`0x00415380`, so the report is only useful as row/original-RVA confirmation for
this pass.

Focused baseline from the existing 2026-06-05 WIP:

```text
Artifact: a\setup_init_hunt_dialog_20260605_reccmp_probe1
Symbol: _OtSetupInitHuntDialog_00015380_20260605_Wip
Raw diff: 184 / 536
```

## Source Shaping

Changes kept in the default-disabled WIP:

- Use the dialog parameter directly rather than a separate `dialog_window`
  register local. This did not change the allocator result by itself, but keeps
  the source simpler.
- Add explicit `dialog_x` and `dialog_y` temporaries for the parent-client
  layout call. This closes the `SetWindowPos` arithmetic schedule: the candidate
  now matches the original `ecx = top + 10`, `eax = left + 10`, and `edx`
  height/width computation order.
- Store `state->command_pressed = 0` before `SetWindowLongA`, matching the
  original tail schedule.

Final focused build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\setup_init_hunt_dialog_20260605_reccmp_final `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_SETUP_INIT_HUNT_DIALOG_20260605_WIP=1
```

Final focused diff:

```text
Artifact: a\setup_init_hunt_dialog_20260605_reccmp_final
Candidate RVA: 0x00047a60
Raw diff: 138 / 536
```

## Residual

Mask-like operand spans, assuming instruction shape eventually closes:

```text
0x0c-0x0f   EH handler address
0x27-0x2a   USER32 LoadCursorA import operand
0x2e-0x31   USER32 SetCursor import operand
0x3f-0x42   USER32 GetParent import operand
0x46-0x49   USER32 GetClientRect import operand
0x4c-0x4f   GetDialogBaseUnits pointer/global operand
0x86-0x89   USER32 SetWindowPos import operand
0x91-0x94   USER32 GetClientRect import operand
0x9e-0xa1   direct call: dialog-unit scale helper for 0x900
0xae-0xb1   direct call: dialog-unit scale helper for 0x901
0xbb-0xbe   direct call: operator new
0xda-0xdd   direct call: state constructor
0xee-0xf1   allocation-failure caption/data operand
0xf3-0xf6   allocation-failure text/data operand
0xfa-0xfd   USER32 GetParent import operand
0x101-0x104 USER32 MessageBoxA import operand
0x109-0x10c USER32 PostQuitMessage import operand
0x123-0x126 application module global operand
0x12f-0x132 direct call: descriptor 0x903 load
0x139-0x13c application module global operand
0x145-0x148 direct call: descriptor 0x904 load
0x14f-0x152 application module global operand
0x15d-0x160 direct call: descriptor 0x905 load
0x167-0x16a application module global operand
0x173-0x176 direct call: descriptor 0x906 load
0x18b-0x18e WINMM timeBeginPeriod import operand
0x192-0x195 USER32 GetDC import operand
0x19e-0x1a1 game palette global operand
0x1ac-0x1af GDI32 SelectPalette import operand
0x1b9-0x1bc GDI32 RealizePalette import operand
0x1c9-0x1cc USER32 SetWindowLongA import operand
0x1e4-0x1e7 direct call: resize helper for 0x900
0x202-0x205 direct call: resize helper for 0x901
0x20f-0x212 USER32 SetCursor import operand
```

Non-maskable residual offsets after those spans:

```text
0x33, 0x3c, 0x54, 0x83, 0x8e, 0x96, 0x9c, 0xa6,
0xac, 0xc6, 0xd4, 0xd8, 0xf7, 0x15b, 0x17a, 0x18f,
0x196, 0x1bf, 0x1c6, 0x1e2, 0x200
```

These are real instruction/register differences, not mask candidates. The
dominant blocker is VC4 assigning the long-lived dialog to `esi` and the
dialog-unit/constructor scratch to `edi`; the original uses `edi` for the dialog
and `esi` for base-x, allocation result, and zero stores. That swap accounts for
the early `mov/push` drift, both scale calls, allocation/constructor state, the
null branch constructor call setup, zero stores after descriptor load, palette
setup, `SetWindowLongA`, resize calls, and the final cursor restore path.

## Status

Not byte-identical and not legal-mask-only. The best retained WIP improves the
focused raw diff from `184 / 536` to `138 / 536` and closes the parent
`SetWindowPos` arithmetic schedule plus the `SetWindowLongA` tail ordering, but
the `esi`/`edi` allocation swap remains a promotion blocker.
