# FUN_00402ed0 / current OtHuntResultPaintDispatch WIP

Date: 2026-06-03
Updated: 2026-06-04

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

The WIP TU remains default-disabled behind
`OTWIN_ENABLE_HUNT_RESULT_PAINT_DISPATCH_00002ED0_20260603_WIP`.

## Current Best Candidate

Best candidate symbol from the 2026-06-04 continuation:

- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt18`
- Artifact dir: `a\hunt2ed0_codex_20260604_probe4`
- Candidate RVA: `0x00001ef0`
- Compared size: 233 bytes
- Raw diff: `78 / 233`

Raw diff offsets:

`0xb, 0xc, 0xd, 0xe, 0xf, 0x10, 0x11, 0x12, 0x13, 0x19, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x46, 0x47, 0x48, 0x49, 0x4d, 0x4e, 0x4f, 0x50, 0x58, 0x59, 0x5a, 0x5b, 0x5f, 0x60, 0x61, 0x62, 0x6c, 0x70, 0x71, 0x72, 0x73, 0x7b, 0x7c, 0x7d, 0x7e, 0x82, 0x83, 0x84, 0x85, 0x8f, 0x93, 0x94, 0x95, 0x96, 0x9f, 0xa0, 0xa1, 0xa2, 0xac, 0xbf, 0xc0, 0xc1, 0xc2, 0xcf, 0xd3, 0xd4, 0xd5, 0xd6`

This improves the previous 2026-06-03 best (`HuntAlt1`/`HuntAlt2`/
`HuntAlt5`, `83 / 233`) by using direct repeated `GetMessageA` calls and the
declaration order:

```cpp
register OtTranslateMessageProc_00402ed0_20260603 translate_message;
register OtIsWindowProc_00402ed0_20260603 is_window;
register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
```

Useful partial match:

- The prologue through `push ebp` now matches the original.
- `IsWindow` is in `ebx`, matching the original body.
- `TranslateMessage` is in `edi`, matching the original body.

## Legal Mask Analysis

Legal decimal mask ranges for the best candidate, limited to address operands
where instruction shape is aligned:

`36-39 70-73 77-80 88-91 95-98 112-115 123-126 130-133 147-150 159-162 191-194 211-214`

These cover only relocated IAT/global operands:

- `IsDialogMessageA` IAT load
- `TranslateAcceleratorA` and `DispatchMessageA` IAT calls
- `DAT_004390b4`, `DAT_004390c8`, `DAT_004390cc`, `DAT_004390d0`

After these 48 legal address bytes, 30 illegal bytes remain:

`0xb, 0xc, 0xd, 0xe, 0xf, 0x10, 0x11, 0x12, 0x13, 0x19, 0x23, 0x28, 0x29, 0x2a, 0x2b, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x6c, 0x8f, 0xac, 0xcf`

Hard blockers:

- `GetMessageA` is CSE-cached by VC4 into `esi`; the original uses `ebp`.
  This leaves non-maskable setup/call drift at offsets `0xb-0x13`, `0x19`,
  and the loop-bottom `call` byte at `0xcf`.
- `IsDialogMessageA` is assigned to `ebp`; the original uses `esi`. This
  leaves a non-maskable setup ModR/M byte at `0x23` and call-register bytes at
  `0x6c`, `0x8f`, and `0xac`.
- The setup schedule is still wrong after the first successful `GetMessageA`:
  the original loads `DAT_004390b4` between the `IsDialogMessageA` and
  `TranslateMessage` loads, while Alt18 loads `TranslateMessage` and
  `IsWindow` before the accelerator global. This accounts for the non-maskable
  schedule drift across `0x28-0x38`.
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt16` proves the target
  register assignment is reachable (`GetMessageA` in `ebp`,
  `IsDialogMessageA` in `esi`, `TranslateMessage` in `edi`, `IsWindow` in
  `ebx`), but only by hoisting all function-pointer loads before the first
  `GetMessageA`, which breaks the original prologue/stack schedule.

Conclusion: readable behavior is recovered and the best raw candidate improved
to `78 / 233`, but this row is still not promotable under legal operand masks.

## Probe Results

Existing 2026-06-03 variants reproduced on 2026-06-04:

- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntWip`: `208 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt1`: `83 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt2`: `83 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt3`: `88 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt4`: `88 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt5`: `83 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt6`: `98 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260603_HuntAlt7`: `98 / 233`

New 2026-06-04 variants:

- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt8`: `83 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt9`: `98 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt10`: `95 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt11`: `204 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt12`: `82 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt13`: `217 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt14`: `217 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt15`: `100 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt16`: `93 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt17`: `98 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt18`: `78 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt19`: `82 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt20`: `79 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt21`: `81 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt22`: `82 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt23`: `82 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt24`: `80 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt25`: `78 / 233`

Focused flag probes on `HuntAlt18`:

- `/O2`: `78 / 233`
- `/Ox`: `78 / 233`
- `/O1 /Oy-`: `228 / 233`
- `/O1 /Ob0`: `78 / 233`
- `/O1 /Gs`: `78 / 233`

## Commands Run

Focused one-TU probe build pattern:

```powershell
cmd /c "call C:\msdev\bin\vcvars32.bat >nul && cl /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_HUNT_RESULT_PAINT_DISPATCH_00002ED0_20260603_WIP=1 /FoO:\a\hunt2ed0_codex_20260604_probe4\hunt.obj O:\src\otwin\_recovery\hunt\hunt_result_paint_dispatch_00002ed0_20260603_wip.cpp && link /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /MAP:O:\a\hunt2ed0_codex_20260604_probe4\hunt.map /PDB:O:\a\hunt2ed0_codex_20260604_probe4\hunt.pdb /OUT:O:\a\hunt2ed0_codex_20260604_probe4\hunt.dll O:\a\hunt2ed0_codex_20260604_probe4\hunt.obj user32.lib"
```

Best-symbol byte/disasm diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x2ed0 -Size 233 `
  -CandidatePath a\hunt2ed0_codex_20260604_probe4\hunt.dll `
  -CandidateMapPath a\hunt2ed0_codex_20260604_probe4\hunt.map `
  -CandidateSymbol _OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt18 `
  -CandidateObjectPath a\hunt2ed0_codex_20260604_probe4\hunt.obj `
  -DumpHex
```

Default no-probe verification after editing this default-disabled source:

- The normal repo-root build to `artifacts\otmatch\vc40` hit the existing
  long `link.exe` command-line failure.
- Retried from `O:\` with short output dir `a\vc40_default_20260604`; build
  succeeded.
- Manifest summary against `a\vc40_default_20260604` reported
  `Function match failures: 401/856`. This includes the existing
  `FUN_00402ed0_00002ed0` WIP row (`c0de5b0209bf96b8`).
- Checked `a\vc40_default_20260604\otwin-match-candidates.map`; no
  `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt*` probe symbols were
  present in the default no-probe build.

Main-agent integration note:

- The `401/856` summary above came from the temporary combined workspace while
  another non-closing active WIP body change was present.
- With that active body change removed and only default-disabled probes/notes
  retained, the full default build from `O:\` into
  `a\verify_to150_batch2_cleaned` verified the expected baseline:
  `match: 701`, `mismatch: 155`.
