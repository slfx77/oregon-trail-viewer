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

Best candidate symbol from the 2026-06-04 continuation pass 2:

- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt31`
- Artifact dir: `a\hunt_result_paint_dispatch_20260604_worker\p6`
- Candidate DLL: `a\hunt_result_paint_dispatch_20260604_worker\p6\hunt.dll`
- Candidate MAP: `a\hunt_result_paint_dispatch_20260604_worker\p6\hunt.map`
- Candidate object: `a\hunt_result_paint_dispatch_20260604_worker\p6\hunt.obj`
- Candidate RVA: `0x00002b20`
- Compared size: 233 bytes
- Raw diff: `67 / 233`

Raw diff offsets:

`0x11, 0x12, 0x13, 0x14, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x46, 0x47, 0x48, 0x49, 0x4d, 0x4e, 0x4f, 0x50, 0x58, 0x59, 0x5a, 0x5b, 0x5f, 0x60, 0x61, 0x62, 0x70, 0x71, 0x72, 0x73, 0x7b, 0x7c, 0x7d, 0x7e, 0x82, 0x83, 0x84, 0x85, 0x93, 0x94, 0x95, 0x96, 0x9f, 0xa0, 0xa1, 0xa2, 0xbf, 0xc0, 0xc1, 0xc2, 0xd3, 0xd4, 0xd5, 0xd6`

This improves the prior best (`HuntAlt18`/`HuntAlt25`, `78 / 233`) by moving
the dialog/translation function pointer locals into the post-`GetMessageA`
block while preserving direct repeated `GetMessageA` calls:

```cpp
if (GetMessageA(&message, 0, 0, 0) != 0) {
    register OtIsDialogMessageProc_00402ed0_20260603 dispatch_to_dialog;
    register OtTranslateMessageProc_00402ed0_20260603 translate_message;
    register OtIsWindowProc_00402ed0_20260603 is_window;
```

Useful partial match:

- The prologue through the first `GetMessageA` call now matches instruction
  shape.
- `GetMessageA` is in `ebp`, matching both calls in the original.
- `IsDialogMessageA` is in `esi`, matching all three dialog-dispatch calls.
- `IsWindow` is in `ebx`, matching the original body.
- `TranslateMessage` is in `edi`, matching the original body.

## Legal Mask Analysis

Legal decimal mask ranges for the best candidate, limited to address operands
where instruction shape is aligned:

`17-20 36-39 70-73 77-80 88-91 95-98 112-115 123-126 130-133 147-150 159-162 191-194 211-214`

These cover only relocated IAT/global operands:

- `GetMessageA` and `IsDialogMessageA` IAT loads
- `TranslateAcceleratorA` and `DispatchMessageA` IAT calls
- `DAT_004390b4`, `DAT_004390c8`, `DAT_004390cc`, `DAT_004390d0`

After these 52 legal address bytes, 15 illegal bytes remain:

`0x28, 0x29, 0x2a, 0x2b, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38`

Hard blockers:

- The only remaining instruction-shape blocker is the setup schedule after the
  first successful `GetMessageA`:
  the original loads `DAT_004390b4` between the `IsDialogMessageA` and
  `TranslateMessage` loads, while Alt31 loads `TranslateMessage` and
  `IsWindow` before the accelerator global. This accounts for all
  non-maskable schedule drift across `0x28-0x38`.
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt16` proves the target
  register assignment is reachable (`GetMessageA` in `ebp`,
  `IsDialogMessageA` in `esi`, `TranslateMessage` in `edi`, `IsWindow` in
  `ebx`), but only by hoisting all function-pointer loads before the first
  `GetMessageA`, which breaks the original prologue/stack schedule.

Conclusion: readable behavior is recovered and the best raw candidate improved
to `67 / 233`, but this row is still not promotable under legal operand masks.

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

Continuation pass 2 variants:

- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt26`: `83 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt27`: `83 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt28`: `88 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt29`: `84 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt30`: `78 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt31`: `67 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt32`: `82 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt33`: `72 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt34`: `215 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt35`: `215 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt36`: `82 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt37`: `77 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt38`: `82 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt39`: `78 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt40`: `82 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt41`: `78 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt42`: `82 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt43`: `75 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt44`: `81 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt45`: `77 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt46`: `82 / 233`
- `_OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt47`: `77 / 233`

Focused flag probes on `HuntAlt18`:

- `/O2`: `78 / 233`
- `/Ox`: `78 / 233`
- `/O1 /Oy-`: `228 / 233`
- `/O1 /Ob0`: `78 / 233`
- `/O1 /Gs`: `78 / 233`

Focused flag probes on `HuntAlt31`:

- `/O2`: `67 / 233`
- `/Ox`: `67 / 233`
- `/O1 /Ob0`: `67 / 233`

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

Continuation pass 2 focused build:

```powershell
cmd /c "call C:\msdev\bin\vcvars32.bat >nul && cl /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_HUNT_RESULT_PAINT_DISPATCH_00002ED0_20260603_WIP=1 /FoO:\a\hunt_result_paint_dispatch_20260604_worker\p6\hunt.obj O:\src\otwin\_recovery\hunt\hunt_result_paint_dispatch_00002ed0_20260603_wip.cpp && link /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /MAP:O:\a\hunt_result_paint_dispatch_20260604_worker\p6\hunt.map /PDB:O:\a\hunt_result_paint_dispatch_20260604_worker\p6\hunt.pdb /OUT:O:\a\hunt_result_paint_dispatch_20260604_worker\p6\hunt.dll O:\a\hunt_result_paint_dispatch_20260604_worker\p6\hunt.obj user32.lib"
```

Continuation pass 2 best-symbol byte/disasm diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x2ed0 -Size 233 `
  -CandidatePath a\hunt_result_paint_dispatch_20260604_worker\p6\hunt.dll `
  -CandidateMapPath a\hunt_result_paint_dispatch_20260604_worker\p6\hunt.map `
  -CandidateSymbol _OtRunApplicationMessagePump_00002ed0_20260604_HuntAlt31 `
  -CandidateObjectPath a\hunt_result_paint_dispatch_20260604_worker\p6\hunt.obj `
  -DumpHex
```

Default-disabled verification after continuation pass 2:

- Focused `cl`/`link` builds with
  `OTWIN_ENABLE_HUNT_RESULT_PAINT_DISPATCH_00002ED0_20260603_WIP=1` succeeded
  for `p0` through `p6`.
- Default no-probe build attempts into
  `a\hunt_result_paint_dispatch_20260604_worker\default` and
  `a\hunt_result_paint_dispatch_20260604_worker\d` compiled the WIP TU without
  errors, then hit the existing `link.exe` command-line length failure.
- The default-disabled object
  `a\hunt_result_paint_dispatch_20260604_worker\d\src_otwin__recovery_hunt_hunt_result_paint_dispatch_00002ed0_20260603_wip.obj`
  is 132 bytes and contains no `OtRunApplicationMessagePump`/`HuntAlt31`
  symbols.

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
