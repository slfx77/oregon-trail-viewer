# VC4.1 / VC4.2 Toolchain Evaluation — Results

> **2026-05-06 reframe:** This entire document was based on the
> hypothesis that residuals in canary functions came from
> compiler-level register-allocator differences across VC4 patch
> levels. That hypothesis was empirically refuted on 2026-05-06 when
> `OtRecomputeTrailTravelMetrics` was promoted to a fully matching
> readable C++ row in the manifest (commit `d35f1a4`) — the residual
> collapsed from 154/192 to 16/192 (all 16 mask-coverable abs32
> sites) by changing the **source** structure, not the toolchain.
> The "wall is structural to VC4 family" framing was wrong; the wall
> was source-structure divergence between our hand-translations of
> Ghidra pseudocode and the C++ the original devs actually wrote.
>
> The experimental data in the rest of this document is still
> accurate (toolchain swaps don't help, hybrid configs don't help,
> `/d2norecy /d2noimmreg` is a real but limited lever). The **conclusions**
> need re-reading: those experiments showed that *under the
> hand-translated Ghidra source*, no toolchain configuration helps —
> not that the original binary requires a special toolchain.
>
> Track 1 toolchain hunt is now deprioritized as a phantom. The real
> bottleneck is per-function source-structure RE; see
> `docs/exact-to-semantic-backlog.md` for the canonical pattern.



**Date:** 2026-05-02
**Question:** Does swapping the legacy MSVC toolchain from VC4.0 to VC4.1 or
VC4.2 break the register-allocator wall that has plateaued `Oregon32.exe`
function coverage at 50.06%?

**Verdict:** **No.** Phase B (broader migration) is not justified.

## Setup

Three toolchains, all extracted as loose files (no SETUP.EXE — both ISOs
ship plain MSDEV trees inside; see `tools/otmatch/canary-toolchain-comparison.ps1`):

| Root | Compiler | Linker | C2.EXE size |
|---|---|---|---:|
| `C:\MSDEV` | 10.00.5270 (1995) | 3.00.5270 | 567,296 B |
| `C:\MSDEV41` | 10.10.6038 (1996) | 3.10.6038 | 547,328 B |
| `C:\MSDEV42` | 10.20.6166 (1996) | **4.20**.6164 | 549,888 B |

Three canary functions, hand-translated from the Ghidra dumps in
`c:\tmp\exe_5_medium.c` to preserve control-flow and operator ordering verbatim
(source at `c:\tmp\canary_toolchain_eval.cpp`):

| Function | RVA | Size |
|---|---|---:|
| `OtRunWildFruitEvent` | `0x16b90` | 189 |
| `OtRecomputeTrailTravelMetrics` | `0x2ddc0` | 192 |
| `OtRollHuntTargetSpawnChance` | `0x128c0` | 258 |

## Results

Diff byte count vs. the original `Oregon32.exe` at the matching RVA, by
optimization flag and toolchain:

### `/O1` and `/O2` (essentially identical output)

| Canary | Size | VC4.0 | VC4.1 | VC4.2 |
|---|---:|---:|---:|---:|
| `OtRunWildFruitEvent` | 189 | 128 | 128 | 128 |
| `OtRecomputeTrailTravelMetrics` | 192 | **154** | 155 | 155 |
| `OtRollHuntTargetSpawnChance` | 258 | 183 | 183 | 183 |

### `/Ox`

| Canary | Size | VC4.0 | VC4.1 | VC4.2 |
|---|---:|---:|---:|---:|
| `OtRunWildFruitEvent` | 189 | 127 | 127 | 127 |
| `OtRecomputeTrailTravelMetrics` | 192 | 154 | 155 | 155 |
| `OtRollHuntTargetSpawnChance` | 258 | 183 | 183 | 183 |

### `/Os` (size-favoring)

| Canary | Size | VC4.0 | VC4.1 | VC4.2 |
|---|---:|---:|---:|---:|
| `OtRunWildFruitEvent` | 189 | 175 | 175 | 175 |
| `OtRecomputeTrailTravelMetrics` | 192 | 177 | 177 | 177 |
| `OtRollHuntTargetSpawnChance` | 258 | 240 | 240 | 240 |

## Analysis

The headline diff numbers (~67–95% mismatch) are misleading. Side-by-side
hex of `OtRecomputeTrailTravelMetrics` under VC4.0 `/O2` shows the function
prologue + first two stores match **exactly** — divergence begins at the
first `DAT_` reference and is dominated by two cascading effects:

