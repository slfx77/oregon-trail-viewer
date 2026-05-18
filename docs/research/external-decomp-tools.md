# External Decompilation Tools — Evaluation for OTWINRe VC4 Walls

Date: 2026-05-11

This document evaluates external tools/projects for whether they can move
OTWINRe past the 7 functions blocking the 40% byte-match target. Focus is the
specific failure mode we keep seeing: semantically correct C++ that VC4
compiles with wrong register choices or wrong instruction scheduling, and that
source-level rewrites (`register`, declaration order, `#pragma optimize`,
expression rephrasing) have not unstuck.

The current residual targets (per `docs/exact-to-semantic-backlog.md`):
`OtCloseMidiAudioDevice`, `OtStopWaveAudio` Alts; the four
`semantic_40pct_promotions.cpp` WIPs (`OtFormatTrailOverlayCaption`,
`OtConfirmStateTransitionMsgBox`, `OtDestroyTrailGameDialogOwnedResources`
schedule wall at 43/154, `OtRefreshTrailTravelView`).

## Ranked shortlist — top 2 to spike next

1. **Adopt LEGO Island's force-include "entropy header" technique** (effort: 1
   afternoon). `isledecomp/isle` solves the exact "VC4 picks wrong register /
   schedule for unrelated reasons" problem by force-including a single header
   (`/FI entropy.h`) into every TU, then mutating that header to nudge
   codegen. This is the only confirmed technique a same-compiler-family
   project uses to crack scheduler walls. We have never tried it. See
   [isle/CMakeLists.txt][isle-cmake] for the `ISLE_INCLUDE_ENTROPY` /
   `ISLE_ENTROPY_FILENAME` mechanism. Effort: add `/FI` to the
   `build-match-candidates.ps1` candidate compile, write an
   `entropy_otwin.h` with a small pool of toggleable declarations (inline
   stubs, enum filler, unused `typedef`s), and re-run the 7 residuals. Even
   one closure validates the lever.

2. **Spike `reccmp` as the diff-visualization layer only** (effort: 1 day).
   Our `match-functions.ps1` is already authoritative for the
   pass/fail/percentage signal — we do **not** need `reccmp` for that. But
   `reccmp-reccmp --html` and `reccmp-stackcmp` produce per-function
   side-by-side asm diffs that highlight register/scheduling differences in a
   form Codex/Claude can read more easily than our current
   `diff-symbol-disasm.ps1` text dump, and `stackcmp` specifically targets
   "almost-matching" functions — exactly our 7 residuals. The previous spike
   ([.agents/.../external-tools.md][our-spike]) blocked on "needs a
   recompiled binary plus PDB"; we already produce a candidate DLL with a
   PDB, so that blocker is largely artificial. Worth a one-day re-spike
   limited to the report layer.

Everything else below is **Skip** for the 7-residual problem, with reasoning.

---

## decomp-permuter

Repo: <https://github.com/simonlindholm/decomp-permuter>

- **Architecture support:** MIPS (IDO and GCC), PowerPC, ARM32 only. The
  README states: "This tool supports MIPS [...], PowerPC, and ARM32 assembly."
  See [README][permuter-readme].
- **x86 / MSVC:** Not supported. An ARM port exists
  ([laqieer/decomp-permuter-arm][permuter-arm-fork]), confirming that adding a
  new backend is non-trivial. No x86 backend exists in the upstream tree or
  in any fork found via search of `simonlindholm/decomp-permuter`'s PRs.
- **Permutations applied:** introducing/removing temporaries, ternary <->
  if/else swap, statement merging/splitting, line reordering, type swaps,
  controlled by `PERM_GENERAL` / `PERM_RANDOMIZE` / `PERM_LINESWAP` macros.
  These are exactly the levers our coaxing playbook already exhausts by hand.
- **Adoption cost:** writing an x86 + MSVC 4.0 backend is effectively a
  research project (assemble-and-link MSVC objects via a script the permuter
  scores against an authoritative binary range). Bottom-end estimate: 1–2
  weeks of focused work before the first useful permute, and the score
  function would have to be re-invented because MSVC `.obj`s aren't directly
  comparable to PE byte ranges.

**Recommendation: Skip** for the 7 residuals. The permutation classes it
applies are the same ones we've already manually tried, and the upfront cost
of an x86/MSVC backend is large relative to the size of the prize (7
functions). Revisit only if we ever tackle the ~73 large dialog procs and need
automation.

## reccmp

Repos: <https://github.com/isledecomp/reccmp> (tooling),
<https://github.com/isledecomp/isle> (consumer)

- **Scope:** "Compares an original binary with a recompiled binary, provided
  a PDB file." Supports "C++ compiled to 32-bit x86 with old versions of MSVC
  (like 4.20)." Latest release: 0.1.1, 2026-05-02 (per repo).
