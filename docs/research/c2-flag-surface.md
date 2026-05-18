# C2 backend flag surface — strings sweep of VC4's c2.exe

Date: 2026-05-11

## Background

Microsoft Visual C++ 4.0 splits compilation across `cl.exe` (front-end), `c1.exe` /
`c1xx.exe` (parser), and `c2.exe` (codegen back-end). `cl.exe /d2<flag>` passes
`<flag>` directly to `c2.exe`. Modern MSVC catalogs this surface (Geoff Chappell);
no VC4-era catalog exists.

This document is the result of running `strings` against `C:\MSDEV\BIN\C2.EXE` and
filtering for flag-shaped tokens.

## Source-file evidence inside c2.exe

The binary embeds its own source-file paths:
- `\school.tp3\test\c10\src\P2\386\sched.c`
- `\school.tp3\test\c10\src\P2\386\schedp5u.c`

`P2/386` is the Pentium scheduler module. `schedp5u.c` is the P5 (original
Pentium) U/V-pipe pairing scheduler. Confirms what `docs/research/vc4-codegen-heuristics.md`
inferred: the scheduler is tuned for the 1995 Pentium pipeline.

## Discovered flags (via strings sweep)

All discovered as bare `-flag` tokens; pass via `cl.exe /d2<flag>`.

| Flag | Likely meaning | Status |
|---|---|---|
| `-sched#` | Scheduler with cost arg | Numerical arg syntax unclear |
| `-nosched` | Disable scheduler | Tested: REGRESSES all residuals |
| `-nojsched` | Disable jump scheduler | Untested |
| `-norecy` | Disable register recycling | **Tested: shrank OtDrawTrailMapProgressSegment 15→12** |
| `-cost#` | Per-instruction cost model | Numerical arg syntax unclear |
| `-isize#` | Instruction size threshold | Numerical arg syntax unclear |
| `-forcerisc` | RISC-style codegen | Tested per-file: no improvement |
| `-norisc` | Disable RISC style | Untested |
| `-noimmreg` | No immediate-register opt | Tested per-file: no change |
| `-noalign` | No code alignment | Untested |
| `-nojmp` | No jump opt | Untested |
| `-nolock` | No `lock` prefix opt | Untested |
| `-norange` | Disable range tracking | Untested |
| `-nofrange` | Disable float range tracking | Untested |
| `-nofreg` | Disable float reg opt | Tested per-file: no change |
| `-nofpeep` | Disable peephole | Untested |
| `-nospl` | Disable spill | Tested per-file: no change |
| `-nostack` | Disable stack opt | Untested |
| `-noforder` | Disable operand ordering | Untested |
| `-nogen` | Disable codegen pass | Likely fatal |
| `-nocombine` | Disable inst combine | Untested |
| `-noblend` | Disable blend opt | Untested |
| `-nodouble` | Disable double-prec | Untested |
| `-bzalign` | Block-zero align | Untested |
| `-cbstring` | C string compile flag | Untested |
| `-defaultlib:` | Default library | Linker pass-through |
| `-export:` | Export symbol | Linker pass-through |
| `-ehopt` / `-noehopt` | EH optimization | Untested |
| `-Brepro` | Reproducible build | Untested |
| `-QIfdiv-` | Disable Pentium FDIV workaround | Untested |
| `-unroll` | Loop unrolling | Untested |

## Practical takeaways

1. **Per-file flag application is essential.** Global flags break matched
   siblings. The `build-match-candidates.ps1` per-file injection block (added
   2026-05-11) is the right model — add a `like` clause for each TU that
   benefits from a specific `/d2` flag.

