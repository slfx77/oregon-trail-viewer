# OtRecalculateGeneralStoreTotals_00009560 reccmp notes - 2026-06-05

Target: `OtRecalculateGeneralStoreTotals_00009560`, Oregon32.exe RVA
`0x00009560`, size `0x14c`.

Current shared baseline was left untouched:

- Candidate artifact baseline: `a\command_latch_product_promote_probe1`
- Residual dashboard: `artifacts\otmatch\vc40\wip-residuals-current-20260605-command-latch`
- Reccmp report: `artifacts\otmatch\vc40\reccmp-wip-current-20260605-command-latch`
- Current manifest symbol: `_OtRecalculateGeneralStoreTotals_00009560_Wip`
  at candidate RVA `0x00050830`, `326 / 332` differing bytes.

## Owned source

Owned probe TU:
`src\otwin\_recovery\trade\recalculate_general_store_totals_20260605_reccmp_wip.cpp`

The TU is default-disabled behind:
`OTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260605_RECCMP_PROBES`

Best preserved candidate source:
`_OtRecalculateGeneralStoreTotals_00009560_20260605_TextRelativeLimitWip`

The probe keeps the recovered general-store total loop semantic shape and tries
to express the loop limit as a text-buffer-relative address, matching the
original stack aliasing better than the manifest WIP. It did not improve past
the existing 68-byte plateau.

## Build and probe results

Build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\recalculate_store_totals_probe1 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260605_RECCMP_PROBES=1
```

Build completed and produced:
`a\recalculate_store_totals_probe1\otwin-match-candidates.dll`

Probe byte diffs:

- `_OtRecalculateGeneralStoreTotals_00009560_20260605_TextAddressRegisterWip`:
  candidate RVA `0x00052890`, `233 / 332`
- `_OtRecalculateGeneralStoreTotals_00009560_20260605_TextAddressClearOnlyWip`:
  candidate RVA `0x000529e0`, `160 / 332`
- `_OtRecalculateGeneralStoreTotals_00009560_20260605_TextRelativeLimitWip`:
  candidate RVA `0x00052b30`, `68 / 332`
- `_OtRecalculateGeneralStoreTotals_00009560_20260605_TextAddressRelativeLimitWip`:
  candidate RVA `0x00052c80`, `218 / 332`

Best byte diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x9560 -Size 0x14c -CandidatePath a\recalculate_store_totals_probe1\otwin-match-candidates.dll -CandidateMapPath a\recalculate_store_totals_probe1\otwin-match-candidates.map -CandidateSymbol _OtRecalculateGeneralStoreTotals_00009560_20260605_TextRelativeLimitWip -DumpHex
```

Raw byte diff artifact:
`a\recalculate_store_totals_probe1\TextRelativeLimit_diff_bytes.txt`

Raw byte diff summary:

```text
Original RVA:  0x00009560
Candidate RVA: 0x00052b30
Size:          332 bytes
Differences:   68 / 332

All diff offsets: 0x32, 0x33, 0x34, 0x35, 0x47, 0x48, 0x49, 0x4a, 0x6a, 0x6b, 0x6c, 0x6d, 0x70, 0x71, 0x72, 0x73, 0x8d, 0x8e, 0x8f, 0x90, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9e, 0x9f, 0xa0, 0xa1, 0xa2, 0xa6, 0xa7, 0xa8, 0xa9, 0xc7, 0xc8, 0xc9, 0xca, 0xce, 0xcf, 0xd0, 0xd1, 0xe1, 0xe2, 0xe3, 0xe4, 0xe8, 0xe9, 0xea, 0xeb, 0xed, 0xf5, 0x121, 0x122, 0x123, 0x124, 0x128, 0x129, 0x12a, 0x12b, 0x139, 0x13a, 0x13b, 0x13c, 0x140, 0x141, 0x142, 0x143
```

Disassembly command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x9560 -Size 0x14c -CandidatePath a\recalculate_store_totals_probe1\otwin-match-candidates.dll -CandidateMapPath a\recalculate_store_totals_probe1\otwin-match-candidates.map -CandidateSymbol _OtRecalculateGeneralStoreTotals_00009560_20260605_TextRelativeLimitWip -CandidateObjectDirectory a\recalculate_store_totals_probe1 -DumpHex
```

Disassembly artifact:
`a\recalculate_store_totals_probe1\TextRelativeLimit_diff_disasm.txt`

## Reccmp

Scratch manifest:
`a\recalculate_store_totals_probe1\reccmp_text_relative_manifest.csv`

Command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\run-reccmp-report.ps1 -ManifestPath a\recalculate_store_totals_probe1\reccmp_text_relative_manifest.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -CandidatePath a\recalculate_store_totals_probe1\otwin-match-candidates.dll -CandidatePdbPath a\recalculate_store_totals_probe1\otwin-match-candidates.pdb -CandidateMapPath a\recalculate_store_totals_probe1\otwin-match-candidates.map -OutputDirectory a\recalculate_store_totals_probe1\reccmp_text_relative -Program Oregon32.exe -FullJson -ReccmpPath .venv-reccmp\Scripts\reccmp-reccmp.exe
```

