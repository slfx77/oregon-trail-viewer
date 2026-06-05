# FUN_0040ad80_0000ad80 guidebook text refresh WIP

Target: `FUN_0040ad80_0000ad80`, Oregon32.exe RVA `0x0000ad80`, size
`0x000000c4`.

Current manifest symbol:
`_OtBitmapDescriptorRead_0000ad80_Wip`.

Candidate role:
despite the stale manifest/WIP name, Ghidra output and guidebook dialog callers
show this helper refreshes the current guidebook page title and text. It finds
and loads RCDATA resource `g_guidebookPageIndex + 0x5654`, clears a 50-byte
stack title buffer, copies `"Guide book: "`, appends string resource
`g_guidebookPageIndex + 2000`, sets the dialog caption, sets child control
`23000` to the locked text payload, and frees the resource handle.

Context read:

- `tools/ghidra/otwin32/output/small_wip_decompile.c`
- `tools/ghidra/otwin32/output/fortieth_graphics_decompile.c`
- `tools/ghidra/otwin32/output/fortysecond_graphics_decompile.c`
- `src/otwin/graphics/load_positioned_bitmap_descriptor.cpp`
- `docs/recovery/app/guidebook_resource_text_ad80_2026_05_26_notes.md`

Candidate source:

- `src/otwin/_recovery/graphics/bitmap_descriptor_read_20260603_wip.cpp`

## Verification

Build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\bdr1 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Result: succeeded. A first build to
`artifacts\otmatch\vc40-ad80-20260603` compiled this file but failed at link
with `The filename or extension is too long`; the short `a\bdr1` path avoided
the link command-length limit in this dirty shared worktree.

One-symbol diffs:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0000ad80 -Size 0x000000c4 `
  -CandidatePath a\bdr1\otwin-match-candidates.dll `
  -CandidateMapPath a\bdr1\otwin-match-candidates.map `
  -CandidateSymbol <symbol> -DumpHex
```

| Symbol | Raw residual |
| --- | ---: |
| `_OtBitmapDescriptorRead_0000ad80_Wip` | 193 / 196 |
| `_OtGuidebookDialogTextRefresh_0040ad80_BdrWipA` | 70 / 196 |
| `_OtGuidebookDialogTextRefresh_0040ad80_BdrWipB` | 183 / 196 |
| `_OtGuidebookDialogTextRefresh_0040ad80_BdrWipC` | 123 / 196 |
| `_OtGuidebookDialogTextRefresh_0040ad80_BdrHybrid` | 48 / 196 |

Full manifest check in this shared dirty worktree:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -CandidatePath a\bdr1\otwin-match-candidates.dll `
  -CandidateMapPath a\bdr1\otwin-match-candidates.map `
  -CandidateLcmtPath a\bdr1\otwin-match-candidates-lcmt.dll `
  -CandidateLcmtMapPath a\bdr1\otwin-match-candidates-lcmt.map `
  -CandidateDllcrtPath a\bdr1\otwin-match-candidates-dllcrt.dll `
  -CandidateDllcrtMapPath a\bdr1\otwin-match-candidates-dllcrt.map `
  -SummaryOnly -AllowMismatches
