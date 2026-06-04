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

## 2026-06-03 continuation pass

Added four more source-only probes to the same default-disabled TU:

```text
src/otwin/_recovery/graphics/load_raw_indexed_bitmap_20260603_wip.cpp
```

Build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\lrib-20260603-probes2 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_20260603_WIP
```

Measured symbols:

```text
?OtLoadRawIndexedBitmapCalleeCommaAlloc_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
  candidate RVA 0x0003ee60
  raw diff 159/191

?OtLoadRawIndexedBitmapSizeofAssignCall_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
  candidate RVA 0x0003ef20
  raw diff 113/191

?OtLoadRawIndexedBitmapIntegerSizeof_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
  candidate RVA 0x0003efe0
  raw diff 113/191

?OtLoadRawIndexedBitmapTailComma_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
  candidate RVA 0x0003f0a0
  raw diff 113/191

?OtLoadRawIndexedBitmapScheduleReference_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
  candidate RVA 0x0003f160
  raw diff 36/191
```

The schedule-reference diff offsets are unchanged:

```text
0x32, 0x33, 0x34, 0x35, 0x3c, 0x3d, 0x3e, 0x3f,
0x55, 0x56, 0x57, 0x58, 0x5f, 0x60, 0x61, 0x62,
0x68, 0x69, 0x6a, 0x6b, 0x73, 0x74, 0x75, 0x76,
0x7f, 0x80, 0x81, 0x82, 0x8a, 0x8b, 0x8c, 0x8d,
0xa9, 0xaa, 0xab, 0xac
```

The legal decimal mask ranges also remain unchanged:

```text
50-53 60-63 85-88 95-98 104-107 115-118 127-130 138-141 169-172
```

Each range is still only a pointer operand for a recovery function-pointer
slot: first `GlobalAlloc`, first `GlobalLock`, `FindResourceA`,
`LoadResource`, `LockResource`, `SizeofResource`, second `GlobalAlloc`, second
`GlobalLock`, and `FreeResource`. No opcode, register, stack displacement,
branch, or instruction-length bytes are included in those masks.

### New probe outcomes

- `CalleeCommaAlloc`: tried putting the first `GlobalAlloc` callee behind a
  comma expression so the zero stores could be scheduled around argument
  pushes. VC4 inserted `mov eax, [PTR_GlobalAlloc]; call eax`, delayed the
  `[ebx+8]` and `[ebx]` zero stores, and regressed to `159/191`.
- `SizeofAssignCall`: tried `(sizeof_resource = PTR_SizeofResource)(...)`.
  VC4 still folded the single-use local to `call dword ptr [PTR_SizeofResource]`
  instead of the original `mov ebp, [PTR_SizeofResource]; call ebp`.
- `IntegerSizeof`: tried casting `PTR_SizeofResource` through a register-sized
  integer local inside the callee expression. VC4 optimized it back to the same
  memory-indirect call form at object offset `0x71`.
- `TailComma`: tried placing the old resource-handle load, new pixel-pointer
  store, and argument value in one comma expression. VC4 still emitted
  `mov ecx, [ebx]; push ecx; mov [ebx+4], eax`, not the original
  `mov ecx, [ebx]; mov [ebx+4], eax; push ecx`.

Default-disabled verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\lrib-20260603-disabled-check `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

The added probes do not perturb the normal candidate when disabled:

```text
?OtLoadRawIndexedBitmap_00410490_Semantic@RawIndexedBitmapLoad_00410490@@QAEPAU1@PAXHHPBX@Z
  candidate RVA 0x0003ec20
  raw diff 113/191

_OtLoadRawIndexedBitmap_00010490_Exact_RealCpp
  candidate RVA 0x00015fb7
  raw diff 0/191
```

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

## 2026-06-03 continuation pass 3

Added eight focused source-only probes to the same default-disabled TU:

```text
src/otwin/_recovery/graphics/load_raw_indexed_bitmap_20260603_wip.cpp
```

The current shared worktree failed the full opt-in candidate link with:

```text
Program 'link.exe' failed to run: The filename or extension is too long
```

The WIP TU compiled successfully, so measurements below used a reduced
single-object comparison DLL. This artifact is valid for symbol byte/disasm
diffing of this TU only; it is not a full-manifest verification artifact.

