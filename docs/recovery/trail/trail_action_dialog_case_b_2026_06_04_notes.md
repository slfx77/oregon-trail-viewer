# Trail Action Dialog Case B 2026-06-04 WIP

Target row:

- Manifest id: `FUN_0042bcd0_0002bcd0`
- Program: `Oregon32.exe`
- VA/RVA/size: `0x0042bcd0` / `0x0002bcd0` / `0x186`
- Current manifest candidate: `_OtTrailActionDialogCaseB_0002bcd0_Wip`

## Dossier

- Current row remains a WIP semantic conversion. The manifest still points at the root drain placeholder in `src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp`.
- Exact bytes remain in `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp` as `FUN_0042bcd0_0002bcd0_Exact_RealCpp`.
- Targeted Ghidra decompile: `a/case_b_20260604_ghidra/case_b_decompile.c`.
- Baseline build artifact: `a/case_b_20260604_baseline/otwin-match-candidates.dll`.
- Initial focused validation artifact: `a/case_b_20260604_probe_v1/case_b_probe.dll`.
- Retained-source focused validation artifact: `a/case_b_20260604_final_source/trail_action_dialog_case_b_20260604_wip.dll`.

## Recovered Behavior

`FUN_0042bcd0` is a `thiscall` member-style dispatcher. It receives a device context at `[esp+4]`, a command id at `[esp+8]`, and keeps the dialog/state pointer in `ecx`.

The handled command ids are `0x0fd2..0x0fe1`. Each case selects one positioned bitmap subobject and calls `OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0)`. Unknown command ids return without side effects.

The state layout inferred from neighboring case A/C dispatchers and this function is:

- State has `0x08` bytes before the action bitmap slots.
- Each action slot is `0x78` bytes, containing three `0x28` positioned bitmap records.
- Case C uses slot offset `+0x00`, case B uses slot offset `+0x28`, and case A uses slot offset `+0x50`.
- Command mapping wraps: `0x0fd4..0x0fe1` map to slots `0..13`; `0x0fd2` maps to slot `14`; `0x0fd3` maps to slot `15`.

## Validation

Baseline full build from `O:\` with `C:\msdev` succeeded into `a/case_b_20260604_baseline`. The dirty-tree full manifest summary reported `397/856` failures, so it is not a clean promotion baseline. The current manifest symbol `_OtTrailActionDialogCaseB_0002bcd0_Wip` still differs by `372/390` bytes against the original.

Final default-disabled full build succeeded into `a/case_b_20260604_final_default`. The full manifest summary remained `397/856` failures, and the active manifest symbol still resolved to `src_otwin__recovery_root_scaffold_drain_to_0_wip.obj` with `372/390` raw diff.

The retained WIP source in `src/otwin/_recovery/trail/trail_action_dialog_case_b_20260604_wip.cpp` is default-disabled behind `OTWIN_ENABLE_TRAIL_ACTION_DIALOG_CASE_B_20260604_WIP`.

Focused VC4 one-symbol harness result for the retained source:

- Best symbol: `?OtTrailActionDialogCaseB_0002bcd0_Wip@TrailActionDialog_0042bcd0@@QAEXPAXH@Z`
- Raw diff: `68/390`
- Real instruction/body drift: none found in focused harness.
- Status: mask-valid focused C++ candidate, not full-manifest promotion evidence.

Legal mask ranges for the focused harness:

- `0x15-0x18`: jump-table absolute address operand.
- Direct-call displacement operands: `0x29-0x2c`, `0x40-0x43`, `0x54-0x57`, `0x6b-0x6e`, `0x82-0x85`, `0x99-0x9c`, `0xb0-0xb3`, `0xc7-0xca`, `0xde-0xe1`, `0xf5-0xf8`, `0x10c-0x10f`, `0x123-0x126`, `0x13a-0x13d`, `0x151-0x154`, `0x168-0x16b`, `0x17f-0x182`.

## Blockers

- The byte-closed semantic shape is a true C++ member function, so the matching public symbol is decorated, not the current manifest C symbol `_OtTrailActionDialogCaseB_0002bcd0_Wip`.
- A free `extern "C" __thiscall` probe was rejected by VC4 (`C4234`).
- An `extern "C" __fastcall` probe emitted the same body under `@OtTrailActionDialogCaseB_0002bcd0_Wip@16`, but requires a dummy `edx` register argument and was not retained as the semantic candidate.
- Promotion would require manifest/link-symbol handling outside this task's write scope.
