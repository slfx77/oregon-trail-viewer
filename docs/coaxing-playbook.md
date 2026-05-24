# Source-Level Coaxing Playbook for VC4 Register Allocator

## Context

`Oregon32.exe` semantic-C++ match coverage sits at **39.25%** (336/856 functions
including DLL) and total byte coverage at `856/856` (100% accepted, the rest
held by naked-asm `_emit` scaffolds in `src/otwin/_exact/`). Three converging
research tracks (`docs/research/external-decomp-tools.md`,
`docs/research/vc4-codegen-heuristics.md`,
`docs/research/induced-coaxing-patterns.md`) reframe the project state:

- The original 1995 build was almost certainly compiled with `/Ot`-equivalent
  flags (speed-favoring), not the VC4 stock `/O1` default. Several matched
  semantic functions only close when their TU has `#pragma optimize("s", off)
  #pragma optimize("t", on)` wrapping; this is now a **baseline assumption**,
  not a lever.
- The "VC4 register-allocator wall" framing was correct but pessimistic. We
  have now demonstrated 13 distinct source-shape patterns produce
  byte-identical codegen, and the same-compiler-family LEGO Island decomp
  (MSVC 4.20) has carried byte coverage past 90% over four years without
  using `register`, `__forceinline`, or `#pragma optimize` *at all* — they
  rely on TU-level perturbation ("compiler entropy") instead.
- `__forceinline` does not exist in MSVC 4.0. It was added later. Any
  playbook reference to it is obsolete.
- The honest ceiling is plausibly closer to 100% than to the ~50% the prior
  playbook implied. The remaining residuals are scheduler-or-register-
  pressure walls that may yield to TU-context shifts (a sibling function
  landing in the same file, or an `entropy_otwin.h` perturbation) rather
  than per-function source rework.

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
   Use `tools\otmatch\diff-symbol-disasm.ps1` for the same symbol when the
   residual needs instruction-order or register-allocation context.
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

## Baseline assumption (not a lever)

Every match-candidate TU must wrap its bodies with:
```cpp
#pragma optimize("s", off)   // disable size-favoring
#pragma optimize("t", on)    // enable speed-favoring (matches the original)
// ... matched function bodies ...
#pragma optimize("", on)     // restore defaults
```

This is **not optional and not a lever**. The original 1995 build was
compiled with `/Ot`-equivalent flags; the stock `/O1` default emits
size-favoring encodings (`mov eax, [DAT]` short forms, `imul`-by-reciprocal
for divisions) that diverge from the original at the byte level. Every
lever below assumes this wrapper is already in place.

## Levers (apply in order, cheapest first)

### Lever 1: Verbatim Ghidra translation
Preserve Ghidra's exact short/int/uint promotions, cast patterns, and
expression order **at the expression level**. Do not "clean up" temporaries
that look redundant — they constrain the allocator. BUT: do *not* import
Ghidra's synthetic temporary locals (`puVar3 = &state->fieldA38; *puVar3 = …`).
Those are decompiler artifacts; use direct `*(unsigned int*)(state + 0xa38) = …`
instead. See `docs/research/induced-coaxing-patterns.md` Pattern 6 and
failure pattern F2.

### Lever 2: `register` keyword on the first 2–3 live locals
Biases VC4 toward callee-saved registers (ESI/EDI/EBX). The **order matters**:
the first `register` local lands in ESI, the second in EDI, the third in EBX.

```cpp
register Type* state = this;             // → ESI
register void* window = arg;             // → EDI
register void* dc = PTR_GetDC(window);   // → EBX after the call
```

Skip if the function is a single straight-line stub (the keyword becomes
noise). Confirmed via the Phase A trail-overlay state-machine promotions
(`OtRefreshTrailAnimationFrame`, `OtAdvanceTrailOverlayStartPhase`, etc.).

### Lever 3: Variable declaration order (Pattern 2 / Pattern 9 trade-off)
Two related but distinct rules:

- **Pattern 2** (locals that the original caches across calls): declare
  `register` locals in the order they should occupy ESI/EDI/EBX. The
  ordering anchors role assignment.
- **Pattern 9** (function-pointer-typed locals): the IAT load happens at the
  declaration site, NOT at the call site. Declare the function-pointer
  local *before* the first arg-materializing expression when the original
  loads the IAT entry early (mov first, push later), and *after* it when
  the original loads it late (push first, mov later).

