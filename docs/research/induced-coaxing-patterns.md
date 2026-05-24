# Induced Coaxing Patterns — Mining the 336 Matched Semantic Functions

Cutoff: 2026-05-11. Corpus: `tools/otmatch/functions.vc40-real-cpp.csv`
(rows whose `candidate_symbol` does not contain `_Exact_RealCpp`); ~30
representative rows sampled across `src/otwin/{trail,river,graphics,app,audio}/`.

This document is a forensic catalog of the *source idioms* that have produced
byte-identical VC4/O1 codegen in OTWINRe so far, together with a comparative
audit against the 7 residuals blocking the 40% semantic target. The
[`coaxing-playbook.md`](../coaxing-playbook.md) framing (Levers 1–7) was
written before most of these patterns were demonstrated; treating it as
exhaustive understates what we now know.

---

## Section 1: Pattern catalog

### Pattern 1 — Speed-favoring `/Ot` pragma wrapper

**Summary.** Almost every matched semantic function in the corpus sits inside
a `#pragma optimize("s", off) … #pragma optimize("t", on) … #pragma optimize("", on)`
sandwich. The default `/O1` is *size-favoring* and emits `imul reg, reg, imm`
for small constant multiplies and `mov+test` shortened encodings. The
original 1995 build was `/O2`-class (speed-favoring), giving `shl + LEA`
chains and the longer `mov reg, [DAT]; push reg` encodings.

**Template.**
```cpp
#pragma optimize("s", off)
#pragma optimize("t", on)
// matched function bodies here
#pragma optimize("", on)
```

**Result.** Constant multiplies turn into `lea reg, [reg+reg*N]` chains;
register-spill choices switch from `eax`-special short encodings (e.g.
`a1 ?? ?? ?? ??`) to the longer general-encoding variants the original used;
divisions emit IDIV instead of `imul`-by-reciprocal.

**Examples.**
- `OtRecomputeTrailTravelMetrics` at `src/otwin/trail/trail_travel_metrics.cpp:21-22` — closing detail per `trail_travel_metrics.cpp:32-42` is that this single pragma converts `eax*125` into the `shl + LEA` chain the original emits.
- `OtAdvanceTrailMapProgressLine` at `src/otwin/_recovery/graphics/graphics_pipeline_recovery.cpp:670-703` — uses a per-function `#pragma optimize("a", on)` (no-alias) *on top of* the file-level `/Ot` wrapper to anchor the signed-compare orientation.
- `OtFreeSpriteBlitter`, `OtBlitWrappedPositionedBitmap`, `OtResetSpriteBlitterBitmapInfo`, `OtBlitRawIndexedBitmap`, and 20+ small wrappers in `src/otwin/app/utility_stubs.cpp` (lines 230-845) all wrap individually.

**When to reach for it.** First. Always. Treat any candidate compiled without
this wrapper as untested. The `coaxing-playbook.md` Lever 4 mentions this
pragma, but understates: it is not "one of several levers," it is the
*baseline* — the rest of the catalog assumes it is already on.

---

### Pattern 2 — `register` keyword on the function's first 2-3 live locals

**Summary.** VC4/O1 allocates roughly in declaration order for `register`-
hinted locals, biasing toward `esi/edi/ebx`. The *order* of these
declarations within the function body is load-bearing.

**Template.**
```cpp
void Type::Method(void* arg)
{
    register Type* state = this;    // → esi
    register void* window = arg;    // → edi
    register void* dc = PTR_GetDC(window);  // → ebx after the call
    // …
}
```

**Result.** `this` lands in ESI, the first stack arg in EDI, a function-pointer
result in EBX. This matches the original 1995 code's preference for caching
`this` in ESI almost universally.

**Examples.**
- `OtRefreshTrailAnimationFrame` at `semantic_40pct_promotions.cpp:393-395` — the three-line `state/window/dc` declaration produces the exact ESI/EDI/EBX role assignment the original used.
- `OtAdvanceTrailOverlayStartPhase` at `trail_overlay_animation.cpp:163` — single `register TrailOverlayStartState_0042dc20* state = this;` is sufficient for the smaller functions.
- `OtShowRiverCrossingView` at `utility_stubs.cpp:633-637` — three-local pattern (`state`, `render_dc`, `owner`); deliberately leaves `owner` non-register so it gets stack-spilled like the original.
- `OtAdvanceRiverCrossingState` at `trail_overlay_animation.cpp:213-216` — note how `register void* owner_window = owner;` is declared *inside* the `if` block (after `state`) so it only takes ESI when actually needed.

