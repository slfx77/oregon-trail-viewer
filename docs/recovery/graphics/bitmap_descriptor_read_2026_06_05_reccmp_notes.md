# FUN_0040ad80_0000ad80 guidebook text refresh reccmp WIP

Target: `FUN_0040ad80_0000ad80`, Oregon32.exe RVA `0x0000ad80`,
size `0x000000c4`.

Current manifest symbol: `_OtBitmapDescriptorRead_0000ad80_Wip`.

## Context

The manifest/WIP name is stale. Ghidra output shows this helper refreshes the
guidebook dialog title and text for the current guidebook page index:

- loads RCDATA resource `g_guidebookPageIndex + 0x5654`
- clears a 50-byte stack title buffer
- copies `"Guide book: "`
- appends string resource `g_guidebookPageIndex + 2000`
- sets the dialog caption
- locks the RCDATA payload and sets child control `23000`
- frees the resource handle

Context read:

- `tools/ghidra/otwin32/output/small_wip_decompile.c`
- `tools/ghidra/otwin32/output/graphics_api_callers.txt`
- `tools/ghidra/otwin32/output/fortieth_graphics_decompile.c`
- `tools/ghidra/otwin32/output/fortysecond_graphics_decompile.c`
- `docs/recovery/graphics/bitmap_descriptor_read_2026_06_03_notes.md`
- `docs/recovery/app/guidebook_resource_text_ad80_2026_06_03_notes.md`
- `tools/otmatch/functions.vc40-real-cpp.csv`

## Source

Lane-local WIP source:

- `src/otwin/_recovery/graphics/bitmap_descriptor_read_20260605_reccmp_wip.cpp`

The TU is default-disabled behind:

```text
OTWIN_ENABLE_BITMAP_DESCRIPTOR_READ_20260605_RECCMP_WIP
```

All probe symbols are pure C++ and unique:

- `_OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpA`
- `_OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpB`
- `_OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpC`
- `_OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpD`
- `_OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpE`
- `_OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpF`
- `_OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpG`

No naked functions, inline asm, `_emit`, oracle byte shims, or hybrid exact
scaffolds were added.

## Builds

Disabled/default build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\bitmap_descriptor_read_20260605_reccmp_disabled_final `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Result: succeeded. The default-disabled TU compiled but emitted no lane probe
symbols.

Enabled probe build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\bitmap_descriptor_read_20260605_reccmp_probe2 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_BITMAP_DESCRIPTOR_READ_20260605_RECCMP_WIP=1
```

Result: succeeded.

Final artifact:

- DLL: `a\bitmap_descriptor_read_20260605_reccmp_probe2\otwin-match-candidates.dll`
- MAP: `a\bitmap_descriptor_read_20260605_reccmp_probe2\otwin-match-candidates.map`
- OBJ: `a\bitmap_descriptor_read_20260605_reccmp_probe2\src_otwin__recovery_graphics_bitmap_descriptor_read_20260605_reccmp_wip.obj`

## Focused Diffs

Command shape:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0000ad80 -Size 0x000000c4 `
  -CandidatePath a\bitmap_descriptor_read_20260605_reccmp_probe2\otwin-match-candidates.dll `
  -CandidateMapPath a\bitmap_descriptor_read_20260605_reccmp_probe2\otwin-match-candidates.map `
  -CandidateSymbol <symbol>
```

Results:

| Symbol | Raw residual |
| --- | ---: |
| `_OtBitmapDescriptorRead_0000ad80_Wip` | `193 / 196` |
| `_OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpA` | `70 / 196` |
| `_OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpB` | `101 / 196` |
| `_OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpC` | `77 / 196` |
| `_OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpD` | `114 / 196` |
| `_OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpE` | `122 / 196` |
| `_OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpF` | `108 / 196` |
| `_OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpG` | `122 / 196` |

Best symbol:

```text
_OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpA
```

Raw diff offsets for the best symbol:

