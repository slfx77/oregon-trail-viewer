# OtLoadGlobalPalette_004036b0 Semantic Recovery

Target: `OtLoadGlobalPalette_000036b0`

Manifest candidate: `?OtLoadGlobalPalette_004036b0_Semantic@PaletteOwner_004036b0@@QAEHXZ`

Original RVA/size: `0x000036b0`, `0x17f` bytes.

## 2026-06-02 Agent Result

Built with:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\agent-load-global-palette -DefaultOptimization /Od -SemanticOptimization /O1
```

Compared with `diff-symbol-bytes.ps1` and `diff-symbol-disasm.ps1` against:

```text
?OtLoadGlobalPalette_004036b0_Semantic@PaletteOwner_004036b0@@QAEHXZ
```

Candidate RVA in `artifacts/otmatch/agent-load-global-palette/otwin-match-candidates.dll`: `0x0003e940`.

Residual: `80/383`, all four-byte absolute address operands for globals or imports.

Diff offsets:

```text
0xa, 0xb, 0xc, 0xd, 0x1d, 0x1e, 0x1f, 0x20, 0x31, 0x32, 0x33, 0x34, 0x38, 0x39, 0x3a, 0x3b, 0x4f, 0x50, 0x51, 0x52, 0x5e, 0x5f, 0x60, 0x61, 0x6d, 0x6e, 0x6f, 0x70, 0x82, 0x83, 0x84, 0x85, 0xcc, 0xcd, 0xce, 0xcf, 0xd2, 0xd3, 0xd4, 0xd5, 0x115, 0x116, 0x117, 0x118, 0x11b, 0x11c, 0x11d, 0x11e, 0x121, 0x122, 0x123, 0x124, 0x12f, 0x130, 0x131, 0x132, 0x138, 0x139, 0x13a, 0x13b, 0x140, 0x141, 0x142, 0x143, 0x147, 0x148, 0x149, 0x14a, 0x158, 0x159, 0x15a, 0x15b, 0x163, 0x164, 0x165, 0x166, 0x16e, 0x16f, 0x170, 0x171
```

Decimal mask ranges:

```text
10-13 29-32 49-52 56-59 79-82 94-97 109-112 130-133 204-207 210-213 277-280 283-286 289-292 303-306 312-315 320-323 327-330 344-347 355-358 366-369
```

Code-shaping notes:

- Move `index = 0` before the entry-count assignment to reproduce `xor ecx, ecx` between the count load and the `palNumEntries` store.
- Keep the entry-count gate unsigned (`> 0`) to reproduce `jbe`.
- Delay the red-byte store with a local `red` temp, then advance destination and source before incrementing `index`; this reproduces the original loop schedule and restores the full `0x17f` byte span.

## Final Integration

The manifest row uses the same product-source symbol with mask ranges
`10-13 29-32 49-52 56-59 79-82 94-97 109-112 130-133 204-207 210-213 277-280 283-286 289-292 303-306 312-315 320-323 327-330 344-347 355-358 366-369`.
The 2026-06-02 full verification reports `673/856`, leaving `183` deliberate
WIP semantic failures.
