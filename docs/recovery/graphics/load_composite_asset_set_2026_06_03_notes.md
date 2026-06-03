# OtLoadCompositeAssetSet 2026-06-03 Notes

## Target

- Manifest row: `OtLoadCompositeAssetSet_00006010`
- Original: `Oregon32.exe` VA `0x00406010`, RVA `0x00006010`, size `0x225`
- Current accepted symbol: `_OtLoadCompositeAssetSet_00006010_Wip`
- Current accepted WIP location: `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`
- Exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`, symbol `_OtLoadCompositeAssetSet_00006010_Exact_RealCpp`
- Manifest note before this attempt: root WIP measured `526/549` residual on 2026-05-21.

## Dossier

Primary evidence:

- `tools/ghidra/otwin32/output/onehundredfiftythird_trail_map_display_decompile.c`
- `tools/ghidra/otwin32/output/onehundredfiftythird_trail_map_display_neighborhood.txt`
- `docs/recovery/trail/trail_map_display_notes.md`
- original dumpbin window for `0x00406010..0x00406235`

Recovered behavior:

- `this` is a trail-map composite at `ecx`, returned with `ret 8`.
- Parameters are `HMODULE module` and `LPCSTR descriptor_id`.
- Descriptor resource type is `0x07d6`. The descriptor is 9 shorts:
  `x`, `y`, `width`, `height`, `bitmap_resource_id`, then four type-`0x07d9` polyline resource ids.
- Stores geometry into `+0x40/+0x44/+0x48/+0x4c`.
- If descriptor short `4` is nonzero, allocates `0x28`, constructs a positioned bitmap with descriptor `0`, stores it at `+0x00`, then calls the indexed-bitmap loader with module, bitmap id, x, y, width, height.
- Loads four optional type-`0x07d9` resources into handles `+0x18/+0x1c/+0x20/+0x24`; each nonzero handle is locked into point pointers `+0x2c/+0x30/+0x34/+0x38`, otherwise the pointer slot is zeroed.
- Sets selected variant `+0x10 = 1`, progress segment `+0x14 = 0`, calls `OtSelectTrailMapPolylineVariant`, creates a solid red width-2 pen into `+0x3c`, frees the descriptor handle, and returns `this`.
- The prologue includes VC4 C++ EH around the allocation/constructor window. Handler target is original `0x0040612f`; cleanup funclet at `0x00406139` deletes the raw allocation from `[ebp-14h]`.

## WIP Attempt

Added default-disabled isolated TU:

- `src/otwin/_recovery/graphics/load_composite_asset_set_20260603_wip.cpp`
- Guard: `OTWIN_ENABLE_LOAD_COMPOSITE_ASSET_SET_20260603_WIP`
- Candidate member symbol:
  `?OtLoadCompositeAssetSet_20260603_Wip@TrailMapComposite_00406010_20260603@@QAEPAU1@PAXPBD@Z`

Focused object build:

```powershell
cl.exe /nologo /c /Gd /Zl /O1 /GX `
  /DOTWIN_ENABLE_LOAD_COMPOSITE_ASSET_SET_20260603_WIP=1 `
  /Foartifacts\otmatch\load-composite-20260603-wip4-final\load_composite_asset_set_20260603_wip.obj `
  src\otwin\_recovery\graphics\load_composite_asset_set_20260603_wip.cpp
```

The forced isolated link is only a comparison artifact; it reports unresolved
`OtAllocateNewBlock_00406010_20260603`, `__except_list`, `operator delete`, and
`__CxxFrameHandler`, then emits a DLL due to `/FORCE:UNRESOLVED`.

Artifact dir:

- `artifacts/otmatch/load-composite-20260603-wip4-final`
- Diff/disasm transcript:
  `artifacts/otmatch/load-composite-20260603-wip4-final/load_composite_asset_set_20260603_wip.diff-disasm.txt`

Best residual from the forced-link artifact:

```text
Original RVA:  0x00006010
Candidate RVA: 0x00001060
Size:          549 bytes
Differences:   148 / 549
```

## Residual And Blockers

Not byte-closed.

Good alignment:

- Candidate body is exactly `0x225` bytes.
- EH prologue/epilogue size, raw allocation cleanup window, main branch layout,
  auxiliary resource-load clusters, variant-selection call, `CreatePen`, and
  `FreeResource` tail all have the same broad instruction schedule.
- The best source form uses the `module` parameter directly; this restores the
  original geometry load order for `right = x + width`.

Blocking mismatch:

- VC4 assigns the failure flag and descriptor pointer to `ebx`, and keeps module
  in `edi`.
- Original assigns the failure flag to `edi`, reuses `edi` for the locked
  descriptor pointer, and keeps module in `ebx`.
- This is real opcode/register drift throughout the function, not a legal mask
  candidate. Examples: original `xor edi,edi` / `push ebx` API calls /
  `[edi+offset]` descriptor reads; WIP emits `xor ebx,ebx` / `push edi` /
  `[ebx+offset]`.

No final legal masks are proposed because the row is not structurally closed.
Likely future mask classes, after the register allocation is fixed, are limited
to EH handler/data addresses, IAT operands, and direct helper-call rel32s.

Verification status:

- Full baseline candidate build was attempted first and is currently blocked by
  the dirty-tree link failure `LINK : fatal error LNK1141: failure during build
  of exports file`.
- No manifest or backlog rows were edited.