```

Result: `match: 445`, `mismatch: 411`. This is not a clean promotion baseline;
the worktree already contains many unrelated WIP/product edits and manifest
changes outside this assignment.

## Status

Readable no-ASM semantic C++ is **not byte-closed**. The best readable shape is
`_OtGuidebookDialogTextRefresh_0040ad80_BdrWipA` at `70 / 196`, matching the
prior guidebook-text probe. The hard drift remains the VC4 scheduling around:

- initial `FindResourceA`: original emits `push 0Ah` before loading the app
  instance into `esi`; the readable C++ shape hoists the `esi` load first.
- `LoadStringA`: original reloads page index and app instance before
  `not ecx`/suffix pointer materialization; the readable C++ shape computes or
  pushes the suffix first and uses a different module-argument register.

The hybrid oracle `_OtGuidebookDialogTextRefresh_0040ad80_BdrHybrid` is
instruction-identical except for relocated data/import operands. Its raw
residual is `48 / 196`; all bytes are legal mask material:

- Hex offsets:
  `0x04-0x07 0x14-0x17 0x1c-0x1f 0x24-0x27 0x3a-0x3d 0x6f-0x72 0x75-0x78 0x89-0x8c 0x98-0x9b 0xa2-0xa5 0xaf-0xb2 0xb9-0xbc`
- Manifest decimal ranges:
  `4-7 20-23 28-31 36-39 58-61 111-114 117-120 137-140 152-155 162-165 175-178 185-188`

Those ranges cover only page-index globals, app-instance globals, the title
prefix address, and KERNEL32/USER32 import/function-pointer operands. No
semantic instruction bytes differ in the hybrid oracle, but it remains a
hybrid oracle rather than a readable product-semantic close.

## 2026-06-04 checkpoint

Scope stayed limited to `FUN_0040ad80_0000ad80`, RVA `0x0000ad80`, size
`0x000000c4`. `O:` already existed as a real drive, so the VC4 link was run
through a short repo alias:

```powershell
subst T: C:\Users\mmc99\source\repos\OTWINRe
```

Default build from the short alias:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\bdr_ad80_20260604_build1 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Result: succeeded. The same command from the long `C:\Users\...` path to
`a\bdr_ad80_20260604_base` failed at `link.exe` with
`The filename or extension is too long`.

Full manifest summary for `a\bdr_ad80_20260604_build1`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -CandidatePath a\bdr_ad80_20260604_build1\otwin-match-candidates.dll `
  -CandidateMapPath a\bdr_ad80_20260604_build1\otwin-match-candidates.map `
  -CandidateLcmtPath a\bdr_ad80_20260604_build1\otwin-match-candidates-lcmt.dll `
  -CandidateLcmtMapPath a\bdr_ad80_20260604_build1\otwin-match-candidates-lcmt.map `
  -CandidateDllcrtPath a\bdr_ad80_20260604_build1\otwin-match-candidates-dllcrt.dll `
  -CandidateDllcrtMapPath a\bdr_ad80_20260604_build1\otwin-match-candidates-dllcrt.map `
  -SummaryOnly -AllowMismatches
```

Result: `match: 700`, `mismatch: 156`; AD80 is one of the expected WIP
failures in this dirty shared worktree. The manifest row still resolves to
`_OtBitmapDescriptorRead_0000ad80_Wip` from
`src_otwin__recovery_root_scaffold_drain_to_0_wip.obj`, with raw residual
`193 / 196`.

Readable app-side probes in the default artifact:

| Symbol | Raw residual |
| --- | ---: |
| `_OtShowGuidebookResourceText_0000ad80_Wip` | 70 / 196 |
| `_OtShowGuidebookResourceTextAlt2_0000ad80_Wip` | 181 / 196 |
| `_OtShowGuidebookResourceTextAlt3_0000ad80_Wip` | 127 / 196 |
| `_OtGuidebookDialogResourceTitle_0040ad80_CandidateA` | 70 / 196 |
| `_OtGuidebookDialogResourceTitle_0040ad80_CandidateF` | 70 / 196 |
| `_OtGuidebookDialogResourceTitle_0040ad80_CandidateI` | 123 / 196 |
| `_OtGuidebookDialogResourceText_0040ad80_Hybrid` | 48 / 196 |

Owned graphics WIP TU probe build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\bdr_ad80_20260604_bdr_enabled1 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_BITMAP_DESCRIPTOR_READ_20260603_WIP=1
```

Result: succeeded. Lane-local residuals:

| Symbol | Raw residual |
| --- | ---: |
| `_OtGuidebookDialogTextRefresh_0040ad80_BdrWipA` | 70 / 196 |
| `_OtGuidebookDialogTextRefresh_0040ad80_BdrWipB` | 183 / 196 |
| `_OtGuidebookDialogTextRefresh_0040ad80_BdrWipC` | 123 / 196 |
| `_OtGuidebookDialogTextRefresh_0040ad80_BdrHybrid` | 48 / 196 |

Best readable candidate for this lane:
`_OtGuidebookDialogTextRefresh_0040ad80_BdrWipA` in
`a\bdr_ad80_20260604_bdr_enabled1`, raw residual `70 / 196`.

Best mask-only oracle:
`_OtGuidebookDialogTextRefresh_0040ad80_BdrHybrid` in
`a\bdr_ad80_20260604_bdr_enabled1`, raw residual `48 / 196`. The remaining
bytes are the same legal data/import operands as the 2026-06-03 analysis, but
this remains a naked hybrid oracle and not readable semantic C++.

Hard blocker:
the tied readable `70 / 196` forms disassemble identically. VC4 hoists
`g_appInstance` into `esi` before `push 0Ah` for `FindResourceA`, while the
original pushes the `RT_RCDATA` type first and then loads `esi`. In the
`LoadStringA` block, the best readable form computes/pushes the suffix pointer
before adding `0x7d0` and uses `ecx` for the module argument; the original
reloads page index into `eax` and app instance into `esi` before `not ecx`,
then pushes suffix/resource/module. Source shapes that force earlier
resource-id or module evaluation lose the matched suffix-scan/tail schedule and
worsen to `123 / 196` or more. This is not a one-iteration readable close.

## 2026-06-04 continuation

Scope stayed limited to the owned graphics WIP TU, this notes file, and scratch
under `a\bitmap_descriptor_read_20260604_worker`. The manifest, backlog,
product source, generated exact files, and build scripts were not edited.

`O:` is mapped to the repo root. The long physical scratch output path
`a\bitmap_descriptor_read_20260604_worker\base` hit the VC4 `link.exe`
command-line length limit. The same physical scratch directory has 8.3 short
name `a\BITMAP~1`, and short outputs under that path link successfully.

Default baseline before local probes:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\BITMAP~1\b `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Full manifest summary for `a\BITMAP~1\b` in the shared dirty worktree:
`match: 703`, `mismatch: 153`. AD80 still resolves to
`_OtBitmapDescriptorRead_0000ad80_Wip` from
`src_otwin__recovery_root_scaffold_drain_to_0_wip.obj` and remains
`193 / 196`.

