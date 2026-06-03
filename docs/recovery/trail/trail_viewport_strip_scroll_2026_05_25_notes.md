# OtAdvanceTrailViewportStripScroll WIP Notes - 2026-05-25

Target: `OtAdvanceTrailViewportStripScroll`, RVA `0x00007000`, size `0x9d`.

Build used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Baseline workspace note: the tree was already dirty, and a full manifest check
reported `459/856` failures. Focused one-symbol diffs were used for this lane.

After the final rebuild with all probes present, the best raw residual is:

```text
?OtAdvanceTrailViewportStripScrollAlt9_00407000_RealCpp@TrailTravelViewport_00407000@@QAEXHI@Z
raw residual: 59/157
```

`Alt9` is the pointer-alias variant; it preserves the original allocator through
the travel-distance divide and route-strip-span divide. The hard drift starts
immediately after the `idiv`:

```asm
; original
mov  edx,[ecx+9Ch]
mov  [ecx+268h],eax
imul edi,eax
movsx eax,word ptr [ecx+28Ch]
sub  edx,2

; Alt9
mov  edx,[ecx+9Ch]
sub  edx,2
mov  [ecx+268h],eax
imul edi,eax
movsx eax,word ptr [ecx+28Ch]
```

The tail also remains wrong for the first clamp. Original reloads/compares the
stored field:

```asm
mov [ecx+274h],edx
cmp [ecx+274h],esi
jge ...
```

Alt9 keeps the just-stored value in registers:

```asm
mov [ecx+274h],edx
cmp esi,edx
jle ...
```

Final measured no-ASM probes in
`src/otwin/trail/trail_viewport_strip_scroll.cpp`:

- base candidate: `65/157`.
- `Alt1`: `66/157`.
- `Alt2`: `65/157`.
- `Alt3`: `69/157` after the final TU grew; earlier in the session it was
  `59/157` with the same residual shape now carried by `Alt9`.
- `Alt4`: `62/157`.
- `Alt5`: Alt3 with normal `< previous_clip` clamp orientation: `69/157`.
- `Alt6`: assignment-expression span store in multiply: `138/157`.
- `Alt7`: declaration-order probe for `origin`: `65/157`.
- `Alt8`: early `origin` load before span store: `63/157`.
- `Alt9`: pointer alias for clip field: `59/157`.
- `Alt10`: duplicated `clip -= 2` inside branch: `59/157`, but regressed to
  `ebx` clip allocation and moved the branch block.
- `Alt11`: volatile first clamp compare: `65/157`, still register compare and
  regressed clip allocation to `ebx`.
- `Alt12`: volatile span-unit store: `146/157`, allocator spill/regression.
- `Alt13`: volatile span-unit store plus volatile clamp compare: `146/157`.
- `Alt14`: `volatile int*` clip-field alias: `139/157`; it gets a memory
  compare shape, but spills locals and destroys the allocator.

No candidate was byte-closed. The current blocker is VC4 scheduling/allocation:
readable source can preserve Alt3's `edx` clip allocation, or force memory-like
field compares with volatile/pointer aliasing, but the latter introduces stack
locals and changes the whole function. The remaining desirable shape is
specifically `mov edx,width; store span_units; imul edi,eax; movsx origin; sub
edx,2`, followed by the memory compare/original branch orientation.

2026-06-02 retry with `artifacts/otmatch/agent-strip-scroll`: rebuilt with
`build-match-candidates.ps1` and rechecked the stable WIP source. The current
manifest symbol
`?OtAdvanceTrailViewportStripScrollAlt4_00407000_RealCpp@TrailTravelViewport_00407000@@QAEXHI@Z`
still measures `62/157`; the best residual remains
`?OtAdvanceTrailViewportStripScrollAlt9_00407000_RealCpp@TrailTravelViewport_00407000@@QAEXHI@Z`
at `59/157`. Temporary aliasing/pragma probes for hiding the clip-field store
all regressed and were reverted from the source. Blocker unchanged: VC4 either
moves `sub edx,2` before the span store/multiply/origin load, or preserves that
allocator while folding the first clamp into a register compare instead of the
original `cmp [ecx+274h],esi`.
