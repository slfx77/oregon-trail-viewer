# OtAdvanceWeatherState 0x004199a0 Reccmp WIP Notes

Target:

- Original: `Oregon32.exe` VA `0x004199a0`, RVA `0x000199a0`,
  size `0x19c` / 412 bytes.
- Manifest row: `OtAdvanceWeatherState_000199a0`.
- Current manifest symbol:
  `_OtAdvanceWeatherState_000199a0_Wip`.
- Current manifest reccmp baseline from
  `artifacts/otmatch/vc40/reccmp-wip-current-20260605-command-latch/otmatch-reccmp-report.json`:
  `51.79%`.
- Current residual dashboard row from
  `artifacts/otmatch/vc40/wip-residuals-current-20260605-command-latch/wip-residual-dashboard.csv`:
  manifest WIP scaffold residual `399/412` at candidate RVA `0x690f0`.

This session created the assigned default-disabled probe TU:

```text
src/otwin/_recovery/trail/advance_weather_state_20260605_reccmp_wip.cpp
```

Enable only for focused weather-state comparison builds:

```powershell
/DOTWIN_ENABLE_ADVANCE_WEATHER_STATE_20260605_RECCMP_WIP=1
```

## 2026-06-05 Probe Results

Standard VC4 probe build:

```text
a/advance_weather_state_20260605_base/
```

Build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\advance_weather_state_20260605_base `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_ADVANCE_WEATHER_STATE_20260605_RECCMP_WIP=1
```

Best candidate:

- Symbol:
  `?OtAdvanceWeatherState_000199a0_20260605_RiverSlotOffsetReg@JourneyWeatherState_000199a0_20260605@@QAEXXZ`
- Candidate RVA: `0x00057100`.
- Raw byte diff:
  `a/advance_weather_state_20260605_base/river_slot_offset_reg_final_diff.txt`.
- Disasm diff:
  `a/advance_weather_state_20260605_base/river_slot_offset_reg_final_disasm.txt`.
- Reccmp report:
  `a/advance_weather_state_20260605_base/reccmp/otmatch-reccmp-report.json`.
- Reccmp similarity: `82.17%`.
- Raw residual: `78/412`.
- Raw diff offsets:
  `0x11, 0x12, 0x13, 0x14, 0x1c, 0x1d, 0x1e, 0x42, 0x43, 0x44, 0x5d, 0x65, 0x66, 0x67, 0x68, 0x6a, 0x6d, 0x70, 0x71, 0x72, 0x76, 0x80, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9f, 0xa6, 0xa7, 0xa8, 0xae, 0xb4, 0xbe, 0xcb, 0xcc, 0xcd, 0xe8, 0xe9, 0xea, 0x109, 0x10a, 0x10b, 0x10c, 0x13b, 0x13c, 0x13d, 0x13e, 0x13f, 0x140, 0x141, 0x142, 0x15f, 0x160, 0x161, 0x162, 0x163, 0x164, 0x165, 0x166`.

Other retained 0605 source probes:

- `StormChanceBeforeStore`: `300/412`; moving the storm-chance table read
  before the severity store badly desynchronized the mid-body schedule.
- `TailLoadBeforeStormStore`: `156/412`; trying to force the original
  river-route load before the storm-distance store regressed the tail.
- `TailSeverityBeforeRiverStore`: `153/412`; trying to force the original
  compare-before-river-store tail shape also regressed.

## 2026-06-05 Continuation

Fresh guarded build of the existing 0605 probes:

```text
a/advance_weather_20260605_current/
```

Build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\advance_weather_20260605_current `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_ADVANCE_WEATHER_STATE_20260605_RECCMP_WIP=1
```

Current-source confirmation:

- `RiverSlotOffsetReg`: `78/412`.
- `StormChanceBeforeStore`: `300/412`.
- `TailLoadBeforeStormStore`: `156/412`.
- `TailSeverityBeforeRiverStore`: `153/412`.

Additional guarded source probes retained in the assigned TU:

- `BaseSeverityRegister`: `78/412`, same raw offsets as `RiverSlotOffsetReg`.
  A register hint on `base_severity` did not recover the original `bp` role.
- `StormChanceRegister`: `78/412`, same raw offsets as `RiverSlotOffsetReg`.
  A register hint on `storm_chance` did not recover the original
  `cmp ebx,eax` / `jg` storm-roll compare.
- `TailLoadCompareBeforeStore`: `157/412`; combining the river-route pre-load
  with compare-before-store tail source order expanded the tail.
