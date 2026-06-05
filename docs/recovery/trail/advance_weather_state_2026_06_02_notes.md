# OtAdvanceWeatherState 0x004199a0 WIP Notes

Target:

- Original: `Oregon32.exe` VA `0x004199a0`, RVA `0x000199a0`, size
  `0x19c` / 412 bytes.
- Manifest row: `OtAdvanceWeatherState_000199a0`.
- Current manifest symbol: `_OtAdvanceWeatherState_000199a0_Wip`.

This session created an isolated source probe in:

```text
src/otwin/_recovery/trail/advance_weather_state_20260602_wip.cpp
```

The worker thread was shut down after the session target was already reached,
so no byte-closure result was reported and no manifest promotion was made. The
TU is default-disabled in normal candidate builds; enable it only for focused
weather-state comparison work:

```powershell
/DOTWIN_ENABLE_ADVANCE_WEATHER_STATE_20260602_WIP=1
```

## 2026-06-03 Follow-Up

Focused guarded builds added several isolated source-shaping candidates to the
same WIP TU. The best measured candidate is:

- Symbol:
  `?OtAdvanceWeatherState_000199a0_20260603_AddressedRiver@JourneyWeatherState_000199a0@@QAEXXZ`
- Candidate RVA: `0x00053ad0`
- Raw residual: `129/412`
- Raw diff offsets:
  `0x11, 0x12, 0x13, 0x14, 0x1d, 0x1e, 0x43, 0x44, 0x5d, 0x65, 0x66, 0x67, 0x68, 0x6a, 0x6d, 0x71, 0x72, 0x76, 0x80, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9f, 0xa7, 0xa8, 0xae, 0xbe, 0xcc, 0xcd, 0xe9, 0xea, 0x109, 0x10a, 0x10b, 0x10c, 0x13b, 0x13c, 0x13d, 0x13e, 0x13f, 0x140, 0x141, 0x142, 0x157, 0x158, 0x15c, 0x15d, 0x15e, 0x15f, 0x160, 0x161, 0x162, 0x163, 0x164, 0x165, 0x166, 0x167, 0x168, 0x169, 0x16a, 0x16b, 0x16c, 0x16d, 0x16e, 0x16f, 0x170, 0x171, 0x172, 0x173, 0x174, 0x175, 0x176, 0x177, 0x178, 0x179, 0x17a, 0x17b, 0x17c, 0x17d, 0x17e, 0x17f, 0x180, 0x181, 0x182, 0x183, 0x184, 0x185, 0x186, 0x187, 0x188, 0x189, 0x18a, 0x18b, 0x18c, 0x18d, 0x18e, 0x18f, 0x190, 0x191, 0x192, 0x193, 0x194, 0x195, 0x196, 0x197, 0x198, 0x199, 0x19a, 0x19b`

This is not mask-closed. Address and direct-call operands account for only a
small subset of the residual; the remaining hard drift includes the
weather-table register split (`ebx`/`bp` in the original versus the candidate's
remaining offset/severity role swap) and the river-penalty tail schedule from
`0x157` through the epilogue.

## 2026-06-03 Additional Probe

Added guarded source-shaping probes in the same default-disabled TU. The best
new candidate is:

- Symbol:
  `?OtAdvanceWeatherState_000199a0_20260603_RiverSlotAccum@JourneyWeatherState_000199a0@@QAEXXZ`
- Scratch artifact DLL/map: `a/aws8/aws-mini.dll`, `a/aws8/aws-mini.map`
- Candidate RVA: `0x000029b0`
- Raw residual: `83/412`
- Raw diff offsets:
  `0x11, 0x12, 0x13, 0x14, 0x1c, 0x1d, 0x1e, 0x1f, 0x42, 0x43, 0x44, 0x45, 0x5d, 0x65, 0x66, 0x67, 0x68, 0x6a, 0x6d, 0x70, 0x71, 0x72, 0x73, 0x76, 0x80, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9c, 0x9f, 0xa6, 0xa7, 0xa8, 0xa9, 0xae, 0xb4, 0xbe, 0xcb, 0xcc, 0xcd, 0xce, 0xe8, 0xe9, 0xea, 0xeb, 0x109, 0x10a, 0x10b, 0x10c, 0x13b, 0x13c, 0x13d, 0x13e, 0x13f, 0x140, 0x141, 0x142, 0x15f, 0x160, 0x161, 0x162, 0x163, 0x164, 0x165, 0x166`

Legal mask-only ranges in this scratch artifact are limited to relocation or
direct-call operands whose instruction shape already matches:

