# OtRecalculateGeneralStoreTotals 2026-06-03 Notes

## Target

- Manifest row: `OtRecalculateGeneralStoreTotals_00009560`
- Original: `Oregon32.exe` VA `0x00409560`, RVA `0x00009560`, size `0x14c` (`332` bytes)
- Current manifest symbol: `_OtRecalculateGeneralStoreTotals_00009560_Wip`
- Prior notes: `docs/recovery/trade/recalculate_general_store_totals_2026_06_02_notes.md`
- New isolated WIP TU: `src/otwin/_recovery/trade/recalculate_general_store_totals_20260603_wip.cpp`
- Enable probes with `OTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260603_PROBES=1`; default is `0`.

## Baseline

Baseline build with no new probe macros:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\rgst0 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Manifest summary against `artifacts\otmatch\rgst0` reproduced the expected
dirty-WIP baseline: `170/856` function failures, including
`OtRecalculateGeneralStoreTotals_00009560`.

After adding the default-disabled WIP TU, a no-macro rebuild into
`artifacts\otmatch\rgst5` compiled successfully but reported `171/856`.
The extra failure is `write_char`, consistent with the known blank-RVA
reanchor sensitivity when adding/removing candidate source objects. No
manifest or reanchor edit was made in this pass because the requested write
scope excludes `tools/otmatch/functions.vc40-real-cpp.csv`.

## Current Best Candidate

Best 2026-06-03 probe:

- Symbol: `_OtRecalculateGeneralStoreTotals_00009560_20260603_RegisterDivisorWip`
- Artifact: `artifacts\otmatch\rgst4\otwin-match-candidates.dll`
- Map: `artifacts\otmatch\rgst4\otwin-match-candidates.map`
- Candidate RVA: `0x0004f870`
- Raw residual: `68 / 332`
- Mask-eligible residual: `48` bytes
- Non-mask hard residual: `20` bytes

Build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\rgst4 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260603_PROBES=1
```

Diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x9560 -Size 0x14c `
  -CandidatePath artifacts\otmatch\rgst4\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\rgst4\otwin-match-candidates.map `
  -CandidateSymbol _OtRecalculateGeneralStoreTotals_00009560_20260603_RegisterDivisorWip `
  -ContextBytes 0x0