1. **Relocation displacements** — every `mov eax, [DAT_xxxxxxxx]` carries a
   4-byte absolute address that necessarily differs between the candidate
   DLL (image base 0x10000000) and the original `Oregon32.exe`
   (image base 0x00400000). Each `DAT_` reference contributes 4 diff bytes
   that aren't actual codegen disagreements.
2. **Register-choice cascades** — the original allocator picks `ESI` for
   the divisor register (reusing the register from a prior LEA chain); the
   match-candidate allocator inserts an early `push edi` and a `mov edi,
   0x32` before the LEA chain, then uses `EDI` for both the divisor and the
   subsequent `puVar3 = (uint*)(param_1 + 0xa38)` pointer. The actual
   semantic difference is **two register choices and one instruction
   reordering**, but the early `push` shifts every subsequent byte offset,
   inflating the diff count.

This is the canonical VC4 register-allocator wall described in the
`feedback_vc4_register_allocator_blocker` memory.

## Key finding

**All three VC4 versions (4.0, 4.1, 4.2) produce identical bytes for these
canaries**, with a single 1-byte exception in `OtRecomputeTrailTravelMetrics`
where 4.1/4.2 produce 155 diffs vs. 4.0's 154. That one byte is a
**regression**, not an improvement — moving to 4.1/4.2 makes things very
slightly worse, not better.

The implication: **the register-allocator behavior is structural to the VC4
family, not a 4.0-specific patch level**. A different patch level cannot
unblock the wall.

## What the original was likely compiled with

Inconclusive from this experiment. The original byte sequences are
consistent with the VC4 family's general code shape (LEA chains for
small-integer multiplies, `idiv esi` for the `/50` step, `cdq; idiv`
sequence preserved), but the specific register choices differ from all
three of our toolchains. Possibilities:

- A pre-release build of VC4.x with different allocator tuning.
- A hand-tuned `register` keyword pattern in the original source that we
  are not replicating.
- Function-attribute pragmas (`#pragma optimize("g", off)` etc.) that
  changed allocator behavior on a per-function basis.

None of these are easily recoverable without the original source.

## Decision

**Close the toolchain investigation.** Productive next paths:

1. **Per-function source-level coaxing** — for high-value functions where
   readability matters, experiment with variable declaration order,
   `register` hints, expression rewrites, and `__declspec` annotations
   that might steer the allocator toward the original's register choice.
   Slow (multi-hour per function) but can unblock specific functions.
2. **Accept the ~50% byte-match ceiling for `Oregon32.exe`** and pivot
   remaining effort toward semantic-only reconstruction in `_notes.cpp`
   files (excluded from the byte-match build but informative for
   documentation, RE understanding, and a hypothetical future port).
3. **Resource-extraction pipeline** — orthogonal to this investigation.
   If we're not going to climb past 50% on instructions either, the
   resource-byte-identity track (planned in
   `~/.claude/plans/i-don-t-think-we-bubbly-crown.md` before the toolchain
   pivot) is a higher-value use of the same hours.

## Hybrid-toolchain experiment, 2026-05-04

