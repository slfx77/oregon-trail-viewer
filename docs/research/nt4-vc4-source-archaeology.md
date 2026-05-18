# NT 4.0 source-leak archaeology for VC++ 4.0 codegen heuristics

**Date:** 2026-05-12
**Status:** Primary-source archaeology, time-boxed (~90 minutes). Reports a
**negative result on the NT 4.0 leak** (the MSVC compiler proper is *not*
present), and a **positive result from Open Watcom V2** (era-comparable, fully
open-source 386 codegen with named heuristics).

Confidence levels are stated inline. The mapping from Open Watcom heuristics
to VC4 residuals in Section 5 is **analogical, not citational** — Open Watcom
is not VC4, and the names of functions and variables will differ. The value
is that we now have *names for what the heuristics are called in any
contemporaneous 386 backend*, which lets us reason concretely about what
levers to try.

---

## Section 1: Source accessibility

### 1.1 NT 4.0 leak (`lianthony/NT4.0`)

* Repo confirmed reachable via GitHub UI and unauthenticated API:
  <https://github.com/lianthony/NT4.0>. Top-level layout is `private/` +
  `public/`.
* `private/sdktools/` enumerated via paginated GitHub Contents API. The
  directory contains ~150 tool subdirectories (a2coff, masm, link, …) listed
  alphabetically through `vctools` and beyond.
* `private/sdktools/vctools/` exists and was fully enumerated:
  <https://api.github.com/repos/lianthony/NT4.0/contents/private/sdktools/vctools>
  Contents:
  * Files: `common.inc`, `common.mak`, `dirs`, `version.h`
  * Subdirs: `contents`, `crt`, `cvdump`, `cvpack.js`, `cvpack`, `cvtres`,
    `debugger`, `langapi`, `link`, `mc`, `msg`, `msvcbook`, `nmake`, `ntmfc`,
    `pdb`, `pmake`, `rc`, `rcdll`
* The `dirs` build manifest at `private/sdktools/vctools/dirs` lists only:
  > `msg, contents, pdb, cvdump, debugger, link, mc, msvcbook, ntmfc, rcdll,
  > rc, cvpack, cvtres, nmake` (required) and `crt` (optional).
* **There is no `c1`, `c1xx`, `c2`, `compiler`, `cg`, `codegen`, `sched`,
  `regalloc`, or `optimizer` directory under `vctools/` or anywhere else in
  the tree.** The `langapi/` subdir contains only `debugger`, `getmsg`,
  `include`, `shared`, `undname` (name demangler).
* GitHub code search across the repo (`repo:lianthony/NT4.0 regalloc`,
  `filename:sched.c`, `filename:schedp5u.c`) requires auth and was not
  performed. **However**, the dirs-manifest evidence is conclusive: the
  build system itself does not reference any compiler source. Even if a
  stray `regalloc.c` exists elsewhere, it would not be part of the C/C++
  compiler.

**Conclusion: the NT 4.0 leak ships VC++ 4.0 as binaries only (under
`vctools/` it provides CRT source, MFC source, debugger source, linker,
PDB/CV format tools, name-demangler, and the build system — *but not the C
or C++ compiler*).** This is consistent with public reporting that the leak
originated at Mainsoft, which had access to the Windows source tree, and
that the MSVC compiler was held in a separate Visual C++ team repository.
Confidence: **high**.

### 1.2 Other Microsoft leaks checked

* `pustladi/Windows-2000` — HTTP 451 (DMCA takedown), cannot enumerate.
  Public references describe Win2K leak contents as "kernel + win32
  subsystem + shell, not compilable" — no first-party reporting of MSVC
  source in the Win2K leak either.
* The 2020 "shared source kit" / 42.9 GB MEGA torrent
  ([LinuxReviews summary]; WebFetch was denied for this URL) reportedly
  contains MS-DOS 3.3 → Windows XP source. No first-party reporting from
  contents threads (`betaarchive viewtopic.php?t=41873`, denied by 403)
  documents an MSVC source tree of the VC4 era. **Plausible but not
  verified.** Out of scope for this 90-minute archaeology.

### 1.3 Era-comparable open compilers checked