```

Raw diff offsets:

```text
0x32, 0x33, 0x34, 0x35, 0x47, 0x48, 0x49, 0x4a,
0x6a, 0x6b, 0x6c, 0x6d, 0x70, 0x71, 0x72, 0x73,
0x8d, 0x8e, 0x8f, 0x90, 0x96, 0x97, 0x98, 0x99,
0x9a, 0x9e, 0x9f, 0xa0, 0xa1, 0xa2, 0xa6, 0xa7,
0xa8, 0xa9, 0xc7, 0xc8, 0xc9, 0xca, 0xce, 0xcf,
0xd0, 0xd1, 0xe1, 0xe2, 0xe3, 0xe4, 0xe8, 0xe9,
0xea, 0xeb, 0xed, 0xf5, 0x121, 0x122, 0x123,
0x124, 0x128, 0x129, 0x12a, 0x12b, 0x139, 0x13a,
0x13b, 0x13c, 0x140, 0x141, 0x142, 0x143
```

## Legal Mask Ranges

These ranges are legal relocation/IAT/global-address operands after the
instruction shape matches:

- `0x32-0x35`: `GetDlgItemInt` IAT operand
- `0x47-0x4a`: `GetDlgItemInt` IAT operand
- `0x6a-0x6d`: general-store price-table global displacement
- `0x70-0x73`: active route/store descriptor global displacement
- `0xc7-0xca`: currency format string address
- `0xce-0xd1`: `wvsprintfA` IAT operand
- `0xe1-0xe4`: `GetDlgItem` IAT operand
- `0xe8-0xeb`: `SetWindowTextA` IAT operand
- `0x121-0x124`: currency format string address
- `0x128-0x12b`: `wvsprintfA` IAT operand
- `0x139-0x13c`: `GetDlgItem` IAT operand
- `0x140-0x143`: `SetWindowTextA` IAT operand

## Hard Blockers

The remaining `20` bytes are not maskable. They are instruction schedule and
register-selection differences in the loop body:

- `0x8d-0x90`: original emits `lea eax,[esp+1c]`; candidate emits
  `add ebx,4; inc edi`.
- `0x96-0x9a`: original reaches `add ebx,4; inc edi; c7 00...`; candidate
  begins the direct `[esp+1c]` clear.
- `0x9e-0xa2`: original clears through `eax` with `c7 40 04 ...`; candidate
  clears direct `[esp+20]`.
- `0xa6-0xa9`: original clears through `eax` with `c6 40 08 00`; candidate
  clears direct `[esp+24]`.
- `0xed`: original computes the loop-end address in `eax`
  (`lea eax,[esp+48]`); candidate uses `ecx`.
- `0xf5`: original compares `ebx,eax`; candidate compares `ebx,ecx`.

This means the best candidate is not promotable. Masking these bytes would
hide real instruction-shape drift, not relocation or import-address drift.

## Probe Results

Prior 2026-06-02 results reproduced under `artifacts\otmatch\rgst1`:

```text
_OtRecalculateGeneralStoreTotals_00009560_20260602_GhidraWip        217/332
_OtRecalculateGeneralStoreTotals_00009560_20260602_RegisterWip     286/332
_OtRecalculateGeneralStoreTotals_00009560_20260602_InlineWip       259/332
_OtRecalculateGeneralStoreTotals_00009560_20260602_LayoutWip        92/332
_OtRecalculateGeneralStoreTotals_00009560_20260602_PointerFirstWip 109/332
_OtRecalculateGeneralStoreTotals_00009560_20260602_MoneyFirstWip    78/332
_OtRecalculateGeneralStoreTotals_00009560_20260602_StructWip        68/332
_OtRecalculateGeneralStoreTotals_00009560_20260602_TextRegisterWip  68/332
```

New 2026-06-03 source-shape probes:

```text
_OtRecalculateGeneralStoreTotals_00009560_20260603_RegisterDivisorWip     68/332
_OtRecalculateGeneralStoreTotals_00009560_20260603_PlainDivisorWip        68/332
_OtRecalculateGeneralStoreTotals_00009560_20260603_LateIndexWip           79/332
_OtRecalculateGeneralStoreTotals_00009560_20260603_CharClearWip          195/332
_OtRecalculateGeneralStoreTotals_00009560_20260603_TextWordsWip           68/332
_OtRecalculateGeneralStoreTotals_00009560_20260603_InlineClearWip         68/332
_OtRecalculateGeneralStoreTotals_00009560_20260603_InlineClearDivisorWip  68/332
_OtRecalculateGeneralStoreTotals_00009560_20260603_ScratchPointerWip      68/332
_OtRecalculateGeneralStoreTotals_00009560_20260603_DefaultOptWip         322/332
_OtRecalculateGeneralStoreTotals_00009560_20260603_SizeOptWip            322/332
```

No-edit C2 flag spike against `RegisterDivisorWip`:

```text
/d2norecy   68/332
/d2norisc   68/332
/d2noimmreg 68/332
/d2nosched  68/332
/d2noforder 68/332
/d2sched0   68/332
/d2sched1   68/332
```

Conclusion: the readable C++ shape is stable at the same `68/332` plateau as
the 2026-06-02 `StructWip`/`TextRegisterWip` candidates. The remaining hard
bytes are the loop text-clear schedule and loop-end-address register choice.

## 2026-06-04 Continuation

Scope was limited to
`src/otwin/_recovery/trade/recalculate_general_store_totals_20260603_wip.cpp`
and this note. No manifest, backlog, generated scaffold, or product TU edits
were made.

Retained default-disabled probes added under the existing
`OTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260603_PROBES` gate:

```text
_OtRecalculateGeneralStoreTotals_00009560_20260604_MoneyBaseTextWip
_OtRecalculateGeneralStoreTotals_00009560_20260604_TextIntPointerWip
_OtRecalculateGeneralStoreTotals_00009560_20260604_VoidTextPointerWip
_OtRecalculateGeneralStoreTotals_00009560_20260604_CommaClearWip
```

These variants tested whether VC4 would stop folding the scratch text pointer
into direct stack stores when the source forms the address as `scratch.money+2`,
as an `int*`, as a `void*`, or through a comma-expression clear.

Probe build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\storetotals_codex_20260604_probe3 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260603_PROBES=1
```

Results against `a\storetotals_codex_20260604_probe3`:

