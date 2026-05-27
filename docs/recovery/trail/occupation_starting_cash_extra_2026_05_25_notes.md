# OtSetOccupationAndStartingCash Extra Probe Notes - 2026-05-25

Scope:
- Function: `OtSetOccupationAndStartingCash`
- Manifest row: `tools/otmatch/functions.vc40-real-cpp.csv`, original RVA
  `0x00019760`, size `0x000000a1`
- Accepted candidate symbol:
  `?OtSetOccupationAndStartingCash_00419760_RealCpp@JourneyOccupationState_00419760@@QAEXF@Z`
- Existing row masks: `27-30 32-35 37-40 145-148 152-155`

Findings:
- The current product `RealCpp` body already preserves the original explicit
  switch-store layout. VC4 emits separate store blocks for occupation cases
  0, 1, 2, 3, 4, 5, and the shared 6/7 case; the common LoadStringA tail starts
  at object offset `0x80`, matching the original tail layout.
- Raw one-symbol diff for the product `RealCpp` candidate is `20/161`.
  Diff offsets are exactly:
  `0x1b, 0x1c, 0x1d, 0x1e, 0x20, 0x21, 0x22, 0x23, 0x25, 0x26, 0x27, 0x28, 0x91, 0x92, 0x93, 0x94, 0x98, 0x99, 0x9a, 0x9b`.
- Those offsets fall wholly inside the manifest masks for the switch table,
  undefined-occupation string/call, resource-module global, and LoadStringA
  IAT operand. No opcode/register/branch/body mismatches remain for this
  symbol.

Extra WIP candidates:
- `AltExplicit`: same readable explicit-case shape as the product candidate.
  Result with `OTWIN_ENABLE_OCCUPATION_STARTING_CASH_EXTRA_WIP` enabled:
  `20/161`, same mask-only offsets as the product candidate.
- `AltAllTemps`: explicit case blocks with an `int starting_cash` temporary in
  every store case. Result: `20/161`, same mask-only offsets.
- `AltGotoBlocks`: hand-labeled source blocks using `goto`. Result: `35/161`;
  hard instruction/layout drift appears around the switch/default setup, so it
  is worse than the structured switch forms.

Build notes:
- Probe symbols live in
  `src/otwin/_recovery/trail/occupation_starting_cash_extra_wip.cpp`.
- The probe bodies are gated behind
  `OTWIN_ENABLE_OCCUPATION_STARTING_CASH_EXTRA_WIP` so the default candidate
  build does not pick up extra public symbols or shift link layout.
- Probe build used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-occupation-extra-20260525-enabled `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_OCCUPATION_STARTING_CASH_EXTRA_WIP
```

Verification:
- One-symbol product diff was run against
  `artifacts\otmatch\vc40-occupation-extra-default-20260525`.
- Full manifest summary in this workspace is currently not a clean baseline
  (`454/856` failures), because many unrelated WIP/probe files and manifest
  changes are already dirty. This pass did not edit the manifest or backlog.
