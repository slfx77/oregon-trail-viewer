# OtHandleRestAction_0002b7e0 WIP Notes

## Target

- Function: `OtHandleRestAction_0002b7e0`
- Original: `Oregon32.exe` VA `0x0042b7e0`, RVA `0x0002b7e0`
- Size: `0x19b` bytes
- Current manifest symbol: `_OtHandleRestAction_0002b7e0_Wip`
- Current manifest note: WIP semantic conversion with measured `403/411` raw residual.
- Generated exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`
- Existing shared WIP source: `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`

## Dossier

- Primary Ghidra decompile: `tools/ghidra/otwin32/output/sixtyninth_graphics_decompile.c`
- Alternate decompile anchor: `tools/ghidra/otwin32/output/fortysecond_graphics_decompile.c`
- Caller context: `docs/recovery/trail/apply_trail_step_progress_2026_06_02_notes.md`

Recovered behavior:

- Show the rest-days modal dialog with template `0xf2`; the dialog writes an `int rest_days` local.
- If `rest_days > 0`, apply trail progress with `(progress_numerator * 100) / progress_denominator`.
- Add `rest_days` to journey delay days, plus one extra day when `progress_numerator > 1`.
- Set journey route-stop flag bit `0x10`, reset `progress_numerator` to `1`, and call the trail-mode updater.
- Build the diary message as `"I decided to rest for "` or `"We decided to rest for "`, then either `"a day."` or `<rest_days> + " days."`.
- Append the diary message through the state pointer at `+0xa0c`.
- After the rest block, if the delayed-UI globals and state pointer gates are set and journey route-stop flags are zero, call the post-rest dependency through the state pointer at `+0x788`.

Important layout notes:

- `TrailDialogState +0x788`: post-rest dependency object.
- `TrailDialogState +0xa0c`: diary/journal object.
- `TrailDialogState +0xa1c`: delayed post-action gate pointer.
- `TrailDialogState +0xa48`: progress numerator.
- `TrailDialogState +0xa4c`: progress denominator.
- `JourneyState +0x5a`: route-stop flags.
- `JourneyState +0x94`: delay/rest days.

## WIP Source

New isolated source:

- `src/otwin/_recovery/trail/handle_rest_action_20260602_wip.cpp`

The TU is default-disabled. Enable only for focused comparison builds with:

```text
/DOTWIN_ENABLE_HANDLE_REST_ACTION_20260602_WIP=1
```

Focused candidate symbol:

```text
?OtHandleRestAction_20260602@TrailDialogState_0042b7e0_20260602@@QAEXPAX@Z
```

## Validation

Baseline dirty-worktree build:

- Output: `artifacts/otmatch/vc40-handle-rest-baseline-20260602`
- Full manifest summary: `176/856` failures in the current shared dirty workspace, so not usable as promotion evidence.
- Focused live-WIP diff: `_OtHandleRestAction_0002b7e0_Wip` remains `403/411`.

Focused semantic probes:

- Probe 1 output: `artifacts/otmatch/vc40-handle-rest-probe1-20260602`
- Probe 1 result: `324/411`, but the trail-dialog layout was four bytes late after `+0x788` and therefore not semantically valid.
- Probe 2 output: `artifacts/otmatch/vc40-handle-rest-probe2-20260602`
- Probe 2 result: `326/411` after correcting `+0xa0c`, `+0xa1c`, `+0xa48`, and `+0xa4c`.
- Probe 3 output: `artifacts/otmatch/vc40-handle-rest-probe3-20260602`
- Probe 3 result: `326/411`, unchanged by restoring `register` on the journey pointer.
- Probe 4 output: `artifacts/otmatch/vc40-handle-rest-probe4-20260602`
- Probe 4 result: `326/411`, unchanged by switching the delay/flag writes to a raw `char*` offset view.
- Probe 5 output: `artifacts/otmatch/vc40-handle-rest-probe5-20260602`
- Probe 5 result: `326/411`, unchanged by removing the delay-count register hint.

Default-disabled build:

- Output: `artifacts/otmatch/vc40-handle-rest-disabled-20260602`
- Result: build succeeds.
- Focused live-WIP diff in disabled build: `_OtHandleRestAction_0002b7e0_Wip` remains `403/411`.

Best valid semantic residual:

```text
326/411 raw bytes
```

Best valid candidate RVA:

```text
0x0005a730
```

## Blocker

The semantic probe matches the original prologue, local stack frame, dialog argument setup, proportional progress calculation, inline `strcpy`/`strcat` string loops, `_itoa` call shape, diary append shape, final delayed-action gate shape, and epilogue.

The remaining hard blocker is the delay-day update immediately after the `OtApplyTrailStepProgress` call:

```text
original:
A1 <g_journeyState>
8B 54 24 10
83 BB 48 0A 00 00 01
76 02
66 42
66 01 90 94 00 00 00
55
80 48 5A 10

candidate:
A1 <g_journeyState>
8B 4C 24 10
83 BB 48 0A 00 00 01
76 01
41
8B 15 <g_journeyState>
55
66 01 8A 94 00 00 00
80 48 5A 10
```

VC4 keeps using `ECX/CX` for the delay count and reloads `g_journeyState` into `EDX` for the delay-field add. The original uses `EDX/DX` for the count and reuses the first `g_journeyState` load in `EAX` for both the delay-field add and route-stop flag update. That extra global reload and register choice add five bytes, shifting the remainder of the function. This is opcode/register/scheduler drift, not a legal mask candidate.

## Mask Assessment

No masks are proposed.

Many current byte differences are legal address operands in principle: global pointer loads, direct-call rel32 operands, and string literal/global address immediates. They cannot be accepted while the five-byte non-address schedule drift remains, because the downstream differences are alignment fallout rather than only relocation/IAT/direct-call/global/member-call address operands.

No promotion was attempted.
