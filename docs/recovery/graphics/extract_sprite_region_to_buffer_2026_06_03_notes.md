OtExtractSpriteRegionToBuffer_00010840 WIP notes, 2026-06-03.

Scope:
- Original: Oregon32.exe VA 0x00410840 / RVA 0x00010840 / size 0x000001f0.
- Manifest row currently points at `_OtExtractSpriteRegionToBuffer_00010840_Wip`
  and remains a WIP semantic-conversion row.
- Owned WIP TU:
  `src/otwin/_recovery/graphics/extract_sprite_region_to_buffer_20260603_wip.cpp`.
- The WIP TU is default-disabled. Enable with
  `/DOTWIN_ENABLE_EXTRACT_SPRITE_REGION_20260603_WIP`.
- Two later ordered-temp probes are additionally gated behind
  `/DOTWIN_ENABLE_EXTRACT_SPRITE_REGION_20260603_EXTRA_PROBES`; keep them off
  for the normal WIP measurement because their presence in the TU perturbs
  `SourceWip` codegen.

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
- `a/esrb-final-main`: current default WIP build from `O:\` with only
  `/DOTWIN_ENABLE_EXTRACT_SPRITE_REGION_20260603_WIP`. This preserves the best
  `SourceWip` codegen.
- `a/esrb-extra-probes`: current WIP plus
  `/DOTWIN_ENABLE_EXTRACT_SPRITE_REGION_20260603_EXTRA_PROBES` for the
  ordered-temp probes.
- `a/esrb-final-d2norecy`: current default WIP plus `/d2norecy`; this was
  worse for this target.

Build command for current best measured artifact:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\esrb-final-main `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_EXTRACT_SPRITE_REGION_20260603_WIP
```

Best measured candidate:
- Symbol:
  `?OtExtractSpriteRegionToBuffer_00410840_20260603_SourceWip@SpriteBlitter_00410840_20260603@@QAEXPAURawIndexedBitmap_00410840_20260603@@PAE@Z`
- Candidate RVA: `0x0003e3b0`
- Raw diff: `447 / 496` bytes different.
- Command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00010840 -Size 0x000001f0 `
  -CandidatePath a\esrb-final-main\otwin-match-candidates.dll `
  -CandidateMapPath a\esrb-final-main\otwin-match-candidates.map `
  -CandidateSymbol '?OtExtractSpriteRegionToBuffer_00410840_20260603_SourceWip@SpriteBlitter_00410840_20260603@@QAEXPAURawIndexedBitmap_00410840_20260603@@PAE@Z'
```

Other measured candidates:
- `a/esrb-final-main` `RegisterWip`: `458 / 496` bytes different, RVA
  `0x0003e590`.
- `a/esrb-final-main` `PointerLoopWip`: `479 / 496` bytes different, RVA
  `0x0003e760`.
- `a/esrb-extra-probes` `LiteralWip`: `471 / 496` bytes different, RVA
  `0x0003e970`. This Ghidra-literal temp-order probe made the first clip-min
  source more literal, but VC4 spilled the short temporaries and stayed
  structurally far from the original.
- `a/esrb-extra-probes` `OrderedWip`: `470 / 496` bytes different, RVA
  `0x0003eb80`. This register-hinted ordered-temp probe still spilled the
  early clip x/y temps and kept the same prolog/scratch hoist mismatch.
- `a/esrb-extra-probes` `SourceWip`: `486 / 496` bytes different. Merely
  compiling the extra functions in the same TU perturbs the earlier `SourceWip`
  body, so the probes are behind a second macro.
- `a/esrb-final-d2norecy` `/d2norecy` sweep on the default WIP symbols:
  `SourceWip` `468 / 496`, `RegisterWip` `472 / 496`, `PointerLoopWip`
  `467 / 496`. Unlike the sibling compositor WIP, this flag does not improve
  the best candidate.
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
- Ordered-temp probes confirmed that making the source follow the Ghidra temp
  order does not solve the allocator problem. VC4 either spills the short temps
  to `[ebp-*]` locals or changes comparison orientation, and the prolog still
  hoists `scratch_buffer` before `mov ebp, esp`.
- The original bottom/right rejection tests use `test`/`jl` after LEA and later
  `jge`/`jle` branches to the zero-clip block. Source candidates use compare
  against `0xff` in the best build for equivalent signed `>= 0` tests, which is
  an instruction-shape mismatch.
- The original row-copy loop uses ESI as source, EDI as destination, EDX as
  column count, and temporarily pushes EDI/ESI before the loop. The best source
  candidate uses EDX as destination and ECX as source, with no matching temporary
  pushes. This is register allocation and loop-shape drift.
- Enabling extra functions in this one TU changes earlier function codegen even
  when `SourceWip` itself is unchanged. Keep future probes either second-macro
  gated or in a separate isolated WIP file.
- This function has no direct calls, imports, or absolute address operands in
  the recovered body. Therefore there are no legal mask ranges for the current
  residuals.

Conclusion:
- Not promotable from readable C++ in this pass.
- The disabled TU preserves the readable shape and the measured source-shaping
  variants for a later allocator/schedule-focused attempt.