Compile/link artifact:

```text
a\lrib-20260603-codex3\otwin-lrib-minimal.dll
a\lrib-20260603-codex3\otwin-lrib-minimal.map
```

Compile shape:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /DOTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_20260603_WIP `
  /Foa\lrib-20260603-codex3\src_otwin__recovery_graphics_load_raw_indexed_bitmap_20260603_wip.obj `
  src\otwin\_recovery\graphics\load_raw_indexed_bitmap_20260603_wip.cpp
```

The reduced DLL was linked from that object with explicit exports for the
measured WIP symbols and `/DLL /NOENTRY /OPT:NOREF /DEBUG`.

Final all-symbol measurements in `a\lrib-20260603-codex3`:

```text
VolatileSizeof         0x00001000  119/191
StoreAfterFree         0x000010c0  113/191
CalleeCommaAlloc       0x00001180  154/191
SizeofAssignCall       0x00001240  113/191
IntegerSizeof          0x00001300  113/191
TailComma              0x000013c0  113/191
SizeofVolatileLocal    0x00001480  118/191
SizeofPointerSlot      0x00001550  113/191
FreeLocal              0x00001610  100/191
FreeLocalHandleFirst   0x000016d0   93/191
FreeLocalStoreFirst    0x00001790   94/191
FreeLocalVolatileStore 0x00001850   99/191
FreeLocalComma         0x00001910   93/191
TailVolatile           0x000019d0  113/191
ScheduleReference      0x00001a90   36/191
```

New probe outcomes:

- `SizeofVolatileLocal`: used a volatile function-pointer local for
  `SizeofResource`; regressed to `118/191` and did not produce the original
  `mov ebp, [SizeofResource]; call ebp`.
- `SizeofPointerSlot`: dereferenced a volatile pointer-to-function-pointer
  slot; remained `113/191` and still folded to `call dword ptr [SizeofResource]`.
- `FreeLocal`: cached `PTR_FreeResource` in a register local; final TU codegen
  is `100/191`.
- `FreeLocalHandleFirst`: loads the old resource handle before loading the
  `FreeResource` local and is the best source-only shape at `93/191`.
- `FreeLocalStoreFirst`: stores the new pixel pointer before capturing the old
  handle; `94/191`.
- `FreeLocalVolatileStore`: uses a volatile pixel-pointer store in the
  `FreeResource`-local shape; `99/191`.
- `FreeLocalComma`: puts the pixel-pointer store in the register-callee call
  argument expression; ties best source-only at `93/191`.
- `TailVolatile`: uses a volatile pixel-pointer store with the original
  memory-indirect `FreeResource` callee shape; remained `113/191`.

Best source-only tail shape (`FreeLocalHandleFirst` and `FreeLocalComma`) is:

```text
mov ecx, dword ptr [ebx]
mov edx, dword ptr [PTR_FreeResource_00410490_20260603]
push ecx
mov dword ptr [ebx+4], eax
call edx
```

Original tail is:

```text
mov ecx, dword ptr [ebx]
mov dword ptr [ebx+4], eax
push ecx
call dword ptr [0043D46C]
```

This is not maskable: the source-only best still has a register-callee
`FreeResource` call and the `push ecx` remains before the `[ebx+4]` store.

Per-file C2 flag sweep against `FreeLocalHandleFirst`:

```text
baseline   93/191  a\lrib-20260603-c2-baseline
/d2cost0   93/191  a\lrib-20260603-c2-d2cost0
/d2norecy  97/191  a\lrib-20260603-c2-d2norecy
/d2norisc  97/191  a\lrib-20260603-c2-d2norisc
/d2nosched 133/191 a\lrib-20260603-c2-d2nosched
/d2sched1  132/191 a\lrib-20260603-c2-d2sched1
```

Reverified mask-only schedule reference:

```text
?OtLoadRawIndexedBitmapScheduleReference_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
  artifact: a\lrib-20260603-codex3
  candidate RVA: 0x00001a90
  raw diff: 36/191
```

Legal mask ranges remain unchanged:

```text
decimal: 50-53 60-63 85-88 95-98 104-107 115-118 127-130 138-141 169-172
hex:     0x32-0x35 0x3c-0x3f 0x55-0x58 0x5f-0x62 0x68-0x6b
         0x73-0x76 0x7f-0x82 0x8a-0x8d 0xa9-0xac
