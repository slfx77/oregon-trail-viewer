# OtAdvanceTrailAnimationState_0002d490 WIP Notes

Date: 2026-06-02

Target:

- Manifest row: `OtAdvanceTrailAnimationState_0002d490`
- Original: `Oregon32.exe`, VA `0x0042d490`, RVA `0x0002d490`, size `0x140`
- Current manifest symbol: `_OtAdvanceTrailAnimationState_0002d490_Wip`
- Current accepted/WIP location: `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`
- Generated exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`, `OtAdvanceTrailAnimationState_0002d490_Exact_RealCpp`

Dossier sources:

- Manifest row in `tools/otmatch/functions.vc40-real-cpp.csv`
- Existing placeholder in `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`
- Generated exact bytes in `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`
- Ghidra decompile in `tools/ghidra/otwin32/output/thirtyfirst_graphics_decompile.c` and `thirtyfifth_graphics_decompile.c`
- Neighborhood in `tools/ghidra/otwin32/output/function_neighborhood_6.txt`
- Existing nearby semantic code:
  - `src/otwin/trail/event_handlers.cpp`
  - `src/otwin/trail/trail_overlay_animation.cpp`
  - `src/otwin/trail/trail_travel_metrics.cpp`
  - `src/otwin/_recovery/root/semantic_40pct_promotions.cpp`

Semantic summary:

`OtAdvanceTrailAnimationState` is a `__thiscall` trail timer/state method. It
receives the trail state in `ECX` and an owner/window argument on the stack. It:

1. Recomputes trail travel metrics.
2. Computes the current stop/progress range into two stack locals.
3. Checks whether a normal-progress trail stop transition should be triggered.
4. Dispatches river crossing, overlay start/completion, flagged transition, or
   stop-scene handling based on global trail-stop state, journey flags, and
   state fields.
5. Calls `OtCanAdvanceTrailAnimation` twice: once to advance travelled distance
   and refresh the status panel at the end of the segment, then again after
   incrementing elapsed ticks to advance the progress meter.

Key state fields:

- `0x078c`: progress meter object
- `0x0a1c`: travel submode
- `0x0a20`: river crossing mode
- `0x0a30`: elapsed ticks
- `0x0a48`: travelled distance
- `0x0a4c`: total distance
- `0x0a50`: progress-meter step
- `0x0a54`: overlay phase

New isolated WIP:

- `src/otwin/_recovery/trail/advance_trail_animation_state_20260602_wip.cpp`
- Default disabled behind `OTWIN_ENABLE_ADVANCE_TRAIL_ANIMATION_STATE_20260602_WIP`
- Best symbol:
  `?OtAdvanceTrailAnimationStateAlt2_20260602_RealCpp@TrailAnimationState_0002d490@@QAEXPAX@Z`

Validation:

Baseline existing WIP diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002d490 -Size 0x140 `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateSymbol _OtAdvanceTrailAnimationState_0002d490_Wip `
  -ContextBytes 0x0
```

Result: `310 / 320` residual.

Focused WIP build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\advance-trail-animation-state-20260602e `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_ADVANCE_TRAIL_ANIMATION_STATE_20260602_WIP=1
```

Focused WIP diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002d490 -Size 0x140 `
  -CandidatePath artifacts\otmatch\advance-trail-animation-state-20260602e\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\advance-trail-animation-state-20260602e\otwin-match-candidates.map `
  -CandidateSymbol "?OtAdvanceTrailAnimationStateAlt2_20260602_RealCpp@TrailAnimationState_0002d490@@QAEXPAX@Z" `
  -ContextBytes 0x0
```

Result: `168 / 320` residual.

Diff artifact:

- `artifacts/otmatch/advance-trail-animation-state-20260602e-alt2-disasm.txt`

Default-disabled guardrail:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\atadflt `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Result: build passed. Diffing the manifest-selected
`_OtAdvanceTrailAnimationState_0002d490_Wip` in this default build still
measured `310 / 320`, confirming the new WIP TU is inert unless its enable
macro is supplied. A first default-disabled guardrail using the longer output
directory `artifacts\otmatch\advance-trail-animation-state-20260602-default`
hit `LNK1141`; rerunning in the shorter path above passed, so that failure was
treated as path/tooling length sensitivity, not a source issue.

Legal mask candidates before the structural blocker:

- `0x08-0x0b`: direct call displacement to `OtRecomputeTrailTravelMetrics`
- `0x19-0x1c`: direct call displacement to `OtComputeTrailProgressRange`
- `0x1f-0x22`: abs32 global `g_trailProgressStopPending`
- `0x51-0x54`: direct call displacement to `OtCheckForTrailStopTransition`
- `0x5d-0x60`: abs32 global `g_trailProgressStopPending`
- `0x75-0x78`: abs32 global `g_journeyState`
- `0x8f-0x92`: abs32 global `g_activeRouteDescriptor`
- `0x9d-0xa0`: direct call displacement to `OtHandleTrailSceneStop`
- `0xb0-0xb3`: direct call displacement to `OtAdvanceRiverCrossingState`
- `0xb7-0xba`: abs32 global `g_journeyState`

Additional later call displacements should become legal mask candidates after
the blocker is fixed, but the current two-byte instruction-length drift makes
the tail shifted and therefore not maskable as-is.

Hard blocker:

- Original offsets `0xbb-0xc0`: `66 8b 40 5a a8 30`
  (`mov ax, word ptr [eax+5Ah]`; `test al,30h`)
- Candidate offsets `0xbb-0xbe`: `f6 40 5a 30`
  (`test byte ptr [eax+5Ah],30h`)
- The candidate places the following `jne` two bytes early. This also shifts
  target labels and causes non-maskable short-branch displacement drift at
  `0x98`, `0xa2`, and `0xb5`, then broad tail mismatch from `0xbb` onward.

Tried source-shape levers:

- Corrected the trail state field layout after the progress-meter pointer.
- Changed the progress-meter check from `!= 0` to unsigned `> 0`, restoring the
  original `jbe` branch shape.
- Tried register-qualified route flag locals, an unsigned journey flag field,
  and a 16-bit bitfield view. VC4 still folded the route flag check to the
  shorter memory byte-test form.

No promotion was attempted; the manifest and exact scaffold were not edited.
