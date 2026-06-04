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

## 2026-06-04 continuation

Scope remained limited to
`src/otwin/_recovery/trail/trail_viewport_strip_scroll_20260603_wip.cpp` and
this notes file. The probe TU is still default-disabled with `#if 0`.

The first full build from the normal repository path failed at link time with
`link.exe`: `The filename or extension is too long`. Re-running from the short
`O:\` repository mapping fixed the path-length issue while preserving artifact
dirs under `a\strip_*`.

Baseline artifact:

```text
O:\a\strip_20260604_baseline_o
```

Baseline measurements:

```text
?OtAdvanceTrailViewportStripScrollAlt4_00407000_RealCpp@TrailTravelViewport_00407000@@QAEXHI@Z
raw residual: 62/157

full manifest summary with -AllowMismatches:
match:    699
mismatch: 157
```

New enabled-probe artifacts:

```text
O:\a\strip_20260604_probe1
O:\a\strip_20260604_probe2
O:\a\strip_20260604_d2norecy
```

Additional measured symbols:

```text
?OtAdvanceTrailViewportStripScrollWip57_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip58_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip59_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip60_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip61_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip62_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip63_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip64_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip65_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip66_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip67_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip68_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip69_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip70_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip71_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip72_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip73_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip74_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip75_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip76_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
```

New measurement table:

```text
Wip57  RVA 0x0006c510   77/157  direct route_strip_x in both branch arms; regressed branch/origin schedule
Wip58  RVA 0x0006c5b0   52/157  subtract origin before the positive-progress branch; shorter branch, still eax product
Wip59  RVA 0x0006c650   81/157  0 < progress_span orientation; large branch/register regression
Wip60  RVA 0x0006c6f0   68/157  separate span_product local; tail/register regression
Wip61  RVA 0x0006c790   51/157  casted span multiply; same hard product/origin issue plus small ordering drift
Wip62  RVA 0x0006c830   64/157  char-offset origin with register local; tail/register regression
Wip63  RVA 0x0006c8d0   47/157  char-offset origin without register; folded to Wip24-family blocker
Wip64  RVA 0x0006c970   47/157  explicit this-cast first-clamp reads; folded to Wip24-family blocker
Wip65  RVA 0x0006ca10   47/157  inline char-offset clip field reads; folded to Wip24-family blocker
Wip66  RVA 0x0006cab0   47/157  negated clamp predicates; folded to Wip24-family blocker
Wip67  RVA 0x0006cb50  144/157  volatile span store; stack/register blow-up
Wip68  RVA 0x0006cc00  149/157  volatile span store plus field multiply; stack/register blow-up
Wip69  RVA 0x0006ccb0   65/157  span pointer store; returned to Alt4-style post-idiv drift
Wip70  RVA 0x0006cd50   65/157  char-offset span reload multiply; returned to Alt4-style post-idiv drift
Wip71  RVA 0x0006cdf0   64/157  origin loaded before multiply; post-idiv/order regression
Wip72  RVA 0x0006ce90   47/157  non-register progress_span; folded to Wip24-family blocker
Wip73  RVA 0x0006cf30   47/157  clip declared after multiply; folded to Wip24-family blocker
Wip74  RVA 0x0006cfd0   49/157  register short origin; near structural blocker but worse tail schedule
Wip75  RVA 0x0006d070   47/157  assignment-expression first clamp; folded to Wip24-family blocker
Wip76  RVA 0x0006d110   51/157  reversed clamp comparisons; small tail/branch regression
```

The retained best raw candidate remains:

```text
?OtAdvanceTrailViewportStripScrollWip26_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
raw residual: 45/157
```

`Wip26` still wins on raw count by moving some tail bytes back into alignment,
but its non-maskable mid-body drift is structurally worse than Wip24: it loads
`route_strip_x` into `dx` before the span store, uses `imul eax,edi`, moves the
clip base into `edi`, and emits extra `movsx`/branch scheduling around the
positive-progress path.

The retained best structural source remains the Wip8/Wip24/Wip40/Wip63-family
shape:

```text
?OtAdvanceTrailViewportStripScrollWip24_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
raw residual: 47/157
```

It preserves the original post-divide width load and span store:

```asm
mov  edx,[ecx+9Ch]
mov  [ecx+268h],eax
```

but VC4 still chooses the wrong product/origin register roles:

```asm
; original
imul  edi,eax
movsx eax,word ptr [ecx+28Ch]

; Wip24-family
imul  eax,edi
movsx edi,word ptr [ecx+28Ch]
```

The first clamp also remains a real code-shape blocker. Source-level alias,
cast, assignment-expression, negated predicate, and char-offset variants either
fold back to the live-register compare or regress:

```asm
; original
mov [ecx+274h],edx
cmp [ecx+274h],esi
jge ...

