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

Continuation probes after `Wip37` were measured from `O:\` with the same build
command, using these output directories:

```text
a\strip-scroll-20260603-probes1
a\strip-scroll-20260603-probes2
```

Additional measured symbols:

```text
?OtAdvanceTrailViewportStripScrollWip38_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip39_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip40_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip41_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip42_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip43_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip44_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip45_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip46_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip47_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip48_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip49_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip50_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip51_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip52_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip53_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip54_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip55_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip56_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
```

Continuation measurement table:

```text
Wip38  RVA 0x0006b770  51/157  non-register origin local; regressed foreground subtract order at 0x31/0x3d
Wip39  RVA 0x0006b810  68/157  separately declared origin; regressed post-idiv schedule
Wip40  RVA 0x0006b8b0  47/157  const origin local; identical raw offsets/blocker to Wip24
Wip41  RVA 0x0006b950  58/157  register short origin; regressed tail schedule
Wip42  RVA 0x0006b9f0  47/157  late clip-field pointer alias; folded back to Wip24 shape
Wip43  RVA 0x0006ba90  47/157  span-relative clip alias; folded back to Wip24 shape
Wip44  RVA 0x0006bb30  47/157  explicit read_clip local; folded back to Wip24 shape
Wip45  RVA 0x0006bbd0  47/157  first-clamp branch orientation probe; folded back to Wip24 shape
Wip46  RVA 0x0006bc70  47/157  non-register origin plus late pointer alias; folded back to Wip24 shape
Wip47  RVA 0x0006bd10  51/157  char* tail alias; regressed foreground subtract order
Wip48  RVA 0x0006bdb0 143/157  volatile tail pointer; introduced stack frame/register spill
Wip49  RVA 0x0006be60  47/157  reversed local multiply expression; identical raw offsets/blocker to Wip24
Wip50  RVA 0x0006bf00  47/157  casted multiply expression; identical raw offsets/blocker to Wip24
Wip51  RVA 0x0006bfa0  65/157  field-based *=; returned to Alt4-style post-idiv drift
Wip52  RVA 0x0006c040  69/157  reversed field multiply; post-idiv and foreground-order regression
Wip53  RVA 0x0006c0e0  65/157  span_copy reload after store; returned to Alt4-style post-idiv drift
Wip54  RVA 0x0006c180  51/157  store-before-clip-load ordering; regressed foreground subtract order
Wip55  RVA 0x0006c220  51/157  assignment-expression span store; regressed foreground subtract order
Wip56  RVA 0x0006c2c0  51/157  progress_offset copy; regressed foreground subtract order
```

Representative disassembly checks:

- `Wip40` is a direct Wip24-family clone. It keeps
  `mov edx,[ecx+9Ch]` and `mov [ecx+268h],eax`, but still emits
  `imul eax,edi`, `movsx edi,[ecx+28Ch]`, `test eax,eax`, and the first
  clamp as `cmp esi,edx`/`jle`.
- `Wip38`, `Wip54`, `Wip55`, and `Wip56` add non-maskable foreground-span
  order drift before the old post-idiv blocker by swapping the
  `[ecx+2A0]`/`[ecx+0CCh]` subtract order.
- `Wip51` and `Wip53` recover the `Alt4`-style product register pressure but
  lose the desired width-load/span-store order; the diff reopens at `0x4d`.
- `Wip48` confirms that volatile tail aliases are not a viable source-only
  path here: VC4 emits a stack frame and spills the previous clip.

Conclusion: no promotable closure. The best raw count remains the earlier
`Wip26` at `45/157`, but its remaining bytes are real instruction-shape
mismatches. The best structural source remains the Wip8/Wip24/Wip40 family at
`47/157`, still blocked on the `eax`/`edi` product-origin swap and the
first-clamp memory compare. Only `0x2..0x5` is maskable as the relocated
journey-state global load operand; all other residual bytes are opcode,
register, branch, or schedule drift.

No manifest, backlog, scaffold, or product source files were edited.
