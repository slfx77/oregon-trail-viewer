# OtAdvanceTrailViewportStripScroll WIP Notes - 2026-06-05

Target: `OtAdvanceTrailViewportStripScroll`, Oregon32.exe RVA `0x00007000`,
size `0x9d`.

Scope stayed limited to:

```text
src/otwin/_recovery/trail/trail_viewport_strip_scroll_20260603_wip.cpp
docs/recovery/trail/trail_viewport_strip_scroll_2026_06_05_notes.md
```

The accepted manifest row still points at:

```text
?OtAdvanceTrailViewportStripScrollAlt4_00407000_RealCpp@TrailTravelViewport_00407000@@QAEXHI@Z
```

The existing reccmp report
`artifacts/otmatch/vc40/reccmp-wip/otmatch-reccmp-report.html` reports this row
at `0.7317073170731707` similarity, matching the known ~`73.17%` baseline.

## Baseline and final disabled state

Baseline disabled artifact:

```text
a\s5\d0
```

Focused `Alt4` diff:

```text
raw residual: 62/157
```

Full manifest summary with `-AllowMismatches` in the current shared dirty tree:

```text
match:    706
mismatch: 150
```

Final disabled artifact after adding default-off probes:

```text
a\s5\d1
```

Focused `Alt4` diff remained unchanged:

```text
raw residual: 62/157
```

Final full manifest summary with `-AllowMismatches`:

```text
match:    704
mismatch: 152
```

The manifest row still fails. The summary count drift is from concurrent
workspace state outside this lane; this run did not edit the manifest, backlog,
build scripts, exact/generated files, or unrelated TUs.

## Best candidate

Main WIP-only artifact:

```text
a\s5\w3
```

Best symbol remains:

```text
?OtAdvanceTrailViewportStripScrollWip70_00407000_RealCpp@TrailTravelViewport_00407000_20260603@@QAEXHI@Z
```

Raw residual:

```text
41/157
```

Diff offsets:

```text
0x2, 0x3, 0x4, 0x5,
0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f,
0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87,
0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f,
0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97,
0x98, 0x99, 0x9a, 0x9b, 0x9c
```

Only `0x2..0x5` is legally maskable as the relocated
`g_journeyState_00407000_20260603` global-load operand. The remaining
`0x78..0x9c` tail bytes are not maskable.

`Wip70` still matches the original through the route-strip clip store, except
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

The non-maskable blocker remains the first clamp:

```asm
; original
cmp  dword ptr [ecx+274h],esi
jge  ...

; Wip70
cmp  esi,edx
jle  ...
```

## New probes

Added `Wip120` through `Wip129` behind a new default-off macro:

```text
OTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260605_ALIAS_PROBES
```

These probes combine the `Wip70` field-reload multiply with volatile,
non-volatile pointer, char-offset, and explicit reload first-clamp forms.
They are nested separately because enabling them perturbs the existing `Wip70`
codegen from `41/157` to `69/157`.

Explicit alias-probe artifact:

```text
a\s5\wa
```

Measurements:

```text
Wip120   65/157  volatile member read; regressed post-idiv schedule
Wip121   65/157  volatile char-offset read; same regression
Wip122  136/157  volatile pointer store/read; stack/register blow-up
Wip123  140/157  volatile field pointer; stack/register blow-up
Wip124  136/157  volatile this-cast store/read; stack/register blow-up
Wip125   51/157  non-volatile field pointer; product/origin and foreground drift
Wip126   69/157  non-volatile char-offset pointer; Alt4-style mid-body drift
Wip127   65/157  char* self alias; Alt4-style mid-body drift
Wip128   41/157  explicit reload folded back to Wip70 tail shape
Wip129   47/157  inline char-offset read folded/regressed to structural blocker
```

No new probe is byte-identical or mask-only-valid. `Wip128` ties `Wip70` only
because VC4 folds the explicit reload back to the same live-register first-clamp
compare.

## Commands used

Representative command shapes:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\s5\<dir> `
  -DefaultOptimization /Od -SemanticOptimization /O1

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\s5\<dir> `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260603_WIP=1

powershell -NoProfile -ExecutionPolicy Bypass `
  -Command "& tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\s5\wa `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags '/DOTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260603_WIP=1','/DOTWIN_ENABLE_TRAIL_VIEWPORT_STRIP_SCROLL_20260605_ALIAS_PROBES=1'"

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00007000 -Size 0x9d `
  -CandidatePath a\s5\<dir>\otwin-match-candidates.dll `
  -CandidateMapPath a\s5\<dir>\otwin-match-candidates.map `
  -CandidateSymbol "<decorated symbol>"

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00007000 -Size 0x9d `
  -CandidatePath a\s5\<dir>\otwin-match-candidates.dll `
  -CandidateMapPath a\s5\<dir>\otwin-match-candidates.map `
  -CandidateSymbol "<decorated symbol>" -DumpHex

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -CandidatePath a\s5\d1\otwin-match-candidates.dll `
  -CandidateMapPath a\s5\d1\otwin-match-candidates.map `
  -CandidateLcmtPath a\s5\d1\otwin-match-candidates-lcmt.dll `
  -CandidateLcmtMapPath a\s5\d1\otwin-match-candidates-lcmt.map `
  -CandidateDllcrtPath a\s5\d1\otwin-match-candidates-dllcrt.dll `
  -CandidateDllcrtMapPath a\s5\d1\otwin-match-candidates-dllcrt.map `
  -SummaryOnly -AllowMismatches
```

The scratch `a\s5` build artifacts were removed after verification.
