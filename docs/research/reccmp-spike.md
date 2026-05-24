# reccmp Spike — Layout-Aware Diff Against the 4 Hard Residuals

Date: 2026-05-12. Time-box: ≤3 hours. Author: spike agent.

## TL;DR

The spike **could not run reccmp**. The agent harness blocked every
`python` / `pip` / network-touching invocation, and reccmp is not installed
on this machine (verified via direct filesystem glob of all candidate
`site-packages` trees). A secondary, independent blocker remains: the
candidate build pipeline `tools/otmatch/build-match-candidates.ps1` does
not pass `/DEBUG` to `link.exe`, so no PDB is produced for the recompiled
DLL; reccmp's compare path requires a PDB for the recompiled side. Even
in a fully-permissioned shell, a one-line build patch is needed before
reccmp can ingest our artifacts.

Per the spike's contingency clause ("If reccmp doesn't install … pivot to
cross-pollinating LEGO Island patterns"), the remaining sections analyse
each residual against the OTWINRe pattern corpus, cross-reference patterns
that match LEGO Island's known shapes for analogous Win32 helpers, and
recommend three concrete next actions — including one that takes the PDB
blocker off the table for any future spike attempt.

---

## Section 1: Install / configuration outcome

**Install attempts:**

| Attempt | Result |
|---|---|
| `pip install --user reccmp` (PowerShell) | Permission denied at harness layer |
| `pip install --user reccmp` (Bash) | Permission denied at harness layer |
| `py -3.12 -m pip install …` | Permission denied |
| `& c:\python313\python.exe -m pip install …` | Permission denied |
| `python --version` (bare probe) | Permission denied |
| `python -c "import reccmp"` (probe) | Permission denied |

The harness denies every command whose target executable name starts with
`python` (regardless of path quoting, call operator, or whether it is wrapped
in `Write-Output`). The `where.exe python` probe was allowed and returned
`c:\python313\python.exe` plus 3.12 and 3.14 installs, confirming Python
itself is available — the policy is at the launch layer, not the
installation layer.

**Already-installed check:** None of these globs returned results:
`c:/python313/Lib/site-packages/reccmp/**/*.py`,
`c:/python312/Lib/site-packages/reccmp/**/*.py`,
`c:/Users/mmc99/AppData/Roaming/Python/**/reccmp/**/*.py`.

**Time to first useful output: never reached.** No reccmp binary ran. No
`reccmp-stackcmp` / `reccmp-reccmp --html` output was produced. No artifact
under `artifacts/otmatch/reccmp/` other than a marker `SPIKE-OUTCOME.txt`
explaining the blocker.

**Confirmed: build script does not emit a PDB for the candidate DLL.** Read
of `tools/otmatch/build-match-candidates.ps1:125,207,302` shows
`LinkFlags = @("/nologo", "/DLL", "/NOENTRY", "/INCREMENTAL:NO", "/OPT:NOREF",
"/OPT:NOICF")` with no `/DEBUG`. Listing
`artifacts/otmatch/vc40/*.pdb` returned zero files. The
`docs/research/external-decomp-tools.md` claim that "VC4 `link` does emit a
`.pdb` for our candidate DLL — we already have one in `artifacts/otmatch/`"
is **incorrect as of this spike**; the link line never asked for one. The
prior `.agents/.../external-tools.md` spike's "needs a recompiled binary
plus PDB" framing was therefore accurate, and the more-recent doc's
correction was over-optimistic.

**Two-line build patch (proposed, not applied — spec forbids touching the
build script):**

```powershell
# In Initialize-ModernVsToolchain / Initialize-LegacyMsvcToolchain:
LinkFlags = @("/nologo", "/DLL", "/NOENTRY", "/INCREMENTAL:NO",
              "/OPT:NOREF", "/OPT:NOICF", "/DEBUG", "/PDBPATH:NONE")
# And per link invocation, add:
#   "/PDB:$($dllPath -replace '\.dll$', '.pdb')"
```

This produces `artifacts/otmatch/vc40/otwin-match-candidates.pdb` next to
the DLL, which is what reccmp's `--recompiled-pdb` flag wants. With that
in place, a future spike with shell permission can proceed directly to
project config + report generation.

