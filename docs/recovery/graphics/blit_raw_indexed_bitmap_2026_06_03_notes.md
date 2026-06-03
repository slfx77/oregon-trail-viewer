# OtBlitRawIndexedBitmap 004105a0 notes, 2026-06-03

Target: `OtBlitRawIndexedBitmap`, Oregon32.exe original RVA `0x000105a0`,
size `0xbb` (`187` bytes).

Scope:

- Added only
  `src/otwin/_recovery/graphics/blit_raw_indexed_bitmap_20260603_wip.cpp`.
- The WIP TU is default-disabled. Enable it with
  `/DOTWIN_ENABLE_BLIT_RAW_INDEXED_BITMAP_20260603_PROBE`.
- No manifest, backlog, exact scaffold, generated source, or product TU edits.

Baseline:

- Default build in `artifacts/otmatch/agent-blit-raw-20260603-default`
  succeeds when invoked through a temporary short `subst X:` repo path. The
  same long-path build can fail with `LINK : fatal error LNK1141` in the
  current dirty tree because the legacy linker is at its export/path limit.
- The default-disabled WIP TU exports no `ProbeX` symbol without the flag.
- Current manifest symbol remains:

```text
?OtBlitRawIndexedBitmap_004105a0_Semantic@RawIndexedBitmap_004105a0_Semantic@@QAEXPAXHH@Z
```

Result: `40/187`, with drift at:

```text
0x83-0x9a 0x9c-0xa6 0xa8 0xab-0xae
```

Probe build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-blit-raw-20260603 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_BLIT_RAW_INDEXED_BITMAP_20260603_PROBE
```

The command above was run from a temporary `subst X:` repo drive so the output
still lands in `artifacts/otmatch/agent-blit-raw-20260603` while `link.exe`
sees shorter paths.

Best symbol:

```text
?OtBlitRawIndexedBitmapProbeX_004105a0_20260603@RawIndexedBitmap_004105a0_20260603@@QAEXPAXHH@Z
```

Result: `4/187`.

Raw diff offsets:

```text
0xab 0xac 0xad 0xae
```

Mask legality:

- `0xab-0xae` is the absolute IAT operand for the final `StretchDIBits` call:
  original `0c d4 43 00`, candidate link-time import address `94 a2 07 10`
  in the requested artifact build.
- No opcode, register, stack displacement, branch, or argument-order drift
  remains in ProbeX.

Source-shape notes:

- Existing TailI remained `16/187`, with non-maskable preload order
  `y,height,x,width`.
- Probe H reached `12/187` by getting the registers right but emitted
  `width,height,x,y`.
- Probe T reached `8/187` by emitting `width,height,y,x`.
- Probe V reached `8/187` by emitting `height,width,x,y`.
- Probe X combines V's dimension assignment order with T's x/y pointer and
  assignment order, producing the original preload sequence:

```text
mov edx, [esi+10h]      ; height
mov ecx, [esi+14h]      ; width
mov ebx, [esp+18h]      ; y
mov edi, [esp+14h]      ; x
push 0CC0020h
```

Conclusion:

ProbeX is mask-only-valid and promotable by the main owner after adding a mask
for `0xab-0xae` and enabling/moving the source shape into the accepted semantic
path. This pass did not edit the manifest or promotion files.
