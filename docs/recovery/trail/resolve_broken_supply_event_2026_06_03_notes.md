# OtResolveBrokenSupplyEvent_00017190 WIP Notes

Target: `OtResolveBrokenSupplyEvent_00017190`

- PE/RVA/size: `Oregon32.exe`, VA `0x00417190`, RVA `0x00017190`, size `0x133`.
- Manifest symbol at start of this pass: `_OtResolveBrokenSupplyEvent_00017190_Wip`.
- Existing isolated WIP before this pass: `_OtResolveBrokenSupplyEvent_00017190_20260602_Wip`, gated by `OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260602_WIP`.
- New owned source: `src/otwin/_recovery/trail/resolve_broken_supply_event_20260603_wip.cpp`.
- New gate: `OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260603_WIP`, default `0`.

## Build And Diff

Default dirty-tree baseline build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rbs0 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Baseline manifest-symbol diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00017190 -Size 0x133 `
  -CandidatePath a\rbs0\otwin-match-candidates.dll `
  -CandidateMapPath a\rbs0\otwin-match-candidates.map `
  -CandidateSymbol _OtResolveBrokenSupplyEvent_00017190_Wip `
  -DumpHex
```

Current dirty-tree manifest symbol measured `292/307` raw differences and
resolved to candidate RVA `0x00065a40` from
`src_otwin__recovery_trail_trail_state_scaffold_semantics_wip.obj`.

Prior isolated WIP build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rbs_old `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260602_WIP=1
```

`_OtResolveBrokenSupplyEvent_00017190_20260602_Wip` measured `98/307`, candidate
RVA `0x0005eeb0`.

New probe builds:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rbs1 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260603_WIP=1
```

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rbs2 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260603_WIP=1
```

Results:

- `_OtResolveBrokenSupplyEvent_00017190_20260603_A_Wip`: `98/307`, candidate RVA `0x0005eeb0` in retained artifact `a\rbs1`; best new WIP.
- `_OtResolveBrokenSupplyEvent_00017190_20260603_B_Wip`: `103/307`, candidate RVA `0x0005eff0` in `a\rbs1`.
- `_OtResolveBrokenSupplyEvent_00017190_20260603_C_Wip`: `103/307`, candidate RVA `0x0005f130` in `a\rbs1`.
- `_OtResolveBrokenSupplyEvent_00017190_20260603_D_Wip`: `111/307`, candidate RVA `0x0005f270` in `a\rbs2`.
- `_OtResolveBrokenSupplyEvent_00017190_20260603_E_Wip`: `111/307`, candidate RVA `0x0005f3b0` in `a\rbs2`.

Best raw diff offsets for `_OtResolveBrokenSupplyEvent_00017190_20260603_A_Wip`:

```text
0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0xe, 0x10, 0x11, 0x12,
0x13, 0x1a, 0x1b, 0x1c, 0x1d, 0x1f, 0x20, 0x26, 0x27,
0x28, 0x29, 0x2e, 0x2f, 0x30, 0x31, 0x33, 0x34, 0x3d,
0x46, 0x49, 0x4a, 0x4b, 0x4c, 0x51, 0x52, 0x53, 0x54,
0x61, 0x62, 0x63, 0x64, 0x67, 0x6b, 0x6c, 0x6d, 0x6e,
0x75, 0x76, 0x77, 0x78, 0x7c, 0x7d, 0x7e, 0x7f, 0x80,
0x81, 0x83, 0x84, 0x85, 0x86, 0x88, 0x89, 0x8a, 0x8b,
0x9a, 0xa4, 0xaa, 0xab, 0xac, 0xb0, 0xe5, 0xe6, 0xe7,
0xe8, 0xef, 0xf0, 0xf1, 0xf2, 0xf4, 0xf5, 0xfa, 0xfb,
0xfc, 0xfd, 0xff, 0x100, 0x10f, 0x110, 0x111, 0x112,
0x11a, 0x11b, 0x11c, 0x11d, 0x127, 0x128, 0x129, 0x12a
```

## Non-Maskable Blockers

The best new WIP remains structurally close but is not promotable. The remaining
important drift is instruction/register shape, not just relocatable operands:

- Prologue/register setup differs. Original saves `EBX`/`ESI`, loads the dialog
  pointer into `EBX` from `[esp+0x0c]`, then saves `EDI`/`EBP`. Best WIP saves
  all four nonvolatile registers first and loads the dialog pointer into `EBP`
  from `[esp+0x14]`.
- Dialog-relative message-count accesses use `EBP` in the WIP where original
  uses `EBX`: `lea esi,[ebx+6]` versus `lea esi,[ebp+6]`.
- Repair probability stays in `BX` in the WIP, but original uses `BP`: `xor
  bp,bp`, `mov bp,0x32`, `mov bp,0x4b`, and `movsx ecx,bp`.
- The delay-call setup order remains different around original offsets
  `0x7c-0x81`: original emits `push 1; mov ecx,ebx; xor edi,edi`, while the
  WIP emits `xor edi,edi; push 1; mov ecx,ebp`.

These byte groups cannot be legally masked. Masking is still only appropriate
for address/import/direct-call operands after the instruction stream and
register choices match.

## Legal Mask Candidates If Register Closure Is Found

No masks were applied. If a future source shape fixes the non-maskable register
and schedule drift, these raw offset ranges are address/import/direct-call
operands in the current best WIP and would be legal mask candidates:

`0x10-0x13`, `0x1a-0x1d`, `0x1f-0x22`, `0x26-0x29`,
`0x2e-0x31`, `0x33-0x36`, `0x49-0x4c`, `0x51-0x54`,
`0x61-0x64`, `0x6b-0x6e`, `0x75-0x78`, `0x83-0x86`,
`0x88-0x8b`, `0xaa-0xad`, `0xe5-0xe8`, `0xef-0xf2`,
`0xf4-0xf7`, `0xfa-0xfd`, `0xff-0x102`, `0x10f-0x112`,
`0x11a-0x11d`, `0x127-0x12a`.

Justification: these ranges are `rel32` direct-call operands or absolute
global/IAT operands in otherwise corresponding call/global instructions. They
do not cover opcode, register, stack displacement, branch condition, or
instruction-order mismatches.
