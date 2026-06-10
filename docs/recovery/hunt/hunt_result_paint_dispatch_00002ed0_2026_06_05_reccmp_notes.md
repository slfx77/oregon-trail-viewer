# FUN_00402ed0 / OtHuntResultPaintDispatch reccmp WIP

Date: 2026-06-05

## Scope

- Manifest row: `FUN_00402ed0_00002ed0`
- Original PE: `Oregon32.exe`
- RVA: `0x00002ed0` (`0x00402ed0` VA)
- Size: `0x000000e9` / 233 bytes
- Current accepted manifest candidate: `_OtHuntResultPaintDispatch_00002ed0_Wip`
- Assigned WIP source:
  `src/otwin/_recovery/hunt/hunt_result_paint_dispatch_00002ed0_20260605_reccmp_wip.cpp`

The current accepted symbol name is stale. Prior Ghidra output at
`a/hunt_result_paint_dispatch_20260605_ghidra/decompile_00402ed0.c` and the
focused disassembly identify this RVA as the application message pump:

- `GetMessageA(&message, 0, 0, 0)`
- `TranslateAcceleratorA(message.hwnd, DAT_004390b4, &message)`
- modeless dialog filtering through `DAT_004390c8`, `DAT_004390cc`,
  and `DAT_004390d0`
- `TranslateMessage(&message)`
- `DispatchMessageA(&message)`
- return `message.wParam`

## Best Candidate

- Symbol: `_OtRunApplicationMessagePump_00002ed0_20260605_ReccmpWip`
- Artifact dir: `a/hunt_result_paint_20260605_reccmp_p4`
- Candidate DLL: `a/hunt_result_paint_20260605_reccmp_p4/otwin-match-candidates.dll`
- Candidate MAP: `a/hunt_result_paint_20260605_reccmp_p4/otwin-match-candidates.map`
- Candidate PDB: `a/hunt_result_paint_20260605_reccmp_p4/otwin-match-candidates.pdb`
- Candidate object:
  `a/hunt_result_paint_20260605_reccmp_p4/src_otwin__recovery_hunt_hunt_result_paint_dispatch_00002ed0_20260605_reccmp_wip.obj`
- Candidate RVA: `0x00045dd0`
- Raw byte diff: `82 / 233`
- reccmp similarity: `85.55%`

The WIP uses a TU-local accelerator-global stand-in
`DAT_004390b4_00402ed0_20260605_Reccmp` because another active recovery TU
already defines `_DAT_004390b4` in the full candidate link. This preserves the
same load-instruction class for byte comparison; the operand remains a legal
data-address mask candidate.

## Legal Mask Analysis

Legal decimal byte-offset mask ranges for this candidate:

`17-20 36-39 41-44 47-50 53-56 70-73 77-80 88-91 95-98 112-115 123-126 130-133 147-150 159-162 191-194`

Justification:

- `17-20`: `GetMessageA` IAT pointer loaded into `ebp`.
- `36-39`: `IsDialogMessageA` IAT pointer loaded into `esi`.
- `41-44`: accelerator global operand, using the local WIP stand-in for
  original `DAT_004390b4`.
- `47-50`: `TranslateMessage` IAT pointer loaded into `edi`.
- `53-56`: `IsWindow` IAT pointer loaded into `ebx`.
- `70-73`: `TranslateAcceleratorA` IAT call operand.
- `77-80` and `88-91`: first modeless dialog global `DAT_004390c8`.
- `95-98`, `112-115`, and `123-126`: second modeless dialog global
  `DAT_004390cc`.
- `130-133`, `147-150`, and `159-162`: third modeless dialog global
  `DAT_004390d0`.
- `191-194`: `DispatchMessageA` IAT call operand.

After those legal address masks, 22 non-maskable bytes remain:

`0x1e, 0xd2, 0xd3, 0xd4, 0xd5, 0xd6, 0xd7, 0xd8, 0xd9, 0xda, 0xdd, 0xde, 0xdf, 0xe0, 0xe1, 0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8`

## Blocker

The latch source shape fixes the earlier setup-order blocker:

```asm
mov esi, [IsDialogMessageA]
mov eax, [accelerator global]
mov edi, [TranslateMessage]
mov ebx, [IsWindow]
```

The remaining non-maskable drift is the loop tail. Original:

```asm
call ebp
test eax,eax
mov eax,[DAT_004390b4]
jne loop_top
```

Candidate:

```asm
call ebp
test eax,eax
je exit
mov eax,[accelerator global]
jmp loop_top
```

That expands the tail by one byte, changes the initial `je` target byte at
offset `0x1e`, shifts the epilogue, and prevents masking the tail accelerator
operand because the instruction stream is no longer aligned there. This is real
branch-shape drift, not a relocation/IAT residual.

## Probes

- `p0`: declaring `DAT_004390b4` external avoided a duplicate definition but
  changed VC4 argument setup; `_ReccmpWip` regressed to `202 / 233`.
- `p1`/`p2`: local accelerator stand-in restored the intended setup shape.
  Latch forms measured `82 / 233`.
- `p2`/`p3`: local `message_present` tail-reload probes enlarged or reshaped
  the frame/register assignment and regressed to `207 / 233`.
- `p4`: trimmed final default-disabled WIP to the best latch body only;
  `_OtRunApplicationMessagePump_00002ed0_20260605_ReccmpWip` remains
  `82 / 233`, reccmp `85.55%`.

## Commands

Focused build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\hunt_result_paint_20260605_reccmp_p4 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_HUNT_RESULT_PAINT_DISPATCH_00002ED0_20260605_RECCMP_WIP=1
```

Focused diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00002ed0 -Size 0xe9 -CandidatePath a\hunt_result_paint_20260605_reccmp_p4\otwin-match-candidates.dll -CandidateMapPath a\hunt_result_paint_20260605_reccmp_p4\otwin-match-candidates.map -CandidateSymbol _OtRunApplicationMessagePump_00002ed0_20260605_ReccmpWip
```

reccmp used a synthetic annotation under
`a/hunt_result_paint_20260605_reccmp_p4/reccmp_synth/annotations` and did not
touch the shared manifest.

## Conclusion

Not promotable. The best current source-readable, default-disabled candidate is
blocked by the non-maskable loop-tail branch expansion above.