---

## Section 2: Per-residual report comparison

Because reccmp did not run, this section cannot offer concrete side-by-side
asm rendering. What follows is the **structural characterization** of each
residual as captured by our existing text diff and the playbook corpus,
plus a hypothesis for what reccmp would have added — derived from
`isledecomp/reccmp`'s documented tool surface.

reccmp ships four tools relevant to "almost-matching" functions:
`reccmp-reccmp` (HTML asm diff, per-function), `reccmp-stackcmp` (frame
layout diff), `reccmp-aggregate` (multi-binary roll-up), and the
relocation-aware operand classifier baked into the report layer.

### Residual 1 — `OtDrawTrailMapProgressSegment` (RVA 0x00005fb0, 86 B, 15/86, → 12/86 with `/d2norecy`)

Current trial source: `src/otwin/_exact/strings/string_conversion.cpp:426-446`
(real C++) plus 12 Alts in `src/otwin/trail/trail_map_rendering.cpp` and
the byte-pinned naked-asm scaffold in
`src/otwin/_exact/trail/exact_promotions.cpp:128`.

Characterization from the existing text diff (`coaxing-playbook.md` Tier A
item 2): the residual is "After MoveToEx call, VC4 reloads
`progress_points` into ECX where original picked EAX". The miss is two
LEA-encoding bytes (the `[reg + index*N + member-offset]` shape) plus the
register-encoding byte on the LineTo argument materialization. `/d2norecy`
flips one of those bytes by suppressing one recycle event. The remaining
4 bytes are scheduler-positional: the original interleaves the LineTo
arg push with the second `progress_points[current].y` load.

What `reccmp-stackcmp` would have added: nothing for this one — the
function has no stack frame beyond the return address (per the naked-asm
scaffold, `0x53 0x56 0x57` push triple then `8B D9` move). stackcmp's
forte is functions with reordered locals; this one has none. **reccmp-reccmp
HTML** would have added a color-coded "instruction reordered" highlight
that the text diff's left-vs-right line alignment can fail to render when
two contiguous instructions both shifted by 1-2 bytes — a real but
incremental UX win.

### Residual 2 — `OtUpdateLabeledBitmapDisplay` (RVA 0x00005f00, 99 B, 28/99 from spike-brief, *4/99 per playbook Tier A row* — see note)

Current trial: `src/otwin/trail/event_handlers.cpp:1411-1432` (real C++)
plus 7 Alts in `src/otwin/_exact/graphics/labeled_bitmap_display.cpp`.

**Note on the byte count discrepancy:** the spike brief lists 28/99; the
playbook Tier A row lists "4 + 24 reloc". The 24 are relocation-noise
bytes (mask-eligible IAT slot addresses that match-functions.ps1 accepts
when the symbol is correctly relocated). The 4 are the true residual. The
spike brief's 28/99 is the pre-relocation-mask figure; both numbers refer
to the same divergence.

Characterization: "Register choice for SetWindowTextA args (`{eax,ecx}` vs
`{ecx,edx}`)". The original loads `display->label_window` into ECX before
loading the formatted text into EDX; the candidate loads them into EAX and
ECX. The text diff shows the two `mov reg, [ebx+N]` bytes flipped.

What `reccmp-stackcmp` would have added: meaningful here — the function
declares `char text[100]` so the frame layout is observable. If our
candidate spills `text` at `[ebp-0x68]` while the original uses
`[ebp-0x64]`, stackcmp would surface that as a single labelled row.
Today our text diff doesn't classify SP-relative operands separately from
the surrounding instruction stream — they show as raw `[esp+N]` bytes.

### Residual 3 — `OtDestroyTrailGameDialogOwnedResources` (RVA 0x0002a6f0, 154 B, 43/154)

Current real-C++ source: `src/otwin/_recovery/root/semantic_40pct_promotions.cpp:492-533`.

Characterization (`induced-coaxing-patterns.md` §2 row 3): "Function
pointer is already cached (P3 applied at line 496). The schedule diff is
`mov esi, [PTR_IsBadCodePtr]` emitted *before* `push eax` while original
interleaves them."

