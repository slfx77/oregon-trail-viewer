# OtLoadRawIndexedBitmap 00410490 notes, 2026-06-04 worker

Target: `OtLoadRawIndexedBitmap_00010490`, Oregon32.exe VA `0x00410490`,
RVA `0x00010490`, size `0x000000bf` (`191` bytes).

Owned WIP TU:

```text
src/otwin/_recovery/graphics/load_raw_indexed_bitmap_20260603_wip.cpp
```

This pass stayed default-disabled under:

```text
OTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_20260603_WIP
```

No manifest, backlog, product source, exact/generated file, or build script was
edited.

## Full-build baseline

Requested disabled build from `O:\`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\raw_indexed_bitmap_20260604_worker\b0_disabled `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

The build compiled through the shared source tree but failed at the final link:

```text
Program 'link.exe' failed to run: The filename or extension is too long
```

This is the current shared-WIP link-command length failure, so no full disabled
candidate DLL was produced in `b0_disabled`.

## Reduced single-object artifacts

Because the full link failed, source-probe measurements used a reduced DLL
containing only the owned WIP TU. This is valid for symbol byte/disasm diffing
of this function only; it is not a full-manifest verification artifact.

Current pre-edit measurement artifact:

```text
a\raw_indexed_bitmap_20260604_worker\b1_current_min\otwin-lrib-minimal.dll
a\raw_indexed_bitmap_20260604_worker\b1_current_min\otwin-lrib-minimal.map
```

Post-probe measurement artifact:

```text
a\raw_indexed_bitmap_20260604_worker\b2_tail_probes_min\otwin-lrib-minimal.dll
a\raw_indexed_bitmap_20260604_worker\b2_tail_probes_min\otwin-lrib-minimal.map
```

Compile/link shape:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /DOTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_20260603_WIP `
  /Foa\raw_indexed_bitmap_20260604_worker\b2_tail_probes_min\load_raw_indexed_bitmap_20260603_wip.obj `
  src\otwin\_recovery\graphics\load_raw_indexed_bitmap_20260603_wip.cpp

C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /OPT:NOREF /DEBUG `
  /MAP:a\raw_indexed_bitmap_20260604_worker\b2_tail_probes_min\otwin-lrib-minimal.map `
  /OUT:a\raw_indexed_bitmap_20260604_worker\b2_tail_probes_min\otwin-lrib-minimal.dll `
  a\raw_indexed_bitmap_20260604_worker\b2_tail_probes_min\load_raw_indexed_bitmap_20260603_wip.obj `
  kernel32.lib
```

## Baseline rechecks

Best readable direct-import probe before this pass:

```text
?OtLoadRawIndexedBitmapDirectImportFreeLocal_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
  artifact: a\raw_indexed_bitmap_20260604_worker\b1_current_min
  candidate RVA: 0x00001f30
  raw diff: 57/191
```

Existing direct-import volatile-tail probe:

```text
?OtLoadRawIndexedBitmapDirectImportVolatileTailComma_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
  artifact: a\raw_indexed_bitmap_20260604_worker\b1_current_min
  candidate RVA: 0x000020b0
  raw diff: 55/191
```

This `55/191` shape remains the best readable source-only shape from the
previous probes. It is not mask-valid: after the 36 legal pointer-operand bytes,
the remaining drift includes initial `GlobalAlloc` argument scheduling and the
tail `push ecx` / `[ebx+4]` store order.

## Added source-only tail probes

Added four direct-import variants:

```text
?OtLoadRawIndexedBitmapDirectImportDirectFree_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
?OtLoadRawIndexedBitmapDirectImportStoreFirst_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
?OtLoadRawIndexedBitmapDirectImportVolatileHandle_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
?OtLoadRawIndexedBitmapDirectImportInitialVolatile_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
```

Measured in `a\raw_indexed_bitmap_20260604_worker\b2_tail_probes_min`:

```text
DirectImportDirectFree         candidate RVA 0x00002170  raw diff 55/191
DirectImportStoreFirst         candidate RVA 0x00002230  raw diff 56/191
DirectImportVolatileHandle     candidate RVA 0x000022f0  raw diff 79/191
DirectImportInitialVolatile    candidate RVA 0x000023c0  raw diff 55/191
ScheduleReference              candidate RVA 0x00002480  raw diff 36/191
```

Probe outcomes:

- `DirectImportDirectFree`: removed the cached `FreeResource` local and called
  the import directly. VC4 emitted the same best tail as the prior volatile-tail
  probe: `mov ecx, [ebx]; push ecx; mov [ebx+4], eax; call [FreeResource]`.
- `DirectImportStoreFirst`: tried storing the owned pixel pointer before
  capturing the old resource handle. It regressed to `56/191`.
- `DirectImportVolatileHandle`: made the old resource handle volatile. It
  introduced stack spill/reload drift and regressed to `79/191`.
- `DirectImportInitialVolatile`: combined volatile initial zero stores with
  direct imports. It tied the best readable source-only result at `55/191`;
  the initial call argument pushes still stayed before the zero stores.

The original tail remains:

```text
mov ecx, dword ptr [ebx]
mov dword ptr [ebx+4], eax
push ecx
call dword ptr [0043D46C]
```

The best source-only direct-import tail remains:

```text
mov ecx, dword ptr [ebx]
push ecx
mov dword ptr [ebx+4], eax
call dword ptr [FreeResource]
```

That `push`/store ordering is real instruction-order drift and is not maskable.

## Mask-valid schedule reference

Reverified mask-only schedule reference:

```text
?OtLoadRawIndexedBitmapScheduleReference_00410490_Wip@RawIndexedBitmapLoad_00410490_20260603Wip@@QAEPAU1@PAXHHPBX@Z
  artifact: a\raw_indexed_bitmap_20260604_worker\b2_tail_probes_min
  candidate RVA: 0x00002480
  raw diff: 36/191
```

Diff offsets:

```text
0x32-0x35 0x3c-0x3f 0x55-0x58 0x5f-0x62 0x68-0x6b
0x73-0x76 0x7f-0x82 0x8a-0x8d 0xa9-0xac
```

Legal decimal mask ranges:

```text
50-53 60-63 85-88 95-98 104-107 115-118 127-130 138-141 169-172
```

These bytes are only pointer operands for the recovery slots: first
`GlobalAlloc`, first `GlobalLock`, `FindResourceA`, `LoadResource`,
`LockResource`, `SizeofResource`, second `GlobalAlloc`, second `GlobalLock`,
and `FreeResource`. No opcode, register, displacement, branch, stack-layout, or
instruction-length bytes are included.

Product-promotion caveat: this mask-valid candidate is a naked schedule
reference, not readable semantic C++. It is useful as an instruction-schedule
oracle and mask proof only. It should not be promoted as product semantic
source.

## Current state

No byte-identical or mask-only-valid readable semantic C++ candidate was found
in this pass. The best readable source-only residual remains `55/191` in the
direct-import family, blocked by:

- initial `GlobalAlloc` argument pushes emitted before the original zero-store
  interleave;
- tail cleanup ordering where VC4 pushes the old resource handle before storing
  the owned pixel pointer.