```text
0x4 0x5 0x6 0x7 0x10 0x11 0x12 0x13 0x14 0x15 0x16 0x17
0x1c 0x1d 0x1e 0x1f 0x24 0x25 0x26 0x27 0x3a 0x3b 0x3c
0x3d 0x6e 0x6f 0x70 0x71 0x72 0x73 0x74 0x75 0x76 0x77
0x78 0x79 0x7a 0x7b 0x7c 0x7d 0x7f 0x80 0x81 0x82 0x83
0x84 0x85 0x86 0x89 0x8a 0x8b 0x8c 0x8e 0x95 0x98 0x99
0x9a 0x9b 0xa2 0xa3 0xa4 0xa5 0xaf 0xb0 0xb1 0xb2 0xb9
0xba 0xbb 0xbc
```

Focused disasm command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0000ad80 -Size 0x000000c4 `
  -CandidatePath a\bitmap_descriptor_read_20260605_reccmp_probe2\otwin-match-candidates.dll `
  -CandidateMapPath a\bitmap_descriptor_read_20260605_reccmp_probe2\otwin-match-candidates.map `
  -CandidateSymbol _OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpA `
  -ContextBytes 0
```

## reccmp

Scratch manifest only:

- `a\bitmap_descriptor_read_20260605_reccmp_probe2\bitmap_descriptor_read_reccmp_manifest.csv`

The shared manifest was not edited.

Command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\run-reccmp-report.ps1 `
  -ManifestPath a\bitmap_descriptor_read_20260605_reccmp_probe2\bitmap_descriptor_read_reccmp_manifest.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath a\bitmap_descriptor_read_20260605_reccmp_probe2\otwin-match-candidates.dll `
  -CandidatePdbPath a\bitmap_descriptor_read_20260605_reccmp_probe2\otwin-match-candidates.pdb `
  -CandidateMapPath a\bitmap_descriptor_read_20260605_reccmp_probe2\otwin-match-candidates.map `
  -OutputDirectory a\bitmap_descriptor_read_20260605_reccmp_probe2\reccmp `
  -Program Oregon32.exe `
  -ReccmpPath .venv-reccmp\Scripts\reccmp-reccmp.exe
```

Result:

```text
_OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpA (0x40ad80) is 86.96% similar to the original
Total effective accuracy 86.96% across 1 functions (86.96% actual accuracy)
0 functions are aligned (0.00%)
```

Report files:

- `a\bitmap_descriptor_read_20260605_reccmp_probe2\reccmp\otmatch-reccmp-report.json`
- `a\bitmap_descriptor_read_20260605_reccmp_probe2\reccmp\otmatch-reccmp-report.html`

## Blocker

This lane is not promotable. The best pure C++ candidate has real
instruction-schedule and register drift, not just relocatable operand bytes.

Non-maskable blocker 1: initial `FindResourceA` setup.

Original:

```asm
push 0Ah
mov esi, dword ptr [g_appInstance]
push eax
push esi
call dword ptr [FindResourceA]
```

Best pure C++:

```asm
mov esi, dword ptr [g_appInstance]
push 0Ah
push eax
push esi
call dword ptr [FindResourceA]
```

The opcode order differs at offsets `0x10-0x17`. This is not a legal mask.

Non-maskable blocker 2: `LoadStringA` setup.

Original:

```asm
mov eax, [g_guidebookPageIndex]
mov esi, dword ptr [g_appInstance]
not ecx
add eax, 7D0h
lea ecx, [esp+ecx+0Fh]
push ecx
push eax
push esi
call dword ptr [LoadStringA]
```

Best pure C++:

```asm
not ecx
mov eax, [g_guidebookPageIndex]
lea ecx, [esp+ecx+0Fh]
push ecx
add eax, 7D0h
push eax
mov ecx, dword ptr [g_appInstance]
push ecx
call dword ptr [LoadStringA]
```

The candidate computes and pushes the suffix before the resource-id addition,
and it uses `ecx` instead of preserving the module in `esi`. This is also
non-maskable opcode/register/schedule drift.

The older hybrid oracle remains the only known mask-valid close, but it uses a
naked asm oracle and is outside this lane's allowed form. The retained WIP is
therefore readable source evidence, not a promotion candidate.
