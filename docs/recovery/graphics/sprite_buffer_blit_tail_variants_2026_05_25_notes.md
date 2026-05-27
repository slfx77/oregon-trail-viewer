# Sprite Buffer Blit Tail Variants - 2026-05-25

Target row:

- Manifest row: `OtBlitSpriteBuffer_000106e0`
- Original: `Oregon32.exe`, RVA `0x000106e0`, size `0x000000c7`
- Current manifest candidate:
  `?OtBlitSpriteBufferDirectImportA_004106e0_80pct@SpriteBlitter_004106e0_80pct@@QAEXPAXPAURawIndexedBitmap_004106e0_80pct@@PBX@Z`

New isolated candidate TU:

- `src/otwin/_recovery/graphics/sprite_buffer_blit_tail_variants_wip.cpp`
- Object:
  `src_otwin__recovery_graphics_sprite_buffer_blit_tail_variants_wip.obj`

Best candidate measured:

`?OtBlitSpriteBufferTailA_004106e0_Wip@SpriteBlitter_004106e0_TailWip@@QAEXPAXPAURawIndexedBitmap_004106e0_TailWip@@PBX@Z`

Result:

- Raw diff: `39/199`
- Diff offsets:
  `0x0c 0x17 0x28 0x35 0x43 0x4e 0xa1 0xa2 0xa3 0xa4 0xa5 0xa6 0xa7 0xa8 0xa9 0xaa 0xab 0xb1 0xb2 0xb3 0xb4 0xb5 0xb6 0xb7 0xb8 0xb9 0xba 0xbb 0xbc 0xbd 0xbe 0xbf 0xc0 0xc1 0xc2 0xc3 0xc4 0xc5 0xc6`
- Legal closure mask: none. The apparent import-call bytes are not maskable in
  this candidate because the `call dword ptr [IAT]` instruction is shifted by
  two bytes after a different argument setup schedule.

Hard blocker:

The body matches through the prepared `StretchDIBits` tail, but VC4 emits:

- destination `clip_y`/`clip_x` loads before the second width/height pushes,
- `push edi`/`push eax` for destination height/width after those loads,
- stack reload of `dc` from `[esp+44h]`,
- a shifted import call and epilogue.

The original pushes source and destination dimensions before loading destination
coordinates and reloads `dc` from `[esp+40h]`. The resulting branch displacement
bytes and tail instruction schedule are real codegen drift, not relocation,
IAT, direct-call, or data-pointer operands.

Verification command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x000106e0 -Size 0xc7 `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateSymbol '?OtBlitSpriteBufferTailA_004106e0_Wip@SpriteBlitter_004106e0_TailWip@@QAEXPAXPAURawIndexedBitmap_004106e0_TailWip@@PBX@Z' `
  -DumpHex
```

Verification result:

`Differences: 39 / 199`; no legal mask set can close this candidate.

Follow-up source-shape pass:

- Temporarily tested no-ASM volatile-coordinate probes `TailF` and `TailG` in
  `src/otwin/_recovery/graphics/sprite_buffer_blit_tail_variants_wip.cpp`,
  then removed them because they did not close the row and shifted
  layout-sensitive manifest rows.
- `TailF` stayed `39/199` with the same non-maskable shifted
  `StretchDIBits` tail.
- `TailG` regressed to `131/199`.

Conclusion: no sprite-buffer byte-closed candidate from this pass.
