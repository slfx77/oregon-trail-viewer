# Recovery Session Playbook

## Purpose

This playbook keeps five-point decompilation sessions focused on semantic C++
recovery. It separates compiler-shaping work from verifier, linker, asset, and
repository maintenance so elapsed time and instruction progress remain
meaningful.

The non-negotiable source policy remains unchanged:

- original binaries and extracted resources remain local ignored inputs and
  are never committed;
- Visual C++ 4.0-compatible C++ only;
- no inline assembly, naked functions, `_emit`, or embedded instruction bytes;
- no `volatile`, dead operations, fake dependencies, translation-unit entropy,
  or widened masks used only to influence code generation;
- only validated address operands may be masked; and
- only Product-reachable C++ or genuine toolchain-library rows receive progress
  credit.

## Measure the right time

Record these separately for every session:

- **wall time:** start-to-finish elapsed time seen by the user;
- **active recovery time:** time spent understanding or shaping candidate C++;
- **tool time:** build, matcher, audit, link, and test duration; and
- **aggregate agent time:** summed execution time across parallel workers.

Aggregate agent time can exceed wall time and is not a labor or latency metric.
The recovery-wave ledger is the machine-readable source for gate/tool time.
Record session wall time, active recovery time, and aggregate agent time
separately in the checkpoint report; do not copy an aggregate goal counter as
user-visible elapsed time.

## Session boundaries

A percentage session starts from a clean committed checkpoint with a fresh
baseline. Changes to matcher semantics, coverage policy, Product reachability,
or PE comparison belong in a separate tooling commit before or after the
session. A correctness defect that blocks recovery is the only exception, and
it must be fixed and committed before source recovery resumes.

Do not combine these activities with a percentage push:

- verifier schema or mask-policy changes;
- broad Product dependency or source-tier reclassification;
- original-asset or repository-history cleanup;
- executable layout experiments; or
- unrelated Viewer or host-tool feature work.

## Session phases

### 1. Baseline

Run one clean candidate build and the complete matcher. An executed baseline
refuses a dirty worktree, so commit the tooling checkpoint first. Record the
accepted/WIP split, instruction score, mask audit, Product audit, and strict
Product EXE/DLL links. Store it under the session's `baseline` checkpoint. Do
not start worker lanes if the baseline regresses.

### 2. Portfolio

Generate a ranked dashboard from every `expected_status=wip` row. Rank by
instruction value, closure confidence, and expected effort rather than by row
count or raw byte residual alone. The dashboard must consume the baseline's
hash-bound metrics summary; it does not independently reinterpret accepted
coverage or Product/mask policy.

Plan at least 150% of the required instruction gain. At the 50.21% checkpoint,
55% requires 3,092 instructions, so the initial portfolio must contain at least
4,638 instructions. Every worker receives a primary candidate and an alternate
before editing begins.

Portfolio generation fails if the viable, unfrozen queue cannot supply that
target. Keep the emitted shortfall dashboard as a planning diagnostic, but do
not begin the percentage push until the portfolio is replenished or the session
scope is explicitly reconsidered.

The normal policy is a five-point step and a multiplier of at least 1.5. An
explicit instruction target may raise, but not lower, the automatic floor.
`-AllowNonstandardPortfolioPolicy` is the diagnostic-only escape hatch for a
different step, a lower multiplier, or an undersized explicit target;
`-AllowPortfolioShortfall` merely allows reporting an underfilled portfolio and
does not redefine the target.

Exclude frozen lanes unless their recorded revisit condition has been met.
Tiny lifecycle/EH fragments may be accepted when they fall out naturally from
authentic Product ownership, but they are not primary instruction-cadence
targets.

### 3. Fast shaping loop

Keep each partial candidate in an isolated TU. Rebuild only the changed TU and
reuse verified objects for the remainder of the candidate graph. Use the
one-symbol byte/disassembly diff for every variant; the complete matcher is not
an inner-loop tool.

