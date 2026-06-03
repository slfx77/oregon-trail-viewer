# OtAdvanceTrailViewportStripScroll WIP Notes - 2026-06-03

Target: `OtAdvanceTrailViewportStripScroll`, RVA `0x00007000`, size `0x9d`.

Scope: new probes only in
`src/otwin/_recovery/trail/trail_viewport_strip_scroll_20260603_wip.cpp`.
The file is default-disabled with `#if 0`.

Current manifest row remains:

```text
?OtAdvanceTrailViewportStripScrollAlt4_00407000_RealCpp@TrailTravelViewport_00407000@@QAEXHI@Z
```

Baseline in the current dirty workspace:

- Full manifest summary after the initial rebuild: `171/856` failures, with
  this target still failing. The extra failures are unrelated active WIP rows in
  the shared workspace.
- Focused manifest-symbol diff: `Alt4` measured `62/157`.
- Prior structural best from 2026-06-02 (`Wip8`) remains `47/157`.

Probe build command used for measurements:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Measured symbols from the enabled probe build:

```text
?OtAdvanceTrailViewportStripScrollWip24_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip25_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip26_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip27_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip28_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip29_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip30_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip31_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip32_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip33_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip34_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip35_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip36_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip37_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
```

Measurement table:

```text
Wip24  RVA 0x00069520  47/157  control clone of prior Wip8 source shape
Wip25  RVA 0x000695c0  47/157  subtracts clip before loading origin
Wip26  RVA 0x00069660  45/157  uses short origin local; best raw count
Wip27  RVA 0x00069700  69/157  multiplies through route_strip_span_units
Wip28  RVA 0x000697a0  51/157  origin loaded through span-field-relative alias
Wip29  RVA 0x00069840  51/157  reference alias for first clamp
Wip30  RVA 0x000698e0  51/157  char* this alias for first clamp
Wip31  RVA 0x00069980  47/157  volatile read for first clamp
Wip32  RVA 0x00069a20  47/157  register span_units/clip_right
Wip33  RVA 0x00069ac0  51/157  alternate register declaration order
Wip34  RVA 0x00069b60  51/157  comma expression around span store/product
Wip35  RVA 0x00069c00  61/157  route-strip matched-function ordering probe
Wip36  RVA 0x00069ca0  47/157  progress_offset local with late clip subtract
Wip37  RVA 0x00069d40  65/157  span pointer plus clamp orientation probe
```

Best raw candidate:

```text
?OtAdvanceTrailViewportStripScrollWip26_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
raw residual: 45/157
```

Raw diff offsets for `Wip26`:

```text
0x2, 0x3, 0x4, 0x5,
0x4d, 0x4e, 0x4f, 0x50, 0x51,
0x53, 0x54, 0x55, 0x56, 0x57,
0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f, 0x60,
0x64, 0x67, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e,
0x6f, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76,
0x77, 0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d
```

Only `0x2..0x5` is maskable; it is the relocated journey-state global load
operand. The rest is opcode/register/schedule drift. `Wip26` lowers the raw
count by aligning the later tail bytes, but it is structurally worse than
`Wip24`: it loads `route_strip_x` into `dx` before storing span units, keeps the
progress product in `eax`, moves the clip base into `edi`, and still compares
the just-stored clip in a register.

Best structural candidate:

```text
?OtAdvanceTrailViewportStripScrollWip24_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
raw residual: 47/157
```

Raw diff offsets for `Wip24`:

```text
0x2, 0x3, 0x4, 0x5,
0x5b, 0x5e, 0x67, 0x6b, 0x6d, 0x71,
0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f,
0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87,
0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f,
0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97,
0x98, 0x99, 0x9a, 0x9b, 0x9c
```

Only `0x2..0x5` is maskable for `Wip24`. It preserves the desired post-divide
load/store schedule:

```asm
mov  edx,[ecx+9Ch]
mov  [ecx+268h],eax
```

but VC4 then swaps the progress product and strip origin registers:

```asm
; original
imul  edi,eax
movsx eax,word ptr [ecx+28Ch]
sub   edx,2

; Wip24
imul  eax,edi
movsx edi,word ptr [ecx+28Ch]
sub   edx,2
```

The first clamp also remains non-maskable:

```asm
; original
mov [ecx+274h],edx
cmp [ecx+274h],esi
jge ...

; Wip24
mov [ecx+274h],edx
cmp esi,edx
jle ...
```

Conclusion: no promotable closure. The best new raw count is `45/157`, but its
remaining bytes are real instruction-shape mismatches. The best structural
source remains the Wip8/Wip24 family at `47/157`, still blocked on the
`eax`/`edi` product-origin swap and the first-clamp memory compare.

No manifest, backlog, scaffold, or product source files were edited.
