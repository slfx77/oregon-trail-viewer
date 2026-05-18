# VC++ 4.0 Codegen Heuristics — Research Notes

**Status:** First-pass research deliverable. Mixes documented behavior (from
Microsoft, isledecomp, Agner Fog, Geoff Chappell) with inferred and
speculative items based on OTWINRe's own residuals. **Confidence levels are
called out per item.** Treat the speculative entries as hypotheses to test
against our 7 residuals, not as facts.

**Scope:** The 1995 MSVC 4.0 / 4.1 / 4.2 toolchain (`cl.exe` 10.00.5270,
`c1xx.exe`, `c2.exe`). All references to "VC4" mean this family. The C2
backend was the same architecture through MSVC 6.0 (and conceptually through
the modern UTC), so MSVC-6 era documentation is partially applicable.

---

## 1. What we actually know (citable)

### 1.1 Compiler topology

* `c1.exe` / `c1xx.exe` — front end (C / C++). Produces an internal IL.
* `c2.exe` — back-end optimizer + code generator. Reads the IL and emits the
  `.obj`. Geoff Chappell's site catalogs the C2 options surface (most
  reachable only via `/d2` on the CL driver). Many register-related knobs
  live here and are undocumented.
  Source: [Geoff Chappell, "The C/C++ Code Generator (C2)"](https://www.geoffchappell.com/studies/msvc/cl/c2/index.htm)
  and [Geoff Chappell, "CL /d2"](https://www.geoffchappell.com/studies/msvc/cl/cl/options/d2.htm).
* C2 has three phases that matter for us:
  1. **Tuple conversion** — IL → typed tuple stream (a high-level
     pseudo-asm).
  2. **Optimization** — tuple-level transforms (CSE, DCE, hoisting,
     inlining, peephole, scheduling) governed by `/O*` switches.
  3. **Code generation** — runtime stack layout, **register allocation**,
     and final instruction emission.
  Source paraphrase from the MSVC team's overview, which describes the
  same UTC/C2 architecture used since the mid-90s:
  [Optimizing C++ Code : Overview, devblogs.microsoft.com](https://devblogs.microsoft.com/cppblog/optimizing-c-code-overview/).

### 1.2 Calling-convention constraints (hard rules — documented)

On x86 32-bit, all MSVC calling conventions (`__cdecl`, `__stdcall`,
`__fastcall`, `__thiscall`) follow the same register-save discipline:

* **Caller-saved / volatile / scratch:** `EAX`, `ECX`, `EDX`.
* **Callee-saved / non-volatile:** `EBX`, `ESI`, `EDI`, `EBP`.
* **Return value:** `EAX` (32-bit), `EDX:EAX` (64-bit), `ST(0)` (float/double).
* `__thiscall` passes `this` in `ECX`.

Sources: [x86 calling conventions, Wikipedia](https://en.wikipedia.org/wiki/X86_calling_conventions);
[__thiscall, learn.microsoft.com](https://learn.microsoft.com/en-us/cpp/cpp/thiscall);
[Using and Preserving Registers in Inline Assembly, learn.microsoft.com](https://learn.microsoft.com/en-us/cpp/assembler/inline/using-and-preserving-registers-in-inline-assembly).

This is the load-bearing rule that explains the OTWINRe residuals: VC4 will
*prefer* `EAX`/`ECX`/`EDX` for values that don't need to survive a call,
and *prefer* `ESI`/`EDI`/`EBX` for values that *do* need to survive a call
(because then the cost is one prologue push, amortized). The allocator's
inputs include a **liveness graph** showing which values are live across
which call sites; that graph is what the source ultimately controls.

### 1.3 Optimization flags as inputs to the allocator (documented)

From MSVC 4.0's published switches (mirrored on the gunkies.org VC4
inventory and cross-checked against modern docs that still describe the
same letters):

* `/O1` — minimize size. Sets `/Og /Os /Oy /Ob1 /Gs /GF /Gy`.
* `/O2` — maximize speed. Sets `/Og /Oi /Ot /Oy /Ob1 /Gs /GF /Gy`.
* `/Ox` — `/Ogityb1 /Gs`. Strict subset of `/O2`.
* `/Og` — **global optimization**, the master switch for "store frequently
  used variables in registers." This is the flag that turns on the
  graph-coloring-style allocator. With `/Og` off, locals stay in memory.
* `/Oi` — intrinsics. Affects how `memcpy`/`strcpy`/`memset` are lowered,
  which changes register usage at the call site.
* `/Ot` vs `/Os` — favor speed vs space at peephole/scheduling level. Among
  other things this flips between `mov reg, imm` (size: `b8 xx xx xx xx`)
  and `xor reg, reg` (size: `33 c0`) for zero, and between `lea` vs `imul`
  for small constants.
* `/Oy` — frame-pointer omission. Frees `EBP` for general allocation.

Sources: [/O options, learn.microsoft.com](https://learn.microsoft.com/en-us/cpp/build/reference/o-options-optimize-code);
[/Og, learn.microsoft.com](https://learn.microsoft.com/en-us/cpp/build/reference/og-global-optimizations);
[/Ox, learn.microsoft.com](https://learn.microsoft.com/en-us/cpp/build/reference/ox-full-optimization);
[Visual C++ 4.0 — Computer History Wiki](https://gunkies.org/wiki/Visual_C++_4.0).

### 1.4 What modifiers actually do (documented)

* `__declspec(naked)` — disables prologue/epilogue **and the allocator**.
  All register management is the source's responsibility. Useful only for
  the "exact emit" scaffold case, not for real C++ matches.
  [naked (C++), learn.microsoft.com](https://learn.microsoft.com/en-us/cpp/cpp/naked-cpp);
  [Geoff Chappell, "__declspec (naked)"](https://www.geoffchappell.com/studies/msvc/language/keywords/declspec/naked.htm).
* `register` storage class — *hint* only. VC4 honors it weakly; it biases
  the allocator toward keeping a value in a register and toward picking a
  callee-saved register if the value is live across calls. **It does not
  pick a specific register.** (Confirmed by OTWINRe's own observation that
  `register` partially nudged `OtCloseMidiAudioDevice` to cache the
  function pointer but not the zero constant.)
* `volatile` — forces re-load on every access, defeating CSE. Useful when
  the original *re-loads* something VC4 wants to cache.
  ([/volatile, learn.microsoft.com](https://learn.microsoft.com/en-us/cpp/build/reference/volatile-volatile-keyword-interpretation).)
* `__forceinline` — **not available in MSVC 4.0**. It was introduced
  later (the relevant attribute in VC4 is `__inline` / `inline`, with the
  `/Ob` switch and `#pragma inline_depth` controlling depth). Confirmed
  by absence from the VC4 docs and by MSDN history of inlining controls.

### 1.5 The "compiler entropy" phenomenon (documented externally)

The single most important external corroboration of our experience is the
isledecomp project's CONTRIBUTING file:

> "Changes to the code base, for example in a header, can pseudo-randomly
> affect the code generation of functions in compilation units that include
> this header, even if the changes are completely unrelated to those
> functions ... affecting approximately 5% of all decompiled functions."

Source: [isle/CONTRIBUTING.md](https://github.com/isledecomp/isle/blob/master/CONTRIBUTING.md);
[Blaubart — "The decompilation of LEGO Island"](https://blaubart.com/blog/the-decompilation-of-lego-island);
[Hackaday — "Reverse Engineering LEGO Island"](https://hackaday.com/2025/05/24/reverse-engineering-lego-island/).

Our own observation (`OxDeath` in `event_handlers.cpp` perturbed
`OtPauseTrailTravel`; `OtBlitSpriteBuffer` perturbed
`OtBlitWrappedPositionedBitmap`) reproduces this. **The conclusion is the
same as theirs: VC4 makes some allocation decisions at TU granularity, not
just per-function**, and the "function order in TU" / "header expansion
size" act as inputs to the allocator's initial state.

Neither isledecomp nor any other public source documents the exact
mechanism. After working with them at scale, the most plausible explanation
(speculative) is that the function-local liveness graphs share an arena
allocator whose node order depends on tuple emission order; small changes
shift node addresses, which shifts iteration order through the priority
queue inside `c2`'s graph-coloring step. We cannot prove this without
disassembling `c2.exe`.

### 1.6 Pentium-era scheduling (documented)

VC4 ships in late 1995 / early 1996 — its scheduler is tuned for the
**Pentium P5 dual-issue pipeline** (U/V pipe pairing), not for Pentium Pro
out-of-order or anything later. The relevant constraints from the Intel
manual and Agner Fog:

* Two simple ALU ops can issue in one cycle if AGI (address-generation
  interlock) and register-dependency rules are satisfied.
* `push reg` and `mov reg, [mem]` pair only under restricted conditions.
* `call` is a single-cycle-issue instruction with a one-cycle bubble after
  it on P5; the scheduler prefers to schedule independent work into that
  bubble.
* Loads from `[ESP]`-relative addresses suffer AGI penalties if the prior
  instruction modified `ESP` (e.g. another `push`).

Sources: [Intel Architecture Optimization Manual 1997](http://e-maxx.ru/bookz/files/intel_optimization.pdf);
[Agner Fog — How to optimize for the Pentium family](https://cr.yp.to/bib/2004/fog.pdf);
[Agner Fog — The microarchitecture of Intel, AMD, and VIA CPUs](https://www.agner.org/optimize/microarchitecture.pdf).

The OTWINRe `OtDestroyTrailGameDialogOwnedResources` residual — VC4 emits
`mov esi,[PTR_IsBadCodePtr]` *before* `push eax`, while the original
interleaves — is exactly a U/V pairing decision. The scheduler is hoisting
the `mov esi,...` ahead of the `push eax` because:
(a) `mov esi,[mem]` is single-µop and pairable,
(b) it has no dependency on `eax`,
(c) hoisting it minimizes the read-port pressure on `eax` at the `push`
   site, and
(d) it overlaps the IAT load latency with the `push` issue.

Original probably emits the *un-hoisted* form because the source was
written with `mov` after the `push` and the original codebase compiled with
slightly different switches (likely `/O1` "favor size" rather than
`/O2` "favor speed", which biases the scheduler to *not* hoist for
parallelism). This is a **testable hypothesis** — see §4.

---

## 2. Register-allocator model (our best current model)

Confidence: **inferred from OTWINRe residuals + documented calling
convention + general knowledge of graph-coloring allocators of this era.**
This is the model to *test* against the 7 residuals, not a model that's
been mechanically verified against the c2.exe binary.

### 2.1 Preference order, function-local values

For a value with no special properties, VC4's preference order appears to
be (highest first):

1. **`EAX`** — for "first scratch", return-value-bound values, and the
   final left-hand side of an expression chain.
2. **`ECX`** — for `this` (always), for the second scratch slot, and for
   the second load of `this->field` after a call (because `ECX` is
   already going to be clobbered by the next `__thiscall`).
3. **`EDX`** — third scratch. Often picked for the divisor/dividend pair
   with `EAX`, and for the upper half of 64-bit ops.
4. **`ESI`** — first callee-saved. Selected when:
   * the value is live across a call site, **or**
   * the value is hit ≥ 2 times and the cost of one prologue push is
     amortized.
5. **`EDI`** — second callee-saved. Often picked for `rep`-string
   destination, `memcpy` destination, and for the "second" callee-saved
   slot.
6. **`EBX`** — third callee-saved. Used when ESI/EDI are taken or for
   16-bit ops where `BL`/`BH` is convenient.
7. **`EBP`** — only with `/Oy` (frame-pointer omission) on.

### 2.2 Observed deviations

The OTWINRe observation that "VC4 prefers ECX over ESI for the second load
of `this->field` after an inlined call" fits item (2) above: ECX is
*already* about to be clobbered (the next call will overwrite it as the
new `this`), so the allocator is happy to land the second load there
because the live range terminates at the next call anyway. The original
1995 build presumably wrote source where the second load's live range
*extended past* the next call, which would have forced the allocator into
ESI.

The "VC4 picks SI as a 16-bit accumulator when source uses `short`, while
the original uses AX" observation (`OtComputePartyHealthScore`) is the
same heuristic in reverse: VC4 sees the `short` value as live across a
call boundary that's not present in the original. Either the original
source didn't have the call in the same basic block, or the original was
compiled with inlining decisions that eliminated it.

### 2.3 Function-pointer caching

When the original emits `mov esi,[IAT]; call esi`, the allocator believed
ESI's hold time was worth amortizing one push. When VC4 emits
`call dword ptr [IAT]`, it believed the opposite. The threshold appears
to be **two or more uses in the function** — but our `OtLoadTrailEventDescriptor`
case shows the original cached `PTR_FindResourceA` in EBP for a *single*
direct visible use, which means the original source must have either:
* called the function pointer a second time via a path the decomp doesn't
  see (e.g. an inlined helper that's been split out), or
* compiled with a switch that biased the heuristic the other way, or
* placed the pointer in a `register` local whose live range happened to
  extend past where the source-level visible use ends.

Confidence: **inferred.** We have not located documentation of the
specific threshold rule.

---

## 3. Scheduler model (our best current model)

Confidence: **inferred + Pentium-manual-derived.**

### 3.1 Scheduling triggers

VC4's scheduler runs unconditionally under `/O1` and `/O2` (it is part of
`/Og`). It re-orders within basic blocks, subject to:

* Data dependence (RAW/WAW/WAR).
* Memory-aliasing assumptions (writes through non-aliased pointers can be
  reordered relative to each other).
* `volatile` (acts as a barrier).
* Calls (act as barriers, except VC4 will hoist independent loads *across*
  a call if it believes there's no aliasing — this is what produces the
  `mov esi,[IAT]` *before* `push eax` pattern).

### 3.2 What controls `push` vs `mov` ordering

Empirically (from OTWINRe and from isledecomp's reports): when the
scheduler has independent `push arg` and `mov reg, [literal_or_global]`
instructions before a `call`, it prefers to *interleave* them so that the
`mov` is issued in the U pipe and the `push` is issued in the V pipe.
**The interleave depth** is what differs between VC4 builds (and between
the original Oregon32 build and our current builds). The depth appears to
be controlled by:

* **`/Os` vs `/Ot`** — size-favored scheduling is "shorter, less hoisting";
  speed-favored is "more hoisting, more pairing." Strong candidate for
  why our builds and the original differ.
* **The exact tuple emission order** from C1XX, which is in turn affected
  by source layout. (This is the source of "compiler entropy.")

### 3.3 Function-pointer caching as a scheduling decision

The decision to emit `mov esi,[IAT]; call esi` versus `call dword ptr [IAT]`
is partly an allocator decision (do we use up a callee-saved register?)
and partly a scheduler decision (do we hoist the load to overlap latency
with the preceding push block?). VC4 appears to *jointly* make this
decision based on:

* Number of indirect uses in the function (1 → don't cache; 2+ → cache).
* Whether the function already pushes ESI for *another* reason (if yes,
  the marginal cost of caching is zero → tip toward caching even for 1 use).
* Whether there's a scheduling slot available before the `call` site (if
  yes, the load latency can hide → tip toward caching).

This explains why "register" hints partially work: marking a local
`register` adds it to the "needs callee-saved slot" set, which pushes ESI
*already* and so makes pointer-caching free, which flips heuristic (3).

---

## 4. Source-pattern catalog

For each pattern: C++ source shape → assembly outcome → why → example →
confidence.

### 4.1 `register` keyword on a function-pointer local

* **Source:**
  ```cpp
  register int (__stdcall *send_cmd)(...) = PTR_mciSendCommandA_xxx;
  send_cmd(arg1, arg2);
  ```
* **VC4 emits:** `mov esi,[PTR_mciSendCommandA_xxx]; ...; call esi`
* **Why:** The `register` hint plus "live across calls" promotes to ESI.
* **Confidence:** **observed** (worked partially for `OtCloseMidiAudioDevice`).

### 4.2 `volatile` on an IAT entry

* **Source:**
  ```cpp
  extern "C" int (__stdcall * volatile PTR_GetDlgItem)(...) ;
  ```
* **VC4 emits:** every use becomes a fresh `mov reg,[PTR_GetDlgItem]`
  (no caching) → `call reg`.
* **Why:** `volatile` forces re-load on every access.
* **Confidence:** **documented** — `volatile` is in the language; the
  scheduling consequence is a direct consequence.

### 4.3 Inlined `short` arithmetic across a call

* **Source:**
  ```cpp
  short acc = compute(...);   // 16-bit
  do_callback();              // intervening call
  return acc * 2;
  ```
* **VC4 emits:** `mov si, ax; ...; lea ax, [esi+esi]` (uses SI to survive
  call).
* **Original Oregon32 emits:** keeps the value in `AX`/`EAX` without
  surviving the call (suggesting the original source either didn't have
  the intervening call in the same block or had a different return path).
* **Why:** Live-across-call forces a non-volatile register.
* **Confidence:** **inferred** — matches the `OtComputePartyHealthScore`
  residual.

### 4.4 Declaration order matters for which callee-saved goes where

* **Source A:**
  ```cpp
  int total = 0, bonus = 0;     // total first, bonus second
  ```
* **Source B:**
  ```cpp
  int bonus = 0, total = 0;     // bonus first
  ```
* **VC4 emits:** allocator picks ESI/EDI in roughly the order they go live.
  Source A → `total→ESI, bonus→EDI`. Source B → `bonus→ESI, total→EDI`.
* **Why:** First-fit graph-coloring walks the live ranges in liveness
  order; declaration order is the tie-breaker when ranges start in the
  same basic block.
* **Confidence:** **inferred — but consistent with OTWINRe observations**
  (`OtRunWildFruitEvent` BX↔DI register-encoding diffs are exactly this
  shape).

### 4.5 `#pragma optimize("s",off) / ("t",on)` per function

* **Source:**
  ```cpp
  #pragma optimize("s",off)
  #pragma optimize("t",on)
  extern "C" __declspec(dllexport) void __cdecl OtFoo(...) { ... }
  #pragma optimize("",on)
  ```
* **VC4 emits:** scheduler tilts toward speed (more hoisting, more pairing,
  bigger code).
* **Why:** Per-function override of the global `/Os` vs `/Ot` setting.
* **Confidence:** **documented** — `#pragma optimize` is in the MSVC docs;
  the *effect* on the scheduler is consistent with `/Ot` documentation.

### 4.6 Forcing the "indirect call without cache" shape

* **Source:** Use the function pointer exactly once, never assign it to a
  local:
  ```cpp
  ((int (__stdcall *)(...))PTR_mciSendCommandA)(arg1, arg2);
  ```
* **VC4 emits:** `call dword ptr [PTR_mciSendCommandA]` (no caching).
* **Why:** Single use, no `register` hint, no live range → no allocator
  decision to cache.
* **Confidence:** **observed in OTWINRe's own scaffolds.**

### 4.7 Forcing pointer-caching via "phantom" second use

* **Source:**
  ```cpp
  auto cmd = PTR_mciSendCommandA;
  cmd(arg1, arg2);
  if (g_should_drain) cmd(arg3, arg4);   // dead in practice
  ```
* **VC4 emits:** `mov esi,[IAT]; call esi; ...; call esi` (cached).
* **Why:** Two uses crosses the caching threshold.
* **Confidence:** **speculative.** Would need to test, including verifying
  the dead branch survives.

---

## 5. Testable hypotheses for the 7 residuals

For each: the residual, the hypothesis, the experiment, the expected
outcome.

### 5.1 `OtComputePartyHealthScore` — VC4 picks SI, original picks AX

* **Hypothesis:** VC4 sees the `short` value as live across an inlined
  call that the original didn't have. The fix is to *eliminate the
  inlined call from the same basic block as the short* — either by
  introducing a manual `int` temporary that re-narrows to `short` only
  at the return, or by adding `volatile` to the call to break inlining.
* **Experiment 1:** Promote `short acc` to `int acc`; compare bytes. If
  AX appears, we've confirmed the live-across-call theory.
* **Experiment 2:** Add `#pragma optimize("",off)` and inspect — does AX
  appear? If yes, the issue is the optimizer's liveness analysis, not the
  source shape.
* **Expected outcome:** Experiment 1 closes the residual or reveals the
  next layer.

### 5.2 `OtDestroyTrailGameDialogOwnedResources` — scheduler hoists `mov esi,[PTR_IsBadCodePtr]` before `push eax`

* **Hypothesis:** Scheduler is in speed-mode (default `/O2` or `/Ot`); the
  original was compiled with size-mode (`/Os`).
* **Experiment 1:** Wrap the function in `#pragma optimize("t",off)` and
  `#pragma optimize("s",on)`. Compare bytes.
* **Experiment 2:** Add `volatile` to `PTR_IsBadCodePtr` to force a
  re-load at the call site, defeating the hoist.
* **Expected outcome:** Either Experiment 1 closes it (size-mode
  scheduler is less aggressive about hoisting) or Experiment 2 closes it
  (volatile defeats the hoist directly). If neither works, the issue is
  somewhere else in the liveness graph and we need to look at sibling
  TU function order.

### 5.3 `OtLoadTrailEventDescriptor` — original caches `PTR_FindResourceA` in EBP, VC4 emits all `call dword ptr [IAT]`

* **Hypothesis:** Original source had an extra (possibly dead) use of
  `PTR_FindResourceA` that pushed it above the caching threshold; **and**
  the function uses `/Oy` (frame-pointer omission), freeing EBP for
  general allocation.
* **Experiment 1:** Add `auto find_resource = PTR_FindResourceA;` and use
  it 2× (second use guarded by a never-true condition). Verify EBP gets
  picked when /Oy is active.
* **Experiment 2:** Mark the local `register` and add a second use.
* **Expected outcome:** Caching triggers. EBP vs ESI picking depends on
  /Oy and on whether other callee-saveds are already taken.

### 5.4 `OtDrawTrailMapProgressSegment` — VC4 picks ECX as reload base, original picks EAX

* **Hypothesis:** After the `MoveToEx` call, the original source did
  something with the return value (`EAX`) that kept its live range short
  enough that the allocator preferred to reuse `EAX` for the next pointer
  reload. VC4 sees no such use and routes the reload through `ECX`.
* **Experiment 1:** Introduce an explicit use of `MoveToEx`'s return
  value (e.g. `if (!MoveToEx(...)) return;`). See if the reload moves
  to EAX.
* **Experiment 2:** Try `register` on the progress_points local.
* **Expected outcome:** Either closes the residual or reveals the original
  source had a different control-flow shape.

### 5.5 `OtUpdateLabeledBitmapDisplay` — register choice for `SetWindowTextA` args

* **Hypothesis:** Same shape as 5.4 — the original kept a value alive that
  influenced register choice for the argument expressions.
* **Experiment:** Try every permutation of the local declaration order
  (3 locals = 6 permutations) and run the diff. The matching permutation
  reveals the original's likely source order.

### 5.6 `OtRiver_DrawTradeBitmap` — VC4 schedules `mov edi,[stack window]` after push-edi/push-eax, original puts it between push-esi and push-edi

* **Hypothesis:** Scheduler interleaving depth; same family as 5.2.
* **Experiment 1:** `#pragma optimize("s",on)` to force size-mode.
* **Experiment 2:** Re-order the source pushes manually by splitting the
  arg-construction into separate statements with explicit `int t = ...;`
  temporaries. The scheduler runs on tuples emitted from statement order.
* **Expected outcome:** One of these aligns the `mov edi,...` to the
  original's slot.

### 5.7 `OtFinalizeRiverCrossingChoice` — global-to-global copy pattern

* **Hypothesis:** The original used the pattern
  `g_dst = g_src;` (where both are 32-bit globals), which VC4 compiles to
  `mov eax,[g_src]; mov [g_dst],eax`. Our current source compiles to NULL
  stores because there's an intermediate temporary that gets constant-
  propagated to zero.
* **Experiment:** Replace the temporary with a direct global-to-global
  assignment and re-diff.
* **Expected outcome:** The `mov [DAT], offset DAT2` form appears,
  matching the original.

---

## 6. Open questions

These remain genuinely unknown after the research:

1. **Exact threshold for indirect-call caching.** "2+ uses" is our best
   guess. We haven't isolated the exact tuple-count or use-count that
   trips it. Could be a function of estimated execution frequency
   (which `/Og` computes from a simple loop-nest heuristic).

2. **The mechanism behind "compiler entropy."** isledecomp says "we don't
   know"; we don't know either. Plausible explanation is arena-allocator
   pointer addresses feeding back into the allocator's priority queue,
   but un-confirmed. *Practical implication:* keep WIP functions in
   isolated TUs (already in our playbook).

3. **Does `#pragma optimize("t",on) / ("s",on)` per-function actually
   flip the scheduler in VC4?** The pragma is documented for VC4 but the
   exact set of letters it accepts and their interactions are not. Worth
   testing first thing — if it works, it's the single highest-leverage
   coaxing tool we have.

4. **Are the c2.exe `/d2` options the same in VC4 as in later versions?**
   Geoff Chappell's catalog is for `c2.dll` 13.x (VC 2003+). VC4 had
   `c2.exe`, not a DLL, and likely had a smaller `/d2` surface. Worth
   running `c2.exe -help` (some versions print one) or `strings c2.exe |
   grep -i reg` to inventory.

5. **Did the original Oregon32 build use `/O1`, `/O2`, or `/Ox`?** We
   inferred `/O1` from binary characteristics earlier in the project, but
   the *scheduler* differences between `/O1`/`/O2` were never isolated
   from the *allocator* differences. A clean test: compile a known-source
   stub with each switch and compare the residuals to the original.

6. **Whether the leaked NT4 / Win2K source contains MSVC source.** Various
   reports describe `private/sdktools/vctools` directories in those
   leaks, which *could* contain MSVC 4-era code, but we did not locate a
   reliable mirror containing `regalloc.c` / `sched.c` or equivalent.
   The `lianthony/NT4.0` GitHub repo's tree was not navigable via
   WebFetch; a manual clone-and-grep is the unblocking step.

7. **Whether the David Kruglinski "Inside Visual C++" (1996 Microsoft
   Press) chapters on the optimizer document the allocator preference
   order.** The book is on Internet Archive but we did not extract
   chapter content. Worth a direct read.

8. **Whether `__forceinline`-equivalent control exists in VC4.** VC4 has
   `__inline`/`inline` + `/Ob1`/`/Ob2` + `#pragma inline_depth` /
   `#pragma inline_recursion`. None of these *force* inlining; they
   change the heuristic budget. There may not be a "force" mode in VC4.

---

## 7. Practical next steps for OTWINRe

Independent of the deeper research, the following are immediately actionable:

1. **Run experiment 5.7 first** — the `OtFinalizeRiverCrossingChoice`
   fix is the cleanest "shape of source" test and is unblocked.
2. **Run experiment 5.2** — `#pragma optimize` per-function. If it
   works, it unblocks 5.6, 5.4, 5.5 by the same mechanism.
3. **Inventory `c2.exe` `/d2` flags** in the VC4 install by running
   `c2.exe -? 2>&1` and `strings c2.exe` against the toolchain we have on
   disk. Compare to Geoff Chappell's catalog.
4. **Manually clone `lianthony/NT4.0` and grep for `regalloc`, `sched`,
   `colorgraph`, `livegraph`, `prio`, `spill`** in case the leaked source
   contains anything relevant. Even one source comment would be
   load-bearing.
5. **Mirror isledecomp's approach of separating WIP functions into their
   own TU** — already in our playbook, just reinforce it as a research
   finding.

---

## Sources

* Geoff Chappell — [The C/C++ Code Generator (C2)](https://www.geoffchappell.com/studies/msvc/cl/c2/index.htm)
* Geoff Chappell — [C2 Options](https://www.geoffchappell.com/studies/msvc/cl/c2/options/index.htm)
* Geoff Chappell — [CL /d2](https://www.geoffchappell.com/studies/msvc/cl/cl/options/d2.htm)
* Geoff Chappell — [__declspec (naked)](https://www.geoffchappell.com/studies/msvc/language/keywords/declspec/naked.htm)
* Computer History Wiki — [Visual C++ 4.0](https://gunkies.org/wiki/Visual_C++_4.0)
* Microsoft Learn — [/O options (Optimize code)](https://learn.microsoft.com/en-us/cpp/build/reference/o-options-optimize-code)
* Microsoft Learn — [/Og (Global Optimizations)](https://learn.microsoft.com/en-us/cpp/build/reference/og-global-optimizations)
* Microsoft Learn — [/Ox (Enable Most Speed Optimizations)](https://learn.microsoft.com/en-us/cpp/build/reference/ox-full-optimization)
* Microsoft Learn — [__thiscall](https://learn.microsoft.com/en-us/cpp/cpp/thiscall)
* Microsoft Learn — [naked (C++)](https://learn.microsoft.com/en-us/cpp/cpp/naked-cpp)
* Microsoft Learn — [/volatile (volatile Keyword Interpretation)](https://learn.microsoft.com/en-us/cpp/build/reference/volatile-volatile-keyword-interpretation)
* Microsoft Learn — [Using and Preserving Registers in Inline Assembly](https://learn.microsoft.com/en-us/cpp/assembler/inline/using-and-preserving-registers-in-inline-assembly)
* Microsoft Learn — [Rules and Limitations for Naked Functions](https://learn.microsoft.com/en-us/cpp/cpp/rules-and-limitations-for-naked-functions)
* Microsoft devblogs — [Optimizing C++ Code : Overview](https://devblogs.microsoft.com/cppblog/optimizing-c-code-overview/)
* MSDN Magazine (2005, Kang Su Gatlin) — [Using the Visual C++ Programming Model and Compiler Optimizations](https://learn.microsoft.com/en-us/archive/msdn-magazine/2005/january/using-the-visual-c-programming-model-and-compiler-optimizations)
* Wikipedia — [x86 calling conventions](https://en.wikipedia.org/wiki/X86_calling_conventions)
* isledecomp — [isle/CONTRIBUTING.md](https://github.com/isledecomp/isle/blob/master/CONTRIBUTING.md)
* isledecomp — [reccmp repository](https://github.com/isledecomp/reccmp)
* Blaubart blog — [The decompilation of LEGO Island](https://blaubart.com/blog/the-decompilation-of-lego-island)
* Hackaday — [Reverse Engineering LEGO Island](https://hackaday.com/2025/05/24/reverse-engineering-lego-island/)
* Agner Fog — [How to optimize for the Pentium family](https://cr.yp.to/bib/2004/fog.pdf)
* Agner Fog — [The microarchitecture of Intel, AMD, and VIA CPUs](https://www.agner.org/optimize/microarchitecture.pdf)
* Agner Fog — [Calling conventions for different C++ compilers and operating systems](https://www.agner.org/optimize/calling_conventions.pdf)
* Intel — [Architecture Optimization Manual 1997](http://e-maxx.ru/bookz/files/intel_optimization.pdf)
* NT 4.0 source leak — [lianthony/NT4.0 (GitHub mirror)](https://github.com/lianthony/NT4.0)
* Lectem — [MSVC hidden flags](https://lectem.github.io/msvc/reverse-engineering/build/2019/01/21/MSVC-hidden-flags.html)
* Aras Pranckevičius — [Best unknown MSVC flag: d2cgsummary](https://aras-p.info/blog/2017/10/23/Best-unknown-MSVC-flag-d2cgsummary/)
* Internet Archive — [Inside Visual C++ (Version 4) (1996), David J. Kruglinski](https://archive.org/details/InsideVisualCVersion41996)
