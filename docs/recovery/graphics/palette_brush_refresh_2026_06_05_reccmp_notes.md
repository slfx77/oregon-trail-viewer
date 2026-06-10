# FUN_004035b0 / Main Window Creation Reccmp Pass - 2026-06-05

Target: `FUN_004035b0_000035b0` / historical
`OtPaletteBrushRefresh_000035b0`.

- Program: `Oregon32.exe`
- Original VA/RVA: `0x004035b0` / `0x000035b0`
- Size: `0x000000f4` bytes
- Current manifest symbol remains `_OtPaletteBrushRefresh_000035b0_Wip`.
- The name is misleading; the bytes are the main application window creation
  helper.

## Result

Did not close. The best retained source-only WIP is default-disabled in:

- Source: `src\otwin\_recovery\graphics\palette_brush_refresh_20260605_reccmp_wip.cpp`
- Enable macro: `OTWIN_ENABLE_PALETTE_BRUSH_REFRESH_20260605_RECCMP_WIP`
- Symbol: `?OtCreateMainWindowSplitHeight_004035b0_20260605_ReccmpWip@MainWindowCreator_004035b0_20260605_Reccmp@@QAEXXZ`
- Final artifact: `a\palette_brush_20260605_final_reccmp\otwin-match-candidates.dll`
- Final map: `a\palette_brush_20260605_final_reccmp\otwin-match-candidates.map`
- Candidate RVA: `0x0003f880`
- Raw byte diff: `89 / 244`
- reccmp: `80.77%` similar

No product source, exact scaffold, manifest, backlog, shared tool, or older
2026-06-03/2026-06-05 non-reccmp notes were edited.

## Verification

Focused build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\palette_brush_20260605_final_reccmp -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_PALETTE_BRUSH_REFRESH_20260605_RECCMP_WIP=1
```

Focused byte diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000035b0 -Size 0x000000f4 -CandidatePath a\palette_brush_20260605_final_reccmp\otwin-match-candidates.dll -CandidateMapPath a\palette_brush_20260605_final_reccmp\otwin-match-candidates.map -CandidateSymbol "?OtCreateMainWindowSplitHeight_004035b0_20260605_ReccmpWip@MainWindowCreator_004035b0_20260605_Reccmp@@QAEXXZ" -DumpHex
```

Result: `Differences: 89 / 244`.

Focused disassembly diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000035b0 -Size 0x000000f4 -CandidatePath a\palette_brush_20260605_final_reccmp\otwin-match-candidates.dll -CandidateMapPath a\palette_brush_20260605_final_reccmp\otwin-match-candidates.map -CandidateSymbol "?OtCreateMainWindowSplitHeight_004035b0_20260605_ReccmpWip@MainWindowCreator_004035b0_20260605_Reccmp@@QAEXXZ"
```

Reccmp used a scratch artifact manifest because the real manifest still points
at `_OtPaletteBrushRefresh_000035b0_Wip`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\run-reccmp-report.ps1 -ManifestPath a\palette_brush_20260605_final_reccmp\palette_brush_reccmp_manifest.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -CandidatePath a\palette_brush_20260605_final_reccmp\otwin-match-candidates.dll -CandidateMapPath a\palette_brush_20260605_final_reccmp\otwin-match-candidates.map -OutputDirectory a\palette_brush_20260605_final_reccmp\reccmp -ReccmpPath $env:TEMP\otwin-tool-spike\reccmp-venv\Scripts\reccmp-reccmp.exe
```

Reccmp JSON:
`a\palette_brush_20260605_final_reccmp\reccmp\otmatch-reccmp-report.json`.

