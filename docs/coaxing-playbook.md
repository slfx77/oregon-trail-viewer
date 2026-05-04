# Source-Level Coaxing Playbook for VC4 Register Allocator

## Context

`Oregon32.exe` byte-match coverage sits at **50.06%** (394/787 functions). Two
prior closures of growth paths have landed:

- The 12-function Ghidra batch + `OtRunWildFruitEvent` canary confirmed the
  remaining unmatched exe functions are **game-side code subject to the VC4
  register-allocator wall**, not Ghidra-misnamed LIBC twins.
- The VC4.1/VC4.2 toolchain swap produced **identical bytes** to VC4.0 (one
  1-byte regression in 4.1/4.2). The wall is structural to the VC4 family,
  not a 4.0-specific patch level. See
  [docs/toolchain-evaluation-vc41-vc42.md](toolchain-evaluation-vc41-vc42.md).

The prior round of per-function source coaxing
([docs/exact-to-semantic-backlog.md](exact-to-semantic-backlog.md) lines
122–204) closed with: *"Skip brute-force per-function source nudging; pursue
the toolchain-investigation path described in the project notes."* That
conclusion was contingent on the toolchain path. Now refuted, **coaxing is
the only remaining lever** for growing exe function coverage.

This playbook scopes coaxing as a **time-boxed feasibility test**, not an
open-ended commitment. The honest possible outcomes are:

- 2–3 functions promoted under the budget → coaxing is viable, continue;
- 1 function promoted → marginal; trim budget for next batch;
- 0 functions promoted → declare exe coverage capped at ~50%, document the
  ceiling, and pivot remaining effort to subsystem-level semantic
  reconstruction in `_notes.cpp` files (already excluded from match build
  per `tools/otmatch/build-match-candidates.ps1` line 219).

## Iteration loop (per function)

1. **Read the prior characterization** in
   [docs/exact-to-semantic-backlog.md](exact-to-semantic-backlog.md)
   "Blocked on VC4 Codegen Choices" section. The residual byte count and
   the specific divergence (register choice, branch shape, instruction
   order) are already documented for the Tier A targets.
