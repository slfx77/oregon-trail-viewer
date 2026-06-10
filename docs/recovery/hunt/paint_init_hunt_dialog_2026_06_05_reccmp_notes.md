# OtPaintInitHuntDialog 0x004155b0 reccmp WIP notes

Target:

- Manifest row: `OtPaintInitHuntDialog_000155b0`
- Original: `Oregon32.exe` VA `0x004155b0`, RVA `0x000155b0`, size `0xf1`
- Current manifest candidate:
  `_OtPaintInitHuntDialogAlt4_004155b0_80pct@4`
- Current reccmp report:
  `artifacts\otmatch\vc40\reccmp-wip-current-20260605-menu-command-range\otmatch-reccmp-report.json`
  reports about `39.77%` for the manifest candidate.
- Owned WIP TU:
  `src/otwin/_recovery/hunt/paint_init_hunt_dialog_20260605_reccmp_wip.cpp`

## Baseline

The current manifest-selected candidate in `artifacts\otmatch\vc40` still has a
very broad raw byte mismatch in focused compare:

```text
Symbol: _OtPaintInitHuntDialogAlt4_004155b0_80pct@4
Artifact dir: artifacts\otmatch\vc40
Candidate RVA: 0x00046f10
Raw diff: 220 / 241
```

The original function has the VC4 C++ EH prologue shape, a `0x44` stack frame,
`esi` as the hunt-state register, `ebx` as the paint DC, and `edi` as the raw
bitmap allocation/result register.

## Probe Build

Added default-disabled 2026-06-05 probes and built them with `/GX`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command `
  "& { & 'tools\otmatch\build-match-candidates.ps1' `
  -Toolchain LegacyMsvc -VcToolsRoot 'C:\msdev' `
  -OutputDirectory 'a\paintinit_20260605_probe2' `
  -DefaultOptimization '/Od' -SemanticOptimization '/O1' `
  -ExtraCompileFlags @('/GX','/DOTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260605_RECCMP_WIP=1') }"
```

Final probe results:

```text
_OtPaintInitHuntDialogAlt31_004155b0_20260605_GlobalNewFieldCall      68 / 241
_OtPaintInitHuntDialogAlt32_004155b0_20260605_GlobalNewLocal          68 / 241
_OtPaintInitHuntDialogAlt33_004155b0_20260605_GlobalNewStoreExpr      68 / 241
_OtPaintInitHuntDialogAlt34_004155b0_20260605_GlobalNewInitLocal      68 / 241
_OtPaintInitHuntDialogAlt35_004155b0_20260605_LocalNewFieldCall       70 / 241
_OtPaintInitHuntDialogAlt36_004155b0_20260605_LocalNewLocal           69 / 241
_OtPaintInitHuntDialogAlt37_004155b0_20260605_GlobalNewRegisterLocal  68 / 241
_OtPaintInitHuntDialogAlt38_004155b0_20260605_GlobalNewVolatileLocal  68 / 241
```

Small backend-flag sweep against Alt31:

```text
/Ow          68 / 241  a\paintinit_20260605_Ow
/d2noimmreg 68 / 241  a\paintinit_20260605_d2noimmreg
/Oi-         68 / 241  a\paintinit_20260605_OiOff
/d2cost0     68 / 241  a\paintinit_20260605_d2cost0
```

## Best Candidate

Best representative symbol:
`_OtPaintInitHuntDialogAlt31_004155b0_20260605_GlobalNewFieldCall`

Artifact dir: `a\paintinit_20260605_probe2`

Candidate RVA: `0x00046d60`

Raw diff offsets:

```text
0xc, 0xd, 0xe, 0xf,
0x26, 0x27, 0x28, 0x29,
0x36, 0x37, 0x38, 0x39,
0x3f, 0x40, 0x41, 0x42,
0x47, 0x48, 0x49, 0x4a,
0x4e, 0x4f, 0x50, 0x51,
0x5f, 0x60,
0x65, 0x66, 0x67,
0x6f, 0x70, 0x71,
0x79, 0x7a, 0x7b,
0x80, 0x81, 0x82,
0x8a,
0x93, 0x94, 0x95, 0x96,
0xac, 0xad,
0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6,
0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf, 0xc0, 0xc1, 0xc2,
0xc5, 0xc6,
0xdd, 0xde, 0xdf, 0xe0
```

Mask-like operand spans if instruction shape ever closes:

```text
0x0c-0x0f   EH handler address pushed by the C++ EH prologue
0x26-0x29   USER32 GetWindowLongA IAT operand
0x36-0x39   USER32 BeginPaint IAT operand
0x3f-0x42   DAT_004390bc global palette operand
0x47-0x4a   GDI32 SelectPalette IAT operand
0x4e-0x51   GDI32 RealizePalette IAT operand
0x5f-0x62   direct call operand: raw bitmap free helper
0x65-0x68   direct call operand: object free/delete helper
0x6f-0x72   direct call operand: object allocation/operator new helper
0x93-0x96   DAT_004390ac application module/global operand
0xac-0xaf   direct call operand: raw bitmap load helper
0xc5-0xc8   direct call operand: raw bitmap blit helper
0xdd-0xe0   USER32 EndPaint IAT operand
```

These are not sufficient for promotion because real opcode/schedule bytes
remain different outside legal address operands.

## Non-Maskable Blockers

Remaining non-maskable drift after removing the operand spans above:

```text
0x79, 0x7a, 0x7b,
0x80, 0x81, 0x82,
0x8a,
0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6,
0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf, 0xc0, 0xc1, 0xc2
```

Instruction-shape blockers:

- Allocation/EH scheduling differs. Original:
  `mov edi,eax; mov ecx,0; mov [ebp-4],0; test edi,edi`.
  Best probes emit:
  `mov [ebp-4],0; mov edi,eax; mov eax,0; test edi,edi`.
- The null branch is consequently `je +0x25` in the candidate instead of
  original `je +0x27`.
- Post-load scheduling differs. Original:
  `mov ecx,eax; mov [ebp-4],-1; push 0x1e; mov [esi+0x178],ecx; push 0x14`.
  Best probes emit:
  `push 0x1e; mov ecx,eax; mov [ebp-4],-1; push 0x14; mov [esi+0x178],eax`.
- The store-source register is still wrong at the background field write:
  candidate stores from `eax`; original stores from `ecx`.

Conclusion: no byte-identical or legal-mask-only promotable semantic candidate
was found. The best retained family is the `/GX` global-`new` C++ EH shape, but
it remains blocked by instruction order, branch displacement, zero-register
choice, and store-source register choice.
