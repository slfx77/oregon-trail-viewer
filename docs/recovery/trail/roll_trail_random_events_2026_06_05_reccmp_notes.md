# OtRollTrailRandomEvents 2026-06-05 reccmp WIP

Target row:

- Function: `OtRollTrailRandomEvents_00018d50`
- Binary/RVA: `Oregon32.exe`, RVA `0x00018d50`, VA `0x00418d50`
- Size: `0x4ac` / 1196 bytes
- Current manifest symbol: `_OtRollTrailRandomEvents_00018d50_Wip`
- Current reccmp baseline: 24.56% matching in `artifacts\otmatch\vc40\reccmp-wip-current-20260605-run-theft\otmatch-reccmp-report.json`
- Current residual dashboard row: 1167 / 1196 bytes in `artifacts\otmatch\vc40\wip-residuals-current-20260605-run-theft\wip-residual-dashboard.csv`

## Local dossier

Fresh Ghidra dumps:

- `a\roll_trail_random_events_20260605_reccmp_dossier\decompile_00418d50.c`
- `a\roll_trail_random_events_20260605_reccmp_dossier\neighborhood_00418d50.txt`
- `a\roll_trail_random_events_20260605_reccmp_dossier\instruction_windows_00418d50.txt`

Existing source anchors:

- Exact scaffold: `src\otwin\_exact\generated\coverage_bulk_scaffold.cpp`, `_OtRollTrailRandomEvents_00018d50_Exact_RealCpp`
- Current WIP scaffold: `src\otwin\_recovery\root\scaffold_drain_to_100_wip.cpp`, `_OtRollTrailRandomEvents_00018d50_Wip`
- Direct caller in Ghidra neighborhood: `OtApplyTravelProgressEffects @ 00419f60`, call at `00419ff6`
- Direct callees: `OtRandomBelow`, `OtTriggerTrailEventById`, `OtTriggerRandomBrokenWagonPartEvent`, `OtComputePartyHealthScore`

## Behavior recovered

The function is the daily travel random-event coordinator. It reads `g_journeyState` (`DAT_00439d58`) for weather, route, terrain, party, food, wagon, and hunt-region state, then may queue multiple event ids in one pass.

The recovered flow:

- Queue event `0x1d` when the river-route state at journey offset `0x56` exceeds 3000.
- Under weather severity greater than 2, roll for events `0x1c` and `0x1e`.
- If plant food plus hunting food at offsets `0xa4`/`0xa6` is zero, roll for event `0x16`.
- If still travelling or not at route kind 2, and hunt region `0x13a` is 4..8, roll for event `8`.
- Treat delay days `0x94` or route stop flags `0x5a` as active-stop blockers for weather shelter events.
- Use weather code `0x50`, severity `0x52`, storm penalty `0x54`, river-route state `0x56`, and terrain `0x8e` to choose events `6`, `5`, and `0x0b`.
- Use the external supply counter globals `DAT_0043b5d8`, `DAT_0043b5d4`, and `DAT_0043b5ec`, read at `+8`, as blockers for events `7` and `0x14`.
- Roll rare trail events `0x19`/`0x1f`, desert events `0x1b`/`0x15`, wagon/weather events `0x0f`/`0x10`/`0x0a`/broken wagon part, party-health wagon/food-loss events, events `0x18`/`0x17`/`0x20`, events `0x0d`/`0x21`, and storm-route events `0x1a`/`9`/`0x0e`.
- Final sickness roll uses party condition score at journey offset `0xbe`: `OtRandomBelow(60) < party_condition_score / 15 + 1`, then queues event `0x22`.

## Source checkpoint

Readable source-only WIP:

- `src\otwin\_recovery\trail\roll_trail_random_events_20260605_reccmp_wip.cpp`
- Default gate: `OTWIN_ENABLE_ROLL_TRAIL_RANDOM_EVENTS_20260605_RECCMP_WIP` is `0`
- Candidate symbol when enabled: `_OtRollTrailRandomEvents_00018d50_20260605_ReccmpWip`

This file is intentionally not wired into the manifest or product sources. It defines only a disabled scratch candidate plus local placeholder definitions for unresolved supply counter globals while the gate is enabled.

## Verification

Default-disabled build:

- Output: `a\roll_trail_random_events_20260605_reccmp_disabled_final2`
- Command: `tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\roll_trail_random_events_20260605_reccmp_disabled_final2 -DefaultOptimization /Od -SemanticOptimization /O1`
- Result: build succeeded. The warnings were existing repo warnings in generated scaffold/MFC and unrelated files; no WIP-specific warning surfaced.

Enabled scratch pass:

- Output: `a\roll_trail_random_events_20260605_reccmp_enabled_p3`
- Map symbol: `_OtRollTrailRandomEvents_00018d50_20260605_ReccmpWip` at `0x10068990`
- Raw byte diff: 1128 / 1196 bytes, saved at `a\roll_trail_random_events_20260605_reccmp_enabled_p3\roll_trail_random_events_diff_bytes.txt`
- Disassembly diff: `a\roll_trail_random_events_20260605_reccmp_enabled_p3\roll_trail_random_events_diff_disasm.txt`
- Scratch reccmp selection: `a\roll_trail_random_events_20260605_reccmp_enabled_p3\reccmp\otmatch-reccmp-selection.csv`
- Scratch reccmp annotations: `a\roll_trail_random_events_20260605_reccmp_enabled_p3\reccmp\annotations\otmatch-reccmp-annotations.cpp`
- Scratch reccmp log: `a\roll_trail_random_events_20260605_reccmp_enabled_p3\reccmp_run.log`

The reccmp wrapper generated selection and annotation files, but could not run the final report because `reccmp-reccmp` was not installed or discoverable on `PATH`, `RECCMP_RECCMP`, `python -m pip show reccmp`, or `py -m pip show reccmp`.

## Residuals and blockers

This is not byte-identical and no legal-mask-only result exists. No masks are proposed.

The enabled source checkpoint improves the simple raw byte residual from the current dashboard residual of 1167 / 1196 to 1128 / 1196, but the candidate remains far from a promotable VC4 match. The function is broad and branch-heavy, with many event rolls and repeated global loads.

Primary codegen blocker: the readable source currently caches `g_journeyState` in a source local that VC4 keeps in `ESI` and emits stack locals. The original prologue pushes `ebx`, `esi`, `edi`, and `ebp`, then repeatedly reloads `DAT_00439d58` and uses the nonvolatile registers differently without a comparable source-level stack frame. Closing this row likely needs a shaping pass focused on register pressure, explicit global reloads, and branch ordering rather than more semantic discovery.

Data blocker: the supply counter globals `DAT_0043b5d4`, `DAT_0043b5d8`, `DAT_0043b5e8`, and `DAT_0043b5ec` are read by the original through pointer slots at `+8`, but their real semantic ownership is unresolved. The WIP defines local zero-counter placeholders only to let an enabled scratch build link; those definitions are not promotion-ready.

Recommended next pass:

- Replace the cached journey pointer with expression shapes that encourage repeated `DAT_00439d58` loads.
- Reduce source locals and try preserving the original `EBX`/`ESI`/`EDI`/`EBP` lifetimes.
- Resolve or import the real supply counter symbols before any manifest experiment.
- Re-run a real reccmp report once `reccmp-reccmp` is available locally.
