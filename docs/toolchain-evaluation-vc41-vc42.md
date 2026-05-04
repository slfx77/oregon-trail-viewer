# VC4.1 / VC4.2 Toolchain Evaluation — Results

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