Object reuse is content-addressed over the source/include closure, effective
compiler options, relevant toolchain binaries, link inputs, and output hashes.
`-ChangedSource` forces the named TU but never exempts unlisted files from
normal content invalidation. `-Rebuild` bypasses reuse, recompiles/relinks the
complete graph, and refreshes cache/state entries without deleting the shared
cache. `-CleanObjectCache` deletes only a marker-owned cache and implies that
rebuild; `-DisableIncrementalCache` bypasses reuse/publication without deleting
anything. Candidate output must be below a Git-ignored repository `a/` or
`artifacts/` root and cannot traverse an existing reparse point.

Workers do not edit the manifest, shared backlog, Product source list, or
checkpoint documents. The main integrator serializes promotions after reviewing
source readability, masks, and dependencies.

### 4. Promotion waves

Integrate closed candidates in two or three internal waves. For the 55% session,
review near approximately +1,000 and +2,000 accepted instructions. These are
small commits and regression boundaries, not additional user-facing percentage
milestones.

Each promotion wave runs:

- incremental candidate build;
- focused diffs for changed rows;
- complete manifest matcher;
- strict mask audit and progress report;
- Product source audit; and
- strict Product EXE/DLL links.

An executed promotion wave must descend from a passed baseline in the same
session. Its gate-semantics hash must still match, its manifest identity
universe and metrics denominator must remain fixed, and its accepted identity
set/instruction total cannot regress relative to either the baseline or latest
passed ancestral checkpoint.

### 5. Final checkpoint

At or above the five-point threshold, run the final gate once:

- clean candidate build and complete matcher;
- strict mask audit and policy metrics;
- Product source audit and strict EXE/DLL links;
- whole-PE comparisons;
- matcher, metrics, cache, queue, and wave-orchestration contract tests;
- CMake/CTest and Viewer tests;
- asset, staged-path, conflict-marker, and `git diff HEAD --check` audits; and
- checkpoint documentation and a clean commit.

The final automation must receive the requested instruction percentage as an
explicit minimum. A green test suite below that threshold is not a completed
five-point checkpoint.

## Gate matrix

| Gate | Per variant | Promotion wave | Final checkpoint |
|---|---:|---:|---:|
| Changed-TU compile/link | yes | yes | clean rebuild |
| One-symbol byte/disassembly diff | yes | changed rows | as needed |
| Complete manifest matcher | no | yes | yes |
| Mask audit and policy metrics | no | yes | yes |
| Product audit/link | no | yes | yes |
| Whole-PE comparison | no | no | yes |
| Host and Viewer test suites | no | no | yes |
| Asset/worktree/staged audit | no | commit boundary | yes |

## Stop-loss and frozen lanes

Stop a candidate when either condition is reached without reducing the
structural residual:

- 30–45 minutes of focused recovery; or
- eight meaningfully different, policy-clean source variants.

Do not count spelling-only permutations as meaningful variants. Before freezing
a lane, record:

- best clean source and compiler flags;
- original/candidate size and instruction counts;
- validated address operands;
- exact hard offsets and disassembly difference;
- variants already attempted; and
- a concrete revisit condition, such as new type/layout, ABI, call-context, or
  original-source evidence.

The `frozen-wip.csv` entry also records `freeze_date`, diagnostic note, reason,
and revisit condition, then binds that record to evidence/source paths and
SHA-256 hashes, the baseline original hash, the schema-3 mask-aware
per-function candidate hash (`baseline_candidate_function_sha256`),
`strict-linked` hard-difference and compared-byte counts, and at least eight
meaningful variants. `baseline_candidate_sha256` is historical whole-file
provenance/diagnostic context only; promotions elsewhere may change it. The
scanner fails closed when a stable binding or strict residual drifts, or when
the verifier now marks the row promotion-ready. Review and
deliberately refresh or unfreeze the entry. A row with fewer than eight
variants may stay in the ledger as `frozen=false`, but the variant-count
stop-loss does not justify freezing it.

