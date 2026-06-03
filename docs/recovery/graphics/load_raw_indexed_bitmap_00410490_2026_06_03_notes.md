# OtLoadRawIndexedBitmap 00410490 notes, 2026-06-03

Target: `OtLoadRawIndexedBitmap_00010490`, Oregon32.exe VA `0x00410490`,
RVA `0x00010490`, size `0x000000bf` (`191` bytes).

Manifest WIP symbol:

```text
?OtLoadRawIndexedBitmap_00410490_Semantic@RawIndexedBitmapLoad_00410490@@QAEPAU1@PAXHHPBX@Z
```

New default-disabled WIP TU:

```text
src/otwin/_recovery/graphics/load_raw_indexed_bitmap_20260603_wip.cpp
```

Enable only for local measurements:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\lrib2 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_20260603_WIP
```

## Baseline

Default-disabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\lrib4 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

The new WIP file does not alter the manifest candidate when disabled:

```text
?OtLoadRawIndexedBitmap_00410490_Semantic@RawIndexedBitmapLoad_00410490@@QAEPAU1@PAXHHPBX@Z
  artifact dir a\lrib4
  candidate RVA 0x0003e7e0
  raw diff 113/191
```

The generated exact scaffold still matches the original bytes in `a\lrib1`:

```text
_OtLoadRawIndexedBitmap_00010490_Exact_RealCpp
  candidate RVA 0x00015fb7
  raw diff 0/191
```

## 2026-06-03 probes

### Source-only volatile SizeofResource probe

Symbol:

```text
?OtLoadRawIndexedBitmapVolatileSizeof_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
```

Measured in `a\lrib2`:

```text
candidate RVA 0x0003e8a0
raw diff 119/191
```

This tried a volatile function-pointer slot for `SizeofResource` to force a
register call. It regressed module/resource register allocation (`edi` became
`ebp` around the resource calls) and still did not emit the original
`mov ebp, [ptr]; call ebp` shape.

### Source-only FreeResource tail order probe

Symbol:

```text
?OtLoadRawIndexedBitmapStoreAfterFree_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
```

Measured in `a\lrib2`:

```text
candidate RVA 0x0003e960
raw diff 113/191
```

This moved the owned-pixel store before the `FreeResource` handle capture. VC4
emitted `mov [ebx+4], eax; mov ecx, [ebx]; push ecx`, which is still not the
original `mov ecx, [ebx]; mov [ebx+4], eax; push ecx`. The first allocation
argument hoist and `SizeofResource` call-form drift also remain.

### Backend flag pass

Command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\lrib3 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_20260603_WIP /d2cost0
```

Results were unchanged for the source probes:

```text
VolatileSizeof: 119/191
StoreAfterFree: 113/191
ScheduleReference: 36/191
```

## Mask-valid schedule reference

Symbol:

```text
?OtLoadRawIndexedBitmapScheduleReference_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
```

Measured in `a\lrib2`:

```text
candidate RVA 0x0003ea20
raw diff 36/191
all diff offsets:
0x32, 0x33, 0x34, 0x35, 0x3c, 0x3d, 0x3e, 0x3f,
0x55, 0x56, 0x57, 0x58, 0x5f, 0x60, 0x61, 0x62,
0x68, 0x69, 0x6a, 0x6b, 0x73, 0x74, 0x75, 0x76,
0x7f, 0x80, 0x81, 0x82, 0x8a, 0x8b, 0x8c, 0x8d,
0xa9, 0xaa, 0xab, 0xac
```

Legal mask ranges, decimal:

```text
50-53 60-63 85-88 95-98 104-107 115-118 127-130 138-141 169-172
```

Legal mask ranges, hex:

```text
0x32-0x35 0x3c-0x3f 0x55-0x58 0x5f-0x62 0x68-0x6b
0x73-0x76 0x7f-0x82 0x8a-0x8d 0xa9-0xac
```

Justification:

- `0x32-0x35`: pointer operand for first `PTR_GlobalAlloc_00410490_20260603`.
- `0x3c-0x3f`: pointer operand for first `PTR_GlobalLock_00410490_20260603`.
- `0x55-0x58`: pointer operand for `PTR_FindResourceA_00410490_20260603`.
- `0x5f-0x62`: pointer operand for `PTR_LoadResource_00410490_20260603`.
- `0x68-0x6b`: pointer operand for `PTR_LockResource_00410490_20260603`.
- `0x73-0x76`: pointer operand in `mov ebp, [PTR_SizeofResource_00410490_20260603]`.
- `0x7f-0x82`: pointer operand for second `PTR_GlobalAlloc_00410490_20260603`.
- `0x8a-0x8d`: pointer operand for second `PTR_GlobalLock_00410490_20260603`.
- `0xa9-0xac`: pointer operand for `PTR_FreeResource_00410490_20260603`.

No opcode, register, stack displacement, branch, or instruction-length bytes
remain different in the schedule reference. It is a mask reference only, not a
readable source-only promotion candidate.

## Non-maskable source-only blockers

The best source-only shape remains non-promotable:

- Offsets `0x19-0x29`: VC4 hoists `push 228h; push esi` before the zero stores.
  Original stores `[ebx+18]`, `[ebx+1c]`, `[ebx+8]`, then pushes `0x228`, stores
  `[ebx]`, pushes `esi`, and only then stores `[ebx+0c]` and `[ebx+4]`.
- Offsets `0x71-0x78`: source C++ still emits an indirect memory call for
  `SizeofResource`; original loads the function pointer into `ebp` and calls
  `ebp`.
- Offsets around `0xa1-0xa7`: the source-only tail cannot reproduce the exact
  `FreeResource` handle-load/store/push order. The tested orders emit either
  `mov ecx, [ebx]; push ecx; mov [ebx+4], eax` or
  `mov [ebx+4], eax; mov ecx, [ebx]; push ecx`.
- The remaining post-tail drift follows from the earlier instruction-length and
  branch-distance differences, so masks would cover real codegen differences.

Conclusion: keep the manifest on the exact/current WIP row. The 2026-06-03
source-only probes did not improve beyond `113/191`. The schedule-reference
function is mask-valid for address operands only, but it is intentionally
implemented as a naked schedule reference and should not be promoted as readable
semantic C++.