```text
_OtRecalculateGeneralStoreTotals_00009560_20260603_RegisterDivisorWip  68/332
_OtRecalculateGeneralStoreTotals_00009560_20260604_MoneyBaseTextWip    68/332
_OtRecalculateGeneralStoreTotals_00009560_20260604_TextIntPointerWip   68/332
_OtRecalculateGeneralStoreTotals_00009560_20260604_VoidTextPointerWip  68/332
_OtRecalculateGeneralStoreTotals_00009560_20260604_CommaClearWip       68/332
```

The raw diff offsets for the representative retained probe
`_OtRecalculateGeneralStoreTotals_00009560_20260604_CommaClearWip` are unchanged:

```text
0x32, 0x33, 0x34, 0x35, 0x47, 0x48, 0x49, 0x4a,
0x6a, 0x6b, 0x6c, 0x6d, 0x70, 0x71, 0x72, 0x73,
0x8d, 0x8e, 0x8f, 0x90, 0x96, 0x97, 0x98, 0x99,
0x9a, 0x9e, 0x9f, 0xa0, 0xa1, 0xa2, 0xa6, 0xa7,
0xa8, 0xa9, 0xc7, 0xc8, 0xc9, 0xca, 0xce, 0xcf,
0xd0, 0xd1, 0xe1, 0xe2, 0xe3, 0xe4, 0xe8, 0xe9,
0xea, 0xeb, 0xed, 0xf5, 0x121, 0x122, 0x123,
0x124, 0x128, 0x129, 0x12a, 0x12b, 0x139, 0x13a,
0x13b, 0x13c, 0x140, 0x141, 0x142, 0x143
```

The same legal mask ranges from the 2026-06-03 best candidate still apply:

```text
0x32-0x35   GetDlgItemInt IAT operand
0x47-0x4a   GetDlgItemInt IAT operand
0x6a-0x6d   general-store price-table global displacement
0x70-0x73   active route/store descriptor global displacement
0xc7-0xca   currency format string address
0xce-0xd1   wvsprintfA IAT operand
0xe1-0xe4   GetDlgItem IAT operand
0xe8-0xeb   SetWindowTextA IAT operand
0x121-0x124 currency format string address
0x128-0x12b wvsprintfA IAT operand
0x139-0x13c GetDlgItem IAT operand
0x140-0x143 SetWindowTextA IAT operand
```

The remaining `20` bytes are still non-maskable:

- `0x8d-0x90`: original emits `lea eax,[esp+1c]`; retained probes emit
  `add ebx,4; inc edi`.
- `0x96-0x9a`: original has the pointer/index increments before the clear;
  retained probes start the direct stack clear sequence.
- `0x9e-0xa2`: original clears via `eax` with `c7 40 04 ...`; retained probes
  clear direct `[esp+20]`.
- `0xa6-0xa9`: original clears via `eax` with `c6 40 08 00`; retained probes
  clear direct `[esp+24]`.
- `0xed` and `0xf5`: original computes the loop-end address in `eax` and
  compares `ebx,eax`; retained probes use `ecx`.

Regressing probes were removed from the WIP file:

```text
_OtRecalculateGeneralStoreTotals_00009560_20260604_MemsetWip       319/332
_OtRecalculateGeneralStoreTotals_00009560_20260604_TextAddressWip  225/332
```

Additional checks:

- Global `/Oa` probe in `a\storetotals_codex_20260604_oa`: retained 68-byte
  candidates stayed at `68/332`.
- A whole-image `/d2norecy /d2noimmreg` attempt could not be used as a valid
  verification because the global link failed with `LNK1141`.
- A forced single-object `/d2norecy /d2noimmreg` spike in
  `a\storetotals_codex_20260604_single_d2combo` compiled but regressed
  `_OtRecalculateGeneralStoreTotals_00009560_20260603_RegisterDivisorWip` to
  `260/332`, so the combo is not a promising per-function closure lead.
- A no-probe full build to `a\storetotals_codex_20260604_default` compiled this
  TU with probes disabled, then the current whole-image link failed with
  `LNK1141`. This was after the source compile phase and does not identify a
  syntax failure in the default-disabled WIP file.

Conclusion for 2026-06-04: no semantic closure. The best readable source shape
remains `68/332` raw with `48` legal relocation/IAT/address bytes and `20`
non-maskable instruction-schedule/register bytes. No naked-asm or hybrid
closure was added.