- `0x11..0x14`: `g_currentTrailStop_004199a0` data pointer operand.
- `0x1c..0x1f`, `0x42..0x45`, `0x70..0x73`, `0xa6..0xa9`,
  `0xcb..0xce`, `0xe8..0xeb`: direct-call rel32 operands to
  `OtRandomBelow_RealCpp`.
- `0x65..0x68`: `g_weatherTable_004199a0` data pointer operand.
- `0x109..0x10c`: switch jump-table absolute address operand.

The candidate is still not mask-closed. Hard non-maskable blockers:

- Weather-table setup still has the original `ebx`/`bp` schedule swapped into
  `ebp`/`bx` from `0x5d`, `0x6a`, `0x6d`, `0x76`, and `0x80`.
- The severity-store/storm-chance region from `0x86..0x9f` is still scheduled
  differently because the candidate stores `weather_severity` before reloading
  the hunt-region index, while the original reloads the index first.
- The storm roll compare at `0xae`/`0xb4` and severity branch at `0xbe` still
  use the candidate's swapped registers.
- The tail now matches the river accumulator register sequence, but two store
  ordering blocks remain non-maskable: `0x13b..0x142` stores
  `storm_distance_penalty` before loading `river_route_state`, and
  `0x15f..0x166` stores `river_route_state` before the first weather-severity
  compare.

Probe results:

- `RiverSlotAccum`: best scratch residual, `83/412`.
- `RiverAccum`: recovered exact function length and most of the tail but kept
  the river accumulator in `bx`; scratch residual `128/412`.
- `PlainRiver`, `RegionFirstPlain`, and `RegisterRiver`: removing the
  stack-backed/aliased river slot broke the early shape (`379/412` to
  `392/412`).
- `RiverSlotReadFirst`: trying to force the original storm-distance store
  order made scheduling worse (`162/412`).
- Per-TU C2 flags on `RiverSlotAccum`: `/d2cost0` and `/d2cost1` tied the
  default `83/412`; `/d2norecy`, `/d2norisc`, `/d2noimmreg`, `/d2sched1`, and
  `/d2nosched` were worse.

The full guarded match-candidate link still fails after compilation with
`LINK : fatal error LNK1141: failure during build of exports file`. The old
linker also ignores `/NOIMPLIB`, so the measured artifact above is a focused
scratch DLL linked from the guarded weather object plus three local stubs.

## 2026-06-04 Focused Probe

Revalidated the current best under the allowed scratch prefix:

- Scratch artifact DLL/map:
  `a/weather_codex_20260604_mini/weather-mini.dll`,
  `a/weather_codex_20260604_mini/weather-mini.map`.
- Final diff dump:
  `a/weather_codex_20260604_mini/river_slot_accum_final_diff.txt`.
- Symbol:
  `?OtAdvanceWeatherState_000199a0_20260603_RiverSlotAccum@JourneyWeatherState_000199a0@@QAEXXZ`
- Candidate RVA: `0x000029b0`
- Raw residual: `83/412`
- Raw diff offsets:
  `0x11, 0x12, 0x13, 0x14, 0x1c, 0x1d, 0x1e, 0x1f, 0x42, 0x43, 0x44, 0x45, 0x5d, 0x65, 0x66, 0x67, 0x68, 0x6a, 0x6d, 0x70, 0x71, 0x72, 0x73, 0x76, 0x80, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9c, 0x9f, 0xa6, 0xa7, 0xa8, 0xa9, 0xae, 0xb4, 0xbe, 0xcb, 0xcc, 0xcd, 0xce, 0xe8, 0xe9, 0xea, 0xeb, 0x109, 0x10a, 0x10b, 0x10c, 0x13b, 0x13c, 0x13d, 0x13e, 0x13f, 0x140, 0x141, 0x142, 0x15f, 0x160, 0x161, 0x162, 0x163, 0x164, 0x165, 0x166`

Legal mask-only ranges remain limited to relocation or direct-call operands
whose surrounding instruction shape already matches:

- `0x11..0x14`: `g_currentTrailStop_004199a0` data pointer operand.
- `0x1c..0x1f`, `0x42..0x45`, `0x70..0x73`, `0xa6..0xa9`,
  `0xcb..0xce`, `0xe8..0xeb`: direct-call rel32 operands to
  `OtRandomBelow_RealCpp`.
- `0x65..0x68`: `g_weatherTable_004199a0` data pointer operand.
- `0x109..0x10c`: switch jump-table absolute address operand.

No closure was found. The remaining non-maskable blockers are unchanged:

- Original uses `ebx` for the season table offset and `bp` for base severity;
  VC4 keeps the best readable river-slot variants on `ebp`/`bx`.
- Original reloads the hunt-region index before the severity store; forcing
  that source order changed the block shape and regressed to `307/412`.
