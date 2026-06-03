# FUN_00402ed0 / current OtHuntResultPaintDispatch WIP

Date: 2026-06-03

Owned files for this pass:

- `src/otwin/_recovery/hunt/hunt_result_paint_dispatch_00002ed0_20260603_wip.cpp`
- `docs/recovery/hunt/hunt_result_paint_dispatch_00002ed0_2026_06_03_notes.md`

## Scope

Manifest row:

- Source label: `FUN_00402ed0_00002ed0`
- Original PE: `Oregon32.exe`
- RVA: `0x00002ed0` (`0x00402ed0` VA)
- Size: `0x000000e9` / 233 bytes
- Current WIP candidate in manifest: `_OtHuntResultPaintDispatch_00002ed0_Wip`

Despite the current WIP symbol name, the exact bytes are not hunt-result paint
logic. The function is an application message pump:

- `GetMessageA(&message, 0, 0, 0)`
- `TranslateAcceleratorA(message.hwnd, DAT_004390b4, &message)`
- modeless dialog filtering through `DAT_004390c8`, `DAT_004390cc`,
  `DAT_004390d0`
- `TranslateMessage(&message)`
- `DispatchMessageA(&message)`
- returns `message.wParam`

## Candidate

Best candidate symbol from this pass:

- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt1`
- Focused candidate RVA: `0x000010e0`
- Compared size: 233 bytes
- Raw diff: `83 / 233`

Equivalent best-shape variants:

- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt2`
- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt5`

The WIP TU is default-disabled behind
`OTWIN_ENABLE_HUNT_RESULT_PAINT_DISPATCH_00002ED0_20260603_WIP`.

## Legal Mask Analysis

Legal decimal mask ranges for the best candidate, limited to address operands
where instruction shape is aligned:

`36-39 70-73 77-80 88-91 95-98 112-115 123-126 130-133 147-150 159-162 191-194 211-214`

These cover only relocated IAT/global operands:

- `IsDialogMessageA` IAT load
- `TranslateAcceleratorA` and `DispatchMessageA` IAT calls
- `DAT_004390b4`, `DAT_004390c8`, `DAT_004390cc`, `DAT_004390d0`

After these 48 legal address bytes, 35 illegal bytes remain:

`0x5, 0x6, 0x7, 0x8, 0x9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf, 0x10, 0x11, 0x12, 0x13, 0x19, 0x28, 0x29, 0x2a, 0x2b, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x55, 0x78, 0x9b, 0xcf`

Hard blockers:

- VC4 assigns `GetMessageA` to `ebx` and `IsWindow` to `ebp`; original uses
  `GetMessageA` in `ebp` and `IsWindow` in `ebx`.
- The prologue/setup order differs because of that allocation:
  candidate emits `push edi; mov ebx, [GetMessageA]; lea eax, [esp+0Ch];
  push ebp`, while original emits `lea eax, [esp+8]; push edi; push ebp;
  mov ebp, [GetMessageA]`.
- Setup scheduling differs before the loop body: original loads the accelerator
  global between `IsDialogMessageA` and `TranslateMessage`; VC4 variants tested
  load the remaining function pointers first.
- The residual includes call-register opcode bytes (`call ebp` vs `call ebx`,
  `call ebx` vs `call ebp`) and cannot be legally masked.

Conclusion: readable no-ASM behavior is recovered, but this candidate is not
promotable under legal operand masks.

## Commands Run

Full candidate build attempt, blocked by unrelated dirty workspace link length:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Focused one-TU build used for this lane:

```powershell
cmd /c "call C:\msdev\bin\vcvars32.bat >nul && cl /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_HUNT_RESULT_PAINT_DISPATCH_00002ED0_20260603_WIP=1 /Fo<repo>\artifacts\otmatch\hunt_2ed0\hunt_result_paint_dispatch_00002ed0_20260603_wip.obj <repo>\src\otwin\_recovery\hunt\hunt_result_paint_dispatch_00002ed0_20260603_wip.cpp && link /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /MAP:<repo>\artifacts\otmatch\hunt_2ed0\hunt_2ed0.map /PDB:<repo>\artifacts\otmatch\hunt_2ed0\hunt_2ed0.pdb /OUT:<repo>\artifacts\otmatch\hunt_2ed0\hunt_2ed0.dll <repo>\artifacts\otmatch\hunt_2ed0\hunt_result_paint_dispatch_00002ed0_20260603_wip.obj user32.lib"
```

Best-symbol byte/disasm diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x2ed0 -Size 233 `
  -CandidatePath artifacts\otmatch\hunt_2ed0\hunt_2ed0.dll `
  -CandidateMapPath artifacts\otmatch\hunt_2ed0\hunt_2ed0.map `
  -CandidateSymbol _OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt1 `
  -CandidateObjectPath artifacts\otmatch\hunt_2ed0\hunt_result_paint_dispatch_00002ed0_20260603_wip.obj `
  -DumpHex
```

Other focused variants checked:

- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntWip`: `206 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt1`: `83 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt2`: `83 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt3`: `88 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt4`: `88 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt5`: `83 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt6`: `98 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt7`: `98 / 233`

Focused flag probes on `HuntAlt1`:

- `/O2`: `83 / 233`
- `/Ox`: `83 / 233`
- `/O1 /Oy-`: `203 / 233`
- `/O1 /Ob0`: `83 / 233`
- `/O1 /Gs`: `83 / 233`