2. **`/d2norecy` and `/d2norisc` are the only flags that move any residual.**
   Both improved `OtDrawTrailMapProgressSegment` from 15/86 to 12/86 (3 bytes
   better, identical effect — they appear to be aliases or have overlapping
   semantics). All flag combinations explored (norecy+norisc, norecy+noforder,
   norecy+nocombine, norecy+nofpeep, norisc+noimmreg, norecy+noimmreg, etc.)
   stay at 12/86. The 4 remaining bytes are register-choice operand encodings
   (EAX vs EDX modrm + push opcode) that no `/d2` flag has shifted.

3. **Comprehensive sweep results (2026-05-11):** all 21 single flags tested
   on each of the 5 residual TUs:

   | Residual | Baseline | Best `/d2` flag | Improved diff | Notes |
   |---|---:|---|---:|---|
   | `OtDrawTrailMapProgressSegment` | 15/86 | `/d2norecy` or `/d2norisc` | **12/86** | 4 register-choice bytes remain |
   | `OtUpdateLabeledBitmapDisplay` | 28/99 | (none) | 28/99 | `/d2norecy` regresses to 85; all other flags no-op |
   | `OtFinalizeRiverCrossingChoice` | 94/111 | (none) | 94/111 | Structural source-pattern issue, no flag helps |
   | `OtDestroyTrailGameDialogOwnedResources` | 43/154 | (none) | 43/154 | Schedule wall, no flag helps |
   | `OtLoadTrailEventDescriptor` | 68/95 | (none) | 68/95 | `/d2norecy` regresses to 71 |

4. **`/d2noblend` consistently regresses by ~12-14 bytes** across all TUs
   tested. Avoid.

5. **`/d2noimmreg` causes 2 regressions** when applied to `scene_state.cpp`
   and 4 when applied to `semantic_40pct_promotions.cpp` (the second is from
   sibling matched functions). Not universally safe.

6. **Numerical-arg flag syntax cracked (2026-05-11):** `/d2sched<N>`,
   `/d2cost<N>`, `/d2isize<N>` — no separator, just append the integer. The
   `#` in the strings dump is a placeholder/wildcard.
   - `/d2sched0` and `/d2sched5` produce baseline codegen (suggests 5 is the
     default cost).
   - `/d2sched1, 2, 10, 100` all produce identical alt codegen that
     **regresses every residual tested** (OtDrawTrailMapProgressSegment
     15→50, OtUpdateLabeledBitmapDisplay 28→50, OtDestroyTrailGameDialogOwnedResources
     43→45 with 3 sibling regressions).
   - `/d2cost<N>` for N=1..100 are all no-ops at baseline.
   - `/d2isize<N>` for N=0 fails the build; N=1,2 are baseline; N=5+
     dramatically inlines or expands, regressing all tested residuals.
   - **None of the numerical-arg flags unstick any residual.**

7. **Final conclusion for the `/d2` flag surface (2026-05-11):** sweeping
   all 21 single flags + 12 multi-flag combinations + 12 numerical-arg
   variants across all 5 residual TUs (≈225 build/diff cycles total) moves
   exactly **one** residual by **three bytes** (OtDrawTrailMapProgressSegment
   15→12 via `/d2norecy` or `/d2norisc`), and that improvement still leaves
   4 register-encoding bytes outside any defensible mask. The walls are
   deeper than the C2 backend's exposed lever space. No closure achievable
   via `/d2` flags alone.

## How to spike a new flag

1. Edit `tools/otmatch/build-match-candidates.ps1`:
   ```powershell
   if ($sourceFile.FullName -like "*\src\otwin\<subdir>\<file>.cpp") {
       $compileArgs += "/d2<flag>"
   }
   ```
2. Build: `tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40 -DefaultOptimization /Od -SemanticOptimization /O1`
3. Verify the global match still passes: `tools\otmatch\match-functions.ps1 ... -SummaryOnly` (expect `856/856`).
4. Diff the targeted residual: `tools\otmatch\diff-symbol-bytes.ps1 ...`. If
   residual improved AND no other functions regressed, keep the flag.
5. If a sibling regressed, the flag can't be applied to that TU. Try moving
   the residual function to its own TU.
