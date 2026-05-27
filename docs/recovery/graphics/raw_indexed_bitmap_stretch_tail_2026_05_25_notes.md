# Raw Indexed Bitmap Stretch Tail WIP - 2026-05-25

Target: `OtBlitRawIndexedBitmap`, RVA `0x000105a0`, size `0xbb`.

Scope:

- Added isolated candidate TU:
  `src/otwin/_recovery/graphics/raw_indexed_bitmap_stretch_tail_wip.cpp`.
- No manifest, backlog, exact scaffold, or existing graphics WIP files were
  modified.
- All candidates are readable C++ using `StretchDIBits`; no ASM, `_emit`, or
  raw byte arrays.

Build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Results:

- `?OtBlitRawIndexedBitmapTailA_004105a0_Wip@RawIndexedBitmap_004105a0_TailWip@@QAEXPAXHH@Z`
  measured `43/187`.
- `?OtBlitRawIndexedBitmapTailB_004105a0_Wip@RawIndexedBitmap_004105a0_TailWip@@QAEXPAXHH@Z`
  measured `43/187`.
- `?OtBlitRawIndexedBitmapTailC_004105a0_Wip@RawIndexedBitmap_004105a0_TailWip@@QAEXPAXHH@Z`
  measured `43/187`.
- `?OtBlitRawIndexedBitmapTailD_004105a0_Wip@RawIndexedBitmap_004105a0_TailWip@@QAEXPAXHH@Z`
  measured `40/187`.
- `?OtBlitRawIndexedBitmapTailE_004105a0_Wip@RawIndexedBitmap_004105a0_TailWip@@QAEXPAXHH@Z`
  measured `40/187`.
- `?OtBlitRawIndexedBitmapTailF_004105a0_Wip@RawIndexedBitmap_004105a0_TailWip@@QAEXPAXHH@Z`
  measured `40/187`.

Best new symbol:

`?OtBlitRawIndexedBitmapTailD_004105a0_Wip@RawIndexedBitmap_004105a0_TailWip@@QAEXPAXHH@Z`

Raw diff offsets:

`0x83 0x84 0x85 0x86 0x87 0x88 0x89 0x8a 0x8b 0x8c 0x8d 0x8e 0x8f 0x90 0x91 0x92 0x93 0x94 0x95 0x96 0x97 0x98 0x99 0x9a 0x9c 0x9d 0x9e 0x9f 0xa0 0xa1 0xa2 0xa3 0xa4 0xa5 0xa6 0xa8 0xab 0xac 0xad 0xae`

No closure mask is proposed because the residual is real instruction
scheduling in the `StretchDIBits` argument setup, not relocation-only drift.

Follow-up source-shape pass in the shared `artifacts/otmatch/vc40` build:

- Temporarily tested no-ASM tail variants `G` through `Q` in the same isolated
  WIP TU, then removed them because they did not close the row and shifted
  layout-sensitive manifest rows.
- Best new candidate:
  `?OtBlitRawIndexedBitmapTailI_004105a0_Wip@RawIndexedBitmap_004105a0_TailWip@@QAEXPAXHH@Z`
- Result: `16/187`.
- Raw diff offsets:
  `0x7e 0x7f 0x80 0x81 0x82 0x83 0x84 0x85 0x86 0x87 0x88 0x89 0xab 0xac 0xad 0xae`
- Legal mask candidate only covers `0xab-0xae`, the `StretchDIBits` IAT
  operand. The remaining `0x7e-0x89` bytes are real instruction scheduling:
  VC4 still emits the `y`/`x` stack-argument loads before the original
  `height`/`width` member-load order.

Conclusion: improved nearest no-ASM candidate, but still not byte-closed.

Current pass addendum:

- Recovered the removed `TailI` source shape from local session logs and
  verified it in an isolated `artifacts/otmatch/vc40_codex_graphics` build.
- Best source shape:

```cpp
{
    register int draw_x;
    register int draw_y;

    draw_y = *(volatile int*)&y;
    draw_x = *(volatile int*)&x;
    StretchDIBits(
        dc,
        draw_x,
        draw_y,
        width,
        height,
        0,
        0,
        width,
        height,
        indexed_pixels,
        bitmap_info,
        1,
        0x00cc0020ul);
    last_x = draw_x;
    last_y = draw_y;
}
```

- Result remained `16/187`:
  `0x7e 0x7f 0x80 0x81 0x82 0x83 0x84 0x85 0x86 0x87 0x88 0x89 0xab 0xac 0xad 0xae`.
- The only legal mask remains `0xab-0xae` for the `StretchDIBits` IAT
  operand. The hard residual is the pre-call load order:
  candidate `y,height,x,width`; original `height,width,y,x`.
- The probe was not retained in the WIP TU because adding these extra exported
  candidates increased the current dirty-tree manifest summary from
  `194/856` to `195/856` by shifting a layout-sensitive row.
