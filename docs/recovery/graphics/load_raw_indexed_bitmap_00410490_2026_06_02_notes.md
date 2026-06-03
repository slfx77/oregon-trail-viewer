# OtLoadRawIndexedBitmap 00410490 notes

Target: `OtLoadRawIndexedBitmap_00010490`, original RVA `0x00010490`, size
`0xbf` (`191` bytes).

## Baseline semantic candidate

Default VC4 build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-load-raw-indexed `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Manifest symbol:

```text
?OtLoadRawIndexedBitmap_00410490_Semantic@RawIndexedBitmapLoad_00410490@@QAEPAU1@PAXHHPBX@Z
```

Final measured candidate RVA: `0x0003e890`.

Residual remains `113/191`. The first drift is the setup schedule before the
first `GlobalAlloc`: VC4 hoists `push 228h; push esi` before several zero
stores, while the original interleaves the pushes after `[ebx+8] = 0`.

Other hard drift:

- Original `SizeofResource` sequence is `mov ebp, [IAT]; call ebp`; semantic C++
  keeps emitting `call dword ptr [IAT]`.
- Original stores `[ebx+4] = eax` before pushing the old resource handle for
  `FreeResource`; semantic C++ tends to push first.

## WIP probe results

Macro-enabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-load-raw-indexed-probes `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_80PCT_WIP
```

Retained mask-only schedule probe:

```text
?OtLoadRawIndexedBitmapPointerAsm_00410490_80pct@RawIndexedBitmapLoad_00410490_80pctA@@QAEPAU1@PAXHHPBX@Z
```

Final measured candidate RVA: `0x0003ea10`.

Raw diff is `36/191`, and every differing byte is a relocation operand. Decimal
mask ranges that validate the probe:

```text
50-53 60-63 85-88 95-98 104-107 115-118 127-130 138-141 169-172
```

Hex offsets:

```text
0x32-0x35 0x3c-0x3f 0x55-0x58 0x5f-0x62 0x68-0x6b
0x73-0x76 0x7f-0x82 0x8a-0x8d 0xa9-0xac
```

These correspond to `GlobalAlloc`, `GlobalLock`, `FindResourceA`,
`LoadResource`, `LockResource`, `SizeofResource`, second `GlobalAlloc`, second
`GlobalLock`, and `FreeResource` pointer operands.

## Failed source-shape attempts

- Direct-import WIP remained instruction-shape equivalent to the default C++
  candidate; the apparent `112/191` result was not a real closure path.
- Moving the first allocation call earlier regressed to `167/191`.
- Hoisting a `register SizeofResource` local to function scope regressed to
  `119/191` and changed resource/module register allocation.
- Non-naked inline asm for only the resource-copy tail emitted the desired tail
  body, but VC4 introduced an EBP frame and regressed to `187/191`.
- `/d2norecy` and `/d2norisc` regressed the manifest symbol to `115/191`;
  `/d2cost0` stayed at `113/191`; `/d2cost1` and `/d2sched0` failed in unrelated
  WIP lanes under the current dirty tree.
- Changing semantic optimization to `/Os` or `/Ot` regressed to `183/191`;
  `/O1 /Oy` stayed at `113/191`.

Conclusion: source-only semantic C++ is still blocked on VC4's single-use
function-pointer caching and setup scheduling. The retained naked asm probe is
useful only as a schedule/mask reference, not as a semantic promotion target.

## 2026-06-02 worker source-only pass

Added an isolated, default-disabled source-only WIP TU:

```text
src/otwin/_recovery/graphics/load_raw_indexed_bitmap_20260602_wip.cpp
```

Enable it only for local measurements:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-load-raw-cpp-wip `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_20260602_WIP
```

Measured source-only variants in
`artifacts\otmatch\agent-load-raw-cpp-wip`:

```text
?OtLoadRawIndexedBitmapCommaAlloc_00410490_Wip@RawIndexedBitmapLoad_00410490_20260602Wip@@QAEPAU1@PAXHHPBX@Z
  candidate RVA 0x0003f050, 119/191

?OtLoadRawIndexedBitmapSplitAlloc_00410490_Wip@RawIndexedBitmapLoad_00410490_20260602Wip@@QAEPAU1@PAXHHPBX@Z
  candidate RVA 0x0003f110, 113/191

?OtLoadRawIndexedBitmapAssignFn_00410490_Wip@RawIndexedBitmapLoad_00410490_20260602Wip@@QAEPAU1@PAXHHPBX@Z
  candidate RVA 0x0003f1d0, 113/191

?OtLoadRawIndexedBitmapVolatileStores_00410490_Wip@RawIndexedBitmapLoad_00410490_20260602Wip@@QAEPAU1@PAXHHPBX@Z
  candidate RVA 0x0003f290, 119/191
```

Attempt details:

- `CommaAlloc`: moved the first allocation zeroing into comma-expression
  arguments and moved the pre-`FreeResource` pixel-pointer store into the call
  argument expression. VC4 still hoisted `push 228h; push esi` before the zero
  stores and regressed resource/module register choices.
- `SplitAlloc`: kept `bitmap_info_handle = 0` as a separate source statement
  and used a comma-expression only for the remaining first-allocation clears.
  It collapsed back to the default `113/191` schedule.
- `AssignFn`: tested assignment-form function-pointer local for
  `SizeofResource`; VC4 still emitted `call dword ptr [PTR_SizeofResource]`,
  not original `mov ebp, [PTR_SizeofResource]; call ebp`.
- `VolatileStores`: used volatile-qualified field stores for the first zeroing
  block and the pre-`FreeResource` pixel-pointer store. VC4 still hoisted call
  argument pushes across those stores and regressed the resource/module register
  allocation.

Default-disabled verification after adding the WIP TU:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-load-raw-cpp `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

The manifest candidate still measures `113/191`:

```text
?OtLoadRawIndexedBitmap_00410490_Semantic@RawIndexedBitmapLoad_00410490@@QAEPAU1@PAXHHPBX@Z
  candidate RVA 0x0003ee30, 113/191
```

Exact non-maskable drift remains:

- Offsets `0x19-0x29`: first `GlobalAlloc` setup schedule. Original stores
  `[ebx+18]`, `[ebx+1c]`, `[ebx+8]`, then pushes `0x228`, stores `[ebx]`,
  pushes `esi`, and only then stores `[ebx+0c]` and `[ebx+4]`. All semantic C++
  variants still hoist both call-argument pushes before those stores.
- Offsets `0x71-0x78`: `SizeofResource` call form. Original loads the IAT
  operand into `ebp` with `8b 2d <addr>` and calls `ff d5`; semantic C++ keeps
  emitting `ff 15 <addr>`.
- Offsets `0xa1-0xa7`: `FreeResource` argument/store ordering. Original emits
  `mov ecx, [ebx]; mov [ebx+4], eax; push ecx; call [FreeResource]`.
  Semantic C++ keeps emitting `mov ecx, [ebx]; push ecx; mov [ebx+4], eax;
  call [FreeResource]`.
- Default pointer-global semantic C++ also reloads the owned-pixels handle into
  `eax` at offsets `0xab-0xb0`; direct-import C++ can recover the original
  `ecx` reload there, but it does not fix the earlier non-maskable schedule or
  call-form drift.

Mask legality: the retained `PointerAsm` probe remains the only measured
mask-only-valid shape, with legal decimal mask ranges
`50-53 60-63 85-88 95-98 104-107 115-118 127-130 138-141 169-172`.
Those ranges cover only relocation/IAT pointer operands. The source-only
variants above cannot use masks to cover their remaining opcode, ordering,
register, and instruction-length drift.
