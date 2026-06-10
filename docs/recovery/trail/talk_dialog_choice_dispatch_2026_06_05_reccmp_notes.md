# Talk Dialog Choice Dispatch Reccmp WIP Notes

## Target

- Manifest row: `FUN_0041f9c0_0001f9c0`
- Program: `Oregon32.exe`
- Original VA/RVA/size: `0x0041f9c0` / `0x0001f9c0` / `0x0000033a`
- Shared manifest symbol: `_OtTalkDialogChoiceDispatch_0001f9c0_Wip`
- Isolated WIP symbol: `_OtTalkDialogChoiceDispatch_0001f9c0_TrailWip`
- WIP source: `src/otwin/_recovery/trail/talk_dialog_choice_dispatch_20260605_reccmp_wip.cpp`

The shared manifest, product sources, exact/generated sources, and backlog were not edited in this lane.

## Baseline

Baseline artifact from the coordination request:

- Artifact: `a/command_latch_product_promote_probe1/otwin-match-candidates.dll`
- Symbol: `_OtTalkDialogChoiceDispatch_0001f9c0_Wip`
- Source object: `src_otwin__recovery_root_scaffold_drain_to_0_wip.obj`
- Focused byte diff: `800 / 826`
- Diff artifacts:
  - `a/talk_dialog_choice_dispatch_20260605_dossier/baseline_diff_bytes.txt`
  - `a/talk_dialog_choice_dispatch_20260605_dossier/baseline_diff_disasm.txt`

The baseline candidate is still the shared drain-to-0 scaffold call and does not represent the original function body.

## Recovered Semantics

Ghidra decompile scratch:

- `a/talk_dialog_choice_dispatch_20260605_ghidra/decompile_0041f9c0.c`

The function reads the quantity edit control `0x11f9`, parses it with `atoi`, scans radio controls `0x11fd..0x1202` with `SendMessageA(..., 0xf0, 0, 0)`, validates the selected supply category, mutates journey inventory fields, and writes the selected item id plus quantity to the result buffer. If no valid item is selected while quantity is positive, it shows the "Please choose an item." message and returns failure.

Supply cases observed:

- `0`: clothing at journey offset `0x9a`, response id `1` on insufficient count.
- `1`: ammunition at offset `0x9c`, units are `(rounds + 19) / 20`, response id `2`.
- `2`: wagon wheels at offset `0x9e`, clears broken flag bit `2`, response id `3`.
- `3`: wagon axles at offset `0xa0`, clears broken flag bit `4`, response id `4`.
- `4`: wagon tongues at offset `0xa2`, clears broken flag bit `8`, response id `5`.
- `5`: food at offsets `0xa4` and `0xa6`, observes the 2000-pound cap path, response id `6`.

## Probe Results

Probe builds used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -DefaultOptimization /Od -SemanticOptimization /O1 -OutputDirectory <scratch>
```

Results:

- `a/talk_dialog_choice_dispatch_20260605_probe1`: build succeeded, focused byte diff `765 / 826`.
- `a/talk_dialog_choice_dispatch_20260605_probe2`: build succeeded, focused byte diff `663 / 826`.
- Best probe symbol: `_OtTalkDialogChoiceDispatch_0001f9c0_TrailWip`.
- Best probe map RVA: `0x00067a90` in `src_otwin__recovery_trail_talk_dialog_choice_dispatch_20260605_reccmp_wip.obj`.
- Best diff artifacts:
  - `a/talk_dialog_choice_dispatch_20260605_probe2_diff_bytes.txt`
  - `a/talk_dialog_choice_dispatch_20260605_probe2_diff_disasm.txt`

The WIP source is default-disabled with `OTWIN_ENABLE_TALK_DIALOG_CHOICE_DISPATCH_20260605_RECCMP_WIP 0`. Future focused probes should enable it with an extra compile define rather than changing the file default.

Disabled-build verification:

- Artifact: `a/talk_dialog_choice_dispatch_20260605_disabled_verify/otwin-match-candidates.dll`
- Build result: succeeded.
- Map audit: `_OtTalkDialogChoiceDispatch_0001f9c0_TrailWip` is absent; only the existing shared `_OtTalkDialogChoiceDispatch_0001f9c0_Wip` scaffold remains.

## Reccmp Attempt

Generated isolated annotations with:

- Manifest: `a/talk_dialog_choice_dispatch_20260605_reccmp_probe2_manifest.csv`
- Output directory: `a/talk_dialog_choice_dispatch_20260605_reccmp_probe2`
- Annotation file: `a/talk_dialog_choice_dispatch_20260605_reccmp_probe2/annotations/otmatch-reccmp-annotations.cpp`
- Selection file: `a/talk_dialog_choice_dispatch_20260605_reccmp_probe2/otmatch-reccmp-selection.csv`
- Summary file: `a/talk_dialog_choice_dispatch_20260605_reccmp_probe2/otmatch-reccmp-summary.txt`

The report runner stopped before producing JSON/HTML because `reccmp-reccmp` was not found on PATH, `RECCMP_RECCMP` was not set, and no local `reccmp-reccmp` binary was found in the repo or quick local search.

## Current Blockers

Best probe2 improved register intent but is not byte-closed:

- Original prologue schedules stack initialization and callee-save pushes differently from the candidate.
- Probe2 now places `GetDlgItem` in `ebx`, dialog in `ebp`, quantity in `esi`, and selected index in `edi`, but instruction order still diverges before the first control lookup.
- Case 0 still emits an early direct `*count` store where the original branches through the common tail.
- Switch/case control-flow layout, branch widths, and case bodies still have non-maskable shape differences.
- Food case ordering and temporary use still diverge substantially.

## Mask Audit

This is not exact and not mask-only.

Potential legal mask categories, once instruction shape is aligned, are limited to relocation/IAT/global/direct-call/jump-table operands:

- `GetDlgItem`, `GetWindowTextA`, and `SendMessageA` pointer/global references.
- `g_journeyState` and message/caption string globals.
- Direct calls to `atoi`, `OtRunSharedMessageDialog_00401e70_RealCpp`, and `OtTalkDialogResponsePaint_0041f8f0_RealCpp`.
- Jump-table base/entries if the switch layout is otherwise closed.

The remaining probe2 differences include instruction selection, scheduling, branch layout, stores, and case ordering, so they are non-maskable blockers.