```

Those bytes are only pointer operands for the recovery slots:
first `GlobalAlloc`, first `GlobalLock`, `FindResourceA`, `LoadResource`,
`LockResource`, `SizeofResource`, second `GlobalAlloc`, second `GlobalLock`,
and `FreeResource`. No opcode, register, displacement, branch, or
instruction-length bytes are included. Caveat: this remains a naked schedule
reference, not a readable source-only promotion candidate.

Current source-only blockers:

- Initial zeroing still emits `push 228h; push esi` before the zero stores,
  instead of the original interleaved store/push/store schedule.
- `SizeofResource` still emits `call dword ptr [PTR_SizeofResource]`, not the
  original `mov ebp, [PTR_SizeofResource]; call ebp`.
- The best source-only tail lowers the raw count but replaces the original
  memory-indirect `FreeResource` call with a register-callee call and still
  pushes the old handle before storing the owned pixel pointer.

## 2026-06-04 pass

Fresh disabled baseline build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\raw_bitmap_20260604_baseline `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

The full manifest summary for this shared WIP tree reports `156/856` failures.
This is broader WIP baseline noise, not a new lane-specific regression. The
target lane measured:

```text
?OtLoadRawIndexedBitmap_00410490_Semantic@RawIndexedBitmapLoad_00410490@@QAEPAU1@PAXHHPBX@Z
  artifact: a\raw_bitmap_20260604_baseline
  candidate RVA: 0x0003ec20
  raw diff: 113/191

_OtLoadRawIndexedBitmap_00010490_Exact_RealCpp
  artifact: a\raw_bitmap_20260604_baseline
  candidate RVA: 0x00015fb7
  raw diff: 0/191
```

Opt-in WIP build before new probes:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\raw_bitmap_20260604_current_wip `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_20260603_WIP
```

Fresh residuals matched the 2026-06-03 characterization:

```text
VolatileSizeof               119/191
StoreAfterFree               113/191
CalleeCommaAlloc             159/191
SizeofAssignCall             113/191
IntegerSizeof                113/191
TailComma                    113/191
SizeofVolatileLocal          118/191
SizeofPointerSlot            113/191
FreeLocal                    100/191
FreeLocalHandleFirst          93/191
FreeLocalStoreFirst           94/191
FreeLocalVolatileStore        99/191
FreeLocalComma                93/191
TailVolatile                 113/191
ScheduleReference             36/191
```

Added four more source-only probes to
`src/otwin/_recovery/graphics/load_raw_indexed_bitmap_20260603_wip.cpp`:

```text
?OtLoadRawIndexedBitmapArgSideEffectAlloc_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
?OtLoadRawIndexedBitmapOrderedAllocFreeLocal_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
?OtLoadRawIndexedBitmapInitialVolatileFreeLocal_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
?OtLoadRawIndexedBitmapVolatileHandleDirectFree_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
```

Measured in:

```text
a\raw_bitmap_20260604_probe1
```

Results:

```text
FreeLocalHandleFirst             0x0003f3b0   93/191
FreeLocalComma                   0x0003f5f0   93/191
ArgSideEffectAlloc               0x0003f770   93/191
OrderedAllocFreeLocal            0x0003f830   93/191
InitialVolatileFreeLocal         0x0003f8f0   99/191
VolatileHandleDirectFree         0x0003f9b0  116/191
ScheduleReference                0x0003fa80   36/191
```

Probe outcomes:

- `ArgSideEffectAlloc`: moved several first-allocation zero stores into
  `GlobalAlloc` argument comma expressions while keeping the best
  `FreeLocalHandleFirst` tail. VC4 optimized it back to the same schedule as
  `FreeLocalHandleFirst`: `push 228h; push esi`, then all six zero stores.
  Residual tied best source-only at `93/191`.
- `OrderedAllocFreeLocal`: split the early zero block so only the
  `indexed_pixels_handle`, `bitmap_info`, and `indexed_pixels` clears were in
  the first call argument. This also collapsed to the same `93/191` codegen.
