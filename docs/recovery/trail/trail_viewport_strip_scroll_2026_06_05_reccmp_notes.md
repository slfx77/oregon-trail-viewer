# OtAdvanceTrailViewportStripScroll reccmp WIP Notes - 2026-06-05

Target: `OtAdvanceTrailViewportStripScroll`, Oregon32.exe RVA `0x00007000`,
size `0x9d`.

Scope stayed limited to:

```text
src/otwin/_recovery/trail/trail_viewport_strip_scroll_20260605_reccmp_wip.cpp
docs/recovery/trail/trail_viewport_strip_scroll_2026_06_05_reccmp_notes.md
```

The new WIP file is default-disabled. Enable it with:

```text
/DOTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260605_RECCMP_WIP=1
```

The accepted manifest row remains unchanged:

```text
?OtAdvanceTrailViewportStripScrollAlt4_00407000_RealCpp@TrailTravelViewport_00407000@@QAEXHI@Z
```

The supplied current comparison artifact
`a\menu_command_range_product_promote_probe2` still measures that symbol at
`62/157` raw residual, and the supplied reccmp JSON reports similarity
`0.7317073170731707`.

## Probe artifacts

WIP-enabled final artifact:

```text
a\svr4
```

Default-disabled verification artifact:

```text
a\svr5d
```

Representative build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\svr4 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260605_RECCMP_WIP=1
```

Default-disabled focused check:

```text
a\svr5d
?OtAdvanceTrailViewportStripScrollAlt4_00407000_RealCpp@TrailTravelViewport_00407000@@QAEXHI@Z
raw residual: 62/157
```

## Measurements

Final WIP-enabled artifact `a\svr4`:

```text
Wip130   69/157
Wip131   69/157
Wip132   41/157  best preserved checkpoint
Wip133   65/157
Wip134   65/157
Wip135   65/157
Wip136   65/157
Wip137   45/157
Wip138   47/157
Wip139  142/157
Wip140   65/157
Wip141   65/157
Wip142   41/157  tied raw count, alternate branch orientation
Wip143   69/157
Wip144   47/157
Wip145   69/157
Wip146  147/157
Wip147  137/157  volatile store blow-up
Wip148  136/157  volatile store/read blow-up
Wip149  136/157  volatile store blow-up
```

`Wip132` symbol:

```text
?OtAdvanceTrailViewportStripScrollWip132_00407000_RealCpp@TrailTravelViewport_00407000_20260605@@QAEXHI@Z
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

Only `0x2..0x5` is maskable: it is the relocated load operand for
`g_journeyState_00407000_20260605`. The tail offsets `0x78..0x9c` are not
maskable.

`Wip132` matches the original through the route-strip clip store, apart from
the global-load relocation:

```asm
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

The blocker starts at the first clamp:

```asm
; original
cmp  dword ptr [ecx+274h],esi
jge  ...

; Wip132
cmp  edx,esi
jge  ...
```

The branch condition is semantically equivalent, but VC4 keeps the just-stored
clip in `edx` rather than reloading `[ecx+274h]`. The shorter register compare
shifts the rest of the tail, so the remaining bytes are real instruction-shape
drift.

`Wip142` also measures `41/157`, but its first clamp is the alternate register
orientation:

```asm
cmp  esi,edx
jle  ...
```

Direct volatile store/read attempts (`Wip147` through `Wip149`) did force a
different alias model, but they introduced a stack/register blow-up and are not
useful.

## Conclusion

No byte-identical or legal-mask-only semantic candidate was found. The best
preserved checkpoint is `Wip132` at `41/157`; only `0x2..0x5` is maskable, and
the remaining drift is the non-maskable first-clamp memory reload versus live
register compare.

No manifest, backlog, product TU, exact scaffold, or generated scaffold files
were edited.
