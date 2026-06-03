# OtRecalculateGeneralStoreTotals 2026-06-02 Notes

## Target

- Manifest row: `OtRecalculateGeneralStoreTotals_00009560`
- Original: `Oregon32.exe` VA `0x00409560`, RVA `0x00009560`, size `0x14c` (`332` bytes)
- Current manifest symbol: `_OtRecalculateGeneralStoreTotals_00009560_Wip`
- Exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`
- Existing semantic placeholder: `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`
- New isolated WIP TU: `src/otwin/_recovery/trade/recalculate_general_store_totals_20260602_wip.cpp`

## Dossier

Ghidra output (`tools/ghidra/otwin32/output/seventh_graphics_decompile.c`) identifies
the function as:

```cpp
void FUN_00409560(HWND dialog)
```

Behavior:

- Reads seven general-store quantity edit controls, IDs `0x604..0x60a`.
- Computes line totals from `DAT_00439d08[index]` and route/store multiplier
  `*(short *)(DAT_0043a094 + 4)`.
- Treats item index `2` specially by multiplying the entered quantity by `20`
  before applying the scaled price.
- Formats each line total with `wvsprintfA(text, "%4d.%02d", args)` into the
  line-total controls `0x622..0x628`.
- Accumulates the grand total and writes it to control `0x62d`.

Callers from `function_neighborhood_3.txt`:

- `FUN_00407340` / `OtGeneralStoreDialogProc` at call site `0x00407907`
- `FUN_00408ca0` / `OtInitGeneralStoreDialog` at call site `0x00408d19`

Imports/direct calls in the original:

- `GetDlgItemInt`: `0x00409590`, `0x004095a5`
- `wvsprintfA`: `0x0040962c`, `0x00409686`
- `GetDlgItem`: `0x0040963f`, `0x00409697`
- `SetWindowTextA`: `0x00409646`, `0x0040969e`

## Trials

Built with:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-recalc9560 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260602_WIP=1
```

Best candidate:

- Symbol: `_OtRecalculateGeneralStoreTotals_00009560_20260602_StructWip`
- Candidate artifact: `artifacts\otmatch\vc40-recalc9560\otwin-match-candidates.dll`
- Candidate map: `artifacts\otmatch\vc40-recalc9560\otwin-match-candidates.map`
- Candidate RVA: `0x0004f2a0`
- Raw residual: `68 / 332`
- Mask-eligible residual: `48` bytes
- Non-mask hard residual: `20` bytes

Other tested symbols:

- `_OtRecalculateGeneralStoreTotals_00009560_20260602_GhidraWip`: `217 / 332`
- `_OtRecalculateGeneralStoreTotals_00009560_20260602_RegisterWip`: `286 / 332`
- `_OtRecalculateGeneralStoreTotals_00009560_20260602_InlineWip`: `259 / 332`
- `_OtRecalculateGeneralStoreTotals_00009560_20260602_LayoutWip`: `92 / 332`
- `_OtRecalculateGeneralStoreTotals_00009560_20260602_PointerFirstWip`: `109 / 332`
- `_OtRecalculateGeneralStoreTotals_00009560_20260602_MoneyFirstWip`: `78 / 332`
- `_OtRecalculateGeneralStoreTotals_00009560_20260602_TextRegisterWip`: `68 / 332`

## Legal Mask Ranges

For `_StructWip`, these byte ranges are relocation/IAT/global-address operands
only, after instruction shape matches:

- `0x32-0x35`: `GetDlgItemInt` IAT operand
- `0x47-0x4a`: `GetDlgItemInt` IAT operand
- `0x6a-0x6d`: `DAT_00439d08` price-table absolute address
- `0x70-0x73`: `DAT_0043a094` route/store descriptor pointer absolute address
- `0xc7-0xca`: currency format string absolute address
- `0xce-0xd1`: `wvsprintfA` IAT operand
- `0xe1-0xe4`: `GetDlgItem` IAT operand
- `0xe8-0xeb`: `SetWindowTextA` IAT operand
- `0x121-0x124`: currency format string absolute address
- `0x128-0x12b`: `wvsprintfA` IAT operand
- `0x139-0x13c`: `GetDlgItem` IAT operand
- `0x140-0x143`: `SetWindowTextA` IAT operand

## Hard Blockers

The remaining `20` bytes are real instruction-shape drift:

- `0x8d-0x90`: original `8d 44 24 1c` (`lea eax,[esp+1c]`) vs candidate
  `83 c3 04 47` (`add ebx,4; inc edi`). VC4 schedules the pointer/index
  increments before materializing the text-buffer address.
- `0x96-0x9a`: original reaches `add ebx,4; inc edi; c7 ...` here; candidate
  has already advanced the loop registers and starts a direct stack clear.
- `0x9e-0xa2`: original clears through `eax` with `c7 40 04 ...`; candidate
  emits direct `[esp+20]` stack clear bytes.
- `0xa6-0xa9`: original clears through `eax` with `c6 40 08 00`; candidate
  emits direct `[esp+24]` stack clear bytes.
- `0xed` and `0xf5`: original uses `eax` for the loop-end address
  (`lea eax,[esp+48]; cmp ebx,eax`); candidate uses `ecx`
  (`lea ecx,[esp+48]; cmp ebx,ecx`).

No promotion was made. The TU remains disabled by default.
