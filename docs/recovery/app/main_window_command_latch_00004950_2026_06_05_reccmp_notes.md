# Main Window Command Latch Reccmp Pass - 2026-06-05

Target: `FUN_00404950_00004950` / `OtMainWindowCommandLatch`

- Program: `Oregon32.exe`
- Original VA/RVA: `0x00404950` / `0x00004950`
- Size: `0x00000111` bytes
- Current manifest row remains unchanged and still points at `_OtMainWindowCommandLatch_00004950_Wip`.

## Result

Legal-mask-only source candidate found in the default-disabled WIP TU:

- Source: `src\otwin\_recovery\app\main_window_command_latch_20260605_reccmp_wip.cpp`
- Enable macro: `OTWIN_ENABLE_MAIN_WINDOW_COMMAND_LATCH_20260605_RECCMP`
- Symbol: `_OtMainWindowCommandLatch_00004950_ProductPf_20260605_ReccmpWip`
- Final artifact: `a\main_window_command_latch_20260605_reccmp_final\otwin-match-candidates.dll`
- Final map: `a\main_window_command_latch_20260605_reccmp_final\otwin-match-candidates.map`
- Candidate RVA: `0x00038640`
- Raw byte diff: `60 / 273`
- Masked scratch match: `All function ranges matched: 1/1`
- reccmp: `88.51%` similar, `0` aligned functions

The direct WinAPI import source shape closes the three prior non-maskable
scheduling blocks:

- Open-failure `FatalAppExitA`: `push message; mov ebx,[FatalAppExitA]; push 0; call ebx`.
- First `SetBkMode`: `push 1; mov edi,[SetBkMode]; push esi; call edi`.
- First `TextOutA`: `push 0x0c; mov ebx,[TextOutA]; push "Licensed to:"; ...`.

No product TU, exact scaffold, manifest, backlog, or shared tool edits were made.

## Verification

Focused build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\main_window_command_latch_20260605_reccmp_final -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_MAIN_WINDOW_COMMAND_LATCH_20260605_RECCMP=1
```

Artifacts:

- Byte diff: `a\main_window_command_latch_20260605_reccmp_final_diff_bytes.txt`
- Disasm diff: `a\main_window_command_latch_20260605_reccmp_final_diff_disasm.txt`
- Scratch mask manifest: `a\main_window_command_latch_20260605_reccmp_final_mask_manifest.csv`
- Masked match output: `a\main_window_command_latch_20260605_reccmp_final_mask_match.txt`
- reccmp HTML: `a\main_window_command_latch_20260605_reccmp_final\reccmp\otmatch-reccmp-report.html`
- reccmp JSON: `a\main_window_command_latch_20260605_reccmp_final\reccmp\otmatch-reccmp-report.json`
- reccmp selection: `a\main_window_command_latch_20260605_reccmp_final\reccmp\otmatch-reccmp-selection.csv`
- Default-disabled build check:
  `a\main_window_command_latch_20260605_reccmp_disabled_check\otwin-match-candidates.map`
  does not contain `_OtMainWindowCommandLatch_00004950_ProductPf_20260605_ReccmpWip`.

Masked match command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath a\main_window_command_latch_20260605_reccmp_final_mask_manifest.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath a\main_window_command_latch_20260605_reccmp_final\otwin-match-candidates.dll -CandidateMapPath a\main_window_command_latch_20260605_reccmp_final\otwin-match-candidates.map -CandidateLcmtPath a\main_window_command_latch_20260605_reccmp_final\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath a\main_window_command_latch_20260605_reccmp_final\otwin-match-candidates-lcmt.map -CandidateDllcrtPath a\main_window_command_latch_20260605_reccmp_final\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath a\main_window_command_latch_20260605_reccmp_final\otwin-match-candidates-dllcrt.map -SummaryOnly
```

Result:

```text
All function ranges matched: 1/1
  match: 1
```

## Raw Diff Offsets

`0xc, 0xd, 0xe, 0xf, 0x11, 0x12, 0x13, 0x14, 0x16, 0x17, 0x18, 0x24, 0x25, 0x26, 0x27, 0x2a, 0x2b, 0x2c, 0x2d, 0x36, 0x37, 0x38, 0x39, 0x48, 0x49, 0x4a, 0x55, 0x56, 0x57, 0x5d, 0x5e, 0x5f, 0x60, 0x67, 0x68, 0x69, 0x90, 0x91, 0x92, 0x93, 0xa4, 0xa5, 0xa6, 0xa7, 0xad, 0xae, 0xaf, 0xb0, 0xb5, 0xb6, 0xb7, 0xb8, 0xc8, 0xc9, 0xca, 0xcb, 0xcd, 0xce, 0xcf, 0xd0`

## Legal Mask Ranges

Proposed scratch mask:

`0xc-0xf 0x11-0x14 0x16-0x19 0x24-0x27 0x2a-0x2d 0x36-0x39 0x48-0x4b 0x55-0x58 0x5d-0x60 0x67-0x6a 0x90-0x93 0xa4-0xa7 0xad-0xb0 0xb5-0xb8 0xc8-0xcb 0xcd-0xd0`

- `0x0c-0x0f`: relocated `"rb"` string address.
- `0x11-0x14`: relocated `"product.pf"` string address.
- `0x16-0x19`: direct `rel32` call displacement to `_fsopen`.
- `0x24-0x27`: relocated open-failure string address.
- `0x2a-0x2d`: `FatalAppExitA` import operand in the open-failure path.
- `0x36-0x39`: `FatalAppExitA` import operand in the non-open-failure path.
- `0x48-0x4b`: direct `rel32` call displacement to `fread`.
- `0x55-0x58`: direct `rel32` call displacement to the first `fclose`.
- `0x5d-0x60`: relocated read-failure string address.
- `0x67-0x6a`: direct `rel32` call displacement to the second `fclose`.
- `0x90-0x93`: relocated product-identification failure string address.
- `0xa4-0xa7`: `SetTextColor` import operand.
- `0xad-0xb0`: `SetTextAlign` import operand.
- `0xb5-0xb8`: `SetBkMode` import operand; opcode and push/load schedule match.
- `0xc8-0xcb`: `TextOutA` import operand; opcode and push/load schedule match.
- `0xcd-0xd0`: relocated `"Licensed to:"` string address.

The mask covers whole address operands even where one byte happened to match in
this link. No opcode, register, branch, stack-layout, immediate constant, or
instruction-order bytes are masked.

## Probe Summary

- Prior 2026-06-04 pointer-cache shape, copied to the 2026-06-05 TU:
  `71 / 273` in `a\main_window_command_latch_20260605_reccmp_baseline`.
- Target-scoped baseline reccmp:
  `a\main_window_command_latch_20260605_reccmp_baseline\reccmp\otmatch-reccmp-report.html`,
  `83.91%` similar.
- Direct GDI imports with pointer-cached `FatalAppExitA`: `63 / 273`, but the
  open-failure `FatalAppExitA` order remained hard.
- Direct imports for `FatalAppExitA`, `SetBkMode`, and `TextOutA`: `60 / 273`
  and mask-valid; promoted into the final default-disabled WIP symbol.
