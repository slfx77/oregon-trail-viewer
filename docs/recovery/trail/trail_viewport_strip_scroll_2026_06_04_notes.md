# OtAdvanceTrailViewportStripScroll 2026-06-04 worker notes

Scope was limited to:

```text
src/otwin/_recovery/trail/trail_viewport_strip_scroll_20260603_wip.cpp
docs/recovery/trail/trail_viewport_strip_scroll_2026_06_04_notes.md
```

The shared tree had unrelated dirty manifest/backlog/recovery work during this
run. Those files were not edited here.

## Best preserved candidate

Fresh WIP-enabled build from `O:\`:

```text
O:\a\strip_scroll_20260604_worker\b2
```

Command shape:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\strip_scroll_20260604_worker\b2 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260603_WIP=1
```

Best symbol:

```text
?OtAdvanceTrailViewportStripScrollWip70_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
```

Raw residual:

```text
41/157
```

Raw diff offsets:

```text
0x2, 0x3, 0x4, 0x5,
0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f,
0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87,
0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f,
0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97,
0x98, 0x99, 0x9a, 0x9b, 0x9c
```

Only `0x2..0x5` is maskable as the relocated `g_journeyState` global-load
operand. This is not a mask-valid candidate because the remaining bytes are a
real instruction-shape mismatch in the first clamp tail.

`Wip70` matches the original through the route-strip clip store:

```asm
; original and Wip70 through offset 0x77, except the global-load relocation
mov  edx,[ecx+9Ch]
mov  [ecx+268h],eax
imul edi,eax
movsx eax,word ptr [ecx+28Ch]
sub  edx,2
test edi,edi
jle  ...
sub  edx,eax
sub  edx,edi
...
mov  [ecx+274h],edx
```

The blocker starts at `0x78`:

```asm
; original
cmp  dword ptr [ecx+274h],esi
jge  ...

; Wip70
cmp  esi,edx
jle  ...
```

The branch is semantically equivalent, but the original reloads the just-stored
field from memory. VC4 keeps the stored value live in `edx`, shortening the
first clamp compare and shifting the rest of the tail.

## Failed probes

Added `Wip116` through `Wip119` behind a second default-off macro:

```text
OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260604_ASM_PROBES
```

These try empty inline-asm and pointer-alias barriers at the first clamp while
preserving the `Wip70` source shape. Before nested gating, the corresponding
artifact showed the probes did not help:

```text
O:\a\strip_scroll_20260604_worker\b1
Wip116 65/157
Wip117 65/157
Wip118 65/157
Wip119 65/157
```

Their presence also perturbed `Wip70` to `65/157`, so the final source keeps
them disabled unless the second macro is explicitly enabled. A later current
source build with both macros enabled:

```text
O:\a\strip_scroll_20260604_worker\b3a
```

failed at link time with:

```text
LINK : fatal error LNK1141: failure during build of exports file
```

The useful preserved source remains `Wip70`; the asm probes are retained only
as documented failed experiments.

## Default-disabled verification

Default build from `O:\`:

```text
O:\a\strip_scroll_20260604_worker\d0
```

Accepted manifest symbol remains unchanged:

```text
?OtAdvanceTrailViewportStripScrollAlt4_00407000_RealCpp@TrailTravelViewport_00407000@@QAEXHI@Z
raw residual: 62/157
```

Full manifest summary in the current shared dirty tree:

```text
match:    703
mismatch: 153
```

No manifest, backlog, product source, exact generated files, or build scripts
were intentionally edited by this run.
