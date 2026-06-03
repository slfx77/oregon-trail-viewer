OtExtractSpriteRegionToBuffer_00010840 WIP notes, 2026-06-03.

Scope:
- Original: Oregon32.exe VA 0x00410840 / RVA 0x00010840 / size 0x000001f0.
- Manifest row currently points at `_OtExtractSpriteRegionToBuffer_00010840_Wip`
  and remains a WIP semantic-conversion row.
- Owned WIP TU:
  `src/otwin/_recovery/graphics/extract_sprite_region_to_buffer_20260603_wip.cpp`.
- The WIP TU is default-disabled. Enable with
  `/DOTWIN_ENABLE_EXTRACT_SPRITE_REGION_20260603_WIP`.

Behavior recovered:
- `this` is the sprite blitter descriptor at ECX.
- Parameters are `(RawIndexedBitmap* source, unsigned char* scratch_buffer)`.
- The routine copies the clipped background rectangle under the sprite into a
  scratch buffer.
- Source and scratch rows are DWORD-aligned.
- The source bitmap is read as bottom-up DIB data:
  `source->indexed_pixels + ((source->height - clip_y) - clip_height) *
  source_stride + clip_x`.
- The clip rectangle covers both previous and requested sprite positions, then
  clamps to the source bitmap. Non-intersection zeroes `clip_width` and
  `clip_height`.

Artifacts measured:
- `a/esrb1`: first source-shaped build.
- `a/esrb4`: same candidates with local `#pragma optimize("y", off)` to force
  a frame pointer in the WIP TU.

Build command for best measured artifact:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\esrb4 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_EXTRACT_SPRITE_REGION_20260603_WIP
```

Best measured candidate:
- Symbol:
  `?OtExtractSpriteRegionToBuffer_00410840_20260603_SourceWip@SpriteBlitter_00410840_20260603@@QAEXPAURawIndexedBitmap_00410840_20260603@@PAE@Z`
- Candidate RVA: `0x0003df70`
- Raw diff: `447 / 496` bytes different.
- Command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00010840 -Size 0x000001f0 `
  -CandidatePath a\esrb4\otwin-match-candidates.dll `
  -CandidateMapPath a\esrb4\otwin-match-candidates.map `
  -CandidateSymbol '?OtExtractSpriteRegionToBuffer_00410840_20260603_SourceWip@SpriteBlitter_00410840_20260603@@QAEXPAURawIndexedBitmap_00410840_20260603@@PAE@Z'
```

Other measured candidates:
- `a/esrb1` `SourceWip`: `477 / 496` bytes different, RVA `0x0003df70`.
- `a/esrb1` `RegisterWip`: `458 / 496` bytes different, RVA `0x0003e140`.
- `a/esrb1` `PointerLoopWip`: `466 / 496` bytes different, RVA `0x0003e320`.
- `a/esrb4` `RegisterWip`: `458 / 496` bytes different, RVA `0x0003e150`.
- `a/esrb4` `PointerLoopWip`: `479 / 496` bytes different, RVA `0x0003e320`.

Non-maskable blockers:
- The original has an EBP frame with `sub esp, 30h`, then pushes EBX/ESI/EDI.
  `SourceWip` with `optimize("y", off)` gets an EBP frame, but its instruction
  schedule still starts `push ebp; mov edx,[esp+0Ch]; mov ebp,esp; sub esp,14h`.
  This changes real opcodes and stack layout, not relocatable operands.
- Original keeps early clip state in DX/SI/DI and spills selected widened values
  at `[ebp-14h]`, `[ebp-10h]`, `[ebp-18h]`, `[ebp-0Ch]`, etc. The source
  candidates allocate a smaller local frame and use EBX/EDI/stack slots
  differently.
- The original bottom/right rejection tests use `test`/`jl` after LEA and later
  `jge`/`jle` branches to the zero-clip block. Source candidates use compare
  against `0xff` in the best build for equivalent signed `>= 0` tests, which is
  an instruction-shape mismatch.
- The original row-copy loop uses ESI as source, EDI as destination, EDX as
  column count, and temporarily pushes EDI/ESI before the loop. The best source
  candidate uses EDX as destination and ECX as source, with no matching temporary
  pushes. This is register allocation and loop-shape drift.
- This function has no direct calls, imports, or absolute address operands in
  the recovered body. Therefore there are no legal mask ranges for the current
  residuals.

Conclusion:
- Not promotable from readable C++ in this pass.
- The disabled TU preserves the readable shape and the measured source-shaping
  variants for a later allocator/schedule-focused attempt.
