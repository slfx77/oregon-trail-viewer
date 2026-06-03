# OtHandleDropSuppliesAction_0002b0b0 WIP Notes

## Target

- Function: `OtHandleDropSuppliesAction_0002b0b0`
- Original: `Oregon32.exe` VA `0x0042b0b0`, RVA `0x0002b0b0`, size `0x2b6`
- Current manifest symbol: `_OtHandleDropSuppliesAction_0002b0b0_Wip`
- Primary decompile: `tools/ghidra/otwin32/output/fortysecond_graphics_decompile.c`
- WIP source: `src/otwin/_recovery/trail/handle_drop_supplies_action_20260603_wip.cpp`

## Recovery Notes

- The default-disabled TU uses `OTWIN_ENABLE_HANDLE_DROP_SUPPLIES_ACTION_20260603_WIP`.
- The best measured source shape passes a packed two-short dialog result object to `OtRunModalDialogAndRefreshParent_RealCpp`.
- Relevant trail dialog offsets follow the neighboring action notes: post-action object at `+0x788`, diary at `+0xa0c`, pending post-action gate at `+0xa1c`.
- `JourneyState +0x5a` is the route-stop flag checked by the shared final post-action gate.
- Original string literals recovered for the diary path: `"I decided to drop "`, `"We decided to drop "`, `" "`, `"."`, `"pound of food"`, `"set of clothes"`, and `"box of bullets (20/box)"`.

## Verification

- Long output path baseline `artifacts\otmatch\vc40-drop-supplies-baseline-20260603` compiled but failed link with `LINK : fatal error LNK1141: failure during build of exports file`.
- Short-path baseline `artifacts\otmatch\dsbase` built successfully; full manifest summary with `-AllowMismatches`: `match: 683`, `mismatch: 173`.
- Default-disabled build `artifacts\otmatch\dsdis0` built successfully; full manifest summary remained `match: 683`, `mismatch: 173`.
- Enabled first candidate `artifacts\otmatch\ds1` built successfully; candidate symbol `?OtHandleDropSuppliesAction_20260603@TrailDialogState_0042b0b0_20260603@@QAEXPAX@Z`, candidate RVA `0x0005a650`, raw residual `659/694`.
- Enabled struct-result candidate `artifacts\otmatch\ds2` built successfully; same candidate symbol and RVA, raw residual `615/694`. This was the best measured candidate.
- Enabled alias-form candidate `artifacts\otmatch\ds3` built successfully; same candidate symbol and RVA, raw residual `656/694`. It regressed, and the WIP source was restored to the measured `ds2` shape after the stop request.

## Mask Assessment

The candidate is not mask-closed. No legal mask ranges are proposed.

The remaining differences include non-maskable code-shape drift: prologue/local initialization scheduling differs, the candidate body is shorter than the original window, downstream branch displacements shift, and the bounded append/truncate path still emits different opcode/register structure from the original inline scan/copy shape. Address-like differences are present, but masking them would not close the function while these hard opcode and scheduling differences remain.