Report artifacts:

- `a\recalculate_store_totals_probe1\reccmp_text_relative\otmatch-reccmp-report.json`
- `a\recalculate_store_totals_probe1\reccmp_text_relative\otmatch-reccmp-report.html`
- `a\recalculate_store_totals_probe1\reccmp_text_relative\otmatch-reccmp-selection.csv`
- `a\recalculate_store_totals_probe1\reccmp_text_relative\otmatch-reccmp-summary.txt`

JSON result:

```text
name: _OtRecalculateGeneralStoreTotals_00009560_20260605_TextRelativeLimitWip
address: 0x409560
recomp: 0x10052b30
matching: 0.9014084507042254
```

## Legal mask candidates

These 48 bytes are mask-eligible relocation or address operands:

- `0x32-0x35`, `0x47-0x4a`: `GetDlgItemInt` IAT operands.
- `0x6a-0x6d`: general-store price table absolute operand.
- `0x70-0x73`: `DAT_0043a094` absolute operand.
- `0xc7-0xca`, `0x121-0x124`: `"%4d.%02d"` format-string push operands.
- `0xce-0xd1`, `0x128-0x12b`: `wvsprintfA` IAT operands.
- `0xe1-0xe4`, `0x139-0x13c`: `GetDlgItem` IAT operands.
- `0xe8-0xeb`, `0x140-0x143`: `SetWindowTextA` IAT operands.

These are legal mask ranges because they are expected candidate-image
relocations or locally owned stand-in data addresses, not code-shape drift.

## Non-maskable blocker

The remaining 20 bytes are instruction/register differences and should not be
masked:

- `0x8d-0x90`: original emits `lea eax,[esp+1Ch]`; candidate has
  `add ebx,4` / `inc edi` in those bytes.
- `0x96-0x9a`: original has `add ebx,4`, `inc edi`, then begins the clear
  through `[eax]`; candidate begins a direct `[esp+1Ch]` clear.
- `0x9e-0xa2`: original clears `[eax+4]`; candidate clears `[esp+20h]`.
- `0xa6-0xa9`: original clears byte `[eax+8]`; candidate clears
  `[esp+24h]`.
- `0xed`: original loop-limit address uses `lea eax,[esp+48h]`; candidate
  uses `lea ecx,[esp+48h]`.
- `0xf5`: original compares `cmp ebx,eax`; candidate compares `cmp ebx,ecx`.

Reccmp shows the same hard shape: the original materializes the text-buffer
address in `eax` before loading divisor `ecx`, clears through `eax`, then reuses
`eax` for the loop-limit compare. The candidate moves `add ebx` / `inc edi`
earlier, clears the text buffer with direct stack operands, and keeps the
loop-limit address in `ecx`.

This is not mask-valid. Masking the remaining bytes would hide instruction
selection, instruction order, and register allocation drift.

## Default-disabled verification

Command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\recalculate_store_totals_disabled_check -DefaultOptimization /Od -SemanticOptimization /O1
Select-String -Path a\recalculate_store_totals_disabled_check\otwin-match-candidates.map -Pattern 'OtRecalculateGeneralStoreTotals_00009560_20260605_Text'
Select-String -Path a\recalculate_store_totals_disabled_check\otwin-match-candidates.map -Pattern 'g_generalStorePriceTable_00409560_20260605|g_storeCurrencyFormat_00409560_20260605'
```

Output:

```text
Build completed.
No matches for the 20260605 probe functions or probe globals in the default-disabled map.
```

## Status

Blocked. Best preserved candidate is
`_OtRecalculateGeneralStoreTotals_00009560_20260605_TextRelativeLimitWip`
under `a\recalculate_store_totals_probe1`, but it remains `68 / 332` with 20
non-maskable bytes after the 48 legal address masks.

No manifest, backlog, exact generated, product-tree shim, or shared tool edits
were made for this target.
