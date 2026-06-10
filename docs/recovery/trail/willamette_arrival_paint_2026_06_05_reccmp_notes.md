# FUN_0040f950 / Willamette Arrival Paint Reccmp Notes

## Dossier

- Target row: `FUN_0040f950_0000f950`, `Oregon32.exe`, VA/RVA `0x0040f950` / `0x0000f950`, size `0x000001f7` / 503 bytes.
- Current shared manifest candidate remains `_OtWillametteArrivalPaint_0000f950_Wip`; the shared manifest was not edited in this lane.
- Manifest note before this lane: scaffold-like WIP semantic conversion, `496/503` residual measured on 2026-05-21.
- Local Ghidra context:
  - `tools/ghidra/otwin32/output/function_match_manifest_all.csv` and `function_metrics_oregon32_exe.csv` identify `FUN_0040f950` as a 503-byte contiguous Oregon32.exe text function.
  - Local decompile outputs found many callers, but no standalone decompile body for `FUN_0040f950`.
  - Exact bytes are available in `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`.
  - Prior nearby notes are in `docs/recovery/river/willamette_arrival_paint_2026_06_04_notes.md`.
- New isolated WIP source for this lane: `src/otwin/_recovery/trail/willamette_arrival_paint_20260605_reccmp_wip.cpp`.
- All new semantic probes are default-disabled and have 20260605-specific symbols.

## Recovered Behavior

- ABI shape is C++ thiscall: `this` in `ecx`, one `char* pending_text` stack argument, callee cleanup with `ret 4`.
- Returns `0` immediately when `pending_text` is empty.
- Moves the trail journal edit caret to the end through the helper at original `0x0040feb0`.
- Compares the 26-byte current and previous text-cache fields hanging off original global `0x00439d58`.
- If the cache changed, copies current to previous, computes appended length, prompts/flushes through original helper `0x0040fb70` when the journal would exceed `0x7d00`, then appends CR, cached line text, and CR through `WM_CHAR`.
- Appends four spaces, `pending_text`, and a final CR through `WM_CHAR`.
- Sends `EM_EMPTYUNDOBUFFER` (`0x00cd`), clears `pending_text` with the empty string at original `0x004395ac`, sets the trail-journal edit dirty/selection globals, and returns `1`.

## Probes

Best probe:

```text
?OtWillametteArrivalPaint_0040f950_20260605_ReccmpBase@WillametteArrivalPaintState_0040f950_20260605@@QAEHPAD@Z
```

Measured probes:

| Probe | Artifact | Raw diff |
|---|---|---:|
| `ReccmpBase` | `a\willamette_arrival_paint_20260605_reccmp_base` | `200/503` |
| `ReccmpPostIndex` | `a\willamette_arrival_paint_20260605_reccmp_post_index` | `216/503` |
| `ReccmpPendingProjected` | `a\willamette_arrival_paint_20260605_reccmp_pending_projected` | `289/503` |

`ReccmpBase` keeps the prior best source shape. The `PostIndex` and
`PendingProjected` probes were retained as disabled source-shape probes, but
both regress the raw byte diff.

## Verification

Shared candidate-script build used for the best artifact:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\willamette_arrival_paint_20260605_reccmp_base -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260605_RECCMP_BASE=1','/DOTWIN_WILLAMETTE_ARRIVAL_PAINT_20260605_DEFINE_GLOBALS=1')"
```

Focused raw diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0000f950 -Size 0x000001f7 -CandidatePath a\willamette_arrival_paint_20260605_reccmp_base\otwin-match-candidates.dll -CandidateMapPath a\willamette_arrival_paint_20260605_reccmp_base\otwin-match-candidates.map -CandidateSymbol "?OtWillametteArrivalPaint_0040f950_20260605_ReccmpBase@WillametteArrivalPaintState_0040f950_20260605@@QAEHPAD@Z" -DumpHex
```

Focused disassembly diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0000f950 -Size 0x000001f7 -CandidatePath a\willamette_arrival_paint_20260605_reccmp_base\otwin-match-candidates.dll -CandidateMapPath a\willamette_arrival_paint_20260605_reccmp_base\otwin-match-candidates.map -CandidateSymbol "?OtWillametteArrivalPaint_0040f950_20260605_ReccmpBase@WillametteArrivalPaintState_0040f950_20260605@@QAEHPAD@Z" -CandidateObjectDirectory a\willamette_arrival_paint_20260605_reccmp_base
```

Saved focused diff artifacts:

- `a\willamette_arrival_paint_20260605_reccmp_base\willamette_arrival_paint_20260605_reccmp_base_diff_bytes.txt`
- `a\willamette_arrival_paint_20260605_reccmp_base\willamette_arrival_paint_20260605_reccmp_base_diff_disasm.txt`

Scratch reccmp was run from a one-row manifest under the artifact directory,
without editing the shared manifest:

- Manifest: `a\willamette_arrival_paint_20260605_reccmp_base\willamette_arrival_paint_20260605_reccmp_manifest.csv`
- Report directory: `a\willamette_arrival_paint_20260605_reccmp_base\reccmp`
- Result: `87.33%` similar, `0` aligned functions.
- JSON: `a\willamette_arrival_paint_20260605_reccmp_base\reccmp\otmatch-reccmp-report.json`
- HTML: `a\willamette_arrival_paint_20260605_reccmp_base\reccmp\otmatch-reccmp-report.html`

## Non-Maskable Blockers

This lane is not promotion-ready. No masks are proposed.

Remaining legal mask candidates are only the direct helper call displacements,
IAT operands, and global/data addresses. The current residual also includes
real instruction-shape and scheduling drift:

- First cached-line append setup starts with `mov esi,[SendMessageA]` /
  `xor edi,edi` / `push edi`; the original pushes literal `0`, loads the edit
  handle, pushes `0x0d`, loads `SendMessageA`, pushes `WM_CHAR`, then zeroes
  `edi`. This is schedule/opcode drift, not an operand relocation.
- Pending-text capacity check emits `add eax,edi; add eax,5`; the original
  emits `lea eax,[edi+eax+5]`.
- Pending-text loop increments and loads the stack argument in a different
  order, then emits `cmp ebp,edi; jb`; the original emits
  `cmp edi,ebp; ja`.
- Final `EM_EMPTYUNDOBUFFER` call reuses cached `esi` and emits `call esi`;
  the original reloads through the distinct IAT slot and emits
  `call dword ptr [0043d5f0]`.
- Final inline empty-string `strcpy` preserves the byte count through
  `eax/ecx`; the original uses `edx/ecx`, which changes register bytes and
  the surrounding schedule.

## Outcome

Best readable WIP is preserved in the default-disabled 20260605 trail source.
It improves the old manifest note from `496/503` residual to `200/503`, but
the row remains blocked because the remaining bytes are not relocation/IAT/
global/direct-call operand noise only.
