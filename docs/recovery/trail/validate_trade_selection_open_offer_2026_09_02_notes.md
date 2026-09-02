# Validate Trade Selection and Open Offer Product Recovery

## Identity and ownership

- Manifest: `OtValidateTradeSelectionAndOpenOfferDialog_0000eb20`.
- Original: `Oregon32.exe` RVA `0x0000eb20`, `0x102` bytes, 95
  instructions.
- Product symbol:
  `_OtValidateTradeSelectionAndOpenOfferDialog_0040eb20_Product`.
- Product source:
  `src/otwin/trail/validate_trade_selection_and_open_offer_dialog.cpp`.

The isolated Product translation unit replaces the former recovery-only probe.
The owning trade-selection dialog now calls it from the OK-button path, and the
dialog initializer restores the last valid radio selection through the genuine
32-bit state at original address `0x0043995c`. The original data initializes to
`-1`; the Product definition does the same.

## Recovered behavior

The function:

1. reads and parses the requested quantity from edit control `0x64dd`;
2. scans radio controls `0x64e1..0x64e8` for the selected trade item;
3. writes the selected item and remembers a valid selection;
4. calls the genuine stdcall Product `OtBuildTradeOffer` implementation;
5. opens dialog template `0xfd` with the genuine Product offer callback; and
6. reports `"You must select an item to trade for."` with caption
   `"Trading Error"` when a positive quantity has no selected item.

The packed dialog-state view is four `0x28`-byte bitmap objects followed by the
accepted-result pointer at offset `0xa0`; a compile-time check fixes its size at
`0xa4`. The recovered entry is a three-argument cdecl function returning int.
Its build-offer and dialog-callback dependencies retain their real stdcall
ABIs.

## Product dependency closure

The July recovery probe was correctly withheld because it owned empty message
buffers, a synthetic selected-item global, a calling-convention shim over a
naked exact dependency, and a recovery-only dialog callback. Those blockers no
longer exist:

- `OtBuildTradeOffer_00427950_ProductWip` supplies the real stdcall builder;
- `OtTradeOfferDialogProc_0040d580_ProductWip` supplies the real callback;
- `g_applicationModule_00405a40_20260603` is the canonical module handle;
- the accepted Product atoi and shared-message functions are called directly;
- the selected-item state and authentic strings have Product ownership; and
- the dialog callback makes this implementation reachable in the Product
  runtime flow.

The strict Product EXE links with 250 Product sources, zero recovery sources,
and no unresolved symbols. The Product source-policy audit reports zero ASM,
volatile shaping, fake dependencies, or recovery includes.

## Byte and mask evidence

VC4 emits 95 aligned instructions for both original and Product candidate: 82
are byte-identical and 13 differ only in complete four-byte address operands.
There are no structural islands or offset drift. The schema-4 matcher reports
zero hard differences across 206 compared bytes, and the original mask audit
validates every range:

```text
16-19 30-33 46-49 60-63 96-99 124-127 159-162 179-182
184-187 197-200 217-220 222-225 228-231
```

The import operands resolve identically to `GetWindowLongA`, `GetDlgItem`,
`GetWindowTextA`, `SendMessageA`, and `DialogBoxParamA`. Manual source/map/
disassembly review reconciles the remaining operands to atoi, the persisted
selection, build-offer routine, canonical module, offer dialog callback, exact
caption and message data, and shared-message launcher.

The serialized source-shape run tested four meaningful, policy-clean forms.
Three retained zero hard differences; the evidence-selected split state
declaration/assignment form did so without register hints or layout tricks.
The runner then reproduced the original retained source, focused object,
canonical candidate image, and map in its non-trusting restoration step.

Retained evidence is under:

```text
artifacts/otmatch/sessions/55pct-20260901-v2/lanes/validate-trade-product-integration/
artifacts/otmatch/sessions/55pct-20260901-v2/dossiers/validate-trade-product-bound/
```
