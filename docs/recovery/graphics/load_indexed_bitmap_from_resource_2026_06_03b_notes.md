# OtLoadIndexedBitmapFromResource 2026-06-03b Notes

Target row:

- Manifest name: `OtLoadIndexedBitmapFromResource_0000b870`
- Program: `Oregon32.exe`
- Original VA/RVA: `0x0040b870` / `0x0000b870`
- Size: `0x1c7` bytes (`455`)
- Current accepted manifest symbol: `_OtLoadIndexedBitmapFromResource_0000b870_Wip`
- Exact scaffold symbol: `_OtLoadIndexedBitmapFromResource_0000b870_Exact_RealCpp`
- Exact scaffold location: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`
- Current placeholder source: `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`
- Ghidra source: `tools/ghidra/otwin32/output/onehundredfiftieth_resource_primitives_decompile.c`
- Ghidra neighborhood: `tools/ghidra/otwin32/output/onehundredfiftieth_resource_primitives_neighborhood.txt`
- Prior attempt notes: `docs/recovery/graphics/load_indexed_bitmap_from_resource_2026_06_03_notes.md`

Behavior summary:

- If width and height are both nonzero, refreshes positioned-bitmap geometry.
- Releases the previous BITMAPINFO handle with `GlobalUnlock` and `GlobalFree`.
- Releases the previous indexed-pixel handle with `FreeResource`.
- Allocates `0x228` bytes for a `BITMAPINFOHEADER` plus 256 WORD palette indexes.
- Initializes an 8-bit `DIB_PAL_COLORS` header and palette-index table.
- Loads RT_RCDATA (`type 0x000a`), copies the resource bytes into owned global memory, frees the loaded resource handle, and stores the owned handle/pointer.

Baseline:

- `git status --short --branch` already showed dirty manifest/backlog/product/WIP files from other work. Those were treated as baseline.
- The requested baseline VC4 build failed before edits with `LINK : fatal error LNK1141: failure during build of exports file`, so a full manifest match was not available from the current checkout.
- Existing successful artifact `a/final168` still proves the generated exact scaffold byte target:
  - Symbol: `_OtLoadIndexedBitmapFromResource_0000b870_Exact_RealCpp`
  - Candidate RVA: `0x00011964`
  - Raw diff: `0/455`

Scoped 2026-06-03b WIP:

- Source file: `src/otwin/_recovery/graphics/load_indexed_bitmap_from_resource_20260603b_wip.cpp`
- Guard macro: `OTWIN_ENABLE_LOAD_INDEXED_BITMAP_FROM_RESOURCE_20260603B_WIP`
- Default state: disabled, so normal candidate builds only see an empty TU.
- Candidate symbol:
  `?OtLoadIndexedBitmapFromResource_20260603b_Wip@PositionedBitmap_0040b870b_20260603@@QAEHPAXGFFFF@Z`
- Focused artifact dir: `artifacts/otmatch/b870b-probe`
- Focused candidate RVA: `0x00001000`
- Focused raw diff: `374/455`
- Candidate text size: `0x1c3`, four bytes shorter than the original.

Focused build command:

```powershell
$repo = (Get-Location).Path
$out = Join-Path $repo 'artifacts\otmatch\b870b-probe'
New-Item -ItemType Directory -Force -Path $out | Out-Null
$env:PATH = 'C:\msdev\bin;' + $env:PATH
$env:INCLUDE = 'C:\msdev\include;C:\msdev\mfc\include'
$env:LIB = 'C:\msdev\lib;C:\msdev\mfc\lib'
& C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /DOTWIN_ENABLE_LOAD_INDEXED_BITMAP_FROM_RESOURCE_20260603B_WIP=1 `
  "/Fo$out\b870b.obj" `
  "$repo\src\otwin\_recovery\graphics\load_indexed_bitmap_from_resource_20260603b_wip.cpp"
& C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG `
  "/MAP:$out\b870b.map" "/PDB:$out\b870b.pdb" "/OUT:$out\b870b.dll" "$out\b870b.obj"
```

Diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0000b870 -Size 0x1c7 `
  -CandidatePath artifacts\otmatch\b870b-probe\b870b.dll `
  -CandidateMapPath artifacts\otmatch\b870b-probe\b870b.map `
  -CandidateSymbol '?OtLoadIndexedBitmapFromResource_20260603b_Wip@PositionedBitmap_0040b870b_20260603@@QAEHPAXGFFFF@Z'
```

What matches:

- BITMAPINFO/palette initialization keeps the same broad instruction schedule as the original.
- The copy tail still emits `rep movsd` followed by `rep movsb`.
- The WIP uses the semantically correct split between `GlobalLock` for owned global-memory handles and `LockResource` for loaded resource handles.

Residual blockers:

- Prologue and geometry setup are still non-maskable. Original starts with `mov dx,[esp+14h]`, then reserves the local stack slot; the candidate starts with stack reservation and preserved-register pushes, then loads width into `di`.
- Geometry arithmetic still uses different registers from the original (`edx`/`esi`/`di`/`cx` in the candidate versus `ecx`/`edi`/`dx`/`si` in the original).
- `GlobalFree` and `FindResourceA` still do not use the original `mov ebp,[ptr]; call ebp` shape.
- `GlobalAlloc` is cached in `esi`, but VC4 still schedules the pointer load before pushing `0x228`; original pushes `0x228`, loads `esi`, then pushes zero.
- The b variant improved the focused source-only diff from the prior isolated `375/455` to `374/455`, but the improvement is not promotion-relevant.

Mask status:

- No masks are proposed. Many remaining differences are legal address operands, but the function is not close enough to mask because opcode, register, stack-schedule, branch layout, and length differences remain.

Conclusion:

- Not byte-closed.
- Keep the manifest on the current accepted placeholder/exact path.
- Preserve `src/otwin/_recovery/graphics/load_indexed_bitmap_from_resource_20260603b_wip.cpp` as a readable, default-disabled source-only WIP for future shaping.