**When to reach for it.** Whenever the original function caches `this` or a
key pointer arg across more than one call. Skip if the function is a single
straight-line stub (the keyword becomes noise).

---

### Pattern 3 — Cache function-pointer-via-IAT into a local

**Summary.** Original 1995 code routinely cached an IAT slot in a callee-
saved register and used `call reg` instead of `call dword ptr [IAT]`. VC4
will reproduce this *only* if the source explicitly assigns the global
function-pointer to a local with the *right scope*.

**Template.**
```cpp
register int (__stdcall *send_message)(void*, unsigned int, unsigned int, long)
    = PTR_SendMessageA_0040feb0;
send_message(edit, 0x00b1, sel_end, len);
send_message(edit, 0x00b7, 0, 0);
```

**Result.** One `mov ebx, [IAT_SendMessageA]` followed by two `call ebx`
sites — replaces two `call dword ptr [IAT]` (6 bytes each) with one mov
plus two `ff d3` (2 bytes each). Saves 8 bytes, but more importantly
matches the original's register-caching shape.

**Examples.**
- `OtMoveEditCaretToEnd` Alt15+ family at `ui_control_helpers.cpp:581-602` — the closing variant uses a `register` local for `send_message`.
- `OtDestroyTrailGameDialogOwnedResources` at `semantic_40pct_promotions.cpp:496` — `register int (__stdcall *is_bad_code)(void*) = PTR_IsBadCodePtr_0042a6f0;` caches the predicate function pointer for two calls. Still hits a scheduling residual (see Section 2), but the function-pointer cache works.
- `OtInitPaletteBrushes` attempt at `graphics_pipeline_recovery.cpp:531` — `void* (__stdcall *create_brush)(unsigned long) = PTR_CreateSolidBrush_00403530_semantic;` *partially* works but reveals the limit: VC4 hoists the load *too early*. See failed pattern F1.

**Variant: `register * volatile` to prevent CSE.** Used at
`control_enable_state.cpp:9` and `ui_control_helpers.cpp:608`. The
`volatile` qualifier prevents VC4 from eliminating the second IAT load when
the original explicitly reloads.

**When to reach for it.** Any function that calls the same Win32 API twice
or more.

---

### Pattern 4 — `#pragma intrinsic` for libc string/memory primitives

**Summary.** When the original emits inline `rep movsd / rep stosb / repne scas`
for `strcpy`, `memset`, `memcpy`, the source must explicitly enable the
intrinsic form. Without it, VC4 emits a `call _strcpy` that misses by an
entire function-call worth of bytes.

**Template.**
```cpp
extern "C" char* __cdecl strcpy(char* destination, const char* source);
#pragma intrinsic(strcpy)
// …
strcpy(dst->day_name, g_currentDayName);   // emits repne scas + rep movsd
```

**Result.** Inline `repne scasb / sub edi, ecx / rep movsd / rep movsb` block
matching the original byte-for-byte (modulo the abs32 relocation slot for
the source pointer).

**Examples.**
- `OtCopyTrailDateNameTriple` at `src/otwin/trail/copy_trail_date_names.cpp:11-12` — three inline strcpy expansions in 0x77 bytes. This was the 40pct-batch-B closure.
- `OtSetPartyRecoveryEventPendingState` / `OtSetPartyDeathEventPendingState` at `utility_stubs.cpp:411-435` — `memset(member_followup_flags, 0, sizeof(member_followup_flags))` via the file-level `#pragma intrinsic(memset)` at line 36.
- `OtRiverEnsureScratchBuffer` at `semantic_40pct_promotions.cpp:383` — memset of the just-locked Global block, also via the file-level intrinsic pragma.