- Original loads `river_route_state` before storing `storm_distance_penalty`,
  then compares `weather_severity` before storing the new river accumulator.
  Source attempts to force those store placements expanded the tail instead of
  improving it.

Added one default-disabled source probe:

- `?OtAdvanceWeatherState_000199a0_20260604_BaseFirstRegs@JourneyWeatherState_000199a0@@QAEXXZ`
  declares `base_severity` before a `register int season_offset`. It ties the
  best candidate at `83/412` with identical raw offsets, confirming declaration
  order alone does not recover the original `ebx`/`bp` allocation.

Discarded worse probes:

- `SeasonIntOffset`: initializing `season_offset` directly from the trail-stop
  season produced `334/412`.
- `RegionFirstSlotAccum`: moving the hunt-region reload before the severity
  store produced `307/412`.
- `TailCompareFirst`: trying to preserve the original tail store/compare order
  produced `161/412`.

## 2026-06-04 Worker Pass

Baseline:

- A full match-candidate build was attempted into
  `a/advance_weather_20260604_worker/baseline_vc40`, but the current dirty
  source set compiled far enough for VC4 `link.exe` to fail with
  `The filename or extension is too long`. No shared `artifacts` output was
  written.
- Focused guarded mini-builds were used instead, with only the weather WIP TU
  and local scratch stubs linked.

Best focused artifact:

- Scratch artifact DLL/map/object:
  `a/advance_weather_20260604_worker/m2/weather-mini.dll`,
  `a/advance_weather_20260604_worker/m2/weather-mini.map`,
  `a/advance_weather_20260604_worker/m2/aws.obj`.
- Final diff/disasm:
  `a/advance_weather_20260604_worker/m2/river_slot_offset_reg_final_diff.txt`,
  `a/advance_weather_20260604_worker/m2/river_slot_offset_reg_final_disasm.txt`.
- Symbol:
  `?OtAdvanceWeatherState_000199a0_20260603_RiverSlotOffsetReg@JourneyWeatherState_000199a0@@QAEXXZ`
- Candidate RVA: `0x00002ec0`
- Raw residual: `82/412`
- Raw diff offsets:
  `0x11, 0x12, 0x13, 0x14, 0x1c, 0x1d, 0x1e, 0x1f, 0x42, 0x43, 0x44, 0x45, 0x5d, 0x65, 0x66, 0x67, 0x68, 0x6a, 0x6d, 0x70, 0x71, 0x72, 0x73, 0x76, 0x80, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9c, 0x9f, 0xa6, 0xa7, 0xa8, 0xa9, 0xae, 0xbe, 0xcb, 0xcc, 0xcd, 0xce, 0xe8, 0xe9, 0xea, 0xeb, 0x109, 0x10a, 0x10b, 0x10c, 0x13b, 0x13c, 0x13d, 0x13e, 0x13f, 0x140, 0x141, 0x142, 0x15f, 0x160, 0x161, 0x162, 0x163, 0x164, 0x165, 0x166`

Legal mask-only ranges in decimal remain limited to relocation or direct-call
operands whose surrounding instruction shape already matches:

- `17..20`: `g_currentTrailStop_004199a0` data pointer operand.
- `28..31`, `66..69`, `112..115`, `166..169`, `203..206`,
  `232..235`: direct-call rel32 operands to `OtRandomBelow_RealCpp`.
- `101..104`: `g_weatherTable_004199a0` data pointer operand.
- `265..268`: switch jump-table absolute address operand.

This is not mask-closed. The `RiverSlotOffsetReg` shape improves the storm-roll
branch orientation compared with `RiverSlotAccum`, but the remaining
non-maskable blockers are still instruction/register shape differences:

- Weather-table setup still uses `ebp` for the season table offset and `bx` for
  base severity, while the original uses `ebx` for the offset and `bp` for base
  severity.
- The severity-store/storm-chance block still stores `weather_severity` and
  pushes `1000` before the original's hunt-region reload/table reload schedule.
- The tail still has the two store-order blocks at `0x13b..0x142` and
  `0x15f..0x166`: the original loads `river_route_state` before storing
  `storm_distance_penalty`, then compares `weather_severity` before storing the
  new river accumulator.

Scratch-only probes were tried and not retained in the WIP TU because they did
not improve the match and can perturb sibling function codegen:

- `StormChanceRegister`: adding `register` to `storm_chance` tied at `83/412`
  and did not recover the original `ebx`/`bp` role split.
- `TailSeverityTemp`: preloading `weather_severity` before storing
  `river_route_state` regressed to `131/412`.
- `StormRegTailSeverity`: combining the storm register hint with the severity
  preload regressed to `130/412`.

No byte-identical or mask-valid semantic candidate was found, and no manifest,
backlog, product-source, generated-exact, or build-script edits were made.
