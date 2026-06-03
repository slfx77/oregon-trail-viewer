# OtBlitRawIndexedBitmap 004105a0 notes

Target: `OtBlitRawIndexedBitmap`, Oregon32.exe original RVA `0x000105a0`,
size `0xbb` (`187` bytes).

Scope:

- Edited only
  `src/otwin/_recovery/graphics/blit_raw_indexed_bitmap_direct_import_wip.cpp`.
- Added source-only probes behind
  `OTWIN_ENABLE_BLIT_RAW_INDEXED_BITMAP_20260602_PROBES`; they are disabled in
  the normal build.
- Did not edit `tools/otmatch/functions.vc40-real-cpp.csv` or
  `docs/exact-to-semantic-backlog.md`.

Baseline captured before edits:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-blit-raw-indexed-20260602 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

The current dirty-tree manifest summary was `677/856`; this target is one of
the expected WIP mismatches. The manifest symbol

```text
?OtBlitRawIndexedBitmap_004105a0_Semantic@RawIndexedBitmap_004105a0_Semantic@@QAEXPAXHH@Z
```

remained `40/187`, with raw diff offsets:

```text
0x83 0x84 0x85 0x86 0x87 0x88 0x89 0x8a 0x8b 0x8c 0x8d 0x8e
0x8f 0x90 0x91 0x92 0x93 0x94 0x95 0x96 0x97 0x98 0x99 0x9a
0x9c 0x9d 0x9e 0x9f 0xa0 0xa1 0xa2 0xa3 0xa4 0xa5 0xa6 0xa8
0xab 0xac 0xad 0xae
```

Best candidate confirmed:

```text
?OtBlitRawIndexedBitmapTailI_004105a0_Wip@RawIndexedBitmap_004105a0_TailWip@@QAEXPAXHH@Z
```

Existing TailI in `raw_indexed_bitmap_stretch_tail_wip.cpp` measured
`16/187`:

```text
0x7e 0x7f 0x80 0x81 0x82 0x83 0x84 0x85
0x86 0x87 0x88 0x89 0xab 0xac 0xad 0xae
```

The allowed-file equivalent probe

```text
?OtBlitRawIndexedBitmapProbeL_004105a0_20260602@RawIndexedBitmap_004105a0_DirectImport@@QAEXPAXHH@Z
```

also measured `16/187` with the same raw diff offsets.

Mask legality:

- `0xab-0xae` is the `StretchDIBits` IAT operand and is mask-legal.
- `0x7e-0x89` is not mask-legal. These bytes are real instruction scheduling
  and register-allocation drift in the four pre-call loads.

Original pre-call load order:

```text
mov edx, [esi+10h]      ; height
mov ecx, [esi+14h]      ; width
mov ebx, [esp+18h]      ; y
mov edi, [esp+14h]      ; x
push 0CC0020h
```

Best source-only probe order:

```text
mov ebx, [esp+18h]      ; y
mov edx, [esi+10h]      ; height
mov edi, [esp+14h]      ; x
mov ecx, [esi+14h]      ; width
push 0CC0020h
```

Probe summary:

| Probe shape | Best result | Notes |
|---|---:|---|
| TailI-equivalent volatile `draw_y`, `draw_x` locals | `16/187` | Correct final push/store shape; wrong pre-call load order. |
| Assignment-expression call args | `16/187` | Collapsed to TailI-equivalent output. |
| Pointer/volatile pointer param reads | `16/187` | Collapsed to TailI-equivalent output. |
| Reversed x/y assignment order | `16/187` | Moved x/y relative to each other but still did not put width before both. |
| Reversed local declaration order | `20/187` | Swapped callee-saved x/y registers and regressed final push/store bytes. |
| Dimension locals | `24/187` best | Can load dimensions earlier, but changes width/height registers and/or delays x. |
| `#pragma optimize("a", on)` probe | `180/187` | Full shape regression. |
| Direct plain C++ locals without volatile | `40/187` | Reverts to the known delayed x/y argument setup. |

Conclusion:

No byte-identical or mask-only-valid readable C++ candidate was found in this
pass. The blocker remains VC4's late-call register scheduling: the compiler can
either keep the correct `StretchDIBits` push/store tail while ordering the
preloads as `y,height,x,width`, or keep the `height,width` dimension lane while
delaying `x`/`y` until after the raster-op push. The remaining hard bytes are
not relocation/IAT/direct-call operands.

Verification notes:

- Probe build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-blit-raw-indexed-20260602-probes4 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_BLIT_RAW_INDEXED_BITMAP_20260602_PROBES
```

- Final post-edit default rebuild was attempted, but the dirty tree had an
  unrelated compile blocker in
  `src/otwin/_recovery/trail/trail_scene_phase_dispatch_20260602b_wip.cpp(30)`:
  VC4 error `C4234` on `__thiscall`. That file is outside this task's write
  scope and was not modified.