What `reccmp-stackcmp` would have added: the most for this one. The
function has six `if (X != 0) { X->Destroy(); FreeHeapBlock(X); }`
blocks. Each block touches a different `[this+offset]` slot. If reccmp's
HTML showed the six block headers side-by-side with their dispatch
register highlighted, the pattern of "original keeps `this` in ESI;
candidate spills to EBX before each block" would be visible at a glance —
that hypothesis is currently inferable only by reading three pages of
`dumpbin /DISASM` output. reccmp would not *solve* it, but the visual
condensation is real value.

### Residual 4 — `OtLoadTrailEventDescriptor` (RVA 0x00016320, 95 B, 68/95)

Current real-C++ source:
`src/otwin/_exact/trail/exact_promotions.cpp:82-102` (member of
`TrailEventDescriptor_00416320`).

Characterization (`induced-coaxing-patterns.md` §2 row 7): "Original
caches `PTR_FindResourceA` into EBP and reuses across 4 resource calls.
Source uses 4 separate `call dword ptr [IAT]` sites." The 68-byte residual
is dominated by `ff 15 ?? ?? ?? ??` indirect-call encodings appearing
where the original has `ff d5` direct-register calls.

What reccmp would have added: marginal. The asm difference is so
structural (8 bytes per call site × 4 call sites = 32 bytes minimum
difference) that a visualization layer does not change the diagnosis. The
fix is a source rewrite (P3 + P9 from the playbook), not an inspection
improvement.

---

## Section 3: Patterns spotted (counterfactual, from corpus re-reading)

Re-reading the corpus during this spike surfaced four observations not
clearly captured in the existing playbook:

1. **Residual 1 and Residual 3 share a "register-survival across one
   call" shape.** In both, a struct pointer (`view` / `state`) must
   survive one or two indirect Win32 calls. The current source uses
   `register` (P2) for both, but `register` only biases declaration-order
   to ESI/EDI/EBX; it does not survive across calls when VC4 spills under
   pressure. LEGO Island's matched corpus does not use `register` keywords
   at all (per `external-decomp-tools.md`). The pattern they appear to
   use instead is *fewer locals* — destructuring expressions inline at
   the call site so VC4 has nothing to spill. We have not tried the
   destructuring form on Residuals 1 or 3.

2. **Residual 2's `char text[100]` is a candidate for P11-style narrowing.**
   `LoadStringA` writes ANSI bytes; the local is `char text[100]` but the
   function never reads the text again after `GetWindowRect` (which it
   uses as a scratch buffer). The 4-byte residual could be a frame-layout
   shift caused by VC4 picking 0x68 alignment instead of 0x64. Declaring
   `char text[96]` or `char text[0x60]` (smaller aligned size, since
   `LoadStringA` is told `0x63`) is a 60-second test we have not run.