- `ReuseWeatherAsSeasonOffset`: `78/412`, same raw offsets as
  `RiverSlotOffsetReg`. Reusing the dead `weather` local as the season-table
  offset still compiled to `ebp` offset / `bx` base severity.

Best self-contained continuation artifact:

```text
a/advance_weather_20260605_probe3/
```

Best candidate remains:

- Symbol:
  `?OtAdvanceWeatherState_000199a0_20260605_RiverSlotOffsetReg@JourneyWeatherState_000199a0_20260605@@QAEXXZ`
- Candidate RVA: `0x00057100`.
- Raw byte diff:
  `a/advance_weather_20260605_probe3/river_slot_offset_reg_diff.txt`.
- Disasm diff:
  `a/advance_weather_20260605_probe3/river_slot_offset_reg_disasm.txt`.
- Reccmp report:
  `a/advance_weather_20260605_probe3/reccmp_best/otmatch-reccmp-report.json`.
- Reccmp similarity: `82.17%`.
- Raw residual: `78/412`.
- Raw diff offsets:
  `0x11, 0x12, 0x13, 0x14, 0x1c, 0x1d, 0x1e, 0x42, 0x43, 0x44, 0x5d, 0x65, 0x66, 0x67, 0x68, 0x6a, 0x6d, 0x70, 0x71, 0x72, 0x76, 0x80, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9f, 0xa6, 0xa7, 0xa8, 0xae, 0xb4, 0xbe, 0xcb, 0xcc, 0xcd, 0xe8, 0xe9, 0xea, 0x109, 0x10a, 0x10b, 0x10c, 0x13b, 0x13c, 0x13d, 0x13e, 0x13f, 0x140, 0x141, 0x142, 0x15f, 0x160, 0x161, 0x162, 0x163, 0x164, 0x165, 0x166`.

Verification commands:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x000199a0 -Size 0x19c `
  -CandidatePath a\advance_weather_20260605_probe3\otwin-match-candidates.dll `
  -CandidateMapPath a\advance_weather_20260605_probe3\otwin-match-candidates.map `
  -CandidateSymbol "?OtAdvanceWeatherState_000199a0_20260605_RiverSlotOffsetReg@JourneyWeatherState_000199a0_20260605@@QAEXXZ" `
  -DumpHex
```

Output:

```text
Original RVA:  0x000199a0
Candidate RVA: 0x00057100
Size:          412 bytes
Differences:   78 / 412
```

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\run-reccmp-report.ps1 `
  -ManifestPath a\advance_weather_20260605_probe3\scratch-manifest-best.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath a\advance_weather_20260605_probe3\otwin-match-candidates.dll `
  -CandidatePdbPath a\advance_weather_20260605_probe3\otwin-match-candidates.pdb `
  -CandidateMapPath a\advance_weather_20260605_probe3\otwin-match-candidates.map `
  -OutputDirectory a\advance_weather_20260605_probe3\reccmp_best `
  -Program Oregon32.exe -FullJson `
  -ReccmpPath .venv-reccmp\Scripts\reccmp-reccmp.exe
```

Output:

```text
?OtAdvanceWeatherState_000199a0_20260605_RiverSlotOffsetReg@JourneyWeatherState_000199a0_20260605@@QAEXXZ (0x4199a0) is 82.17% similar to the original
Total effective accuracy 82.17% across 1 functions (82.17% actual accuracy)
0 functions are aligned (0.00%)
```

## Mask Accounting

The best candidate is not mask-closed.

Legal-maskable diff bytes: `30`.

Legal operand ranges, if the surrounding instruction shape were otherwise
closed:

- `0x11..0x14`: `g_currentTrailStop_004199a0` data pointer operand.
- `0x1c..0x1f`, `0x42..0x45`, `0x70..0x73`, `0xa6..0xa9`,
  `0xcb..0xce`, `0xe8..0xeb`: direct-call rel32 operands to
  `OtRandomBelow_RealCpp`.
- `0x65..0x68`: `g_weatherTable_004199a0` data pointer operand.
- `0x109..0x10c`: switch jump-table absolute address operand.

Non-maskable residual: `48` bytes:

```text
0x5d, 0x6a, 0x6d, 0x76, 0x80, 0x86, 0x87, 0x88,
0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90,
0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98,
0x99, 0x9a, 0x9b, 0x9c, 0x9f, 0xae, 0xb4, 0xbe,
0x13b, 0x13c, 0x13d, 0x13e, 0x13f, 0x140, 0x141,
0x142, 0x15f, 0x160, 0x161, 0x162, 0x163, 0x164,
0x165, 0x166
```

Concrete blockers:

- Weather-table setup still has the original `ebx`/`bp` roles swapped:
  original uses `ebx` for the season table offset and `bp` for base severity,
  while the best 0605 candidate uses `ebp` for the offset and `bx` for base
  severity.
- The severity-store/storm-chance block is still scheduled differently:
  candidate stores `weather_severity` and pushes `1000` before the original's
  hunt-region reload, weather-table reload, and storm-chance load sequence.
- The storm-roll compare uses the inverted register/branch form
  `cmp eax, ebp` / `jl` instead of original `cmp ebx, eax` / `jg`.
- The tail still has two non-maskable store-order clusters. Candidate stores
  `storm_distance_penalty` before loading `river_route_state`, then stores the
  new `river_route_state` before the weather-severity compare. Original loads
  `river_route_state` before the storm-distance store and performs the
  severity/code tests before the first river accumulator store.

No byte-identical or legal-mask-only semantic candidate was found.

## 2026-07-15 Product Closure

The remaining scheduling and register-allocation differences were closed in the
canonical Product translation unit as
`@OtAdvanceWeatherState_004199a0_RealCpp@4`.  The readable source keeps the
storm comparison as one expression, scopes VC4's `w` optimization around this
function, and makes the canonical weather-table pointer itself volatile.  This
reproduces the original register roles and instruction schedule without ASM,
dummy operations, or recovery-only dependencies.

The linked candidate has the original 412-byte body and all 124 instructions in
the same order.  Its raw byte residual is `33/412`; every residual byte belongs
to a load-address relocation or direct-call operand.  The authoritative masked
matcher reports `match/pass` and `1/1` matched functions.

Validated mask ranges (decimal byte offsets):

```text
17-20 28-31 66-69 101-104 112-115
148-151 166-169 203-206 232-235 265-268
```

The mask audit validates all 10 ranges and all 40 covered bytes with zero mask
debt.  The additional range at `148-151` is the second runtime load of the
canonical weather-table pointer; the older WIP did not have the surrounding
instruction schedule aligned and therefore could not account for this operand.

Verification artifacts are under `a/weather_20260715/`:

- `match-results.csv`: focused `match-functions.ps1` result (`1/1`).
- `mask-audit.csv`: 10/10 ranges and 40/40 bytes validated.
- `linked/`: linked VC4 match-candidate PE, PDB, and MAP.
- `strict_product/`: strict no-ASM Product EXE link and closure report.

The strict Product graph links 171 canonical Product objects plus one anchor,
with zero recovery objects and zero ASM-bearing sources.  The Product
source-policy audit also reports zero null anchors, absolute code pointers,
empty/trivial/sink-only dependencies, empty deallocators, or recovery includes.

## 2026-07-16 Policy-clean closure

The July 15 byte shape was recovered again without the rejected `volatile`
pointer, `register` hints, or the synthetic pointer-to-local river slot.  Two
ordinary semantic value types provide the same natural VC4 lifetimes:

- `TrailWeatherTableStorage_004199a0_Product` owns the canonical one-pointer
  weather-table slot and exposes indexed access through an inline
  `operator[]`.  Its storage layout remains one pointer, while VC4 emits the
  original two runtime pointer reloads and the original EBX/BP roles.
- `WeatherEffects_004199a0_Product` holds the storm-distance and river-route
  accumulators.  VC4 scalarizes its two fields into the original DI and stack
  locations, eliminating the earlier pointer-to-local shaping alias.

The Product symbol remains
`@OtAdvanceWeatherState_004199a0_ProductWip@4`.  A fresh full-TU VC4 `/O1`
compile emits the original 412-byte body and all 124 instructions.  Its raw
object body is byte-for-byte identical to the stored July exact object across
all `0x19c` bytes.  The food and party-health sibling sections are also
byte-for-byte unchanged from the pre-edit Product object.

Fresh focused evidence is under `a/weather_clean_lifetime/`:

- `match-results.csv`: authoritative `match/pass`, `1/1`.
- `mask-audit.csv`: 10/10 ranges and 40/40 bytes fully validated, with zero
  partial or unexplained ranges.
- `focused.dll` / `focused.map`: isolated linked candidate used by the
  matcher.
- `product_clean.obj`: full Product translation-unit compile.
- `source-policy.json`: 224 Product roots / 247 quoted-include closure with
  zero findings in every audited category, including volatile tokens and
  compiler-entropy markers.

The honest mask remains:

```text
17-20 28-31 66-69 101-104 112-115
148-151 166-169 203-206 232-235 265-268
```

The isolated linked image differs at exactly these 40 address/call bytes and
nowhere else.  No integrated strict Product link was launched while the other
active promotion lanes were still mutating the shared graph.