- `InitialVolatileFreeLocal`: used volatile-qualified initial zero stores with
  the current best free-local tail. It regressed to `99/191`; the volatile
  stores still did not produce the original store/push/store interleave.
- `VolatileHandleDirectFree`: used a volatile old-resource handle local with
  the direct memory-indirect `FreeResource` call form. It regressed to
  `116/191` due to stack spill/reload noise and did not recover the original
  tail order.

The tied best source-only probes still have the same non-maskable shape as
`FreeLocalHandleFirst`:

```text
0x19: push 228h; push esi before the zero stores
0x71: call dword ptr [PTR_SizeofResource], not mov ebp, [PTR_SizeofResource]; call ebp
0xa1: mov edx, [PTR_FreeResource]; push ecx; mov [ebx+4], eax; call edx
```

Original at the tail remains:

```text
mov ecx, dword ptr [ebx]
mov dword ptr [ebx+4], eax
push ecx
call dword ptr [0043D46C]
```

Backend flag pass against `ArgSideEffectAlloc`:

```text
a\raw_bitmap_20260604_d2noforder   /d2noforder   93/191
a\raw_bitmap_20260604_d2nojsched   /d2nojsched   93/191
a\raw_bitmap_20260604_d2nofpeep    /d2nofpeep    93/191
a\raw_bitmap_20260604_d2nocombine  /d2nocombine  93/191
a\raw_bitmap_20260604_d2norecy     /d2norecy     93/191
a\raw_bitmap_20260604_d2norisc     /d2norisc     93/191
a\raw_bitmap_20260604_d2nosched    /d2nosched    93/191
```

No tested C2 backend flag moved the best source-only residual.

Reverified mask-only schedule reference in `a\raw_bitmap_20260604_probe1`:

```text
?OtLoadRawIndexedBitmapScheduleReference_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
  candidate RVA: 0x0003fa80
  raw diff: 36/191
```

Diff offsets:

```text
0x32-0x35 0x3c-0x3f 0x55-0x58 0x5f-0x62 0x68-0x6b
0x73-0x76 0x7f-0x82 0x8a-0x8d 0xa9-0xac
```

Decimal mask ranges:

```text
50-53 60-63 85-88 95-98 104-107 115-118 127-130 138-141 169-172
```

These are still only recovery-slot pointer operands for first `GlobalAlloc`,
first `GlobalLock`, `FindResourceA`, `LoadResource`, `LockResource`,
`SizeofResource`, second `GlobalAlloc`, second `GlobalLock`, and
`FreeResource`. No opcode, register, stack displacement, branch, or
instruction-length bytes are included.

Conclusion for this pass: no byte-identical or mask-only-valid readable
semantic C++ candidate was found. The only mask-only-valid candidate remains
the naked schedule reference, which is useful for documenting the exact
instruction schedule but is not a readable semantic promotion target.

## 2026-06-04 direct-import continuation

Scope stayed limited to
`src/otwin/_recovery/graphics/load_raw_indexed_bitmap_20260603_wip.cpp`.
No manifest, backlog, exact scaffold, generated file, or product source was
edited.

Added readable source-only probes for direct Win32 imports and alternate
`SizeofResource`/`FreeResource` scheduling:

- `OtLoadRawIndexedBitmapSizeofVolatileValueFreeLocal_00410490_Wip`
- `OtLoadRawIndexedBitmapSizeofUnionFreeLocal_00410490_Wip`
- `OtLoadRawIndexedBitmapDirectImportFreeLocal_00410490_Wip`
- `OtLoadRawIndexedBitmapDirectImportFreeLocalComma_00410490_Wip`
- `OtLoadRawIndexedBitmapDirectImportVolatileTailComma_00410490_Wip`

Best verified readable candidate:

```text
?OtLoadRawIndexedBitmapDirectImportFreeLocal_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
artifact: artifacts\codex-load-raw-indexed-20260604\probe2
candidate RVA: 0x00001f30
raw residual: 57/191
```

Mask status: not mask-only-valid. Thirty-six bytes are legal import/IAT
operand material, but the remaining bytes include real instruction-order drift
in the initial `GlobalAlloc` setup and tail register/order drift near the
resource-copy cleanup.

The only mask-only-valid shape remains the naked schedule reference at
`36/191`; it is still a schedule oracle, not a readable semantic promotion
target.