Default-disabled build check:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\palette_brush_20260605_disabled_check -DefaultOptimization /Od -SemanticOptimization /O1
```

`a\palette_brush_20260605_disabled_check\otwin-match-candidates.map` does not
contain the retained WIP symbol.

## Raw Diff Offsets

`0x8, 0x9, 0xa, 0xb, 0x17, 0x18, 0x19, 0x1a, 0x1f, 0x20, 0x21, 0x22, 0x25, 0x26, 0x27, 0x28, 0x31, 0x32, 0x33, 0x34, 0x4e, 0x4f, 0x50, 0x51, 0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f, 0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x90, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9e, 0x9f, 0xa0, 0xa1, 0xa2, 0xa4, 0xa5, 0xa6, 0xac, 0xad, 0xae, 0xaf, 0xc6, 0xc7, 0xc8, 0xc9, 0xcb, 0xcc, 0xcd, 0xce, 0xd2, 0xd3, 0xd4, 0xd5, 0xde, 0xdf, 0xe0, 0xe1, 0xe5, 0xe6, 0xe7, 0xe8`

No mask is proposed. Some groups are legal address-like bytes after instruction
shape closes: globals, strings, import operands, and direct call displacements.
The current candidate still contains non-maskable opcode, order, and stack-slot
drift in the rect-prep block.

## Non-Maskable Blocker

Original rect-prep block:

```asm
add dword ptr [esp+10h],eax
mov dword ptr [esp+1Ch],ebx
mov eax,dword ptr [esp+10h]
lea ebp,dword ptr [eax+edi*2+000001B8h]
xor edi,edi
lea eax,dword ptr [esp+14h]
mov dword ptr [esp+14h],edi
mov dword ptr [esp+18h],edi
push eax
mov dword ptr [esp+24h],ebp
push 43920Ch
call 00401110
```

Retained candidate block:

```asm
lea ebp,dword ptr [edi*2+000001B8h]
add dword ptr [esp+10h],eax
add ebp,dword ptr [esp+10h]
xor edi,edi
lea eax,dword ptr [esp+14h]
mov dword ptr [esp+1Ch],ebx
mov dword ptr [esp+14h],edi
push eax
mov dword ptr [esp+1Ch],edi
push <section>
mov dword ptr [esp+28h],ebp
call <placement helper>
```

The unresolved differences are structural:

- The candidate precomputes `frame_height * 2 + 0x1b8` before adding the second
  metric into `[esp+10]`; the original adds the metric first, stores width,
  reloads `[esp+10]` into `eax`, then emits one `lea ebp,[eax+edi*2+0x1b8]`.
- The candidate delays the width store until after the height partial is live;
  the original stores width immediately after the chrome-total add.
- The candidate delays `rect.y = 0` until after `push &rect`, so the store uses
  shifted `[esp+1c]`; the original writes `[esp+18]` before any argument push.
- The candidate stores `rect.height` after both call arguments have been pushed
  through shifted `[esp+28]`; the original stores it between `push &rect` and
  `push section` through shifted `[esp+24]`.

These are not legal mask candidates.

## Probe Summary

- Control body copied from the older WIP: `109 / 244` in the multi-probe TU
  because VC4 moved the cached `GetSystemMetrics` pointer out of `ebp`.
- Split-height body retained here: `89 / 244`.
- Height-argument-second body: `89 / 244`; no improvement over retained shape.
- Rect pointer alias: `92 / 244`.
- Rect-zero-before-height: `108 / 244`.
- Separate `window_height` stack-local frame: `198 / 244`; allocator changed
  state/get-metric/frame registers and broke the function broadly.
- Separate local with simple placement call: `197 / 244`.
- Register chrome-total reload: `89 / 244`; byte-identical residual set to the
  retained shape.
- Volatile chrome-total read: `109 / 244`; changed cached import register and
  hoisted the height partial earlier.
- Chrome-slot-as-final-height: `135 / 244`; fixed the first
  `add [esp+10]; mov [esp+1c]` order but mutated `[esp+10]`, changed the
  create-window tail, and did not close.
- Rect-height expression/copy variants: `131 / 244` and `134 / 244`; both
  fixed the early add/width order but stored or copied height too early and
  regressed the tail.

## Inputs Checked

`rg` found only function metrics/manifest references for `0x4035b0` under
`tools\ghidra\otwin32\output`; no focused decompile for this function was
present. Prior context came from the read-only 2026-06-03 WIP source and the
2026-06-03 / non-reccmp 2026-06-05 notes.