- **Tools shipped:** `reccmp-reccmp` (per-function asm diff + HTML report),
  `reccmp-stackcmp` (stack layout for near-matches), `reccmp-datacmp`,
  `reccmp-vtable`, `reccmp-aggregate` (combine and diff JSON reports). See
  [reccmp README][reccmp-readme].
- **Compared to our pipeline:** Our `tools/otmatch/match-functions.ps1`
  already reports per-function match percent and total bytes. What we lack:
  - A *visualization* of the asm diff that ranks instructions by likelihood
    of being a register-allocator effect vs a real semantic miss.
  - Stack-frame layout comparison for near-matches (`reccmp-stackcmp`). The
    instruction-schedule wall on `OtDestroyTrailGameDialogOwnedResources` is
    exactly the kind of case stackcmp targets.
  - HTML report aggregation for shareable per-PR status.
- **PDB requirement:** The previous OTWINRe spike noted this as a blocker.
  Re-reading: VC4 `link` does emit a `.pdb` for our candidate DLL — we
  already have one in `artifacts/otmatch/`. The "blocker" was that we don't
  rebuild the *original* OREGON32 with debug info, but reccmp's annotation
  model only requires a PDB for the *recompiled* side; the original is
  located by `// FUNCTION: OREGON32 0x...` style annotations, which is the
  same shape as our manifest rows.
- **Best-practices doc:** [docs/recommendations.md][reccmp-recs] gives a
  catalog of structural annotations (sizes, member offsets, vtable indices,
  signed/unsigned `undefined` type aliases) but does **not** document any
  MSVC source-shape tricks. Don't expect reccmp to teach us new levers — it's
  a comparison framework, not a coaxing guide.

**Recommendation: Spike** the diff/visualization layer for the 7 residuals.
Specifically: install `reccmp`, write a manifest-to-reccmp annotation adapter,
generate the HTML report for the 7 residuals, and see whether the
side-by-side display surfaces a pattern in the register/schedule
divergences that text-mode `diff-symbol-disasm.ps1` is hiding. Time-box at
1 day. **Do not adopt** as the primary pipeline — manifest+CSV remains
authoritative.

## objdiff

Repo: <https://github.com/encounter/objdiff>

- **Architecture support:** Lists x86/x86_64 under supported architectures.
  Built-in symbol demangling for MSVC, GCC, CodeWarrior, Itanium.
- **Recent MSVC-specific work:** v3.6.1 (2026-01-30) added "automatically
  match MSVC symbols in anonymous namespaces" (PR #325 by @rjkiv). Latest
  release v3.7.1 (2026-03-22) is mostly ARM relocation work. See
  [objdiff releases][objdiff-releases].
- **Workflow it expects:** target `.obj` versus candidate `.obj`. The
  previous OTWINRe spike ([external-tools.md][our-spike]) confirmed it parses
  VC4 COFF cleanly and surfaces relocation-aware operands; the limitation was
  that the authoritative target is the PE range, not a target `.obj`, and
  `objdiff-cli diff` did not apply project `symbol_mappings` in the one-shot
  path.
- **Re-evaluation against the 7 residuals:** Our blockers are not "we can't
  see what's different" (we can — `dumpbin /DISASM` and `diff-symbol-bytes`
  already give byte+instruction context). The blockers are "we know what's
  different but can't make VC4 pick the other register." objdiff is a better
  UI for inspecting; it does not provide any coaxing lever.

**Recommendation: Skip** for the 7 residuals. Reconsider only if we get an
object-slice generator that emits one `.obj` per function on both sides, at
which point the GUI sidecar becomes useful. The previous spike's conclusion
still holds.

## LEGO Island decomp (`isledecomp/isle`) — same compiler family

Repo: <https://github.com/isledecomp/isle>. Compiler: **MSVC 4.20** — closest
public peer to OTWINRe's VC4.0/4.1/4.2.

This is the most important section. Key findings:

- **They do not use `register`, `__forceinline`, or `#pragma optimize`** in
  their matched source. A sample read of [`LEGO1/define.cpp`][isle-define]
  and a `legomain.cpp` sample confirms idiomatic VC4-era C++ (manual NULL
  init, `goto done` cleanup, RAII via `AUTOLOCK`, `DECOMP_SIZE_ASSERT`
  macros) — *not* compiler-hint pyrotechnics. Our coaxing playbook's
  Lever 2/3/4 toolkit appears to be a dead end they already abandoned. If
  4 years of LEGO Island work hasn't needed `register` keywords, our 7
  residuals probably don't either.

- **They acknowledge the "VC4 register-allocator wall" by name as "compiler
  randomness" / "entropy"** ([CONTRIBUTING.md][isle-contrib]):
  > "changes to the code base, for instance in a header, can pseudo-randomly
  > affect the code generation of functions in compilation units that include
  > modified headers, even if the changes are completely unrelated to those
  > functions [...] This issue roughly affects around ~5% of all decompiled
  > functions."
  >
  > "We are currently unaware of the exact nature of this phenomenon."

