# OtApplyTrailStepProgress_00019bd0 WIP Notes

## Target

- Function: `OtApplyTrailStepProgress_00019bd0`
- Original: `Oregon32.exe` VA `0x00419bd0`, RVA `0x00019bd0`
- Size: `0x16d` bytes
- Current manifest symbol: `_OtApplyTrailStepProgress_00019bd0_Wip`
- Current manifest note: WIP semantic conversion, measured `340/365` residual on 2026-05-21.
- Existing shared WIP source: `src/otwin/_recovery/trail/trail_state_scaffold_semantics_wip.cpp`
- Generated exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`

## Dossier

- Ghidra decompile: `artifacts/recovery/trail/apply_trail_step_progress_20260602/decompile_00419bd0.c`
- Instruction windows: `artifacts/recovery/trail/apply_trail_step_progress_20260602/instruction_window_00419bd0.txt`
- Function neighborhood: `artifacts/recovery/trail/apply_trail_step_progress_20260602/neighborhood_00419bd0.txt`
- Ghidra manifest row: `artifacts/recovery/trail/apply_trail_step_progress_20260602/manifest_00419bd0.csv`
- Baseline shared-WIP diff: `artifacts/recovery/trail/apply_trail_step_progress_20260602/baseline_wip_disasm_diff.txt`
- Final focused probe diff: `artifacts/recovery/trail/apply_trail_step_progress_20260602/final_probe_disasm_diff.txt`

Neighborhood:

- Callers: `OtApplyTravelProgressEffects` at `0x00419f87`, `OtHandleRestAction` at `0x0042b835`, `OtInitTrailGameDialog` at `0x0042c9f6`.
- Direct call: `OtComputePartyHealthScore` at `0x00419560`.

Recovered behavior:

- Clamp today's travel allowance to the current route-step remainder.
- Apply `progress_percent` to `miles_traveled` and subtract the same fraction from `miles_remaining_in_step`.
- Compute weather/distance factor as `max(0, 4000 - miles_to_destination)`.
- Start with party factor `10`; decrement for each party member whose state is neither `0` nor `0x0f`.
- Effective oxen is `oxen_count - (oxen_sick != 0)`, capped at `4`; if it is non-positive, set stop flag bit `0x01` and return.
- Initial oxen allowance is `oxen_count * 250` for up to 8 oxen, otherwise `2400`.
- Scale by party-health score, cap at `125`, multiply by terrain, pace, weather, effective oxen, and party factors, then zero the allowance if route stop flags are set.

Important layout correction versus the older shared WIP:

- `miles_to_destination` is at `+0x56`, not `+0x8c`.
- `terrain_type` is at `+0x8e`.
- `pace` is at `+0x92`.
- `oxen_count` and `oxen_sick` are at `+0x96` and `+0x98`.
- `party_health[5]` starts at `+0x116`.

## WIP Source

New isolated source:

- `src/otwin/_recovery/trail/apply_trail_step_progress_20260602_wip.cpp`

The TU is default-disabled. It emits the probe only when compiled with:

```text
/DOTWIN_ENABLE_APPLY_TRAIL_STEP_PROGRESS_20260602_WIP
```

Best focused candidate symbol:

```text
?OtApplyTrailStepProgress_20260602@JourneyState_00019bd0_20260602_Wip@@QAEXH@Z
```

The helper call currently targets a local focused probe:

```text
@OtApplyTrailStepProgressHealthScoreProbe_20260602@4
```

That keeps the target-only mini build self-contained. The call instruction shape matches the original `thiscall` setup; the rel32 target bytes differ.

## Validation

Baseline shared WIP:

- Build output: `artifacts/otmatch/apply-trail-step-progress-20260602-baseline`
- Diff: `_OtApplyTrailStepProgress_00019bd0_Wip`
- Result: `340/365` residual.

Final focused mini build:

- Build output: `artifacts/otmatch/apply-trail-step-progress-20260602-final-mini`
- Diff artifact: `artifacts/recovery/trail/apply_trail_step_progress_20260602/final_probe_disasm_diff.txt`
- Result: `31/365` residual.
- Residual offsets:

```text
0xe3, 0xe4, 0xe5, 0xe6,
0x104, 0x10a,
0x10f-0x127
```

Default-disabled TU compile:

- Output: `artifacts/otmatch/apply-trail-step-progress-20260602-disabled-tu/apply_trail_step_progress_20260602_wip_disabled.obj`
- Result: compile succeeds without the enabling macro.

Full default candidate build:

- Output log: `artifacts/recovery/trail/apply_trail_step_progress_20260602/final_disabled_full_build.txt`
- Result: source compilation reached link, but VC4 `link.exe` was not invoked because the command line is now too long after unrelated concurrent WIP files were added.
- Blocker: `Program 'link.exe' failed to run: The filename or extension is too long` at `tools/otmatch/build-match-candidates.ps1:400`.

## Mask Assessment

Legal candidate mask range, if the non-call blockers are closed:

- `0xe3-0xe6`: direct-call rel32 operand for the health-score call.

No mask should be applied yet. The remaining non-call residuals are real instruction/register/scheduling differences, not relocation bytes.

Hard blocker bytes:

- `0x104`: original uses `AX` for the selected terrain factor (`mov ax,0x0c` / `mov ax,0x14`); VC4 keeps the WIP terrain factor in `CX`.
- `0x10a`: same `AX` versus `CX` terrain-factor materialization.
- `0x10f-0x127`: original multiply schedule is terrain -> pace -> weather -> effective oxen -> party factor. VC4 keeps reordering the commutative product to pace -> effective oxen -> weather -> terrain -> party factor despite sequential accumulator and register-hint attempts.

## Attempts

- Corrected structure offsets and switched the target from `cdecl` pointer form to a `thiscall` member function shape: `340/365` -> `194/365`.
- Made oxen allowance a 16-bit local, changed the non-positive oxen test to `<= 0`, and shaped terrain selection as `12` then `<= 5` override: `194/365` -> `64/365`.
- Reused `progress_percent` as the progress product, matching Ghidra/original parameter reuse: `64/365` -> `31/365`.
- Tested explicit `travel_capacity`, `pace_factor`, and `register terrain_factor`; no improvement beyond `31/365`.

No promotion was attempted.