The Phase B + Phase A sweeps both fixed each toolchain root as a homogeneous
tree (`BIN\CL.EXE` + `LIB\*` + `INCLUDE\*` from the same MSDEV*). That left
one coverage gap: **cross-mixing components across patch levels had not been
tested.** This was a real gap because VC4.1's `c2.exe` is dated 1996-02-15
(three weeks before OREGON32.DLL's 1996-03-10 link timestamp), making it
temporally closer to the original than VC4.0 RTM's `c2.exe` (1995-09-30).
A plausible MECC build setup might have been "VC4.0 LIBs + a c2 hotfix
that shipped via a subscription patch", invisible to homogeneous-toolchain
testing.

**Experiment:** stage three hybrid roots at `c:\tmp\track1_mix\` —
`MSDEV41c2_VC40lib`, `MSDEV40c2_VC41lib`, `MSDEV42c2_VC40lib` — each
combining the named c2.exe with the other root's LIBC/LINK/INCLUDE. Re-run
the canary harness against the three originals plus the three hybrids.

**Result: negative.** Hybrid bytes track the c2.exe alone, not LIB or LINK:

| Canary | Size | VC4.0 (pure) | VC4.1c2+VC4.0lib | VC4.0c2+VC4.1lib | VC4.2c2+VC4.0lib |
|---|---:|---:|---:|---:|---:|
| `OtRunWildFruitEvent`           | 189 | 128 | 128 | 128 | 128 |
| `OtRecomputeTrailTravelMetrics` | 192 | 154 | 155 | 154 | 155 |
| `OtRollHuntTargetSpawnChance`   | 258 | 183 | 183 | 183 | 183 |

The hybrid `c2 + library` matrices reproduce the homogeneous numbers
exactly. **The libraries and the linker are not the variable for these
canaries — only `c2.exe` is.** Combined with the prior 35-configuration
sweep, this closes the last "did we miss a combination" question with
on-disk Microsoft 1994–1996 x86 assets.

**Implication for Track 1 framing:** Track 1 is not "blocked because
something obvious is untried"; it is blocked specifically by a
register-allocator codegen choice in MECC's `c2.exe` whose patch level
is not represented in our five publicly-released toolchains. The
no-permanent-blockers principle is honored by:

1. One specific acquisition target queued: a Q2 1996 **MSDN Universal
   Subscription** disc set (or a standalone Visual C++ Subscription
   disc) containing a VC4.x subscription `c2.exe` with build number
   between 6038 and 6164. **Not** MSDN Library, **not** MSDN
   Professional — those are different subscription tiers without the
   compiler patches. In 1996 Microsoft sold three MSDN tiers:
   *Library* (docs only), *Professional* (Library + SDKs/DDKs/OS),
   and *Universal* (Professional + Visual Studio Subscription with
   VC++ patches). Two local archives have been verified to be the
   wrong tiers:
   - `c:\dev\tools\MSDN15_{1,2}.iso` (verified 2026-05-04): MSDN
     **Library** CD 15 (April 1996) — right date, docs-only product.
     Recursive sweep found zero `c2.exe`/`cl.exe`/`link.exe`/`ml.exe`.
   - `c:\dev\tools\msdn-april-96.zip` (verified 2026-05-05): a 4.0 GB
     archive of the complete 11-disc **Professional** subscription
     for April 1996 (Library + multiple SDK/DDK/OS discs). All 11
     ISOs were extracted, mounted, and recursively searched. Zero
     `c2.exe`/`cl.exe` files; only `ML.EXE` (MASM 6.11C) and older
     `LINK.EXE` variants from MSVC 2.0. Disc-by-disc summary written
     to the doc archive — TL;DR: SDKs and DDKs are bring-your-own-
     compiler kits, so the compiler patches were not on this tier.
   - `c:\dev\tools\PN-65863.zip` (verified 2026-05-05): the Internet
     Archive item for Microsoft Part Number 65863 — the **standalone
     Visual C++ 4.0 Subscription** disc, distributed as a 633 MB
     `.mdf` (raw + sub-96 CD dump from BetaArchive via Alcohol 120%
     in 2021). Converted to ISO in-process (strip 16-byte sync, keep
     2048-byte user data, drop 288-byte ECC + 96-byte subchannel),
     mounted, and inspected. Contains the full VC4.0 IDE — `MSDEV/`,
     `MFCKIT/`, `WIN32S/`, `STL/`, `NUMEGA/` (Bounds Checker demo),
     `CRYSTAL/` (Crystal Reports), `DAOSDK/`, `ISHIELD/`, `VCMOVIE/`,
     `WINCIM/` (CompuServe). Exactly one set of compiler binaries,
     all dated 1995-09-30: `MSDEV/BIN/{c1,c1xx,c2,cl,link}.exe`.
     **`c2.exe` SHA256 is identical to `C:\MSDEV\BIN\C2.EXE` already
     on disk** — same 567,296-byte VC4.0 RTM build. The "Subscription"
     naming refers to this being the *initial* subscription release
     of VC4.0; the autorun's `SETUP.EXE /UPDATE` flag confirms it is
     packaged as an updater for an existing install but does not ship
     a different `c2.exe`. The actual subscription *update* discs
     (with newer `c2.exe` builds in the 6038–6164 window) would have
     been delivered as separate products in Q3 1995 / Q1 1996 / Q2
     1996, none of which are in any of the local archives checked.
2. A 20-minute validation procedure (the harness with a fourth
   `-ToolchainRoots` entry).
3. No further configuration sweeps under existing toolchains — the
   evidence chain is now exhaustive for what we have. Borland C++ 5.x
   is locally available (`bcd50r1.iso`, `BorlandC.ISO`) but already
   ruled out by string-table forensics (R6002–R6027 range matches
   Microsoft VC4 CRT, not Borland) and the 68/69 LIBC.LIB byte-match
   on `OREGON32.DLL`.

The fallback long-tail option remains custom `c2.exe` register-allocator
patching, an open-ended 20+ hour RE effort with uncertain payoff. Post-link
byte patching stays ruled out per user policy.

## /d2-passthrough flag sweep, 2026-05-05

The hybrid-toolchain experiment closed the "did we miss a c2.exe build?"
gap with on-disk VC4.0/4.1/4.2 binaries. A separate investigation closed
the parallel "did we miss an invocation lever?" gap by reconnaissance of
c2.exe's internal command-line parser and a systematic sweep of the
undocumented `/d2*` switches (which `cl.exe` forwards to c2.exe via the
`MSC_CMD_FLAGS` environment variable).

**Background:** the prior 35-config sweep covered all `cl.exe`-documented
switches. But strings reconnaissance of `C:\MSDEV\BIN\C2.EXE` (offset
`0x07c100..0x07c2f8`) revealed ~50 internal `c2.exe`-only switches
addressable via the `cl /d2<flag>` syntax. The register-allocator-
relevant subset (~16 candidates) was never tried in any prior
configuration.

**Tooling added:**
- [tools/otmatch/canary-toolchain-comparison.ps1](../tools/otmatch/canary-toolchain-comparison.ps1)
  gained an `-ExtraC2Flags` parameter that appends arbitrary `/d2*` (or
  other) flags to the cl invocation.
- [tools/otmatch/sweep-c2-flags.ps1](../tools/otmatch/sweep-c2-flags.ps1)
  is a new driver that runs the harness across a list of single-flag and
  combination candidates and prints a leaderboard.

**Sweep results under VC4.0 RTM `/O2`:**

| Configuration | WildFruit | Recomp | Hunt | Total | Δ |
|---|---:|---:|---:|---:|---:|
| baseline `/O2` (no /d2*) | 128 | 154 | 183 | **465** | — |
| `/d2noimmreg` | 128 | 154 | 174 | 456 | -9 |
| `/d2norecy` | 127 | 155 | 169 | 451 | -14 |
| **`/d2norecy /d2noimmreg`** | **127** | **155** | **168** | **450** | **-15** |
| `/d2norecy /d2noimmreg /d2noforder` (and 4 similar combos) | 127 | 155 | 168 | 450 | -15 |
| `/d2nosched` | 162 | 171 | 236 | 569 | +104 |
| `/d2noblend` | 162 | 180 | 234 | 576 | +111 |
| `/d2nofreg`, `/d2noforder`, `/d2nofpeep`, `/d2nojsched`, `/d2nocombine`, `/d2noalign`, `/d2forcerisc`, `/d2unroll`, `/d2p6gj` | 128 | 154 | 183 | 465 | 0 (no-op) |
| `/d2QI0f`, `/d2QIfdiv` | — | — | — | — | C1007 (VC4.1+ only) |

**Cross-toolchain with `/d2norecy /d2noimmreg /O2`:**

| Canary | VC4.0 | VC4.1 | VC4.2 |
|---|---:|---:|---:|
| `OtRunWildFruitEvent` (189 B) | 127 | 127 | 127 |
| `OtRecomputeTrailTravelMetrics` (192 B) | 155 | **153** | **153** |
| `OtRollHuntTargetSpawnChance` (258 B) | 168 | 168 | 168 |
| **Total** | 450 | **448** | **448** |

VC4.1 / VC4.2 + the new flag combo is the new optimum: **448 total
residual** vs. the prior baseline's 465 — a 17-byte / 3.7% reduction.

**Implication for Track 1 framing:** the prior "wall is structural to
the VC4 family" framing was overstated. Accurate framing: "wall persists
under default flags; `/d2norecy` and `/d2noimmreg` move the Hunt canary
by 15 bytes and the Recomp canary by 1-2 bytes under VC4.1/4.2, but the
remaining 100+ byte-per-canary residuals are not flipped by any
single-flag or short-combination /d2 lever." Two `/d2*` flags
(`/d2nosched`, `/d2noblend`) make things much worse by disabling
correctness-critical phases, so they are not safe combinators.

**Adopt as new baseline:** any future canary or coaxing experiment
should use `/O2 /d2norecy /d2noimmreg` (under VC4.1 or VC4.2) as the
starting point. The previous "blocked on VC4 register allocator"
conclusions in `docs/exact-to-semantic-backlog.md` should be re-tested
against this baseline; the closest residuals (`OtDrawTrailMapProgressSegment`
at 15/86, `OtUpdateLabeledBitmapDisplay` at 28/99) might flip to a
byte-identical match.

**What was NOT moved:** `/d2QI0f` and `/d2QIfdiv` (the FDIV-bug
mitigation flags introduced in VC4.1) are rejected by VC4.0 RTM with
C1007. They are accepted by VC4.1+ but the canaries don't involve
floating-point divides, so they had no effect.

### Numeric-tunable sweep, 2026-05-05

Follow-up sweep tested `/d2cost N`, `/d2sched N`, `/d2isize N`,
`/d2Gt N`, `/d2Gs N` for N in {0, 1, 2, 3, 5, 10, 100, 1000} on top of
the `/O2 /d2norecy /d2noimmreg` baseline under VC4.1. Joined-form
syntax (`/d2cost0`, not `/d2cost 0`) is required — the space-separated
form makes cl treat the numeric as a stray source-filename argument.
**No numeric tunable improved beyond the 448 baseline.** Most are
silent no-ops; `/d2sched1+`, `/d2sched3`, `/d2isize5/10/100`,
`/d2sched10/100` make things worse by 100+ bytes; `/d2isize0` and
`/d2Gs*` break the link with `__chkstk` unresolved (they affect
stack-probe insertion). Conclusion: `/d2norecy` and `/d2noimmreg`
remain the only two `/d2` levers that improve canary residuals.

### Backlog re-test, 2026-05-05

To assess whether the `/d2norecy /d2noimmreg` lever could flip any
already-"blocked on register allocator" rows from
`docs/exact-to-semantic-backlog.md` to byte-identical matches, the
candidate DLL was rebuilt under three configurations and each blocked
function's `_Semantic` trial was diffed against the original via
`diff-symbol-bytes.ps1`:

| Config | Total manifest pass count |
|---|---:|
| In-tree baseline (VC4.0 + /O1, no /d2) | 640/641 |
| VC4.0 + /O1 + /d2norecy /d2noimmreg | 599/641 (−41) |
| VC4.1 + /O1 + /d2norecy /d2noimmreg | 514/641 (−126) |
| VC4.1 + /O2 + /d2norecy /d2noimmreg | 514/641 (−126) |

The /d2 flags alone (under the existing VC4.0 + /O1 default) cost **41
row regressions**. Adding the VC4.1 toolchain swap costs another 85.
The /O2 vs /O1 switch is essentially a no-op once the /d2 flags are
applied — the toolchain change dominates.

Per-function results on the five "blocked on VC4 register allocator"
rows (under VC4.1 + /O2 + /d2norecy /d2noimmreg):

| Function | Old residual | New residual | Δ | Flipped? |
|---|---:|---:|---:|---|
| `OtDrawTrailMapProgressSegment` | 15/86 | **12/86** | −3 | No |
| `OtUpdateLabeledBitmapDisplay`  | 28/99 | 85/99 | +57 | No (much worse) |
| `OtAdvanceTrailMapProgressLine` | 105/133 | 105/133 | 0 | No |
| `OtInitPaletteBrushes`          | 99/121 | 99/121 | 0 | No |
| `OtMoveControlToDialogCoords`   | 103/170 | 110/170 | +7 | No (slightly worse) |

**Conclusion: the /d2 lever is real but cannot be adopted as a global
baseline.** Applying it across the whole manifest costs 41–126 row
regressions while improving only one of the five tested backlog rows
(by 3 bytes, still not byte-matched). The existing VC4.0 + /O1 default
remains correct as the global baseline.

`/d2norecy /d2noimmreg` therefore graduates from "potential global
upgrade" to "narrow per-function tool, useful only when:
1. A specific function is already on a non-matching scaffold (so any
   change is upside).
2. The function is on its own dedicated source file or in
   `_exact/generated/` so the /d2 flags can be applied selectively
   without affecting peers.
3. A targeted trial actually shows improvement (most don't)."

The harness extension (`-ExtraC2Flags`) and sweep driver
(`tools/otmatch/sweep-c2-flags.ps1`) remain useful infrastructure for
any future per-function trial.

## Reproducing this evaluation

```powershell
$canaries = @(
  [pscustomobject]@{ Name="OtRunWildFruitEvent"; OriginalRva=0x16b90; Size=189; SymbolContains="OtRunWildFruitEvent_00416b90_RealCpp" },
  [pscustomobject]@{ Name="OtRecomputeTrailTravelMetrics"; OriginalRva=0x2ddc0; Size=192; SymbolContains="OtRecomputeTrailTravelMetrics_0042ddc0_RealCpp" },
  [pscustomobject]@{ Name="OtRollHuntTargetSpawnChance"; OriginalRva=0x128c0; Size=258; SymbolContains="OtRollHuntTargetSpawnChance_004128c0_RealCpp" }
)
& "tools\otmatch\canary-toolchain-comparison.ps1" -Canaries $canaries -OptimizationFlags @("/O2")
```

The harness compiles `c:\tmp\canary_toolchain_eval.cpp` once per
`-ToolchainRoots` entry, links a tiny DLL per toolchain, and emits a grid
of diff counts. Add a fourth root to test additional patch levels
(VC2.x, VC4.0a, etc.) without code changes.
