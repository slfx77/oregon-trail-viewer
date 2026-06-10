# OtLoadIndexedBitmapFromResource 2026-06-05 reccmp notes

Target:

- Manifest name: `OtLoadIndexedBitmapFromResource_0000b870`
- Program: `Oregon32.exe`
- Original VA/RVA: `0x0040b870` / `0x0000b870`
- Size: `0x1c7` bytes (`455`)
- Current accepted manifest symbol: `_OtLoadIndexedBitmapFromResource_0000b870_Wip`
- Scoped WIP TU: `src/otwin/_recovery/graphics/load_indexed_bitmap_from_resource_20260605_reccmp_wip.cpp`
- Guard macro: `OTWIN_ENABLE_LOAD_INDEXED_BITMAP_FROM_RESOURCE_20260605_RECCMP_WIP`

No shared manifest, product source, exact/generated source, backlog, or unrelated
notes were edited. The worktree was already dirty in many unrelated lanes and was
treated as baseline.

## Context

Local sources checked:

- `docs/recovery/graphics/load_indexed_bitmap_from_resource_2026_06_03_notes.md`
- `docs/recovery/graphics/load_indexed_bitmap_from_resource_2026_06_03b_notes.md`
- `docs/recovery/graphics/load_indexed_bitmap_from_resource_2026_06_04_notes.md`
- `tools/ghidra/otwin32/output/onehundredfiftieth_resource_primitives_decompile.c`
- `tools/ghidra/otwin32/output/onehundredfiftieth_resource_primitives_neighborhood.txt`
- `tools/otmatch/functions.vc40-real-cpp.csv`
- `artifacts/otmatch/vc40/reccmp-wip/otmatch-reccmp-report.json`

The shared reccmp WIP report still measures the accepted placeholder row, not a
semantic source candidate:

```json
{"address":"0x40b870","name":"_OtLoadIndexedBitmapFromResource_0000b870_Wip","matching":0.0,"recomp":"0x100503e0","type":1}
```

## WIP Probes

The new TU is default-disabled and contains unique 20260605 symbols. Enabled
builds used:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\load_indexed_bitmap_from_resource_20260605_reccmp_pN -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_LOAD_INDEXED_BITMAP_FROM_RESOURCE_20260605_RECCMP_WIP=1
```

Probe results:

```text
Pointer-global control           376/455
Direct-import control            160/455
Pointer-global tail labels       381/455
Direct-import tail labels        160/455
Direct-import no register locals 167/455
Direct-import width parameter    167/455
```

Best checkpoint:

```text
?OtLoadIndexedBitmapFromResourceDirectImport_0040b870_20260605_ReccmpWip@PositionedBitmap_0040b870_20260605_ReccmpWip@@QAEHPAXGFFFF@Z
artifact: a\load_indexed_bitmap_from_resource_20260605_reccmp_p2
candidate RVA: 0x0003f790
raw diff: 160/455
reccmp: 81.33% similar
```

The focused diff command was:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0000b870 -Size 0x1c7 -CandidatePath a\load_indexed_bitmap_from_resource_20260605_reccmp_p2\otwin-match-candidates.dll -CandidateMapPath a\load_indexed_bitmap_from_resource_20260605_reccmp_p2\otwin-match-candidates.map -CandidateSymbol "?OtLoadIndexedBitmapFromResourceDirectImport_0040b870_20260605_ReccmpWip@PositionedBitmap_0040b870_20260605_ReccmpWip@@QAEHPAXGFFFF@Z"
```

Raw diff offsets for the best checkpoint:

```text
0x0 0x1 0x2 0x3 0x4 0x5 0x6 0x7 0x9 0xa 0xb 0xc 0xd 0xe 0xf 0x10
0x33 0x39 0x3d 0x40 0x4f
0x5c 0x5d 0x5e 0x5f 0x64 0x65 0x66 0x67 0x7b 0x7c 0x7d 0x7e
0x8d 0x8e 0x8f 0x90 0xaa 0xab 0xac 0xad 0x139 0x13a 0x13b 0x13c
0x146 0x147 0x148 0x149
0x14f 0x150 0x151 0x152 0x153 0x154 0x155 0x156 0x157 0x158 0x159
0x15a 0x15b 0x15c 0x15d 0x15e 0x15f 0x160 0x161 0x162 0x163 0x164
0x166 0x167 0x168 0x169 0x16a 0x16b 0x16c 0x16d 0x16e 0x16f 0x170
0x171 0x172 0x173 0x174 0x175 0x176 0x177 0x178 0x179 0x17a 0x17b
0x17c 0x17d 0x17e 0x17f 0x180 0x181 0x182 0x183 0x184 0x185 0x186
0x187 0x188 0x189 0x18a 0x18b 0x18c 0x18d 0x18e 0x18f 0x190 0x191
0x192 0x193 0x194 0x195 0x196 0x197 0x198 0x199 0x19a 0x19b 0x19c
0x19d 0x19e 0x19f 0x1a0 0x1a1 0x1a2 0x1a3 0x1a4 0x1a5 0x1a6 0x1a7
0x1a8 0x1a9 0x1aa 0x1ab 0x1ac 0x1ad 0x1ae 0x1af 0x1b0 0x1b1 0x1b2
0x1b3 0x1b4 0x1b5 0x1b6 0x1b7 0x1b8 0x1b9 0x1ba 0x1bb 0x1bc 0x1bd
0x1be
```

Legal address-operand differences before the late branch divergence:

```text
hex:     0x5c-0x5f 0x64-0x67 0x7b-0x7e 0x8d-0x90 0xaa-0xad 0x139-0x13c 0x146-0x149
decimal: 92-95 100-103 123-126 141-144 170-173 313-316 326-329
```

Those are import/IAT operands for `GlobalUnlock`, `GlobalFree`,
`FreeResource`, `GlobalAlloc`, `GlobalLock`, `FindResourceA`, and
`LoadResource`. They are not sufficient for promotion because the remaining
differences include real instruction-shape drift.

Scratch reccmp used a one-row manifest under the artifact directory:

```text
a\load_indexed_bitmap_from_resource_20260605_reccmp_p2\load_indexed_bitmap_reccmp_manifest.csv
a\load_indexed_bitmap_from_resource_20260605_reccmp_p2\reccmp\otmatch-reccmp-report.json
```

The JSON row:

```json
{"address":"0x40b870","name":"?OtLoadIndexedBitmapFromResourceDirectImport_0040b870_20260605_ReccmpWip@PositionedBitmap_0040b870_20260605_ReccmpWip@@QAEHPAXGFFFF@Z","matching":0.8132530120481928,"recomp":"0x1003f790","type":1}
```

## Blockers

The candidate is not mask-valid.

- Prologue/width register drift is non-maskable. The original starts with
  `mov dx,[esp+14h]`, then reserves four stack bytes, tests `dx`, and only then
  saves registers. The best direct-import candidate reserves stack, saves
  registers, then loads width into `di`.
- Geometry register allocation is still wrong. The original uses `dx` for
  width and `edi` for Y; the best candidate uses `di` for width and `edx` for Y.
  This accounts for opcode/ModRM register-byte differences around offsets
  `0x33`, `0x39`, `0x3d`, `0x40`, and `0x4f`.
- Resource failure branches are non-maskable. The original uses forward `je`
  branches from `LoadResource` and `LockResource` failure checks to shared tail
  epilogues. VC4 emits `jne` to the success body followed by inline early-return
  epilogues for the source probes, even when explicit tail labels are used.
- The late region after offset `0x14f` is therefore branch/layout drift, not a
  legal relocation or import-mask region.

## Disabled Verification

Default-disabled build:

```text
a\load_indexed_bitmap_from_resource_20260605_reccmp_disabled_verify
```

Verification:

```text
20260605 WIP symbols in disabled map: none
Function match failures in the already-dirty checkout: 128/856
```

Conclusion: no exact or mask-only-valid semantic candidate was found. The best
readable WIP is preserved in the new default-disabled TU; no mask ranges are
proposed for promotion.
