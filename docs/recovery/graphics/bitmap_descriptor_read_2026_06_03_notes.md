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
