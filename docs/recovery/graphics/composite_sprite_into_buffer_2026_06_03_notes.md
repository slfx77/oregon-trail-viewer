OtCompositeSpriteIntoBuffer_00010a30 WIP notes, 2026-06-03.

Scope:
- Original: Oregon32.exe VA 0x00410a30 / RVA 0x00010a30 / size 0x000002bb.
- Manifest row: `OtCompositeSpriteIntoBuffer_00010a30`, current candidate
  `_OtCompositeSpriteIntoBuffer_00010a30_Wip`.
- Exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`,
  symbol `_OtCompositeSpriteIntoBuffer_00010a30_Exact_RealCpp`.
- Placeholder WIP: `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`,
  a 3-argument cdecl placeholder previously noted as 693/699 residual.
- Ghidra source: `tools/ghidra/otwin32/output/onehundredfiftieth_resource_primitives_decompile.c`,
  function `OtCompositeSpriteIntoBuffer @ 00410a30`.
- Owned WIP TU:
  `src/otwin/_recovery/graphics/composite_sprite_into_buffer_20260603_wip.cpp`.
- The WIP TU is default-disabled. Enable with
  `/DOTWIN_ENABLE_COMPOSITE_SPRITE_INTO_BUFFER_20260603_WIP`.

Baseline:
- `git status --short --branch` showed many pre-existing dirty and untracked
  files outside this scope, including manifest/backlog changes.
- The requested VC4 baseline build failed before this WIP was added:
  `LINK : fatal error LNK1141: failure during build of exports file`.
  The failure occurred after compiling unrelated dirty/untracked WIP files.
- Because the full candidate DLL could not be built from the current tree, this
  pass used isolated one-file DLLs for measurement.

Behavior recovered:
- This is a `thiscall` sprite-buffer compositor:
  `this` is the source sprite, arguments are destination-region descriptor,
  destination pixel buffer, and base raw bitmap.
- Early exits require source pixels and destination buffer, then clip the
  destination region against the base bitmap and the sprite frame rectangle.
- Destination and source row strides are DWORD-aligned.
- Destination rows are addressed bottom-up through the scratch/background
  buffer.
- Source offset combines selected frame, source stride, row clipping, horizontal
  clipping, and optional horizontal flip.
- Pixels equal to `transparent_index` at source offset `+0x10` are skipped.

Artifacts measured:
- `artifacts/otmatch/composite-sprite-20260603-isolated`
  - First non-volatile source-pointer shape.
  - Raw diff: 681 / 699.
- `artifacts/otmatch/composite-sprite-20260603-isolated-v2`
  - Current source with `source_pixels` declared as a volatile pointer field.
  - Raw diff: 622 / 699.
- `artifacts/otmatch/composite-sprite-20260603-o1_d2norecy`
  - Current source compiled with `/O1 /d2norecy`.
  - Raw diff: 617 / 699. This is the best measured candidate.
- Flag sweep on current source:
  - `/O1`: 622 / 699.
  - `/O2`: 622 / 699.
  - `/O1 /d2noimmreg`: 622 / 699.
  - `/Od`: 673 / 699.
  - `/Os`: 673 / 699.
  - `/Ot`: 673 / 699.

Best measured symbol:
- `?OtCompositeSpriteIntoBuffer_00410a30_SourceWip@SpriteBlitter_00410a30_20260603@@QAEXPAU1@PAEPAURawIndexedBitmap_00410a30_20260603@@@Z`
- Candidate RVA in the best isolated DLL: `0x00001000`.

Best isolated build command:

```powershell
$out='artifacts\otmatch\composite-sprite-20260603-o1_d2norecy'
New-Item -ItemType Directory -Force -Path $out | Out-Null
$env:PATH='C:\msdev\bin;' + $env:PATH
$env:INCLUDE='C:\msdev\include;C:\msdev\mfc\include;' + $env:INCLUDE
$env:LIB='C:\msdev\lib;C:\msdev\mfc\lib;' + $env:LIB
& C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /d2norecy `
  /DOTWIN_ENABLE_COMPOSITE_SPRITE_INTO_BUFFER_20260603_WIP `
  /Fo"$out\composite_sprite_into_buffer_20260603_wip.obj" `
  src\otwin\_recovery\graphics\composite_sprite_into_buffer_20260603_wip.cpp
& C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG `
  /MAP:"$out\otwin-match-candidates.map" `
  /OUT:"$out\otwin-match-candidates.dll" `
  "$out\composite_sprite_into_buffer_20260603_wip.obj"
```

Best diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00010a30 -Size 0x000002bb `
  -CandidatePath artifacts\otmatch\composite-sprite-20260603-o1_d2norecy\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\composite-sprite-20260603-o1_d2norecy\otwin-match-candidates.map `
  -CandidateSymbol '?OtCompositeSpriteIntoBuffer_00410a30_SourceWip@SpriteBlitter_00410a30_20260603@@QAEXPAU1@PAEPAURawIndexedBitmap_00410a30_20260603@@@Z'
```

Non-maskable blockers:
- The original prolog is `push ebp; mov ebp,esp; sub esp,40h`. The best source
  candidate reaches the same initial memory compare only after reducing the
  frame to `sub esp,30h`; the stack layout and all frame-relative locals drift.
- The original loads `destination_region` into EDX and `base_bitmap` into ESI
  before the first clip checks. The source candidate keeps them as ESI and EDX,
  respectively, so the early instruction stream diverges after the shared
  null checks.
- The original widens destination width/height through DI/SI and later reuses
  EDX for source width. The source candidate uses EAX/EBX/EDI differently,
  including `movzx`, `lea`, and extra stack temporaries where the original uses
  `xor reg,reg` plus 16-bit loads.
- The original spills key values at fixed slots including `[ebp-40h]`,
  `[ebp-3Ch]`, `[ebp-38h]`, `[ebp-34h]`, `[ebp-30h]`, `[ebp-2Ch]`,
  `[ebp-28h]`, `[ebp-24h]`, `[ebp-20h]`, and `[ebp-1Ch]`. The candidate uses
  a smaller frame and different slot meanings.
- The row-copy loops in the original use ESI as source cursor, EDI as
  destination cursor, EDX as the column counter, and push/pop ESI/EDI around
  the loop bodies. The candidate uses different cursor/counter registers and
  has no matching loop prologue shape.
- This routine has no calls, imports, or absolute data references in the
  recovered body. All residual differences are instruction shape, register
  allocation, branch displacement, or stack-layout differences.

Legal masks:
- None. There are no relocation/IAT/direct-call/data-pointer byte ranges to
  mask, and the current residual is non-maskable semantic codegen drift.

Conclusion:
- Not byte-closed in this pass.
- The disabled WIP TU preserves a readable source-shaped candidate and the best
  measured residual for a later allocator/stack-layout-focused attempt.