; Wip24-family
mov [ecx+274h],edx
cmp edx,esi
jge ...
```

Only decimal offsets `2-5` (`0x2..0x5`) are maskable as the relocated
`g_journeyState` global load operand. No byte-identical or mask-only-valid
candidate was found.

Backend flag spike:

```text
O:\a\strip_20260604_d2norecy
Wip24 51/157
Wip26 49/157
Wip63 47/157
Wip72 47/157
Wip73 47/157
Wip75 47/157
```

The global `/d2norecy` check did not improve the best raw or structural shapes;
it worsened `Wip24`/`Wip26` and left the structural clones at `47/157`.

Final disabled-state verification artifact:

```text
O:\a\strip_20260604_final_disabled
```

Focused diff in the final disabled-state build:

```text
?OtAdvanceTrailViewportStripScrollAlt4_00407000_RealCpp@TrailTravelViewport_00407000@@QAEXHI@Z
raw residual: 62/157
```

Full manifest summary with `-AllowMismatches` in the final disabled-state build:

```text
match:    700
mismatch: 156
```

That one-row improvement is unrelated concurrent workspace state:
`OtRunWagonFireEvent_00018040` no longer appeared in the final failure list,
and the final build included an out-of-scope `wagon_fire_event_20260604.cpp`.
The strip-scroll manifest row still fails at `62/157`.

No manifest, backlog, scaffold, product-tree, or generated files were edited.

## 2026-06-04 macro-gated continuation

Scope remained limited to
`src/otwin/_recovery/trail/trail_viewport_strip_scroll_20260603_wip.cpp` and
this notes file. The probe TU now uses the default-off macro
`OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260603_WIP`, enabled for focused
builds with:

```text
/DOTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260603_WIP=1
```

Enabled-probe artifacts from `O:\`:

```text
O:\a\strip_20260604_codex_anchor
O:\a\strip_20260604_codex_probe1
O:\a\strip_20260604_codex_probe2
O:\a\strip_20260604_codex_probe3
```

Macro-enabled anchor checks showed that the current stable structural family is
`Wip63`/`Wip72`/`Wip73` at `47/157`; `Wip24` measures `51/157` in this
command-line shape because VC4 swaps the foreground-span load order. `Wip26`
also measures `49/157` under the macro build, reopening the foreground-span
drift that earlier raw `45/157` notes did not have.

New measured symbols:

```text
?OtAdvanceTrailViewportStripScrollWip77_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip78_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip79_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip80_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip81_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip82_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip83_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip84_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip85_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip86_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip87_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip88_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip89_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip90_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip91_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip92_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
?OtAdvanceTrailViewportStripScrollWip93_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
```

New measurement table:

```text
Wip77  RVA 0x0006ca90   65/157  field reload recovers imul edi,eax pressure but delays span/clip schedule
Wip78  RVA 0x0006cb30  138/157  span-field pointer store/reload spills and blows up the body
Wip79  RVA 0x0006cbd0   47/157  span_copy before store folds back to the Wip63 structural blocker
Wip80  RVA 0x0006cc70   65/157  span_product plus field multiply returns to delayed span/clip schedule
Wip81  RVA 0x0006cd10   65/157  reversed field multiply returns to delayed span/clip schedule
Wip82  RVA 0x0006cdb0   65/157  assignment-expression span store returns to delayed span/clip schedule
Wip83  RVA 0x0006ce50   65/157  clip-field pointer first clamp does not force memory compare
Wip84  RVA 0x0006cef0   65/157  clip-field pointer plus branch orientation still regresses
Wip85  RVA 0x0006cf90   49/157  explicit clip_left with short origin keeps Wip26-style foreground drift
Wip86  RVA 0x0006d030   49/157  direct foreground-right minus clip-left keeps Wip26-style foreground drift
Wip87  RVA 0x0006d0d0   46/157  expression span calc removes foreground drift but emits cmp esi,edi/jle
Wip88  RVA 0x0006d170   58/157  fully combined span expression regresses mid-body/tail schedule
Wip89  RVA 0x0006d210   47/157  volatile first-clamp read folds back to structural blocker
Wip90  RVA 0x0006d2b0   47/157  volatile first-clamp orientation folds back to structural blocker
Wip91  RVA 0x0006d350   45/157  Wip87 plus >= first-clamp orientation; best raw count
Wip92  RVA 0x0006d3f0   45/157  Wip87 plus previous_clip > field orientation; same best raw count
Wip93  RVA 0x0006d490   49/157  assignment-expression clamp reopens foreground drift
```

Best raw macro-enabled candidate:

```text
?OtAdvanceTrailViewportStripScrollWip91_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
raw residual: 45/157
```

Raw diff offsets for `Wip91`:

```text
0x2, 0x3, 0x4, 0x5,
0x4d, 0x4e, 0x4f, 0x50, 0x51,
0x53, 0x54, 0x55, 0x56, 0x57,
0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f, 0x60,
0x64, 0x67, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e,
0x6f, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76,
0x77, 0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d
```

Only `0x2..0x5` is maskable as the relocated `g_journeyState` global load
operand. `Wip91` is still not promotable: it recovers the old best raw count
without closing the real instruction-shape drift. It loads `route_strip_x` into
`dx` before the route-strip span store, emits `imul eax,edi`, moves the clip
base into `edi`, and compares the just-stored clip in a register:

```asm
; original
mov  edx,[ecx+9Ch]
mov  [ecx+268h],eax
imul edi,eax
movsx eax,word ptr [ecx+28Ch]
sub  edx,2

; Wip91
mov  dx,word ptr [ecx+28Ch]
mov  [ecx+268h],eax
imul eax,edi
mov  edi,[ecx+9Ch]
sub  edi,2
```

The retained best structural source remains the `Wip63`/`Wip72`/`Wip73`/`Wip79`
family at `47/157` in macro-enabled builds. That family preserves the original
foreground-span order and the post-divide width-load/span-store schedule, but
still has the `eax`/`edi` product-origin swap and first-clamp register compare.

Default-disabled verification from a short `O:\` output path:

```text
O:\a\sfd
```

Longer disabled output directories hit VC4 `link.exe` path sensitivity:

```text
LINK : fatal error LNK1141: failure during build of exports file
```

The short disabled build completed. Focused diff for the accepted manifest
symbol remained unchanged:

```text
?OtAdvanceTrailViewportStripScrollAlt4_00407000_RealCpp@TrailTravelViewport_00407000@@QAEXHI@Z
raw residual: 62/157
```

Full manifest summary with `-AllowMismatches` from the short disabled build:

```text
match:    698
mismatch: 158
```

No manifest, backlog, scaffold, product-tree, or generated files were edited.