- **Their primary mitigation: a force-included entropy header.** Build flag
  `ISLE_INCLUDE_ENTROPY=ON` adds `/FI entropy.h` to every relevant target
  ([CMakeLists.txt][isle-cmake]); the contents of `entropy.h` are tuned to
  flip codegen on residual functions. This is the **only documented
  technique** by a same-compiler-family project for cracking the exact wall
  we're hitting, and it operates at *translation-unit scope* — matching the
  caveat in our own `_exact/README.md` ("VC4 may change sibling codegen at
  translation-unit scope"). The lever is structurally equivalent to our
  decision-order/declaration-order experiments but applies a much broader
  perturbation surface (any unused inline, enum, or typedef in the
  force-included header counts).

- **No documented "source pattern catalog"** beyond annotation conventions.
  [docs/recommendations.md][reccmp-recs] focuses on signedness inference and
  struct-size assertions. Source-shape tricks per function are not
  catalogued — confirming our experience that the lever space is sparse and
  per-function.

**Recommendation: Adopt the entropy-header technique.** Concrete plan:

1. Add `ISLE_INCLUDE_ENTROPY`-style switch to
   `tools/otmatch/build-match-candidates.ps1` (CL flag: `/FI entropy_otwin.h`).
2. Create `src/otwin/entropy_otwin.h` with a small pool of toggleable
   declarations (unused inline functions, enums, typedefs).
3. Re-run the 7 residuals through this lever as Lever 7 in the coaxing
   playbook. Document outcomes whether positive or null — a null result
   itself differentiates our wall from LEGO Island's and reframes the
   ceiling discussion in `docs/coaxing-playbook.md`.

## OpenRCT2 (RollerCoaster Tycoon 2)

Repo: <https://github.com/OpenRCT2/OpenRCT2>

- **Approach:** Original was ~99% MASM, ~1% C. Decompilation method is
  *runtime DLL hooking* — patch `rct2.exe` so its `WinMain` calls into
  `openrct2.dll`, replace procedures one at a time, verify by running the
  game. No static byte-match constraint.
- **Relevance to OTWINRe:** None for the 7 residuals. OpenRCT2 doesn't try
  to make MSVC emit byte-identical machine code; they substitute behavior at
  runtime. Different problem, different toolchain.

**Recommendation: Skip.**

## Pizza Tower / OpenTower

Repos: `femloy/OpenTower`, `GenericPsycho/OpenTower-DA`, etc.

- **Approach:** GameMaker Studio decompilation via `UndertaleModTool`
  extracting `data.win` bytecode. Not a native-code byte-match project.

**Recommendation: Skip.** Wrong runtime entirely.

## m2c

Repo: <https://github.com/matt-kempster/m2c>

- "A decompiler for 32-bit MIPS, ARM and PowerPC assembly that produces C
  code, with partial support for C++." Targets IDO, GCC, MetroWerks
  CodeWarrior.
- No x86 or MSVC support, and the goal is *initial decompilation*, not byte
  matching. We already have Ghidra for the initial-decompilation role.

**Recommendation: Skip.**

## asm-differ

Repo: <https://github.com/simonlindholm/asm-differ>

- Supports MIPS, PPC, AArch64, ARM32, SH2, SH4, m68k. x86 only "to a limited
  extent." No MSVC or PE specifics.
- Conceptually similar to our `diff-symbol-disasm.ps1`. No coaxing lever.

**Recommendation: Skip.** `reccmp-reccmp`'s diff layer is a strictly better
option in the MSVC space.

---

## Summary

The 7 residuals are blocked on the same phenomenon LEGO Island documents as
"compiler entropy", and the only same-compiler-family project to publicly
solve it does so with a **force-included entropy header**, not with
`register`/`__forceinline`/`#pragma optimize`. That technique has never been
tried in OTWINRe and is the single highest-leverage next step. `reccmp`'s
HTML/stack diff layer is a useful secondary spike. Everything else surveyed
(decomp-permuter, objdiff, asm-differ, m2c, OpenRCT2, Pizza Tower) does not
apply to our specific failure mode at acceptable cost.

[isle-cmake]: https://github.com/isledecomp/isle/blob/master/CMakeLists.txt
[isle-contrib]: https://github.com/isledecomp/isle/blob/master/CONTRIBUTING.md
[isle-define]: https://github.com/isledecomp/isle/blob/master/LEGO1/define.cpp
[permuter-readme]: https://github.com/simonlindholm/decomp-permuter/blob/main/README.md
[permuter-arm-fork]: https://github.com/laqieer/decomp-permuter-arm
[reccmp-readme]: https://github.com/isledecomp/reccmp
[reccmp-recs]: https://github.com/isledecomp/reccmp/blob/master/docs/recommendations.md
[objdiff-releases]: https://github.com/encounter/objdiff/releases
[our-spike]: ../../.agents/skills/otwin-vc4-semantic-recovery/references/external-tools.md