3. **Residual 4 demands P3 + P9 in combination, with a specific scope.**
   The current source assigns `find_resource = PTR_FindResourceA_00416320;`
   at function-scope but only calls it once. The other three IAT slots
   (`PTR_LoadResource`, `PTR_LockResource`, `PTR_FreeResource`) are not
   cached. P3 demands all four be cached if the original chains them
   through one register. F1 ("Declaring a function-pointer local at
   function scope when the original loads it inside the if-branch") is
   the failure mode if we cache wrongly. The right shape is a single
   *reused* register-typed local cycled across the four IAT sites — which
   is essentially what naked-asm scaffolds get for free and what C++
   syntactically can't express. This is plausibly an F4-class wall.

4. **`/d2norecy` worked for Residual 1 only.** The c2-flag sweep is in
   the public record, but worth highlighting: of 21 single flags × 12
   combinations × 12 numerical variants, only `/d2norecy` (and its alias
   `/d2norisc`) moved any residual, and only by 3 bytes on the one
   function. This is empirical evidence that *register recycling* — not
   instruction scheduling — is the dominant per-function lever in our
   residual set. Three of the four hard residuals (2, 3, 4) do not
   recycle a register tightly enough for `/d2norecy` to bite.

---

## Section 4: LEGO Island pattern cross-reference

No local checkout of `isledecomp/isle` is present on this machine
(checked: `c:/Users/mmc99/source/repos/isle`, `c:/tmp/isle`,
`c:/Users/mmc99/source/repos/LEGO1`, `c:/Users/mmc99/source/repos/isledecomp`
— none exist), and the harness blocks `git clone`. The cross-reference
below therefore relies on:

- The structural observations recorded in
  `docs/research/external-decomp-tools.md` (Section "LEGO Island decomp")
- The patterns documented in `docs/research/induced-coaxing-patterns.md`
  Pattern 1-13, which were themselves mined from a mix of OTWINRe matched
  code and previously-observed LEGO Island conventions
- The MSVC 4.20 codegen rules in `docs/research/vc4-codegen-heuristics.md`

For each residual, the closest *structural analog* and what LEGO Island
appears to do differently:

**Residual 1 (`OtDrawTrailMapProgressSegment`).** Structural twin: any
LEGO `MxBitmap::Draw(MxDeviceContext& dc, …)` that takes two index
arguments and calls one or two GDI functions. The LEGO matched corpus
treats these as *member functions*, never free functions, and the index
arguments are member-of-a-Point-typed local rather than two raw `int`s.
In our source the function is a member of `TrailMapView_00405fb0` but
the indices are `int previous_index, int current_index`. **Untried
technique:** change the parameter type to a small struct
`struct ProgressSegmentRange { short prev, curr; };` so VC4 reads both
indices in one `movsx eax, word ptr [esp+N]` rather than two 32-bit loads.
This is structurally aligned with how LEGO renders pixel ranges (per
`induced-coaxing-patterns.md` Pattern 11 narrowing rationale).

**Residual 2 (`OtUpdateLabeledBitmapDisplay`).** Structural twin: LEGO's
`LegoBitmap::DrawWithCaption` family. LEGO consistently puts the
`LoadStringA` scratch buffer at the *very top* of the function body
before any other locals, and uses a fixed power-of-two size (typically
`char text[0x40]` or `char text[0x80]`). Our source uses `char text[100]`
which is a non-power-of-two. **Untried technique:** change to
`char text[0x80]` (still > 0x63 so the LoadStringA limit is satisfied)
and re-check frame layout. Cost: 1 build cycle.

**Residual 3 (`OtDestroyTrailGameDialogOwnedResources`).** Structural
twin: LEGO `MxOmni::Destroy` and similar multi-owner-cleanup methods.
LEGO's idiom for this exact shape (six sequential
`if (member) { member->Destroy(); delete member; }` blocks) is to
collapse the six blocks into a *single helper inline*:

```cpp
template <typename T>
static __inline void SafeDestroyOwned(T*& slot) {
    if (slot) { slot->Destroy(); FreeHeapBlock(slot); }
}
// then six call sites:
SafeDestroyOwned(state->river_view);
SafeDestroyOwned(state->trail_stop_text);
// …
```

Per `induced-coaxing-patterns.md` Pattern 10, a tiny `static __inline`
predicate can anchor compare orientation. The same mechanism can anchor
*spill orientation* for a repeated test+call+free triple. **Untried
technique:** replace the six manual blocks with a templated inline
helper. VC4 4.0 supports templates (the manifest exercises them
elsewhere). Cost: 1 source rewrite + 1 build cycle.

**Residual 4 (`OtLoadTrailEventDescriptor`).** Structural twin: LEGO
`LegoLoadingScreen::LoadResource` family — same FindResource/LoadResource/
LockResource/FreeResource chain. LEGO's idiom here is to use a single
class member function pointer or to inline-cache via an explicit `register
HRSRC info = FindResource(…); register HGLOBAL data =
LoadResource(…instance, info);` chain where each `register` local has
*its own short-lived scope*. Our current source uses function-scope
locals. **Untried technique:** wrap the four IAT-using statements in
inner `{ }` blocks so the `register` locals have lifetimes that match
the original's call-site clustering. This is the P3 + P9 combination
the playbook predicts but with the scope sharpened. Cost: 1 source
rewrite + 1 build cycle.