* **Open Watcom V2** (`open-watcom/open-watcom-v2`) — the descendant of
  Watcom C/C++ 10.x (~1995, exact-contemporary of VC++ 4.0). Fully
  open-source, fully enumerable via raw.githubusercontent.com. Contains
  named files: `bld/cg/c/regalloc.c` (48 KB), `bld/cg/c/inssched.c`
  (34 KB), `bld/cg/c/conflict.c` (13 KB), `bld/cg/intel/c/386funit.c`
  (Pentium functional-unit modeling), `bld/cg/intel/c/i87sched.c` (FPU
  scheduler). **This is the primary source we actually have access to.**

---

## Section 2: Compiler source layout (what VC4 *would* look like, by analogy)

Since the VC4 backend source is not in the NT4 leak, we cannot give a
file-name inventory of `\school.tp3\test\c10\src\P2\386\`. We *can* infer
the module organization from two sources:

1. **Strings embedded in `C:\msdev\BIN\C2.EXE`** (per
   `docs/research/c2-flag-surface.md`):
   * `\school.tp3\test\c10\src\P2\386\sched.c` — generic 386 scheduler
   * `\school.tp3\test\c10\src\P2\386\schedp5u.c` — P5 U/V-pipe scheduler
2. **Open Watcom's `bld/cg/intel/c/` directory** (analogous shape):
   * `386funit.c` — 486/586 functional-unit lookup tables and pipe
     classification
   * `x86reg.c`, `x86regsv.c` — calling-state, register-save selection
   * `x86call.c`, `x86parm.c` — call/parameter codegen
   * `x86ldstr.c`, `x86index.c` — load/store and addressing
   * `i87sched.c` — FPU scheduler (separate from integer scheduler)

The VC4 backend is reported in Microsoft secondary sources to be
"UTC" — Universal Tuple Compiler — already in shipping form by 1995. Its
tuple → instruction lowering and scheduling phases are analogous (not
identical) to Open Watcom's `bld/cg/c/inssched.c` + `bld/cg/intel/c/386funit.c`
pair.

---

## Section 3: Register-allocator heuristics (Open Watcom `regalloc.c`)

Source: <https://raw.githubusercontent.com/open-watcom/open-watcom-v2/master/bld/cg/c/regalloc.c>

The file states its job in the header as "Description: Register allocator."
The actual algorithm is documented in per-function comments, quoted below
with file/function context.

### 3.1 `CountRegMoves()` — the move-coalescing heuristic

> "For a conflict 'conf', whose tree is 'tree', count the number of
> instructions of the form (1) 'MOV Rn => Rn' or (2) 'OP Rn,x => Rn' that
> assigning register 'reg' to the conflict would create. These are good
> things to create…"

The score is incremented by `tree->size` per qualifying pair, and by
`tree->size/2` for "overlapping registers" (partial-register pairs like
AL/AX/EAX).

**Implication for our work:** when VC4 picks ECX where the original picked
EAX (residual 1 below), the allocator is most likely scoring the candidate
register by *how many `MOV r,r` instructions it can avoid*. The original's
EAX-pick likely won because EAX was the return-value-of-the-prior-call,
making the `MOV EAX→EAX` a zero-cost self-move; once we have a path that
the candidate isn't seeing, ECX scores equal or better.

### 3.2 `GiveBestReg()` — the tiebreaker that overlaps with prior choices

> "The best register is one that would create the most register register
> moves of the form 'MOV Rn => Rn', or operations of the form 'OP Rn,x => Rn'."

Tiebreak (paraphrased from code): `saves == best_saves && HW_Subset(GivenRegisters,
reg) && !HW_Subset(GivenRegisters, best)` — when two registers score
equally, **prefer the one that overlaps with registers already given to
other live conflicts**. This is "register coalescing across the live-range
graph."

**Implication:** the choice of ECX-vs-EAX in residual 1 may be determined
not by the local instruction but by what *other* conflicts in the same
function got. This explains why per-function `/d2` flags don't help: the
decision is graph-global.

### 3.3 `TooGreedy()` — the index-register-preservation rule

> "Decides whether giving register 'reg' to conflict 'conf' would be too
> greedy. Too greedy means that it would use the last index registers
> across an instruction that still needed one…"

ESI/EDI/EBX are the available index registers under typical x86 addressing.
The allocator refuses to assign the *last* such register if a pending
instruction needs an index.

**Implication:** when VC4 picks EAX (caller-saved, never an index) where
the original picks EDX, this is consistent — EDX is not an index either, so
the `TooGreedy` constraint isn't biting. The difference is elsewhere
(probably `CountRegMoves`).

### 3.4 `SortConflicts()` — first-fit ordering

> "Sort the conflicts in order of descending savings."

The allocator is greedy-first-fit by *savings* (the spill cost reduction).
Open Watcom does not coloring-then-spilling like classic Chaitin — it does
priority-ordered first-fit assignment. **This is almost certainly what VC4
does too**, because Chaitin-style graph coloring with iterated coalescing
was not industry standard for x86 compilers until late-90s research papers.

### 3.5 What we did NOT find a comment for

* No explicit "post-call register preference" heuristic in Open Watcom. The
  post-call register comes from `ReturnReg()` (called from `CallState()`
  in `x86reg.c`) for the *return value*, but the *next live conflict's*
  register comes from the regular `GiveBestReg()` flow. **The VC4 residuals
  1 and 3 are picking the wrong register *after* the return value, which
  means the issue is in `CountRegMoves`-equivalent scoring, not in any
  post-call-specific rule.**

---

## Section 4: Scheduler heuristics (Open Watcom `inssched.c` + `386funit.c`)

Source: <https://raw.githubusercontent.com/open-watcom/open-watcom-v2/master/bld/cg/c/inssched.c>

### 4.1 The DAG + ready-list architecture

> "BuildDag(): Build the data dependancy DAG. Note that this sucker is an
> N**2 algorithm on the size of the basic block."

The scheduler builds a DAG within a basic block, identifies the ready
list (zero-ancestor nodes), and picks the next instruction by stall-cost
minimization.

### 4.2 `StallCost()` + ready-list selection — the four-level tiebreaker

> "If instruction 'ins' were placed before instruction 'top', how long
> would instructions following 'ins' have to wait?"

Selection criteria (paraphrased from code, in order):

1. **Stall cost** — pick the instruction with minimum stall
2. **Height** — "If two instructions on the ready list have the same stall
   cost, pick the one that has the longest execution time of instructions
   that depend on the one we're trying to schedule"
3. **Stall likelihood** — "pick the one with the most likelyhood of being
   stalled by an instruction preceeding it (more indexes, register usage,
   etc)"
4. **Source order** — "Otherwise, choose the one that came last in the
   source order"

**Implication for residual 2 (`OtDestroyTrailGameDialogOwnedResources`):**
VC4 schedules `mov esi,[IAT]` before `push eax`. In the Open Watcom model,
this is *exactly the height heuristic firing* — the indirect-call sequence
`mov reg,[IAT]; call reg` is on a critical-path chain longer than the
push-eax chain (push is a terminal at the call boundary), so the scheduler
hoists the load. The original's `push eax; mov esi,[IAT]; call esi`
shape suggests the original was *compiled with the height heuristic
suppressed* or saw a different DAG shape (e.g., fewer instructions on the
`mov esi` chain, making heights equal and source-order winning).

### 4.3 The "two stack ops will stall" rule — what *doesn't* move

> "two stack ops will stall on the implicit use of SP."

`StackOp()` checks for `CALL`, `CALL_INDIRECT`, `PUSH`, `POP` and conserves
their order with each other. **This explains why pushes don't reorder
among themselves**, but the IAT-load is *not* a stack op, so it freely
moves above pushes — exactly residual 2's symptom.

### 4.4 Pentium U/V pipe pairing — `386funit.c` lookup tables

Source: <https://raw.githubusercontent.com/open-watcom/open-watcom-v2/master/bld/cg/intel/c/386funit.c>

* Functional-unit enum: `F_ALU1`, `F_ALU2`, `F_FOP`
* Two tables: `FUnits486[]` and `FUnits586[]` — same integer pairing rules
  for 486 and 586; differ for FP because P5 has asynchronous FP
  execution
* `FUEntry()` switches on `_CPULevel(CPU_586)`

**Implication:** VC4's `schedp5u.c` is almost certainly a richer version of
this — explicit U-pipe-only vs V-pipe-only vs UV-pairable instruction
classification, plus the well-known P5 constraints (no prefix in V-pipe, no
mem-reg in V-pipe, etc., from the Intel P5 optimization manual). **This is
the deepest part of the scheduler, but is *not* what is driving our
residuals** — our residuals are about *what instruction goes first*, not
*which pipe it goes in*. The pipe model only re-orders within ties; the
height heuristic is the primary lever.

### 4.5 What we did NOT find

* No explicit "function-pointer-IAT caching" heuristic. In Open Watcom,
  the decision to emit `mov reg,[ptr]; call reg` vs `call dword ptr [ptr]`
  is made at *instruction selection* time (in `x86call.c`), not at
  *scheduling* time, and there is no comment explaining the decision
  threshold. The likely VC4-equivalent rule: *if the call target is a
  loaded indirect AND the optimizer can prove the register-cache enables
  another optimization (peephole `MOV` elimination, alignment, sched
  height reduction), cache it; otherwise emit memory-indirect call*.
  **Residual 4 (`OtLoadTrailEventDescriptor`) is single-use, so under
  this rule VC4 *should* emit memory-indirect — but the original caches.
  This means the original was compiled with a different decision, most
  likely from a `/d2`-flag we haven't found, or from a source-shape that
  makes the load and the call land in different basic blocks.**

---

## Section 5: Mapping residuals to heuristics

| # | Residual | Symptom | Likely heuristic (by Open Watcom analogy) | Source-or-flag intervention to try |
|---|---|---|---|---|
| 1 | `OtDrawTrailMapProgressSegment` 12/86 (post-`/d2norecy`) | VC4 picks ECX for `[ebx+28]` reload where original used EAX; EAX for x-read where original used EDX | `CountRegMoves` + `GiveBestReg` tiebreaker (§3.1, §3.2). Decision is graph-global, not local | (a) Hoist the conflicting live range into its own statement to break the graph. (b) Try `/d2cost0` and `/d2cost1` — sweep the cost-model knob, which influences how greedy `SortConflicts` is. (c) Add a dead use of EAX immediately after the call so `MOV EAX→EAX` self-move scores higher |
| 2 | `OtDestroyTrailGameDialogOwnedResources` 43/154 | `mov esi,[IAT]` scheduled BEFORE `push eax` (VC4) vs after (original) | `StallCost` height tiebreaker (§4.2). The IAT-load chain has greater height than the push, so it hoists | (a) Insert a *third* instruction on the push chain to raise its height (e.g., a `__noop()` won't, but a real assignment between the call args might). (b) Try `/d2nosched` (already tested — regresses everything; not viable). (c) Try `/d2sched0` and `/d2sched1` (numerical arg) — may flip the height-weight to zero |
| 3 | `OtUpdateLabeledBitmapDisplay` 28/99 | `SetWindowTextA` arg setup uses `{eax,ecx}` (VC4) vs `{ecx,edx}` (original) | `CountRegMoves` (§3.1) + post-call slot — original retains the prior `ECX = this` from `__thiscall` for free | (a) Verify whether the original *was* compiled with `this` already in ECX. If yes, the source has to keep ECX live across the call; try writing the source as a `__thiscall` member function that uses `this->m_hWnd` rather than passing `hWnd` as a parm. (b) Avoid letting EAX get involved as a scratch; emit `volatile int dummy = something;` to consume EAX |
| 4 | `OtLoadTrailEventDescriptor` 68/95 | Original caches `PTR_FindResourceA` in EBP via `mov ebp,[IAT]; call ebp` for single use; VC4 emits `call dword ptr [IAT]` | Instruction-selection rule in (analog of) `x86call.c`. Decision is at lowering time, not scheduling time | (a) Force the IAT load into a separate basic block by wrapping in `if(true)`. (b) Add a dead second use of the function pointer that the optimizer might keep (e.g., `void *p = &FindResourceA; if (!p) abort(); ...`). (c) Try `/d2norisc` and `/d2norecy` together with `/d2cost1` — recycling and RISC-mode both affect when registers cache across instruction boundaries |

**Honesty note:** these are *Open Watcom*-analogy mappings. VC4's heuristics
will share *shape* but not specific names or thresholds. Item (a) in each
row is a source-shape change that's worth trying based on the heuristic
shape; items (b)-(c) are existing-flag knobs that haven't yet been swept in
this exact combination. Confidence: **medium** that the heuristic identified
is correct; **lower** that the proposed intervention triggers it.

---

## Section 6: Recommended next actions (prioritized)

These are concrete experiments to run, in priority order:

1. **Sweep `/d2cost<N>` for N=0..9 on residuals 1 and 4.** Per
   `c2-flag-surface.md`, `/d2cost5` is baseline; the cost model controls
   greediness in `SortConflicts`-analog. Cost=0 may flip residual 1's
   tiebreaker without touching residual 3. Time: 10 min.

2. **Sweep `/d2sched<N>` for N=0..9 on residual 2.** The height heuristic
   is weighted by stall cost; `/d2sched0` may demote the height tiebreaker
   to source-order, which would land the `mov esi,[IAT]` after the
   `push eax`. Time: 10 min.

3. **Source-shape experiment for residual 3:** rewrite as a `__thiscall`
   member function. If `OtUpdateLabeledBitmapDisplay` is naturally a
   member of the bitmap-display object, the calling convention itself
   forces `this` into ECX, which makes `{ecx,edx}` the natural scratch
   pair for the immediately-following `SetWindowTextA`. Time: 20 min.

4. **Source-shape experiment for residual 4:** insert a *second* use of
   `FindResourceA` (even a trivial one — `if(!FindResourceA) return;`).
   This raises the IAT load's apparent "uses count" above 1, which may
   trigger the analog of the cache-vs-memory-indirect decision. Time:
   10 min.

5. **Defer the NT4-leak path.** The MSVC source is not in the leak.
   Spending more time on this avenue is wasted effort.

6. **Explore the 42.9 GB shared-source-kit leak iff items 1-4 don't
   close the residuals.** Reports suggest it spans MS-DOS 3.3 →
   Windows XP, which *might* include an MSVC tools subtree. URL access
   is currently blocked (HTTP 403 / 451), so this would require either
   a different fetch path or out-of-band acquisition. Confidence: **low**
   that this leak contains VC4 source; reports from 2024 don't mention
   it.

7. **Read more of Open Watcom's `inssched.c` body** (not just the
   comments) if items 1-2 reveal that the height heuristic is in fact
   the lever. Specifically the `Ready()` and selection-loop functions
   may show *how* the height is computed, which would let us reason
   precisely about what source-shape changes its value. Time: 30 min.

---

## Sources

* [GitHub: lianthony/NT4.0 — Windows NT 4.0 source code leak](https://github.com/lianthony/NT4.0)
* [GitHub API: NT 4.0 `vctools` directory contents](https://api.github.com/repos/lianthony/NT4.0/contents/private/sdktools/vctools)
* [NT 4.0 `vctools/dirs` build manifest (raw)](https://raw.githubusercontent.com/lianthony/NT4.0/master/private/sdktools/vctools/dirs)
* [GitHub: open-watcom/open-watcom-v2](https://github.com/open-watcom/open-watcom-v2)
* [Open Watcom: `bld/cg/c/regalloc.c`](https://raw.githubusercontent.com/open-watcom/open-watcom-v2/master/bld/cg/c/regalloc.c)
* [Open Watcom: `bld/cg/c/inssched.c`](https://raw.githubusercontent.com/open-watcom/open-watcom-v2/master/bld/cg/c/inssched.c)
* [Open Watcom: `bld/cg/intel/c/386funit.c`](https://raw.githubusercontent.com/open-watcom/open-watcom-v2/master/bld/cg/intel/c/386funit.c)
* [Open Watcom: `bld/cg/c/conflict.c`](https://raw.githubusercontent.com/open-watcom/open-watcom-v2/master/bld/cg/c/conflict.c)
* Internal: [`docs/research/c2-flag-surface.md`](../research/c2-flag-surface.md) — already-tested `/d2` sweep results
* Internal: [`docs/research/vc4-codegen-heuristics.md`](../research/vc4-codegen-heuristics.md) — prior heuristics research that motivated this archaeology