Enabled graphics WIP build from the restored source:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\BITMAP~1\e4 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_BITMAP_DESCRIPTOR_READ_20260603_WIP=1
```

Final enabled artifact:

- DLL: `O:\a\BITMAP~1\e4\otwin-match-candidates.dll`
- Map: `O:\a\BITMAP~1\e4\otwin-match-candidates.map`
- Object: `O:\a\BITMAP~1\e4\src_otwin__recovery_graphics_bitmap_descriptor_read_20260603_wip.obj`

Current-source residuals in `a\BITMAP~1\e4`:

| Symbol | Raw residual |
| --- | ---: |
| `_OtBitmapDescriptorRead_0000ad80_Wip` | `193 / 196` |
| `_OtGuidebookDialogTextRefresh_0040ad80_BdrWipA` | `70 / 196` |
| `_OtGuidebookDialogTextRefresh_0040ad80_BdrWipB` | `183 / 196` |
| `_OtGuidebookDialogTextRefresh_0040ad80_BdrWipC` | `123 / 196` |
| `_OtGuidebookDialogTextRefresh_0040ad80_BdrHybrid` | `48 / 196` |

Map locations in `a\BITMAP~1\e4`:

- `_OtGuidebookDialogTextRefresh_0040ad80_BdrWipA`:
  `0001:0003cda0`, VA `1003dda0`, object
  `src_otwin__recovery_graphics_bitmap_descriptor_read_20260603_wip.obj`
- `_OtGuidebookDialogTextRefresh_0040ad80_BdrHybrid`:
  `0001:0003d010`, VA `1003e010`, object
  `src_otwin__recovery_graphics_bitmap_descriptor_read_20260603_wip.obj`
- `_OtBitmapDescriptorRead_0000ad80_Wip`:
  `0001:0004cc4e`, VA `1004dc4e`, object
  `src_otwin__recovery_root_scaffold_drain_to_0_wip.obj`

Transient probes were tried for register hints, volatile global reloads,
same-TU app-instance globals, default/size pragma mode, and
`#pragma optimize("g", off)`. They were pruned back out of the WIP TU because
none beat the readable `70 / 196` floor and adding disabled probe source made
the already-dirty full-manifest baseline more unstable. Probe artifact results:

| Artifact | Probe symbols | Raw residuals |
| --- | --- | --- |
| `a\BITMAP~1\e1` | D/E | `70 / 196`, `70 / 196` |
| `a\BITMAP~1\e1` | F/G | `191 / 196`, `191 / 196` |
| `a\BITMAP~1\e1` | H | `182 / 196` |
| `a\BITMAP~1\e2` | I | `70 / 196` |
| `a\BITMAP~1\e3` | J | `193 / 196` |

The existing hybrid oracle remains the only mask-valid close. Its residual is
still only relocation/IAT/data operand bytes, with the same legal decimal mask
ranges:

```text
4-7 20-23 28-31 36-39 58-61 111-114 117-120 137-140 152-155 162-165 175-178 185-188
```

No opcode, register, branch, stack-layout, or instruction-shape bytes are
included in those ranges. The hybrid remains a naked assembly/function-pointer
oracle, not a readable semantic promotion candidate. Product promotion still
requires solving the two instruction-order drifts in readable source or making
an explicit policy decision to accept the hybrid plus masks. The manifest still
points at the root drain-to-0 WIP symbol.

After the transient probes were removed, the target WIP TU had no source diff.
Later default builds in this shared dirty worktree (`a\BITMAP~1\c` and
`a\BITMAP~1\r2`) summarized at `match: 459`, `mismatch: 397`; because the AD80
WIP source diff was empty at that point, treat that as shared-baseline/layout
instability outside this function rather than AD80 source progress.
