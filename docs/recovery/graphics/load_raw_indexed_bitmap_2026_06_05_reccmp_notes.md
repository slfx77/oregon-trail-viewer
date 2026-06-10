# OtLoadRawIndexedBitmap 00410490 reccmp notes, 2026-06-05

Target: `OtLoadRawIndexedBitmap_00010490`, Oregon32.exe VA `0x00410490`,
RVA `0x00010490`, size `0xbf` (`191` bytes).

Owned WIP TU:

```text
src/otwin/_recovery/graphics/load_raw_indexed_bitmap_20260605_reccmp_wip.cpp
```

Enable only for local measurements:

```text
OTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_20260605_RECCMP_WIP
```

No manifest, product TU, exact scaffold/generated file, backlog, or shared tool
file was edited.

## Baseline

Default-disabled build before this WIP pass:

```text
a\lrib25_b0
```

Full manifest summary in the shared dirty tree:

```text
Function match failures: 130/856
```

Target measurements:

```text
?OtLoadRawIndexedBitmap_00410490_Semantic@RawIndexedBitmapLoad_00410490@@QAEPAU1@PAXHHPBX@Z
  candidate RVA: 0x0003f6c0
  raw diff: 112/191

_OtLoadRawIndexedBitmap_00010490_Exact_RealCpp
  candidate RVA: 0x00015fb7
  raw diff: 0/191
```

Existing reccmp row from
`artifacts\otmatch\vc40\reccmp-wip\otmatch-reccmp-report.json`:

```json
{"address":"0x410490","name":"?OtLoadRawIndexedBitmap_00410490_Semantic@RawIndexedBitmapLoad_00410490@@QAEPAU1@PAXHHPBX@Z","matching":0.7746478873239436,"recomp":"0x1003f420","type":1}
```

Fresh one-row reccmp adapter artifacts were generated, but `reccmp-reccmp` is
not on PATH and Python has no `reccmp` module installed, so no new HTML/JSON
execution ran:

```text
a\lrib25_reccmp_baseline
a\lrib25_reccmp_direct_import_wip
```

## Probe Results

Enabled build artifacts:

```text
a\lrib25_p1
a\lrib25_p2
a\lrib25_p3
```

Measured source-only variants:

```text
Pointer-global control                         113/191
Pointer-global argument zero stores            113/191
Pointer-global volatile pixel-store tail       113/191
Pointer-global volatile handle tail            122/191
Pointer-global Sizeof register + tail barrier  113/191
Direct-import control                           55/191
Direct-import volatile tail                     55/191
Direct-import argument zero stores              55/191
Direct-import tail field reload                 56/191
```

Best checkpoint:

```text
?OtLoadRawIndexedBitmapDirectImportControl_00410490_Wip@RawIndexedBitmapLoad_00410490_20260605Wip@@QAEPAU1@PAXHHPBX@Z
artifact: a\lrib25_p3
candidate RVA: 0x0003fb50
raw diff: 55/191
```

Diff offsets for that best checkpoint:

```text
0x19-0x1e 0x21-0x29
0x32-0x35 0x3c-0x3f
0x55-0x58 0x5f-0x62 0x68-0x6b
0x73-0x76 0x7f-0x82 0x8a-0x8d
0xa3-0xa6 0xa9-0xac
```

Legal address-operand bytes only:

```text
hex:     0x32-0x35 0x3c-0x3f 0x55-0x58 0x5f-0x62 0x68-0x6b
         0x73-0x76 0x7f-0x82 0x8a-0x8d 0xa9-0xac
decimal: 50-53 60-63 85-88 95-98 104-107 115-118 127-130 138-141 169-172
```

Those ranges are import/IAT operands for first `GlobalAlloc`, first
`GlobalLock`, `FindResourceA`, `LoadResource`, `LockResource`,
`SizeofResource`, second `GlobalAlloc`, second `GlobalLock`, and
`FreeResource`. They do not cover opcode, register, branch, stack, or schedule
bytes.

Non-maskable drift in the best checkpoint:

- `0x19-0x1e` and `0x21-0x29`: VC4 hoists `push 228h; push esi` before the
  zero stores. Original interleaves stores and pushes:
  `[ebx+18]`, `[ebx+1c]`, `[ebx+8]`, `push 228h`, `[ebx]`, `push esi`,
  `[ebx+0c]`, `[ebx+4]`.
- `0xa3-0xa6`: VC4 emits `mov ecx, [ebx]; push ecx; mov [ebx+4], eax`.
  Original is `mov ecx, [ebx]; mov [ebx+4], eax; push ecx`.

The `DirectImportTailFieldReload` probe proved the opposite tail ordering is
reachable from C++ (`mov [ebx+4], eax; mov ecx, [ebx]; push ecx`) but still not
the original load/store/push schedule, and it regressed to `56/191`.

## Disabled Verification

Default-disabled build after adding the WIP TU:

```text
a\lrib25_disabled_verify
```

Results:

```text
Function match failures: 130/856
accepted target candidate: 112/191
20260605 WIP symbols in disabled map: none
```

Conclusion: no byte-identical or mask-only-valid readable semantic C++
candidate was found. The best readable checkpoint remains the direct-import
family at `55/191`, blocked by the two non-maskable instruction-schedule
regions above.