The single most misleading line in the prior playbook was "declare locals
in the order their values become live." That's underspecified. The
function-pointer ordering is independent of the live-value ordering.

### Lever 4: Expression inlining vs. intermediate temporaries
If the original interleaves operations (LEA chains, etc.), inline the C++
expressions. If the original sequences operations cleanly, introduce
intermediates. Worked closures: `OtRecomputeTrailTravelMetrics`,
`OtAdvanceTrailMapProgressLine`.

### Lever 5: `volatile` on function pointers (CSE prevention)
Prevents VC4 from doing common-subexpression elimination on indirect calls
that the original reloads. Use when the original re-loads a function
pointer that VC4 wants to cache.

```cpp
extern "C" int (__stdcall * volatile PTR_GetDlgItem_xxx)(...) = 0;
```

### Lever 6: Branch reordering
Swap if/else arms when the original takes the "false" branch first (look
for `je` vs `jne` differences in the diff hex). May require negating the
condition or restructuring a chain into a single ternary.

### Lever 7: Boolean-idiom flip (Pattern 5)
`(x - K) < 1`, `!(x - K)`, `x == K`, and `(x - K) <= 0` produce **four
byte-distinct** 1-byte boolean encodings of the same logical predicate. The
diff hex tells you which one the original used:

| C++ idiom | ASM | When to use |
|---|---|---|
| `!(x - K)` | `sbb eax, eax; neg eax` | original ends with `1B C0 F7 D8 C3` |
| `x == K` | `setz al; movzx eax, al` | original ends with `0F 94 C0 0F B6 C0` |
| `(x - K) < 1` | `mov eax, 1; adc eax, -1` | original starts result with `B8 01 00 00 00` |
| `(x - K) <= 0` | scheduler-dependent | rare |

Closure example: `OtIsCloseConfirmationState` — `(x - 0xb) < 1` and `!(x - 0xb)`
compile to byte-distinct shapes; only the second matched the original.

### Lever 8: `#pragma intrinsic` for CRT primitives
Original 1995 code consistently emits inline `rep movsd / rep stosb / repne scas`
for `strcpy` / `memcpy` / `memset`. Without `#pragma intrinsic`, VC4 emits
a `call _strcpy` that misses by an entire function-call worth of bytes.

```cpp
extern "C" char* __cdecl strcpy(char* destination, const char* source);
#pragma intrinsic(strcpy)
```

Closure example: `OtCopyTrailDateNameTriple` (three inline strcpy
expansions in 0x77 bytes, only 12 mask-eligible relocation bytes left).

### Lever 9: Comma-idiom for in-call clears (Pattern 7)
Where the original emits `xor reg, reg; mov [DAT], reg; push reg; call …`,
use a comma-expression to keep the zero-source register live across the
assignment and the call:

```cpp
OtFoo((state->field = 0, owner_window), 1);
```

Single store-and-call sequence; no separate intermediate. Closure example:
`OtResetTrailActionState`.

### Lever 10: Cross-TU opaque-struct forward-declarations (Pattern 13)
When a function accesses a global struct defined in another TU, declare
just `struct X;` in the using TU and access via offset arithmetic:

```cpp
struct JourneyState_00416380;
extern "C" JourneyState_00416380* g_journeyState;
if (*(short *)((char*)g_journeyState + 0x92) == 0) { … }
```

VC4 emits identical `mov edx, [g_global]; movsx eax, word ptr [edx+0x92]`
regardless of what neighbouring TUs say the struct's full layout is.
Closure examples: `OtRecomputeTrailTravelMetrics`, `OtShutdownJourneyRuntime`.

### Lever 11: Address-of taken on a struct field (Pattern 12)
Keeps a field's address register-resident across read-modify-write:

```cpp
short* flags = &journey->route_stop_flags;
short cur = *flags;
if (cur & 2) *flags = (short)(cur ^ 2);
```

Closure examples: the three `OtRunBrokenWagon*` event handlers.

