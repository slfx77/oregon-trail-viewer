# FUN_004035b0 / Main Window Creation WIP - 2026-06-05

Owned lane for `FUN_004035b0_000035b0` at Oregon32.exe RVA
`0x000035b0`, size `0x000000f4`. The manifest name
`_OtPaletteBrushRefresh_000035b0_Wip` is still misleading; the bytes are the
main application window creation helper.

## Current Candidate

- Established WIP file:
  `src/otwin/_recovery/graphics/palette_brush_refresh_20260603_wip.cpp`.
- Best semantic candidate symbol:
  `?OtCreateMainWindow_004035b0_20260603_Wip@MainWindowCreator_004035b0_20260603@@QAEXXZ`.
- Exact scaffold symbol:
  `_FUN_004035b0_000035b0_Exact_RealCpp`.
- Manifest placeholder symbol:
  `_OtPaletteBrushRefresh_000035b0_Wip`.
- Final candidate RVA in the build below: `0x0003f780`.

No source change was retained on 2026-06-05. The existing one-function WIP body
remains the best source candidate found so far.

## Inputs Used

No focused Ghidra decompile for `0x004035b0` was present under
`tools/ghidra/otwin32/output`. Available local Ghidra outputs used for this
pass were the metrics and call-site references:

- `tools/ghidra/otwin32/output/function_metrics_oregon32_exe.csv`.
- `tools/ghidra/otwin32/output/function_match_manifest_all.csv`.
- `tools/ghidra/otwin32/output/onehundredfortyeighth_audio_entrypoints_decompile.c`.
- `tools/ghidra/otwin32/output/onehundredfortyninth_audio_entrypoints_labeled_decompile.c`.

The concrete schedule comparison used the exact original bytes plus
`diff-symbol-disasm.ps1` output from the final build.

## Final Verification

Build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\palette_brush_refresh_20260605_final -DefaultOptimization /Od -SemanticOptimization /O1
```

Artifacts:

- `a\palette_brush_refresh_20260605_final\otwin-match-candidates.dll`.
- `a\palette_brush_refresh_20260605_final\otwin-match-candidates.map`.

Focused diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000035b0 -Size 0x000000f4 -CandidatePath a\palette_brush_refresh_20260605_final\otwin-match-candidates.dll -CandidateMapPath a\palette_brush_refresh_20260605_final\otwin-match-candidates.map -CandidateSymbol "?OtCreateMainWindow_004035b0_20260603_Wip@MainWindowCreator_004035b0_20260603@@QAEXXZ" -DumpHex
```

Result: `Differences: 89 / 244`.

Diff offsets:

```text
0x8, 0x9, 0xa, 0xb, 0x17, 0x18, 0x19, 0x1a, 0x1f, 0x20, 0x21, 0x22, 0x25, 0x26, 0x27, 0x28, 0x31, 0x32, 0x33, 0x34, 0x4e, 0x4f, 0x50, 0x51, 0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f, 0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x90, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9e, 0x9f, 0xa0, 0xa1, 0xa2, 0xa4, 0xa5, 0xa6, 0xac, 0xad, 0xae, 0xaf, 0xc6, 0xc7, 0xc8, 0xc9, 0xcb, 0xcc, 0xcd, 0xce, 0xd2, 0xd3, 0xd4, 0xd5, 0xde, 0xdf, 0xe0, 0xe1, 0xe5, 0xe6, 0xe7, 0xe8
```

Full manifest context against the same dirty-worktree artifact:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath a\palette_brush_refresh_20260605_final\otwin-match-candidates.dll -CandidateMapPath a\palette_brush_refresh_20260605_final\otwin-match-candidates.map -CandidateLcmtPath a\palette_brush_refresh_20260605_final\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath a\palette_brush_refresh_20260605_final\otwin-match-candidates-lcmt.map -CandidateDllcrtPath a\palette_brush_refresh_20260605_final\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath a\palette_brush_refresh_20260605_final\otwin-match-candidates-dllcrt.map -SummaryOnly -AllowMismatches
```

Result: `match: 720`, `mismatch: 136`. The row
`FUN_004035b0_000035b0` still mismatches because the manifest remains anchored
to `_OtPaletteBrushRefresh_000035b0_Wip`, not to the isolated semantic member
symbol.

## Remaining Drift

Some residual groups are legal address or call-target operands once the
instruction shape closes: global addresses, import slots, string addresses,
and direct-call relocation bytes. No mask ranges are proposed, because the
rect-prep block still has non-maskable instruction order and stack-slot drift.

Original block:

```asm
add dword ptr [esp+10h],eax
mov dword ptr [esp+1Ch],ebx
mov eax,dword ptr [esp+10h]
lea ebp,dword ptr [eax+edi*2+000001B8h]
xor edi,edi
lea eax,dword ptr [esp+14h]
mov dword ptr [esp+14h],edi
mov dword ptr [esp+18h],edi
push eax
mov dword ptr [esp+24h],ebp
push 43920Ch
call 00401110
```

Current candidate block:

```asm
lea ebp,dword ptr [edi*2+000001B8h]
add dword ptr [esp+10h],eax
add ebp,dword ptr [esp+10h]
xor edi,edi
lea eax,dword ptr [esp+14h]
mov dword ptr [esp+1Ch],ebx
mov dword ptr [esp+14h],edi
push eax
mov dword ptr [esp+1Ch],edi
push <section>
mov dword ptr [esp+28h],ebp
call <placement helper>
```

The main unresolved issue is that VC4 keeps precomputing
`frame_height * 2 + 0x1b8` before adding the chrome total, delays the width
store until after the rect address is materialized, delays the `y = 0` store
until after `push &rect`, and stores the height after both call arguments have
been pushed. Those are real opcode/order/stack-offset differences, not legal
mask bytes.

## Probes Tried

- Split height as `window_height = locals.total_chrome_height; window_height += frame_height * 2 + 0x1b8;`.
  Result: byte-identical to final retained shape, `89/244`.
- Reassociated height as `window_height = locals.total_chrome_height + 0x1b8; window_height += frame_height * 2;`.
  Result: byte-identical to final retained shape, `89/244`.
- Width-only volatile store through
  `((volatile SavedWindowRect_004035b0_20260603*)&locals.rect)->width`.
  Result: regression to `166/244`; stack frame grew to `0xac`, register plan
  changed, and the tail call shape drifted.

Conclusion: still structurally blocked, not byte-identical or mask-only.
