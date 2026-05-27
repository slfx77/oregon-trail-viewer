Raw bitmap and sprite blit WIP pass, 2026-05-25.

Scope:
- Source experiments were limited to
  `src/otwin/_recovery/graphics/raw_bitmap_blit_80pct_wip.cpp`.
- Manifest/backlog were not edited.
- Worker artifacts:
  `artifacts/otmatch/vc40-codex-raw-bitmap-blit`
  and `/O2` probe `artifacts/otmatch/vc40-codex-raw-bitmap-blit-o2`.

Commands used:
- `tools/otmatch/build-match-candidates.ps1` with LegacyMsvc, `C:\msdev`,
  `-DefaultOptimization /Od`, and `-SemanticOptimization /O1`.
- `tools/otmatch/diff-symbol-disasm.ps1` for both best candidates.
- `tools/otmatch/diff-symbol-bytes.ps1 -DumpHex` for compact residual bytes.

Best candidates measured:
- `OtBlitRawIndexedBitmap`, RVA `0x000105a0`, size `0xbb`:
  `?OtBlitRawIndexedBitmapDirectImportD_004105a0_80pct@RawIndexedBitmap_004105a0_80pct@@QAEXPAXHH@Z`
  remains `40/187`. The only maskable bytes are the aligned
  `StretchDIBits` IAT operand at offsets `0xab-0xae`
  (`0c d4 43 00` original, `5c 02 06 10` candidate in this artifact).
  Hard non-maskable bytes are `0x83-0x9a`, `0x9c-0xa6`, and `0xa8`.
  The candidate still delays `x`/`y` stack-argument loads and interleaves
  them with later pushes, while the original loads `y` into EBX and `x` into
  EDI before pushing the raster op.
- `OtBlitSpriteBuffer_000106e0`, RVA `0x000106e0`, size `0xc7`:
  `?OtBlitSpriteBufferDirectImportA_004106e0_80pct@SpriteBlitter_004106e0_80pct@@QAEXPAXPAURawIndexedBitmap_004106e0_80pct@@PBX@Z`
  remains `39/199`. Diff offsets are
  `0x0c 0x17 0x28 0x35 0x43 0x4e 0xa1-0xab 0xb1-0xc6`.
  The late block is shifted by two bytes because VC4 computes `clip_y` into
  ESI before pushing args 5/4; original pushes dest height/width first, then
  computes `y_dest` in EAX and `x_dest` in EDX. Because the call instruction
  is shifted, there is no isolated relocation-only mask for this shape.

Source-shape probes:
- Raw variants that added explicit `draw_x`/`draw_y`, `draw_dc`, width/height,
  pixels, and bitmap-info locals all stayed at `40/187`.
- Sprite variants with explicit draw width/height locals and precomputed
  destination coordinates regressed to `187/199` and `96/199`.
- Rebuilding the existing best source with `-SemanticOptimization /O2` did not
  change the best raw or sprite residuals.