**When to reach for it.** Any time Ghidra shows a `_strcpy` / `_memset` /
`_memcpy` *unresolved* call (i.e., no internal symbol; it's a CRT name).
Those are intrinsics in the original build.

---

### Pattern 5 — Boolean-idiom flip via `!(value - constant)`

**Summary.** `(x - 0xb) < 1` emits the `mov eax, 1; sub eax, …; sbb …`
boolean idiom. `!(x - 0xb)` emits `sbb eax, eax; neg eax`. These are
byte-distinct encodings of "x == 0xb returns 1, else 0".

**Template.**
```cpp
int OtIsCloseConfirmationState_RealCpp() const {
    return !(interaction_state - 0x0b);     // sbb+neg form
}
// Alternative which compiles to a DIFFERENT byte sequence:
// return interaction_state == 0x0b;        // setz al; movzx eax, al
// return (interaction_state - 0x0b) < 1;   // mov eax,1; adc eax,-1
```

**Result.** The `!()` form picks the `sbb eax,eax / neg eax` 4-byte
boolean idiom, matching one specific 1995 callsite pattern.

**Examples.**
- `OtIsCloseConfirmationState` at `utility_stubs.cpp:274-277` — uses `!(interaction_state - 0x0b)`.
- The sibling at `event_handlers.cpp:369-372` uses the equivalent `interaction_state == 0x0b` form, because the original at that RVA picked the setz encoding. Two valid 1995 sites used *different* C idioms; we must match each.

**When to reach for it.** When the diff shows a `sbb/neg` boolean-idiom
mismatch with the candidate's `setz/movzx` (or vice-versa). The fix is
*purely cosmetic at the C level* but byte-affecting at the asm level.

---

### Pattern 6 — Inline struct-member-access expression vs intermediate temporary

**Summary.** Ghidra synthesises temporaries (`puVar3 = &p->fieldA38;
*puVar3 = …`). Treating those literally — as if they were source — produces
wrong codegen because VC4 keeps them live as locals. The original used
direct member accesses; the Ghidra temp is a decompiler artifact.

**Template (BAD — Ghidra-literal):**
```cpp
unsigned int* progress_a3c = (unsigned int*)((char*)state + 0xa3c);
*progress_a3c = 0x19;
unsigned int* progress_a40 = (unsigned int*)((char*)state + 0xa40);
*progress_a40 = 0x6e;
```

**Template (GOOD — direct):**
```cpp
*(unsigned int*)(param_1 + 0xa3c) = 0x19;
*(unsigned int*)(param_1 + 0xa40) = 0x6e;
```

**Result.** Direct-form emits two independent `mov [eax+0xa3c], imm32`
without the intermediate `lea` materializations.

**Examples.**
- `OtRecomputeTrailTravelMetrics` at `trail_travel_metrics.cpp:48-49` — the function that closed the "VC4 wall is real" misdiagnosis used direct member-offset writes throughout.
- `OtCanAdvanceTrailAnimation` at `event_handlers.cpp:400-407` — the chained `&&` reads the globals/fields directly; VC4 emits the short-circuit `je` chain matching the original.

**When to reach for it.** Always, when Ghidra has synthesized aliases.
Hand-checked test: if Ghidra named a local `puVar3 = &p->fieldA38;`, do NOT
include it in your source; use `*(unsigned int*)(p + 0xa38)` instead.

---

### Pattern 7 — Compound assignment-as-argument for in-call clears

**Summary.** Where the original emits `xor reg, reg; mov [DAT], reg; push reg;
call …`, the source idiom is `Foo((state->field = 0, state), arg)`. The
comma-expression keeps the zero-source register live across the assignment
and the call.

**Template.**
```cpp
int OtResetTrailActionState_RealCpp(void* owner_window) {
    OtSyncTrailActionControlsDependency_RealCpp(
        (travel_submode = 0, owner_window), 1);   // <-- comma idiom
    return 0;
}
```

**Result.** Single `xor eax, eax; mov [esi+0xa1c], eax; mov edx, owner;
push 1; push edx; call …` sequence — no separate store.

**Examples.**
- `OtResetTrailActionState` at `utility_stubs.cpp:303-307` — sole comma idiom in the corpus; closed at byte-zero residual.
- The negative-evidence pair `g_paletteBackgroundBrush_403530_semantic = create_brush(...)` at `graphics_pipeline_recovery.cpp:533` does *not* use the comma form; that store is hoisted away from the call site and creates the unclosed 98/121 residual.

**When to reach for it.** When the diff shows a *separate* store-then-call
sequence in the candidate but the original interleaves the store with arg
materialization.

---

### Pattern 8 — `volatile` parameter qualifier to force a register reload

**Summary.** `volatile int param` prevents VC4 from caching the parameter
across calls. When the original consistently re-reads a parameter from the
stack (rather than caching it in a callee-saved register), this is the lever.

**Template.**
```cpp
extern "C" void* __cdecl OtAllocateNewBlock_RealCpp(unsigned int volatile size)
{
    return OtAllocateBlockDependency_RealCpp(size, 1);
}
```

**Result.** The parameter is read from `[esp+04h]` each use rather than
copied once into a register.

**Examples.**
- `OtAllocateNewBlock`, `OtCrtExit`, `OtCrtQuickExit`, `OtCrtIsMbbLead` at `utility_stubs.cpp:714, 726, 738, 750` — all CRT wrappers with `int volatile` parameter.
- `OtSetTrailEventPendingState` at `utility_stubs.cpp:399-403` — `int volatile pending_value` makes VC4 read the parameter into AX (truncating to 16-bit) rather than caching the full int.
- `OtUpdateLabeledBitmapDisplay` at `event_handlers.cpp:1413` — `volatile unsigned int string_id` matches the original's reload behavior.

**When to reach for it.** When the candidate emits `mov reg, [esp+N]` once
followed by `mov reg2, reg`, but the original emits two separate `[esp+N]`
loads.

---

### Pattern 9 — Hoist function-pointer-typed local into structural position

**Summary.** Distinct from Pattern 3 (which uses `register`). Some matched
functions declare a *non-register* function-pointer local *before* the first
arg-materializing expression so that VC4 emits the `mov reg, [IAT]` *first*,
then the args. Move the declaration *after* a parameter capture and VC4
delays the load.

**Template.**
```cpp
void Method(void* arg)
{
    int (__stdcall *get_state)(void*) = PTR_IsWindowEnabled;   // load first
    void* window = arg;                                         // capture next
    if (get_state(window) == 0) { … }
}
```

vs.

```cpp
void Method(void* arg)
{
    void* window = arg;                                         // capture first
    int (__stdcall *get_state)(void*) = PTR_IsWindowEnabled;   // load second
    if (get_state(window) == 0) { … }
}
```

**Result.** First form: `mov ebx, [IAT]; mov edi, [esp+4]; push edi; call ebx`.
Second form: `mov edi, [esp+4]; mov ebx, [IAT]; push edi; call ebx`. Single
instruction reorder, but byte-position-distinct.

**Examples.**
- `OtSetControlEnabledStateAlt1` at `control_enable_state.cpp:31-34` — `is_window_enabled` declared *first* (no initializer), then assigned inside the `if` branch.
- `OtToggleMenuItemCheckStateAlt12` at `dialog_menu_helpers.cpp:380-381` — runtime captured first, then chained GetMenu/GetSubMenu without an explicit pointer local. The choice depends on the original's order.

**When to reach for it.** When the candidate and original differ only in
the relative order of one `mov reg, [IAT]` and one `mov reg, [esp+N]`.
Reorder the source declarations to match.

---

### Pattern 10 — Local predicate function to anchor compare orientation

**Summary.** VC4 picks `cmp X, Y; jg` vs `cmp Y, X; jl` based on the exact
shape of the comparison expression. A tiny `static __inline` predicate locks
the orientation.

**Template.**
```cpp
static __inline int OtProgressSegmentReached(int target, int current) {
    return target <= current;     // anchors  cmp target, current; jle
}
// inside the loop:
while (!OtProgressSegmentReached(target_segment, ++last_segment)) { … }
```

**Result.** The predicate is inlined, but its source-level argument order
controls VC4's compare-operand order in a way that `target <= current` vs
`current >= target` in the inlined site would not.

**Examples.**
- `OtAdvanceTrailMapProgressLine` at `graphics_pipeline_recovery.cpp:653-657` (inline) + lines 689-696 (uses) — the closing detail for that promotion.

**When to reach for it.** When the diff shows a single-byte `jg`↔`jl` /
`jge`↔`jle` flip with otherwise-matching operands.

---

### Pattern 11 — Pre-declare narrow type to match implicit-widening store

**Summary.** A short field assigned from an `int` argument compiles
differently if the intermediate is declared `short` (truncate-store
`66 89 …`) vs unchanged `int` (movzx + 32-bit store).

**Template.**
```cpp
short days_short = static_cast<short>(OtRandomBelow_RealCpp(5) + 1);
event->OtSetTrailDelayDaysDependency_RealCpp(days_short);
```

**Result.** Encodes the truncation at the source level so VC4 emits the
`66 …` prefix at the store site rather than an intermediate widening.

**Examples.**
- `OtRunTrailImpassableEvent`, `OtRunWanderingOxEvent`, `OtRunLostTrailEvent`, `OtRunSnowboundWagonEvent`, `OtRunWrongTrailEvent` — all at `event_handlers.cpp:733-843` — uses `short delay_days = static_cast<short>(OtRandomBelow_RealCpp(N) + 1);` then passes to the dependency.
- `OtAdvanceGameDate` at `event_handlers.cpp:1487-1517` — declaration order between `current_month` and `next_day` (line 1490-1491) was the closing detail per the playbook's reference, keeping month in AX and incremented day in DX.

**When to reach for it.** Any function with `short` struct fields receiving
`int` computation results.

---

### Pattern 12 — Address-of taken on a struct field to coerce a pointer-keeping register role

**Summary.** `short* flags = &journey->route_stop_flags;` keeps the address
of the field live in a register across the read-modify-write, instead of
recomputing it. This matches a common original pattern where one register
holds the field address for both load and store.

**Template.**
```cpp
JourneyState_00424e30* journey = g_journeyState;
short* flags = &journey->route_stop_flags;
short route_stop_flags = *flags;
short spare_flag = static_cast<short>(route_stop_flags & 2);
if (spare_flag != 0 && wheels > 0) {
    if (spare_flag != 0) {
        *flags = static_cast<short>(route_stop_flags ^ 2);
    }
    --wheels;
}
```

**Result.** Pointer register persists, store emits `66 89 03` instead of
recomputing the address.

**Examples.**
- `OtRunBrokenWagonWheelEvent`, `OtRunBrokenWagonAxleEvent`, `OtRunBrokenWagonTongueEvent` at `event_handlers.cpp:849-933` — identical structural shape across 3 byte-matched functions.
- `OtAddTrailDelayDays` at `utility_stubs.cpp:812-826` — uses the same `short* delay_days = &journey->delay_days;` idiom.

**When to reach for it.** Read-modify-write on a short struct field where
the original keeps the address register-resident.

---

### Pattern 13 — Forward struct decl + cast through `(char*)global + offset` for global access

**Summary.** When the function reads a global through several offsets but
the *struct layout* is shared across many TUs, declare just `struct X;` in
the using TU and access via `*(short*)((char*)g_global + 0x88)`. Keeps the
codegen offset-by-offset without forcing the full layout to be
ABI-compatible across files.

**Template.**
```cpp
struct JourneyState_00416380;
extern "C" JourneyState_00416380* g_journeyState;
// …
if (*(short *)((char*)g_journeyState + 0x92) == 0) { … }
```

**Result.** VC4 emits `mov edx, [g_journeyState]; movsx eax, word ptr [edx+0x92]`
identically across all uses, regardless of what struct definition exists in
neighboring TUs.

**Examples.**
- `OtRecomputeTrailTravelMetrics` at `trail_travel_metrics.cpp:13-15, 60-77` — full opaque-pointer form for cross-TU access.
- `OtRunTrailDivideChoiceDialog` at `event_handlers.cpp:1358-1360` — `*reinterpret_cast<short*>(static_cast<char*>(g_activeRouteDescriptor) + 0x16)`.
- `OtShutdownJourneyRuntime` at `event_handlers.cpp:1325-1348` — same pattern for three globals freed in sequence.

**When to reach for it.** Cross-TU struct field access. Also good when the
authoritative struct definition has not yet stabilized.

---

## Section 2: Pattern-to-residual application

The 7 remaining residuals blocking 40% semantic coverage, and the patterns from
Section 1 that have *not yet been combined* on them.

| Residual | Closest patterns to try | Specific approach |
|---|---|---|
| `OtDrawTrailMapProgressSegment` 15/86 | P9 + P10 | The 12 Alts in `trail_map_rendering.cpp` all use P2 (`register` locals) and P1 (`/Ot`). They have *not* tried P9 (relocating the `progress_points` capture relative to the index local) — the original picks EAX for the second reload, which suggests the source must reload via `view->progress_points + index` rather than capturing it into a fresh local at the LineTo site. Try: capture `progress_points` to EAX-preferred ordering via declaring `int idx = current_index; short* pts = view->progress_points;` then `PTR_LineTo(dc, pts[idx*2], pts[idx*2 + 1])` using *raw byte arithmetic* (`pts[index*2]` not `pts[index].x`). Also try P10 — a tiny `__inline OtIsPointDrawable(short x, short y)` predicate may anchor the AND-chain encoding. |
| `OtUpdateLabeledBitmapDisplay` 4/99 | P9 + P11 | 4 residual bytes around SetWindowTextA arg setup (`{eax,ecx}` vs original `{ecx,edx}`). P9 in reverse: try declaring `int (__stdcall *set_text)(void*, const char*) = PTR_SetWindowTextA;` *between* the LoadStringA call and the ShowWindow call. This may push the IAT load late enough that VC4 picks `ecx` instead of `eax` for the label_window arg. Also experiment with using `__fastcall` shaping on the surrounding LabeledBitmapDisplay class to force the `this` capture into ECX, freeing EAX for the call-arg setup. |
| `OtDestroyTrailGameDialogOwnedResources` 43/154 | P3 *order* + P7 | Function pointer is already cached (P3 applied at `semantic_40pct_promotions.cpp:496`). The schedule diff is `mov esi, [PTR_IsBadCodePtr]` emitted *before* `push eax` while original interleaves them. Try: move the `register int (__stdcall *is_bad_code)(...)` declaration *after* the `state` capture but use the comma idiom: `(state = this, is_bad_code = PTR_IsBadCodePtr_0042a6f0)`. Alternatively, take advantage of P9 (forced ordering by inserting an unrelated statement between the pointer load and the first call). |
| `OtRiver_DrawTradeBitmap` (`OtRiver_DrawTradeBitmap_RealCpp`) ESI/EDI swap | P2 *re-ordering* | The current source at `river_trade_bitmap.cpp:43-55` declares `w` (window) before `dc`. Original wants `state` (the trade view) in ESI and `window` in EDI. Try: convert from free function to a member `RiverTradeView_004278f0::Draw(void* window)`, then `register RiverTradeView_004278f0* state = this; register void* w = window;` — the implicit `this` capture sequences before the explicit window capture and locks ESI=state. |
| `OtComputePartyHealthScore` 76/93 | P10 + P11 | Pure leaf-math. The current source at `party_health_scoring.cpp` and `graphics_pipeline_recovery.cpp:641-651` reorders independent reads. Try a single 16-bit `short` accumulator with *explicit declaration order matching the original's apparent computation sequence* (field_9c first, then field_9e, etc.) and `short subtotal = static_cast<short>(field_9c / 20);` form (P11 narrowing). Possibly also wrap the whole multiply chain in a `static __inline short ScoreContribution(short field, short scale)` (P10) to anchor the imul-operand order. |
| `OtFinalizeRiverCrossingChoice` 94/111 | P7 comma idiom | The existing source emits NULL stores instead of `mov [DAT], offset DAT2` immediates. Try: `(g_riverDestination = &g_riverRouteAvailable, 1)` comma form inside the conditional, *avoiding* a separate intermediate temporary. This is the same shape that worked for P7's `OtResetTrailActionState`. |
| `OtLoadTrailEventDescriptor` 68/95 | P3 + P9 | Original caches `PTR_FindResourceA` into EBP and reuses across 4 resource calls. Source uses 4 separate `call dword ptr [IAT]` sites. Apply P3 (one `register void* (__stdcall *find_resource)(...) = PTR_FindResourceA;`) and place the declaration *after* the `instance` capture (P9) so the IAT load lands in EBP rather than EBX. Additionally: since the original chains FindResource/LoadResource/LockResource/FreeResource through one register each, try a *table* of 4 register-typed locals declared in resource-call order, not in IAT-address order. |

---

## Section 3: Failure patterns — source idioms that demonstrably DON'T work

### F1 — Declaring a function-pointer local at function scope when the original loads it inside the if-branch

**Evidence.** `OtInitPaletteBrushes` at `graphics_pipeline_recovery.cpp:531`
hoists `create_brush` to function scope. VC4 *also* hoists the IAT load to
before the branch. The original loads `PTR_CreateSolidBrush` *after* both
arms have pushed their color argument. Result: 98/121 residual.

**Lesson.** P3 (cache the pointer) is not a "more is better" lever. The
*scope* of the local determines when VC4 emits the load. If the original
loads inside a branch, the source must declare the local inside that branch.

### F2 — Treating Ghidra's synthetic temporaries as source

**Evidence.** Original 2026-05-02 attempt on `OtRunWildFruitEvent` produced
128/189 residual; a follow-up that "cleaned up" the temporaries regressed
to 180/189. See `exact-to-semantic-backlog.md:84-91`.

**Lesson.** Ghidra-style `puVar3 = &state->fieldA38; *puVar3 = …` is a
decompiler artifact, not original source. Use Pattern 6 (direct-member
access) instead. Conversely, the Ghidra-literal *expression* form (e.g.
`*(unsigned int*)(param_1 + 0xa3c) = 0x19`) IS correct — it's only the
local temporaries that are artifacts.

### F3 — Adding a partial-match function to a TU containing matching functions

**Evidence.** `OtOxDeathEvent` added to `event_handlers.cpp` regressed the
previously-matching `OtPauseTrailTravel` due to a register-allocation swap.
`OtBlitSpriteBuffer` added to `graphics_pipeline_recovery.cpp` regressed
`OtBlitWrappedPositionedBitmap`. See backlog lines 73-122.

**Lesson.** WIP partial-match functions belong in a separate TU (`*_wip.cpp`
or a fresh subsystem file) until they close. Adding a non-matching body to
a shared TU is a *destructive* operation for the matched siblings.

### F4 — Dual-register caching for MCI/audio helpers

**Evidence.** 4 audio MCI helpers (MIDI/wave close, stop, sndPlaySound)
have hit the same wall over multiple attempts at `audio_device_management.cpp`.
The original caches BOTH `edi=0` (zero-source + compare register) AND
`esi=PTR_mciSendCommandA` (call register) simultaneously, while VC4 emits
immediate stores (`c7 05 …`) and indirect-memory calls (`ff 15`). Single-
`register` hints partially nudge but never close.

**Lesson.** When the original requires two simultaneous register caches
across multiple call sites, no source rewrite under `/O1` produces the
match. These are candidates for the "documented in `_notes.cpp`, scaffold
remains" endpoint, not coaxing targets.

### F5 — Free-function form for what should be a struct method

**Evidence.** `OtComputePartyHealthScore` tried both `__fastcall` free-
function and `__thiscall` method form. The free-function form regressed
some tests because the original's `this` capture is implicit, freeing EAX
for accumulator use.

**Lesson.** Prefer the member-function form for any function that takes a
pointer to a struct and reads multiple fields. The implicit `this` capture
in ECX (under `/MS_THISCALL`) is part of the matched codegen contract.

### F6 — `bool` return type for predicates that return `int`

**Evidence.** Implicit: every byte-matched predicate in the corpus
(`OtIsCloseConfirmationState`, `OtShouldTriggerGraveSiteEvent`,
`OtCanAdvanceTrailAnimation`) returns `int`, not `bool`. VC4 emits
different return-value encodings for `bool` (single-byte AL with `movzx`
caller) vs `int` (full EAX).

**Lesson.** Match the original's apparent return width. `int` not `bool`
for 32-bit predicates; `short` not `int` for the few 16-bit predicates.

---

## Section 4: Concrete additions to coaxing-playbook.md

The current playbook has 7 levers and treats coaxing as "time-boxed
feasibility." The corpus has now demonstrated 13 patterns work and 6
patterns don't. Suggested edits to `docs/coaxing-playbook.md`:

1. **Promote `/Ot` pragma from Lever 4 to "baseline assumption."**
   Replace the current Lever 4 paragraph with: "Every match-candidate TU
   must sandwich its bodies with `#pragma optimize("s", off) /
   #pragma optimize("t", on) / #pragma optimize("", on)`. This is not a
   lever; it is the baseline that the other levers assume."

2. **Add Lever 8: `#pragma intrinsic` for CRT primitives.** With template
   from Pattern 4. Reference the `OtCopyTrailDateNameTriple` closure as
   evidence.

3. **Add Lever 9: Boolean-idiom flip.** Template from Pattern 5. Note
   that `!(x - K)`, `x == K`, `(x - K) < 1`, and `(x - K) <= 0` produce
   four byte-distinct 1-byte boolean idioms and each must be matched
   per-site, not per-function.

4. **Add Lever 10: Comma-idiom for in-call clears.** Template from
   Pattern 7. Used exactly once successfully (`OtResetTrailActionState`)
   but the pattern is reusable on any function that emits separate
   "clear field + call dependency" sequences.

5. **Add Lever 11: Cross-TU opaque-struct forward-declarations.** Template
   from Pattern 13. Critical for any function that reads through a global
   pointer-to-struct that's defined in another TU.

6. **Rewrite the "What this playbook does NOT do" section.** The
   current playbook implies coaxing might cap at ~50%. The corpus now
   shows it gets at least to 39.25%. Replace the pessimistic framing
   with: "Coaxing can plausibly carry semantic coverage to 100% over time;
   the 7 current residuals are scheduler-or-register-pressure wall cases
   that may yield to a TU-context shift (a sibling function landing in
   the same file) rather than per-function source rework."

7. **Add a "Failure patterns" section** mirroring Section 3 of this doc.
   Specifically call out F1 (function-pointer scope) and F3 (TU
   contamination) — these have cost the most time across the project.

8. **Add a "When a function is genuinely uncoaxable" decision flow.**
   The 4 audio MCI helpers (F4) are the empirical example. Endpoint:
   keep the naked-asm scaffold; document the readable form in
   `<file>_notes.cpp`; do not waste hours on Alt variants of these.

9. **Add the Pattern 2 / Pattern 9 trade-off discussion.** The single most
   misleading guideline in the current playbook is "declare locals in the
   order their values become live." That's *under-specified*. The
   stronger rule, from the corpus: "the function-pointer local should
   come AFTER the first arg-materializing statement when the original
   loads the IAT entry late, and BEFORE it when the original loads it
   early." Show the dialog_menu_helpers.cpp Alt2 vs Alt12 split as
   evidence.

10. **Stop the "1995 build was VC4-something" framing.** Several
    matched semantic functions (`OtRecomputeTrailTravelMetrics`,
    `OtCopyTrailDateNameTriple`) demonstrate the original was compiled
    with `/Ot`-equivalent flags, not VC4.0 stock `/O1`. The playbook
    should say: "the original was likely compiled with `/Ot` or `/O2`,
    not the VC4 stock `/O1` default."

Estimated impact of applying these edits: of the 7 remaining residuals,
Section 2 above predicts 3-5 are addressable by combining patterns that
have not yet been tried (`OtRiver_DrawTradeBitmap`, `OtUpdateLabeledBitmapDisplay`,
`OtDestroyTrailGameDialogOwnedResources`, `OtFinalizeRiverCrossingChoice`,
`OtLoadTrailEventDescriptor`). The other 2 (`OtDrawTrailMapProgressSegment`
across 12 prior Alts, `OtComputePartyHealthScore` after multiple rewrites)
are F4-class — they likely need a TU-context shift or remain documented
in `_notes.cpp`.