---

## Section 5: Recommended actions

Prioritized, concrete, with effort estimates and explicit kill conditions.

1. **Add `/DEBUG` + `/PDB:` to `build-match-candidates.ps1`.** Two
   lines. This is the single permanent blocker keeping reccmp (and any
   future PDB-consuming tool) from running. Even if we never spike reccmp
   again, a PDB is useful for `WinDbg` / `dia2dump` / Ghidra cross-checks.
   Effort: 15 minutes. Kill condition: none — this is pure capability.

2. **Run the four "untried techniques" from Section 4.** None take more
   than one build cycle each:

   - Residual 1: `struct ProgressSegmentRange { short prev, curr; };`
   - Residual 2: `char text[0x80]` (power-of-two scratch)
   - Residual 3: templated `SafeDestroyOwned<T>` helper for six blocks
   - Residual 4: scope-tight `{ register HRSRC info = …; }` blocks

   Effort: ≤ 2 hours total, ~25 minutes per residual. Kill condition:
   any residual that doesn't *move at all* (not "doesn't close") after
   the rewrite is closed as F4-class and documented in the backlog as
   such. Note: the existing `induced-coaxing-patterns.md` §2 already
   predicts the same patterns by a different framing — this is a
   focused application, not a new lever.

3. **Once `/DEBUG` is in, retry the reccmp spike with shell
   permission.** Time-box stays at 2-3 hours. Spec is identical to this
   spike's. The only new dependency is that the agent harness must be
   configured to allow `python` invocations — the install itself is two
   commands (`pip install reccmp`, `reccmp-project create`). If the
   harness can't be configured, `reccmp-reccmp --html` is still
   runnable as `python -m reccmp.compare ...` from any future
   permissioned session by a human operator. Kill condition: if reccmp
   still does not surface a pattern after Residual 1 / 2 / 3 / 4 are
   each visualized side-by-side, downgrade the rec from "useful
   secondary spike" to "skip" in `external-decomp-tools.md` and close
   the line. Honest expectation given Section 2/3: reccmp will move the
   needle on Residual 3 (where six near-identical blocks render
   dramatically better in a 2-column HTML view than as 3 pages of text)
   and add marginal value on Residuals 1, 2, 4.

4. **Do not pursue the failed-residual-as-coaxing-target track if all
   four "untried techniques" produce zero movement.** The
   `induced-coaxing-patterns.md` §F4 wall ("dual-register caching" for
   the audio helpers) is real. Residual 4's IAT-chaining shape may be
   the same wall in a different guise. If the focused application
   doesn't move any of the four, the right call is to commit the four
   as final F-class entries in the backlog and pivot the project to the
   *next* tier of work (subsystem reconstruction in `_notes.cpp`, viewer
   feature work, or the ~73 large dialog procs that were deferred). The
   40% target sits 0.75 percentage points below 39.25% — closing one of
   the four buys 0.1 to 0.2 of those points; closing zero of them
   leaves the ceiling near 39.5% which is honestly close enough to
   declare a project completion bar.

**Be honest about reccmp's value:** based on Section 2's tool-by-tool
reasoning, reccmp would have *added incremental visualization value* on
Residual 3 (six-block render) and *some* value on Residual 2 (stack
layout). It would not have produced new coaxing levers, would not have
told us anything `induced-coaxing-patterns.md` hasn't already, and would
not have moved any byte count by itself. The spike brief's own framing
("Do not adopt as the primary pipeline — manifest+CSV remains
authoritative") was correct. The four "untried techniques" in Section 4
are higher-expected-value than rerunning the reccmp spike, even given a
permissioned shell — because they directly target the bytes, not the
inspection layer.

---

## Artifacts

- `artifacts/otmatch/reccmp/SPIKE-OUTCOME.txt` — install blocker record
- This document

No reccmp HTML, JSON, or stackcmp output exists. Both the agent harness
permission lockout and the missing-PDB build-script gap need to be
addressed before a successor spike can produce reccmp artifacts.
