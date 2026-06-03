# OtAdvanceTrailViewportStripScroll WIP Notes - 2026-06-02

Target: `OtAdvanceTrailViewportStripScroll`, RVA `0x00007000`, size `0x9d`.

Build/diff artifact used while probes were enabled:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-strip-scroll `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Baseline recheck in the dirty workspace:

- Manifest symbol
  `?OtAdvanceTrailViewportStripScrollAlt4_00407000_RealCpp@TrailTravelViewport_00407000@@QAEXHI@Z`:
  `62/157`.
- Prior best
  `?OtAdvanceTrailViewportStripScrollAlt9_00407000_RealCpp@TrailTravelViewport_00407000@@QAEXHI@Z`:
  `59/157`.

New isolated probes were added in
`src/otwin/_recovery/trail/trail_viewport_strip_scroll_20260602_wip.cpp` and
then default-disabled with `#if 0` after measurement.

Best new source shape:

```text
?OtAdvanceTrailViewportStripScrollWip8_00407000_RealCpp@TrailTravelViewport_00407000_Wip@@QAEXHI@Z
raw residual: 47/157
same residual also seen for Wip16 and Wip21
```

Raw diff offsets for Wip8:

```text
0x2, 0x3, 0x4, 0x5,
0x5b, 0x5e, 0x67, 0x6b, 0x6d, 0x71,
0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f,
0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87,
0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f,
0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97,
0x98, 0x99, 0x9a, 0x9b, 0x9c
```

Only `0x2..0x5` is maskable; it is the global journey-state address operand.
All other offsets are opcode/register/scheduler drift.

What Wip8 fixed:

```asm
mov  edx,[ecx+9Ch]
mov  [ecx+268h],eax
imul eax,edi
movsx edi,word ptr [ecx+28Ch]
sub  edx,2
```

This finally keeps the old blocker schedule around `sub edx,2`, but VC4 swaps
the progress product and route-strip origin registers. The original needs:

```asm
mov  edx,[ecx+9Ch]
mov  [ecx+268h],eax
imul edi,eax
movsx eax,word ptr [ecx+28Ch]
sub  edx,2
```

The first clamp remains the larger blocker. Wip8 emits:

```asm
mov [ecx+274h],edx
cmp edx,esi
jge ...
```

The original reloads/compares the stored field and therefore keeps the tail
aligned:

```asm
mov [ecx+274h],edx
cmp [ecx+274h],esi
jge ...
```

Tried and rejected:

- Volatile origin loads: either regressed clip allocation to `ebx` or swapped
  the product/origin registers.
- Volatile first-clamp reads and volatile pointer aliases: VC4 either folded
  them back to the live register compare or introduced stack locals/large drift.
- Direct member access with ordered span arithmetic: produced the best schedule
  (`47/157`) but caused the `eax`/`edi` product-origin swap.
- Char/neighbour-member alias stores and compares around `route_strip_clip_x`:
  still folded to `cmp reg,esi`, or regressed allocation.
- `#pragma optimize("g", off)` and `#pragma optimize("a", on)` clones:
  large regressions (`151/157` and `146/157`).

Conclusion: not closed. The best source-only variant improves the old residual
from `59/157` to `47/157`, but the remaining drift is non-maskable register and
first-clamp compare shape.
