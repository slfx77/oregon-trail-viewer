# OtBuildTradeOffer_00027950 WIP

Target: Oregon32.exe VA `0x00427950`, RVA `0x00027950`, size `0x37d`.

Current manifest symbol remains `_OtBuildTradeOffer_00027950_Wip`; this pass did
not edit the manifest, backlog, generated exact scaffold, or shared product TUs.

Candidate file:
`src/otwin/_recovery/trade/build_trade_offer_20260603_wip.cpp`

Candidate symbol:
`_OtBuildTradeOffer_00027950_20260603_GhidraWip@8`

The TU is default-disabled behind
`OTWIN_ENABLE_BUILD_TRADE_OFFER_20260603_PROBES`.

Best build artifact:
`a\bto2`

Candidate RVA:
`0x0004f8a0`

Build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\bto2 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_BUILD_TRADE_OFFER_20260603_PROBES=1
```

Diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00027950 -Size 0x37d `
  -CandidatePath a\bto2\otwin-match-candidates.dll `
  -CandidateMapPath a\bto2\otwin-match-candidates.map `
  -CandidateSymbol _OtBuildTradeOffer_00027950_20260603_GhidraWip@8 `
  -DumpHex
```

Best raw diff:

```text
Differences: 767 / 893
```

Non-promotable blockers:

- Broad opcode/register/schedule drift remains after the prologue and local
  frame were brought into alignment. This is not mask-eligible.
- The original keeps the offered item in `bp`, uses `ebx` for the offered value
  and later candidate total, and stores the requested quantity at `[esp+10]`.
  The best candidate still uses a different register plan around the first
  `LoadStringA` / `wsprintfA` sequence and the offer-value calculation.
- The candidate switch table is semantically close but still has different
  case ordering distances and branch targets. Those are control-flow bytes, not
  relocation/import/direct-call operands.
- The local `TradeAdjustmentList_00427950` constructor does reproduce the
  initial `ECX`-based clear call and stack frame size, but the source still
  calls a local semantic stub for the `0041a960` check. A later pass may need a
  cleaner thiscall dependency alias or a source-shaped helper to match the call
  and surrounding register pressure.

Attempt notes:

- `a\bto1`: first readable Ghidra-shaped candidate, `806 / 893` raw diff.
- `a\bto2`: added explicit requested-quantity local and direct inventory switch,
  yielding the best observed `767 / 893` raw diff.
- `a\bto3`: tried disassembly-informed normalization of the offered-side value;
  raw diff regressed to `789 / 893`, so the WIP source was restored to the bto2
  shape.

No legal mask ranges are proposed from this pass because the remaining
differences include real instruction shape, register allocation, stack-local
use, and branch-layout drift.