Being one or three bytes away is not itself a revisit condition. A deterministic
VC4 register-allocation or scheduling plateau remains frozen until new evidence
changes the hypothesis.

## Parallel work

Use parallel workers for disjoint dossiers or isolated TUs. Each lane has one
primary and one alternate candidate. Workers use separate stable output
directories seeded from the same clean baseline; they never share a mutable
candidate directory or promote rows independently.

Dossier analysis and builds against an unchanged source graph may run in
parallel. A source-shape plan that temporarily rewrites a TU holds the exclusive
candidate-graph lock through build, focused diff, source restoration, and the
restoration build. Those mutation windows are deliberately serialized so one
lane cannot measure a candidate containing another lane's temporary variant.

The main integrator owns:

- manifest/status/mask changes;
- Product source-list changes;
- full verification and regression review;
- shared documentation; and
- commits.

## Artifact retention

Use one stable session directory, an explicitly named checkpoint directory
(`baseline`, `wave-1000`, `wave-2000`, `final`), and one stable directory per
lane. Reuse lane directories across variants so object caches remain effective.
Do not create a new timestamped full-build directory for every trial.

Retain only:

- the clean session baseline;
- accepted promotion-wave results;
- the final checkpoint results; and
- concise failed-lane dossiers containing the best source and residual.

Scratch objects, maps, binaries, and duplicate full result CSVs are regenerable
and remain ignored. Existing historical artifacts are not deleted implicitly;
cleanup is a separate, explicit operation.

The session ledger and metrics summary are each atomically replaced files. The
WIP dashboard CSV and Markdown are also replaced atomically one file at a time;
the two-file dashboard is not a transactional pair, so a write/process failure
can leave versions from different runs. The deliberate portfolio-shortfall
failure happens after both files are written and retains them as diagnostics.
Checkpoint, candidate, dashboard, and metrics-summary destinations must be
Git-ignored `a/` or `artifacts/` paths with no existing reparse-point ancestor.

## Machine-readable boundaries

An exclusive per-session lock serializes ledger/checkpoint updates. The
schema-3 ledger records commands, logs, durations, Git state, and hashes for the
gate scripts/runner, originals and metrics, manifest/Product list, VC4
`BIN`/`INCLUDE`/`LIB` and available ATL/MFC payload trees, and the ignored
Product-resource tree. Promotion/final runs require the clean baseline commit
to be an ancestor of current `HEAD` and reject changed gate semantics. Before
an executed run may pass, it must reproduce its starting HEAD plus worktree,
index, and untracked-file content snapshot, then recompute the same gate and
input hashes.

The schema-1 metrics summary binds the exact manifest, schema-3 verifier CSV,
mask-audit CSV, Product source list, Ghidra metric CSVs, and metrics reporter by
content hash. It records a deterministic accepted-identity set and accepted
instruction/body-byte totals plus the denominator identity/count/totals. This
is the evidence used at session boundaries: the orchestrator holds the
universe/denominator fixed and enforces accepted-identity and instruction
monotonicity, while retaining body-byte totals for the record. Console
percentages alone are not a checkpoint.

After validating a summary destination, the reporter deletes any previous
summary before report validation. It parses immutable in-memory byte snapshots
and rehashes every consumed input before atomic publication, so a later failure
cannot leave the previous green summary in place.

## Commit cadence

Commit the clean tooling baseline before recovery starts. During recovery,
commit each reviewed promotion wave after its full gate passes. The final
five-point checkpoint then contains only the last wave, final reports, and
documentation rather than an entire session's unrelated worktree history.

If a wave regresses, bisect or revert that wave without disturbing accepted
earlier waves. Never preserve a percentage by selecting an ASM oracle, fake
dependency, invalid mask, or recovery-only match.
