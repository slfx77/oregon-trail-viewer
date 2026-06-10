# FUN_00402ed0 / OtHuntResultPaintDispatch WIP

Date: 2026-06-05

## Scope

- Manifest row: `FUN_00402ed0_00002ed0`
- Original PE: `Oregon32.exe`
- RVA: `0x00002ed0` (`0x00402ed0` VA)
- Size: `0x000000e9` / 233 bytes
- Current manifest candidate: `_OtHuntResultPaintDispatch_00002ed0_Wip`
- New one-function WIP source:
  `src/otwin/_recovery/hunt/hunt_result_paint_dispatch_00002ed0_20260605_wip.cpp`

The manifest symbol name is stale. A focused Ghidra decompile to
`a\hunt_result_paint_dispatch_20260605_ghidra\decompile_00402ed0.c`
identifies this RVA as the application message pump:

- `GetMessageA(&msg, 0, 0, 0)`
- `TranslateAcceleratorA(msg.hwnd, DAT_004390b4, &msg)`
- modeless dialog filtering through `DAT_004390c8`, `DAT_004390cc`,
  `DAT_004390d0`
- `TranslateMessage(&msg)`
- `DispatchMessageA(&msg)`
- return `msg.wParam`

## Candidate

Best focused candidate from this pass:

- Symbol: `_OtRunApplicationMessagePump_00002ed0_20260605_Wip`
- Candidate DLL: `a\hunt_result_paint_dispatch_20260605_onefunc\hunt.dll`
- Candidate MAP: `a\hunt_result_paint_dispatch_20260605_onefunc\hunt.map`
- Candidate object: `a\hunt_result_paint_dispatch_20260605_onefunc\hunt.obj`
- Candidate RVA: `0x00001000`
- Raw residual: `67 / 233`

The candidate is a clean one-function copy of the prior best Alt31 source
shape, isolated from the older multi-probe TU to avoid TU-level codegen drift.
It compiles default-disabled to a 132-byte empty object at
`a\hunt_result_paint_dispatch_20260605_disabled\hunt_disabled.obj`.

## Diff Result

Raw diff offsets:

`0x11, 0x12, 0x13, 0x14, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x46, 0x47, 0x48, 0x49, 0x4d, 0x4e, 0x4f, 0x50, 0x58, 0x59, 0x5a, 0x5b, 0x5f, 0x60, 0x61, 0x62, 0x70, 0x71, 0x72, 0x73, 0x7b, 0x7c, 0x7d, 0x7e, 0x82, 0x83, 0x84, 0x85, 0x93, 0x94, 0x95, 0x96, 0x9f, 0xa0, 0xa1, 0xa2, 0xbf, 0xc0, 0xc1, 0xc2, 0xd3, 0xd4, 0xd5, 0xd6`

Legal mask ranges in decimal offset notation, limited to aligned IAT/global
address operands:

`17-20 36-39 70-73 77-80 88-91 95-98 112-115 123-126 130-133 147-150 159-162 191-194 211-214`

Those 52 bytes cover `GetMessageA`, `IsDialogMessageA`,
`TranslateAcceleratorA`, `DispatchMessageA`, `DAT_004390b4`,
`DAT_004390c8`, `DAT_004390cc`, and `DAT_004390d0` operands.

After legal address masks, the remaining 15 bytes are real shape drift:

`0x28, 0x29, 0x2a, 0x2b, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38`

The blocker is the setup schedule after the first successful `GetMessageA`.
Original:

```asm
mov esi, [IsDialogMessageA]
mov eax, [DAT_004390b4]
mov edi, [TranslateMessage]
mov ebx, [IsWindow]
```

Candidate:

```asm
mov esi, [IsDialogMessageA]
mov edi, [TranslateMessage]
mov ebx, [IsWindow]
mov eax, [DAT_004390b4]
```

This is not mask-only: the accelerator global and function-pointer loads are
instruction-schedule drift, not just relocated operands.

## Commands

Focused VC4 build:

```powershell
cmd /c "call C:\msdev\bin\vcvars32.bat >nul && cl /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_HUNT_RESULT_PAINT_DISPATCH_00002ED0_20260605_WIP=1 /Foa\hunt_result_paint_dispatch_20260605_onefunc\hunt.obj src\otwin\_recovery\hunt\hunt_result_paint_dispatch_00002ed0_20260605_wip.cpp && link /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /MAP:a\hunt_result_paint_dispatch_20260605_onefunc\hunt.map /PDB:a\hunt_result_paint_dispatch_20260605_onefunc\hunt.pdb /OUT:a\hunt_result_paint_dispatch_20260605_onefunc\hunt.dll a\hunt_result_paint_dispatch_20260605_onefunc\hunt.obj user32.lib"
```

Focused byte/disasm diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x2ed0 -Size 233 `
  -CandidatePath a\hunt_result_paint_dispatch_20260605_onefunc\hunt.dll `
  -CandidateMapPath a\hunt_result_paint_dispatch_20260605_onefunc\hunt.map `
  -CandidateSymbol _OtRunApplicationMessagePump_00002ed0_20260605_Wip `
  -CandidateObjectPath a\hunt_result_paint_dispatch_20260605_onefunc\hunt.obj
```

Conclusion: readable behavior is recovered and isolated into a one-function WIP
candidate, but the row remains structurally blocked. It is neither
byte-identical nor mask-only.