### Lever 12: TU-level perturbation via `entropy_otwin.h` (Pattern: LEGO Island)
Add a force-included header `src/otwin/entropy_otwin.h` (the build script
applies `/FI entropy_otwin.h` when the file exists; see
`tools/otmatch/build-match-candidates.ps1`). Content of the header doesn't
matter semantically — adding/removing unused inlines, typedefs, or enums
pseudo-randomly shifts VC4's codegen for unrelated functions in every TU.

**Spike result (2026-05-11/12):** the mechanism is confirmed working
(empty and content variants produced distinct regressions in
previously-matching functions). **Comprehensive sweep against the current
hard residuals — 20 header content variants × 2 isolated TUs — produced
zero residual movement** beyond the baseline diff. Combined with the
isolation experiment (moving `OtDestroyTrailGameDialogOwnedResources` to
its own TU got 43→42, a 1-byte coincidence not a real improvement), this
is strong empirical evidence that the current residuals are NOT
perturbation-sensitive. They are deeper allocator/scheduler walls.

The lever stays in the playbook for **future** residuals that may be
perturbation-sensitive (LEGO Island estimates ~5% of functions respond).
For the current 4 hard residuals, the spike is exhausted. Recreate
`src/otwin/entropy_otwin.h` to re-enable the spike against new targets.

### Lever 13: Per-file `/d2` C2 backend flags
The VC4 C2 backend accepts undocumented flags via `cl.exe /d2<name>`. A
strings sweep of `c2.exe` revealed 27+ flags including scheduler/register
controls (`-nosched`, `-norecy`, `-noimmreg`, `-noforder`, etc.) catalogued
in `docs/research/c2-flag-surface.md`. **Apply per-file, never globally** —
global application breaks too many matched siblings.

The build script (`tools/otmatch/build-match-candidates.ps1`) has a per-file
flag injection block. Add a `like` clause matching your residual's TU:

```powershell
if ($sourceFile.FullName -like "*\src\otwin\<subdir>\<file>.cpp") {
    $compileArgs += "/d2<flag>"
}
```

**Confirmed lever (2026-05-11):** `/d2norecy` (disable register recycling)
shrinks `OtDrawTrailMapProgressSegment` residual from 15/86 to 12/86 when
applied only to `src/otwin/trail/trail_map_rendering.cpp`. Still not
byte-identical (4 register-encoding bytes remain). The lever is the only
per-function knob that has ever moved a stuck residual.

**Comprehensive sweep result (2026-05-11/12):** 21 single flags + 12
multi-flag combinations + 12 numerical-arg variants (e.g. `/d2sched<N>`)
tested across all 5 residual TUs, ≈250 build/diff cycles. Result:
- `OtDrawTrailMapProgressSegment` moves from 15 → 12 with `/d2norecy` or
  `/d2norisc` (both effectively aliases). No combination drops below 12.
- The other 4 residuals (`OtUpdateLabeledBitmapDisplay`,
  `OtDestroyTrailGameDialogOwnedResources`, `OtFinalizeRiverCrossingChoice`,
  `OtLoadTrailEventDescriptor`) **do not move under any /d2 flag tested**.

See `docs/research/c2-flag-surface.md` §6-7 for the full table. Numerical-
arg syntax cracked: `/d2sched<N>`, `/d2cost<N>`, `/d2isize<N>` (no
separator). `/d2sched0` and `/d2sched5` are baseline; `/d2sched1, 2, 10,
100` produce a distinct alt codegen that regresses every residual tested.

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
- Item 2: [src/otwin/_recovery/graphics/graphics_pipeline_recovery.cpp](../src/otwin/_recovery/graphics/graphics_pipeline_recovery.cpp)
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

## Failure patterns — source idioms that demonstrably DON'T work

The following have been tried multiple times and consistently fail. Don't
re-attempt without strong evidence that something has changed.

### F1: Function-pointer local at function scope when original loads inside an if-branch
Hoisting the `register int (__stdcall *…)(…)` declaration above the
conditional makes VC4 emit the IAT load above the branch. If the original
loads it inside the branch, the source must declare the local inside that
branch. `OtInitPaletteBrushes` hit this at 98/121 residual.

### F2: Treating Ghidra synthetic temporaries as source
`puVar3 = &state->fieldA38; *puVar3 = …` is decompiler output, not source.
Translating it literally introduces register-resident locals that VC4
keeps live and that the original never had. Use `*(unsigned int*)(state + 0xa38) = …`
directly. The 2026-05-02 `OtRunWildFruitEvent` regression (128/189 → 180/189)
came from cleaning up these temporaries incorrectly.

