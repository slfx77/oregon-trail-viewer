# FUN_0040f950 / Willamette Arrival Paint Notes

## Dossier

- Manifest row: `FUN_0040f950_0000f950`, `Oregon32.exe`, VA/RVA `0x0040f950` / `0x0000f950`, size `0x000001f7` / 503 bytes.
- Current manifest candidate before this pass: `_OtWillametteArrivalPaint_0000f950_Wip`.
- Manifest residual note before this pass: WIP semantic conversion with `496/503` residual from the 2026-05-21 drain-to-0 scaffold rewrite.
- Existing WIP source: `src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp`, where the function is only `Drain0DialogPump_00400000(0xf950, 0xf, 0, hwnd)`.
- Exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`, symbol `_FUN_0040f950_0000f950_Exact_RealCpp`.
- Source-shaped WIP added in this pass: `src/otwin/_recovery/river/willamette_arrival_text_layout_20260603_wip.cpp`, default-disabled by `OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260604_WIP`.
- Isolated candidate symbol:
  `?OtWillametteArrivalPaint_0040f950_20260604_Wip@WillametteArrivalPaintState_0040f950@@QAEHPAD@Z`.
- Scratch root: `a\willamette_arrival_paint_20260604_worker`.

## Recovered Behavior

- ABI is a C++ member/thiscall shape: `this` in `ecx`, one stack argument `char* pending_text`, callee cleanup with `ret 4`.
- Returns `0` immediately when `pending_text` is empty.
- Calls the edit caret helper at `0x0040feb0` before appending text.
- Compares two 26-byte text-cache fields from the global text-cache owner at original `0x00439d58`: source field `+0x124`, cached/previous field `+0x13e`.
- If the fields differ, copies `+0x124` to `+0x13e`, computes the cached line length, checks whether appending it would exceed `0x7d00`, and calls the flush/prompt helper at `0x0040fb70` if needed.
- Appends a carriage return, cached line characters, another carriage return, four spaces, `pending_text`, and a final carriage return to the edit control via `WM_CHAR` (`0x0102`).
- Sends `EM_EMPTYUNDOBUFFER` (`0x00cd`) after appending.
- Clears `pending_text` by copying the empty string at original `0x004395ac`.
- Sets the two trail-journal edit dirty/selection globals at original `0x004390fc` and `0x004390f8` to `1`, then returns `1`.

## Exact Shape Notes

- The first `strlen`, `strcmp`, 26-byte `memcpy`, cached-line `strlen`, and final `strcpy(empty)` are all emitted as VC4 intrinsics.
- A `register unsigned int projected_length` local in the cached-line capacity check is currently necessary to get the original `lea edx,[ecx+eax+2]` / `cmp edx,7d00h` shape.
- Do not carry the same projected-length trick to the later pending-text capacity check. It regressed the isolated diff from `200/503` to `288/503`.
- Moving the cached-line `index = 0` assignment after the first `WM_CHAR '\r'` call regressed the isolated diff from `200/503` to `215/503`.
- A separate function-pointer global for the final `EM_EMPTYUNDOBUFFER` call restored the direct `call dword ptr [addr]` shape locally, but it changed allocator roles (`esi`/`ebp`) through the append loops and regressed the diff to `255/503`.

## Verification

- Baseline full build was attempted from `O:\` into owned scratch:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\willamette_arrival_paint_20260604_worker\base -DefaultOptimization /Od -SemanticOptimization /O1
```

- Baseline build result: object compilation progressed, but final link failed outside this row:

```text
Program 'link.exe' failed to run: The filename or extension is too long
```

- Isolated final build artifacts:
  - Object: `a\willamette_arrival_paint_20260604_worker\final\willamette_arrival_text_layout_20260603_wip.obj`
  - DLL: `a\willamette_arrival_paint_20260604_worker\final\willamette_arrival_paint.dll`
  - Map: `a\willamette_arrival_paint_20260604_worker\final\willamette_arrival_paint.map`

- Final isolated diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath a\willamette_arrival_paint_20260604_worker\inspect\Oregon32.exe -OriginalRva 0x0000f950 -Size 0x000001f7 -CandidatePath a\willamette_arrival_paint_20260604_worker\final\willamette_arrival_paint.dll -CandidateMapPath a\willamette_arrival_paint_20260604_worker\final\willamette_arrival_paint.map -CandidateSymbol "?OtWillametteArrivalPaint_0040f950_20260604_Wip@WillametteArrivalPaintState_0040f950@@QAEHPAD@Z" -DumpHex
```

- Final isolated result: `200/503` bytes differ.
- This is not byte-identical and not mask-valid. Remaining differences include instruction-shape and scheduling drift, not only relocation/IAT/direct-call operands.
- No legal mask ranges are proposed for promotion from this artifact.

## Residual

- The readable candidate cuts the raw residual from the manifest note's `496/503` to `200/503`, but the row must stay WIP/default-disabled.
- Main residual clusters:
  - First append-call setup is one byte short because VC4 emits `push edi` after zeroing the index instead of the original `push 0` plus later `xor edi` schedule.
  - Pending-text capacity check still emits `add eax,edi; add eax,5` instead of original `lea eax,[edi+eax+5]`.
  - Pending-text loop has an argument-load / index-increment schedule drift and emits the opposite compare/jump spelling (`cmp ebp,edi; jb`) from the original (`cmp edi,ebp; ja`).
  - Final `EM_EMPTYUNDOBUFFER` call currently reuses the cached `SendMessageA` register; forcing a direct call needs a different allocator solution.
  - Final inline `strcpy(empty)` copy uses `eax/ecx` where the original preserves the byte count through `edx/ecx`.

## Promotion Caveats

- Do not promote or mask this row yet.
- Any future mask can cover only the direct helper-call displacements, IAT operands, and data/global address operands after instruction shape closes.
- The existing product helpers at `0x0040fb70` and `0x0040feb0` should remain direct semantic dependencies in a promoted version; the isolated WIP uses empty local stubs only so the one-symbol DLL can link.