2. **Locate the existing trial file** (per the backlog "Current Trial Files"
   list) or pick the subsystem destination
   (e.g., `src/otwin/trail/trail_map_rendering.cpp` for Tier A item #1).
3. **Hand-write a new `_RealCpp` form** alongside the existing `_Exact_RealCpp`
   scaffold. Use the established conventions from
   [src/otwin/app/control_enable_state.cpp](../src/otwin/app/control_enable_state.cpp)
   and [src/otwin/app/dialog_menu_helpers.cpp](../src/otwin/app/dialog_menu_helpers.cpp)
   as templates (`extern "C" __declspec(dllexport)`, `_RealCpp` suffix,
   `PTR_*_<addr>` for indirect calls, `DAT_*` externs).
4. **Build:**
   `tools\otmatch\build-match-candidates.ps1`
5. **Diff:**
   `tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath ... -OriginalRva 0x... -Size ... -CandidatePath ... -CandidateMapPath ... -CandidateSymbol _<symbol>_RealCpp -DumpHex`
6. **Apply the lever sequence below** until match achieved or 2-hour cap.
7. **On match:** add a manifest row to
   `tools/otmatch/functions.vc40-real-cpp.csv` referencing the new
   `_RealCpp` symbol. Re-run
   `tools\otmatch\match-functions.ps1` and confirm accepted-row count
   incremented by 1.
8. **On bail-out:** move the trial source to `<file>_notes.cpp` (excluded
   from match build) so the readable form survives as documentation.
   Update the backlog "Blocked on VC4 Codegen Choices" section with the
   updated residual byte count and characterization.

## Levers (apply in order, cheapest first)

### Lever 1: Verbatim Ghidra translation
Preserve Ghidra's exact short/int/uint promotions, cast patterns, and
expression order. Do not "clean up" temporaries that look redundant — they
constrain the allocator. The successful canary baseline in
[c:\tmp\canary_toolchain_eval.cpp](file:///c:/tmp/canary_toolchain_eval.cpp)
demonstrates this style.

### Lever 2: `register` keyword on locals
Biases VC4 toward preserved registers (ESI/EDI/EBX). Worked partially for
`OtCloseMidiAudioDevice` (it cached the function pointer but not the zero
constant). Useful when the original holds a value across multiple uses.

```cpp
register int (__stdcall *send_cmd)(...) = PTR_mciSendCommandA_xxx;
register int zero_source = 0;
```

### Lever 3: Variable declaration order
Declare locals in the order their values become live. VC4 allocates roughly
in declaration order for `register`-hinted locals; mismatched order is the
single most common cause of register-choice diffs.

### Lever 4: `#pragma optimize` per function
```cpp
#pragma optimize("s", off)   // disable size-favoring
#pragma optimize("t", on)    // enable speed-favoring (changes scheduling)
extern "C" __declspec(dllexport) void __cdecl OtFoo_RealCpp(...) { ... }
#pragma optimize("", on)     // restore defaults
```

### Lever 5: Expression inlining vs. intermediate temporaries
If the original interleaves operations (LEA chains, etc.), inline the C++
expressions. If the original sequences operations cleanly, introduce
intermediates. The
[`semantic_48pct_control_state_batch.cpp` originals](../src/otwin/app/control_enable_state.cpp)
include alts that flip on this single decision.

### Lever 6: `volatile` on function pointers
Prevents VC4 from doing common-subexpression elimination on indirect calls.
Use when the original re-loads a function pointer that VC4 wants to cache.

```cpp
extern "C" int (__stdcall * volatile PTR_GetDlgItem_xxx)(...) = 0;
```

### Lever 7: Branch reordering
Swap if/else arms when the original takes the "false" branch first (look
for `je` vs `jne` differences in the diff hex). May require negating the
condition or restructuring a chain into a single ternary.

## Tier A: Start here (6-hour total budget, 2 hours per function)

Three highest-ROI targets, ranked by **prior residual byte count** (lowest
= closest to a match):

| Rank | Function | RVA | Size | Prior residual | Specific blocker |
|---|---|---|---:|---:|---|
| 1 | `OtUpdateLabeledBitmapDisplay` | `0x5f00` | 99 | **4** + 24 reloc | Register choice for SetWindowTextA args (`{eax,ecx}` vs `{ecx,edx}`) |
| 2 | `OtDrawTrailMapProgressSegment` | `0x5fb0` | 86 | **7** + 8 reloc | After MoveToEx call, VC4 reloads `progress_points` into ECX where original picked EAX |
| 3 | `OtComputePartyHealthScore` | `0x19560` | 93 | 76 | VC4 reorders independent subexpressions in the score computation |

**Why these three:** items 1 and 2 are within 4 and 7 bytes of the original
ignoring relocation noise. A correctly-applied register hint (Lever 2) or
declaration order (Lever 3) might close them. Item 3 is the pure-math leaf
case — the cleanest possible test of expression-order coaxing (Lever 5)
without any IAT noise.

**Existing trial files:**
- Item 1: [src/otwin/_exact/graphics/labeled_bitmap_display.cpp](../src/otwin/_exact/graphics/labeled_bitmap_display.cpp)
- Item 2: [src/otwin/graphics/graphics_pipeline_recovery.cpp](../src/otwin/graphics/graphics_pipeline_recovery.cpp)
- Item 3: [src/otwin/trail/party_health_scoring.cpp](../src/otwin/trail/party_health_scoring.cpp)

## Decision gate after Tier A

| Promotions | Action |
|---|---|
| 2–3 | Tier A confirms coaxing is viable. Proceed to Tier B with same per-function budget. |
| 1 | Marginal. Run a 3-function Tier A.5 (additional small named OT scaffolds from the manifest) at half budget (1 hour each) before committing to Tier B. |
| 0 | Close the coaxing track. Update [docs/decompilation-metrics.md](decompilation-metrics.md) with a "Final ceiling" row and add a note to [docs/exact-to-semantic-backlog.md](exact-to-semantic-backlog.md) closing the section. Pivot to: subsystem-level reconstruction in `_notes.cpp` files (semantic value, no byte-match commitment). |

## Tier B: Conditional — 6 high-yield candidates (only if Tier A ≥ 2 promotions)

Graphics-batch exact scaffolds in the 100–200 byte range, all with
`_Exact_RealCpp` rows in the manifest:

- `OtRenderTrailTravelScene` `0x6510` (182 B)
- `OtRenderTrailTravelOverlay` `0x66c0` (159 B)
- `OtRenderTrailConditionOverlayFrame` `0x68a0` (156 B)
- `OtDestroyTrailTravelViewport` `0x6e70` (142 B)
- `OtUpdateTrailViewportRouteStripState` `0x6f70` (135 B)
- `OtAdvanceTrailViewportStripScroll` `0x7000` (157 B)

Same 2-hour-per-function cap. Same decision gate after the batch.

## Tier C: Explicitly OUT of scope

The audio MCI helpers
(`OtCloseMidiAudioDevice`, `OtCloseWaveAudioDevice`, `OtStopWaveAudio`,
`OtPlayEmbeddedRaftCrashSound`) failed deeply in the prior pass — the
original caches BOTH `edi=0` (zero-source AND compare register) AND
`esi=PTR_xxx` (call register) simultaneously, while VC4 emits immediate
stores + `ff 15` indirect calls. `register` hints partially nudge but not
enough. **Do not attempt** under this playbook unless a Tier A success
demonstrates a new technique that specifically addresses dual-register
caching.

## Files to modify

| Outcome | Modify |
|---|---|
| **Match** | (a) trial `.cpp` (add `_RealCpp` function alongside existing `_Exact_RealCpp`); (b) `tools/otmatch/functions.vc40-real-cpp.csv` (new row referencing the new symbol); (c) `docs/exact-to-semantic-backlog.md` (move the function from "Blocked" to "Completed Micro-Batches"); (d) `docs/decompilation-metrics.md` (refresh coverage table if it crossed a percentage point) |
| **Bail-out** | (a) trial `.cpp` → `<file>_notes.cpp` (preserves readable form, excluded from match build); (b) `docs/exact-to-semantic-backlog.md` (update residual byte count + characterization in the "Blocked" section) |

## Verification

- `tools\otmatch\match-functions.ps1` accepted-row count must increment by
  1 per claimed promotion. Any drop is a regression.
- `tools\otmatch\report-progress-metrics.ps1` shows function% climbing.
- `git log --oneline tools/otmatch/functions.vc40-real-cpp.csv` provides
  a clean per-promotion audit trail.

## What this playbook does NOT do

- It does not commit to a coverage target. The honest answer to "what % can
  we reach?" is "unknown — the Tier A test will reveal it."
- It does not attempt to make every function readable. The `_notes.cpp`
  pattern lets us ship semantic understanding without byte-match
  commitment, and that's a perfectly valid endpoint for functions where
  coaxing fails.
- It does not chase `FUN_*` placeholder rows. Those need RE/naming work
  first; promoting unnamed exact scaffolds adds no documentation value.