### F3: Adding a partial-match function to a TU containing matching functions
WIP partial-match bodies break the codegen of previously-matching siblings
at TU scope. Examples: `OtOxDeathEvent` regressed `OtPauseTrailTravel`;
`OtBlitSpriteBuffer` regressed `OtBlitWrappedPositionedBitmap`. Keep WIPs in
a separate file until they byte-close, then merge.

### F4: Dual-register caching for MCI/audio helpers
The four audio MCI helpers (`OtCloseMidiAudioDevice`, `OtCloseWaveAudioDevice`,
`OtStopWaveAudio`, `OtPlayEmbeddedRaftCrashSound`) need the original's
double-cached pattern: `edi=0` (zero-source + compare register) AND
`esi=PTR_mciSendCommandA` (call register) simultaneously. Under `/O1`,
single-`register` hints partially nudge but never close. **Do not attempt**
without a new dual-cache lever.

### F5: Free-function form for what should be a struct method
`__thiscall` member-function form gets `this` in ECX implicitly, freeing
EAX as accumulator. Free-function `__cdecl` forms regress because the
implicit-`this` capture is part of the matched codegen contract.

### F6: `bool` return type for `int`-returning predicates
Every byte-matched predicate returns `int`, not `bool`. VC4 emits different
return-value encodings (`bool` → byte AL + caller `movzx`; `int` → full EAX).
Match the original's apparent return width.

### F7: Power-of-two padding for stack scratch buffers
Tested (2026-05-12) on `OtUpdateLabeledBitmapDisplay`: changing
`char text[100]` → `char text[0x80]` regressed 28→93 bytes. The original
buffer size is part of the matched contract; non-power-of-two is correct
when the original used it. Don't "round up for alignment" — frame layout
is observable.

### F8: Member-function-pointer template parameters
VC++ 4.0's template machinery does not deduce member-function-pointer
template args (C2660 compile error). The LEGO Island
`template <typename T> SafeDestroyOwned(T*&, void (T::*)())` idiom that
works on modern MSVC does not work on VC4. Use a `#define` macro fallback
if the cleanup-block consolidation is structurally useful — but expect
the macro version to regress codegen substantially because scope changes
cascade through the allocator (tested: regressed 43→135 bytes).

### F9: Volatile-sink "dead use" to coerce IAT caching
Tested (2026-05-12) on `OtLoadTrailEventDescriptor`: assigning
`g_sink = (void*)find_resource;` after caching the function pointer
*regressed* 68→83 bytes (the volatile store adds a `mov [g_sink], reg`
that wasn't in the original). VC4's "should I cache this in EBP"
decision is not triggered by spurious second uses — it appears to be
purely use-count-based, and single-use functions are emitted as `call
dword ptr [IAT]` regardless of source-level hints.

## When a function is genuinely uncoaxable

If you've tried Levers 1–11 plus a 30-minute spike of Lever 12 (entropy-header
content variants) and the function still hasn't closed:

1. Document the specific residual byte count and which bytes fall outside
   any defensible mask.
2. Save the readable form in `<file>_notes.cpp` (excluded from match build).
3. Leave the naked-asm scaffold in place as the manifest-accepted form.
4. Add an entry to `docs/exact-to-semantic-backlog.md` describing the
   precise blocker (with hex offsets and the candidate vs original asm
   shape for at least one site).

This is a valid endpoint. The 4 audio MCI helpers (F4 class) are the
empirical example.

## What this playbook does NOT do

- It does not commit to a coverage target. We've shown 39.25% is reachable
  via per-function source coaxing alone, and the LEGO Island precedent
  (same compiler family, 90%+ over 4 years using TU-perturbation) suggests
  the ceiling is much higher with the entropy-header lever in play.
- It does not attempt to make every function readable. The `_notes.cpp`
  pattern lets us ship semantic understanding without byte-match
  commitment, and that's a valid endpoint for F1–F6 class functions.
- It does not chase `FUN_*` placeholder rows. Those need RE/naming work
  first; promoting unnamed exact scaffolds adds no documentation value.
- It does not use `__forceinline`. The keyword did not exist in MSVC 4.0.
