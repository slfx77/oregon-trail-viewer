# OtPaintInitHuntDialog 0x004155b0 2026-06-03 Probe Notes

Target:

- Manifest row: `OtPaintInitHuntDialog_000155b0`
- Original: `Oregon32.exe` VA `0x004155b0`, RVA `0x000155b0`, size `0xf1`
- Current manifest candidate: `_OtPaintInitHuntDialogAlt4_004155b0_80pct@4`
- New owned WIP TU:
  `src/otwin/_recovery/hunt/paint_init_hunt_dialog_20260603_wip.cpp`
- The new TU is default-disabled behind
  `OTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260603_WIP`.

## Baseline

The long requested artifact path first compiled but failed at link with Windows
command-line/path-length pressure from the current dirty recovery tree. Retried
with short output directories.

Default build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\hp1default `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Manifest-selected current row still does not close:

- Symbol: `_OtPaintInitHuntDialogAlt4_004155b0_80pct@4`
- Artifact dir: `a\hp1default`
- Candidate RVA: `0x000445f0`
- Raw diff: `221 / 241`

## Focused Probe Builds

Opt-in `/GX` probe build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command `
  "& { & 'tools\otmatch\build-match-candidates.ps1' `
  -Toolchain LegacyMsvc -VcToolsRoot 'C:\msdev' `
  -OutputDirectory 'a\hpgx1' `
  -DefaultOptimization '/Od' -SemanticOptimization '/O1' `
  -ExtraCompileFlags @('/GX','/DOTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260603_WIP=1') }"
```

Best new probes in `a\hpgx1`:

- `_OtPaintInitHuntDialogAlt8_004155b0_20260603_ZeroLocal`
  - Candidate RVA: `0x000443e0`
  - Raw diff: `69 / 241`
- `_OtPaintInitHuntDialogAlt9_004155b0_20260603_StoreExpr`
  - Candidate RVA: `0x000444f0`
  - Raw diff: `69 / 241`

Second opt-in `/GX` probe build after local/register-order variants:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command `
  "& { & 'tools\otmatch\build-match-candidates.ps1' `
  -Toolchain LegacyMsvc -VcToolsRoot 'C:\msdev' `
  -OutputDirectory 'a\hpgx2' `
  -DefaultOptimization '/Od' -SemanticOptimization '/O1' `
  -ExtraCompileFlags @('/GX','/DOTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260603_WIP=1') }"
```

Best additional probes in `a\hpgx2`:

- `_OtPaintInitHuntDialogAlt12_004155b0_20260603_NewFirst`
  - Candidate RVA: `0x000447d0`
  - Raw diff: `69 / 241`
- `_OtPaintInitHuntDialogAlt13_004155b0_20260603_RegisterResult`
  - Candidate RVA: `0x000448e0`
  - Raw diff: `69 / 241`
- `_OtPaintInitHuntDialogAlt14_004155b0_20260603_VolatileAlias`
  - Candidate RVA: `0x000449f0`
  - Raw diff: `69 / 241`

`Alt11_DirectLoaded` intentionally removed C++ `new`; it regressed to
`232 / 241` because it lost the original-style C++ EH prologue.

## Raw Diff For Best Probe

Best representative symbol:
`_OtPaintInitHuntDialogAlt8_004155b0_20260603_ZeroLocal`

Artifact dir: `a\hpgx1`

Diff offsets:

```text
0xc, 0xd, 0xe, 0xf,
0x26, 0x27, 0x28, 0x29,
0x36, 0x37, 0x38, 0x39,
0x3f, 0x40, 0x41, 0x42,
0x47, 0x48, 0x49, 0x4a,
0x4e, 0x4f, 0x50, 0x51,
0x5f, 0x60,
0x65, 0x66, 0x67, 0x68,
0x6f, 0x70, 0x71, 0x72,
0x79, 0x7a, 0x7b,
0x80, 0x81, 0x82,
0x8a,
0x93, 0x94, 0x95, 0x96,
0xac, 0xad,
0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6,
0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf, 0xc0, 0xc1, 0xc2,
0xc6,
0xdd, 0xde, 0xdf, 0xe0
```

Mask-like operand ranges if the instruction schedule were otherwise closed:

```text
0x0c-0x0f   EH handler address pushed by the function prologue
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

These ranges are not sufficient for promotion because real instruction bytes
remain different outside address/import/direct-call operands.

## Non-Maskable Blockers

After removing the legal operand spans above, the remaining exact drift is:

```text
0x79, 0x7a, 0x7b,
0x80, 0x81, 0x82,
0x8a,
0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6,
0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf, 0xc0, 0xc1, 0xc2
```

Instruction-shape blockers:

- Allocation EH scheduling still differs. Original:
  `mov edi,eax; mov ecx,0; mov [ebp-4],0; test edi,edi`.
  Best probes emit:
  `mov [ebp-4],0; mov edi,eax; mov eax,0; test edi,edi`.
- The null branch is consequently `je +0x25` instead of original `je +0x27`.
- Post-load scheduling still differs. Original:
  `mov ecx,eax; mov [ebp-4],-1; push 0x1e; mov [esi+0x178],ecx; push 0x14`.
  Best probes emit:
  `push 0x1e; mov ecx,eax; mov [ebp-4],-1; push 0x14; mov [esi+0x178],eax`.

Conclusion: no promotable byte-identical or mask-only-valid candidate was found.
The best readable shape remains a VC4 `/GX` C++ `new`/constructor-unwind probe,
but it is blocked by instruction order, branch displacement, zero-register
choice, and store-source register choice.
