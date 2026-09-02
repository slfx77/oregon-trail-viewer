# OtValidateTradeSelectionAndOpenOfferDialog_0000eb20

> Historical recovery-probe record. The Product dependencies were recovered
> and the ownership issues below were resolved on 2026-09-02; see
> `docs/recovery/trail/validate_trade_selection_open_offer_2026_09_02_notes.md`.

Target: Oregon32.exe RVA `0x0000eb20`, size `0x102`.

Candidate file:
`src/otwin/_recovery/river/validate_trade_selection_open_offer_20260602_wip.cpp`

Candidate symbol:
`_OtValidateTradeSelectionAndOpenOfferDialog_0000eb20_RiverWip`

The candidate is default-disabled behind
`OTWIN_ENABLE_VALIDATE_TRADE_SELECTION_OPEN_OFFER_WIP` so the normal link order
does not move. Enable it only for this probe:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_VALIDATE_TRADE_SELECTION_OPEN_OFFER_WIP=1
```

Diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0000eb20 -Size 0x102 `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateSymbol _OtValidateTradeSelectionAndOpenOfferDialog_0000eb20_RiverWip `
  -DumpHex
```

Result: `51 / 258` raw byte differences, all mask-eligible. No instruction
shape residual remains.

Proposed mask ranges, in manifest decimal-offset format:

```text
16-19 30-33 46-49 60-63 96-99 124-127 159-162 179-182 184-187 197-200 217-220 222-225 228-231
```

Mask legality:

- `16-19`: `GetWindowLongA` IAT operand.
- `30-33`: `GetDlgItem` IAT pointer-load operand.
- `46-49`: `GetWindowTextA` IAT pointer-load operand.
- `60-63`: direct-call displacement to the accepted `_atoi` wrapper.
- `96-99`: `SendMessageA` IAT operand.
- `124-127`: selected-trade-index global relocation (`DAT_0043995c` in the original).
- `159-162`: direct-call displacement for `OtBuildTradeOffer`.
- `179-182`: app-instance/global module relocation (`DAT_004390a8` in the original).
- `184-187`: trade-offer dialog-proc address operand (`0x0040d580` in the original).
- `197-200`: `DialogBoxParamA` IAT operand.
- `217-220`: shared-message text/caption global relocation.
- `222-225`: shared-message text/caption global relocation.
- `228-231`: direct-call displacement to `OtRunSharedMessageDialog`.

Semantic shape:

- Reads the dialog state with `GetWindowLongA(dialog, 8)`.
- Reads the wanted quantity from edit control `0x64dd` via staged
  `GetDlgItem` / `GetWindowTextA`, then parses with `_atoi`.
- Scans radio controls `0x64e1..0x64e8` with `SendMessageA(..., 0xf0, 0, 0)`.
- Writes selected item or `-1`, preserving the selected-index global write.
- For positive quantity and valid item, builds the offer and opens template
  `0xfd` using `OtTradeOfferDialogProc_0000d580_Wip`.
- For positive quantity and missing item, invokes the shared message dialog and
  returns `0`.
- For non-positive quantity, returns `1`.

Codegen note:

`OtBuildTradeOffer_00027950` returns with `ret 8`, so this caller must not emit
`add esp,8` after the call. VC4's linker ignored `/alternatename`, so the WIP
uses a local `__stdcall` dependency shim to get the exact caller instruction
shape without editing shared root/exact files. The direct-call operand is still
mask-eligible; main-agent promotion can decide whether to keep that shim or
provide a cleaner stdcall alias.

## 2026-07-16 strict Product audit

This row is not eligible for Product promotion in its current form and should
be demoted from `match` to `wip`. Its byte match still depends on recovery-only
scaffolding:

- It defines `g_lastSelectedTradeItem_0040eb20` locally instead of referring to
  Product-owned storage.
- It defines the missing-selection message and caption as empty synthetic
  arrays. The original strings are `"You must select an item to trade for."`
  and `"Trading Error"`, but their proper Product ownership has not yet been
  recovered.
- `OtBuildTradeOffer_00027950_StdcallDependency` exists solely to shape the
  caller around the naked `_exact` implementation. It is not a real runtime
  dependency.
- The dialog callback remains the recovery-only
  `OtTradeOfferDialogProc_0000d580_Wip` row, which is itself still `wip`.

Promoting this function cleanly therefore requires Product implementations and
owned data for those dependencies first. The accepted masks remain valid for
future verification, but they do not make the current source Product-safe.
