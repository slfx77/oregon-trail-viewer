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
accepted/WIP split, schema-4 verifier result, instruction score, mask audit,
Product audit, and strict Product EXE/DLL links. Store it under the session's
`baseline` checkpoint. Do not start worker lanes if the baseline regresses.

The candidate build consumes `tools/otmatch/vc4-tu-metadata.csv` for the small,
reviewed set of per-TU `/GX` and `/Oy-` exceptions. The build validates every
metadata row against the default candidate graph and includes the metadata hash
in focused-build and cache boundaries. Keep exceptions there instead of adding
source pragmas or broad session flags.

Regenerate Ghidra function metrics at every checkpoint. Each metric row carries
canonical sorted half-open RVA `body_ranges`. The reporter and WIP scanner
independently require the entry RVA to be owned, every range to stay inside the
function envelope, the range union to equal `body_bytes`, and all function
bodies in one program to be disjoint. The metrics summary binds the ownership
digest and total range count, preventing overlapping envelopes or a malformed
future export from silently double-counting instruction yield.

### 2. Portfolio

Generate a ranked dashboard from every `expected_status=wip` row. Rank by
instruction value, closure confidence, and expected effort rather than by row
count or raw byte residual alone. The dashboard must consume the baseline's
hash-bound metrics summary; it does not independently reinterpret accepted
coverage or Product/mask policy.

The first scan always emits deterministic schema-1 templates for two distinct
checkpoint-bound ledgers:

- the readiness ledger covers every WIP identity and defaults to
  `readiness=needs-implementation`, `dependency_state=incomplete`, and
  `template_default=true`; and
- the session-lane ledger records attempted-lane state, hypothesis, active/tool
  time, meaningful variant count, evidence/source hashes, and a
  `strict-linked` residual.

Both ledgers bind the manifest, verifier, metrics summary, candidate DLL/map,
and original EXE/DLL hashes. Review and fill the readiness ledger before normal
planning. Only a row with `readiness=ready` and `dependency_state=ready` is
eligible; every unresolved, blocked, non-policy, Product-unreachable,
zero-yield, frozen, paused, or closed row receives a zero queue score and an
exclusion reason. Replaying the conservative template therefore queues zero
work. `-AllowHeuristicReadiness` is an explicit compatibility diagnostic, not
permission to start a session without semantic/dependency review.

For a new clean checkpoint, run `carry-forward-recovery-ledgers.ps1` with the
prior dashboard/reviewed ledgers and the current dashboard/templates. It
reproduces a reviewed readiness decision only when row identity, size,
reachability, implementation kind, verifier/residual/yield, mask-aware function
content, and evidence still bind. It carries only paused/frozen/closed session
states whose source and evidence reproduce; active work never carries. Inspect
the JSON/Markdown audit and manually review every row left at the current
fail-closed template default. The output directory must be new and nonexistent:
all four artifacts publish by one directory rename, and overwriting an earlier
review with `-Force` is prohibited.

Plan at least 150% of the required instruction gain. At the 51.4349% checkpoint,
55% requires 2,300 instructions, so the initial portfolio must contain at least
3,450 instructions. Every worker receives a primary candidate and an alternate
before editing begins.

Portfolio generation also requires complete primary/alternate assignments and
fails if the viable queue cannot supply the instruction target. Keep the
emitted dashboard, assignment CSV, and seed templates as planning diagnostics,
but do not begin the percentage push until readiness is reviewed and the
portfolio is replenished or the session scope is explicitly reconsidered.
`-AllowIncompleteAssignments` and `-AllowPortfolioShortfall` retain diagnostic
output only; they do not make the queue session-ready.

The normal policy is a five-point step and a multiplier of at least 1.5. An
explicit instruction target may raise, but not lower, the automatic floor.
`-AllowNonstandardPortfolioPolicy` is the diagnostic-only escape hatch for a
different step, a lower multiplier, or an undersized explicit target;
`-AllowPortfolioShortfall` merely allows reporting an underfilled portfolio and
does not redefine the target.

Refresh the portfolio after every promotion boundary with
`refresh-recovery-session.ps1`. It regenerates the verifier, mask audit,
metrics, and residual dashboard from the current manifest and candidate graph.
A frozen identity that became `match` retires from the active freeze set only
when the current schema-4 verifier also passes it; other drift remains
fail-closed.

For a single autonomous worker, pass `-SerialPortfolio` to produce a ranked
queue plus reserves without artificial primary/alternate pairs. Readiness,
dependency, frozen-lane, Product, policy, and portfolio-size gates remain
unchanged. Queue scoring also applies a near-closure factor from the current
hard matched fraction, keeping raw instruction yield from dominating
structurally closer candidates.

Exclude frozen lanes unless their recorded revisit condition has been met.
Tiny lifecycle/EH fragments may be accepted when they fall out naturally from
authentic Product ownership, but they are not primary instruction-cadence
targets.

### 3. Fast shaping loop

Generate a hash-bound function dossier before editing. The repository dossier
generator resolves the exact program/name identity and gathers the schema-4
verifier row, metrics/mask state, Product reachability, effective TU flags,
candidate sources, Ghidra anchors and direct-call hints, prior notes, and
frozen/session/readiness state. Its generated schema-1 JSON is a fail-closed
template, not a match result: the `promotion_review` starts pending. After a
candidate closes, regenerate it against the current accepted result and finish
every checklist item in a reviewed JSON copy. Bind the exact source path/hash,
reviewer/time, nonblank semantic/type-layout/ABI/mask notes, and an exact
disposition of every warning. Its nested original PE, candidate PE, and map
path/hash/length provenance must remain current. The Markdown rendering is for
humans and never substitutes for the reviewed JSON, focused evidence, or match.

Keep each partial candidate in an isolated TU. Batch four to eight meaningful,
policy-clean hypotheses so candidate setup and restoration are amortized; never
pad a batch with spelling-only permutations. Put those variants in a schema-1
variant spec, then generate the executable plan with
`new-source-shape-plan.ps1`. The generator resolves the exact manifest identity
and binds its own hash, the manifest/row, source bytes, candidate object, and
one-occurrence replacement anchors. The plan identifies `program`, exact
manifest `name`, `checkpointId`, and `priorBoundaryRunId`; every promotion
candidate records a nonblank hypothesis and `meaningful=true`.

Run the generated plan with `invoke-source-shape-variants.ps1`. After taking
the exclusive candidate-graph lock, the runner automatically repeats generated
plan preflight before deleting previous evidence or starting a build. Any
generator, manifest, source, or anchor drift fails closed and requires a newly
generated plan. It then validates the candidate graph and compiles exactly the
changed TU, reuses verified untouched objects, and relinks only the main
candidate per trial. Interactive output deliberately shows a compact status,
residual, hash, and timing record. The checkpointed diagnostic CSV remains the
complete record, including hypothesis, resolved symbol/RVA, and raw/mask-aware
hard offset lists. Beside it, the runner emits a schema-1 `*.evidence.json` file
(derived from the CSV path by default) with current script provenance and
identity/checkpoint/source bindings. The complete matcher is not an inner-loop
tool.

The focused runner holds the exclusive candidate-graph lock throughout its
temporary source changes. At the boundary it restores the original source bytes,
runs a non-trusting focused rebuild, and requires the exact focused-object hash
plus canonical candidate DLL/map content to reproduce the initial validated
baseline. Canonicalization ignores only documented VC4 linker timestamp fields
and the three reserved bytes of validated `IMAGE_DEBUG_MISC` records.
Promotion accepts only the runner JSON whose selected meaningful,
nonblank-hypothesis trial has zero hard residual and whose non-trusting
source/object/candidate/map restoration passed; the CSV and generic JSON are
diagnostic only. Its elapsed and no-improvement stop-losses default to 45
minutes and eight meaningful variants. Separate latency stop-losses end the
batch after the first focused build over 15 seconds or focused diff over 30
seconds. That completed trial and the mandatory restoration are retained. The
evidence JSON records focused setup, baseline diff, variant loop, per-trial
tool/wall, restoration, runner elapsed, and stop-reason telemetry; it does not
measure manual review or dossier preparation.
`-NoRestoreBuild` is diagnostic only; do not use it for evidence or promotion.

Use `-Exploration` for diagnostic hypothesis batches. Exploration retains the
graph lock, focused measurements, exact source restoration, and non-trusting
restoration build, but emits `promotion_eligible=false`. Reproduce any
zero-hard-residual spelling in normal mode before promotion. Periodically run
`export-source-shape-patterns.ps1` to collect successful hypotheses,
unsuccessful batches, and stop reasons from retained evidence.

Use one stable `-WarmBaselineProofPath` per lane boundary. If that ignored
`.json` is absent, the runner performs the cold normal seed plus two fixed-point
relinks and publishes the proof only after successful non-trusting restoration.
If it exists, every source/configuration/graph/output/runner/build/original
binding must still agree; the runner then performs one non-trusting focused
setup validation.
A corrupt or stale proof fails closed rather than silently taking the cold path.
After an intentional retained-source or configuration change, archive/remove
the old proof or use a new path, then let the next cold run publish its
replacement. Omitting the parameter disables proof reuse and publication. The
proof is acceleration state, not promotion evidence.

The final 2026-07-17 real-VC4 timing probe over the 523-TU candidate graph
measured 32.21 seconds for the one-time normal seed plus two fixed-point
relinks, 3.295 seconds for one hypothesis (2.876 seconds to compile/relink and
0.418 seconds to diff), and 4.866 seconds for the mandatory non-trusting
restoration. The complete one-variant smoke took 41.9 seconds; a cold rebuild
after tooling changes measured 78.57 seconds. Historical slow diffs have also
reached 15-26 seconds while focused builds remained healthy. The runner
therefore defaults to a 15-second build budget and a separate 30-second diff
budget. Exceeding either stops the batch after one durable measurement without
misclassifying the known diff tail as an object-cache regression.

The asset-free warm-baseline contract separately measured setup call count:
three calls for the cold seed/fixed-point path versus one call for a valid warm
proof, a two-call (67%) reduction before trial compilation. This is a call-count
contract, not a replacement for the real-VC4 timing probe.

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

When a manifest mask is present, pass it to the focused byte diff so raw and
hard residuals remain visible. This is telemetry, not the acceptance oracle.
The full schema-4 matcher requires every masked range to cover complete paired
operands at the same offsets with the same kinds in original and candidate
bytes, and rel32 targets must land in executable sections. It also preserves
original HIGHLOW import identity. It does not prove non-import HIGHLOW/data
target identity or compare non-import rel32 target identity; review those
targets explicitly from the dossier/disassembly. The original-side mask audit
remains independently required.

When instruction scheduling or address operands are difficult to localize, run
`diff-symbol-disasm.ps1 -ResultsJsonPath <ignored-lane-path>.json -SummaryOnly`.
The JSON preserves input hashes, the raw child diff/offsets, instructions,
alignment, and structural mismatch islands. It is diagnostic evidence with zero
acceptance credit: `diff-symbol-bytes.ps1` remains the authoritative raw focused
comparison and schema-4 `match-functions.ps1` remains the full acceptance
authority.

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

Every promotion wave supplies a positive `-MinimumInstructionGain`; the
orchestrator measures it against the latest passed ancestral boundary after the
metrics step. If the accepted set gains identities, a repository-relative
schema-1 promotion-evidence JSON file is mandatory. Its identity set must
exactly equal that delta. Each entry binds by SHA-256 a generated dossier, the
reviewed source under `src/`, and a schema-1 focused `*.evidence.json`. This is
normally the current source-shape runner's artifact. A manifest-only Product
reanchor instead uses `otwin-product-reanchor-evidence` and must be the sole
entry in its promotion document; it cannot be mixed with source-shape evidence
or another reanchor. The dossier must be a reviewed schema-1 JSON that binds the
current accepted pure-C++ row, completed checklist, passed `promotion_review`,
exact warning disposition, current source/Product/TU state, and current nested
original/candidate/map provenance. A source-shape artifact must bind this
identity/checkpoint/prior boundary/source and dossier symbol, a meaningful
zero-hard trial, and passing non-trusting restoration. A Product-reanchor
artifact instead requires an unchanged Product-listed TU, a prior boundary
whose start and end bind the same clean commit, and a clean current worktree at
the committed one-row promotion. Its whole half-open candidate byte range
`[base+offset, base+offset+size)` must remain before the next public in the
qualified Product object's VC4 map interval; the orchestrator independently
recomputes that containment from both the evidence-build map and the promotion
checkpoint's metrics-bound schema-4 map/result during validation and at the
execution end boundary. The outer entry still
records `semantic_review_passed`, `type_review_passed`, `abi_review_passed`, and
`mask_review_passed` as true; those required booleans do not replace the
structured dossier review. The schema-4 recovery-wave ledger records the
measured delta and evidence bindings and revalidates them at execution end.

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
five-point checkpoint. Unlike a promotion wave, a final run may leave
`-MinimumInstructionGain` at zero. Any newly accepted identity still requires
the same exact promotion evidence as an internal wave.

## Gate matrix

| Gate | Per variant | Promotion wave | Final checkpoint |
|---|---:|---:|---:|
| Changed-TU compile/link | yes | yes | clean rebuild |
| One-symbol byte/disassembly diff | yes | changed rows | as needed |
| Dossier and semantic/type/ABI/mask review | before editing | bound for new identities | bound for new identities |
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
SHA-256 hashes, the baseline original hash, the schema-4 mask-aware
per-function candidate hash (`baseline_candidate_function_sha256`), the
map-resolved candidate object name and raw object hash
(`baseline_candidate_object` and
`baseline_candidate_object_sha256`), `strict-linked` hard-difference and
compared-byte counts, and at least eight meaningful variants. The object hash,
source hash, original hash, and compared-byte mask coverage are the stable
freeze gates. VC4 emits the recovery objects deterministically, while
unrelated link-layout changes can alter an unmasked linked address operand
without changing the object; that can change both the linked function hash and
the number of differing linked bytes. `baseline_candidate_sha256`,
`baseline_candidate_function_sha256`, and `hard_diff_count` therefore remain
visible historical provenance diagnostics rather than freeze gates. A changed
object, source, original, or compared-byte count still fails closed, as does a
verifier result that is now promotion-ready. Review and deliberately refresh
or unfreeze the entry. A row with fewer than eight variants may stay in the
ledger as `frozen=false`, but the variant-count stop-loss does not justify
freezing it.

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
restoration focused validation/relink. Those mutation windows are deliberately
serialized so one lane cannot measure a candidate containing another lane's
temporary variant.

Inspect a wait with
`tools\otmatch\get-candidate-graph-lock-status.ps1` (add `-AsJson` for machine
output). It reports lock state, owner/PID, active plan when recoverable, and
process age without changing the lock. The lock file can persist while no handle
is held, so do not delete it or infer ownership from its presence.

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
- the final checkpoint results;
- concise failed-lane dossiers containing the best source and residual; and
- reviewed readiness/session ledgers, diagnostic focused result CSVs, and
  promotion dossier/focused `*.evidence.json` artifacts needed to reproduce
  accepted wave decisions.

Retain a warm-baseline proof only while its exact lane boundary remains useful;
it and instruction-shape JSON are ignored diagnostic/acceleration artifacts and
are not promotion evidence. The focused CSV retains more detail than the compact
runner console and should accompany any failed-lane analysis that cites exact
offsets or timings.

Scratch objects, maps, binaries, and duplicate full result CSVs are regenerable
and remain ignored. Existing historical artifacts are not deleted implicitly;
cleanup is a separate, explicit operation.

The recovery-wave ledger and metrics summary are each atomically replaced
files. The WIP dashboard CSV, Markdown, assignments, and ledger templates are
also replaced atomically one file at a time; the group is not a transactional
unit, so a write/process failure can leave versions from different runs. The
deliberate readiness, assignment, or portfolio-shortfall failure happens after
diagnostics and templates are written. Checkpoint, candidate, dashboard,
dossier, focused-result, evidence, and metrics-summary destinations must be
Git-ignored `a/` or `artifacts/` paths with no existing reparse-point ancestor.

## Machine-readable boundaries

An exclusive per-session lock serializes ledger/checkpoint updates. The
schema-4 recovery-wave ledger records commands, logs, durations, Git state,
promotion deltas/evidence, and hashes for the gate scripts/runner, originals
and metrics, manifest/Product list, VC4
`BIN`/`INCLUDE`/`LIB` and available ATL/MFC payload trees, and the ignored
Product-resource tree. Promotion/final runs require the clean baseline commit
to be an ancestor of current `HEAD` and reject changed gate semantics. Before
an executed run may pass, it must reproduce its starting HEAD plus worktree,
index, and untracked-file content snapshot, then recompute the same gate and
input hashes.

The schema-2 metrics summary binds the exact manifest, schema-4 verifier CSV,
mask-audit CSV, Product source list, Ghidra metric CSVs, and metrics reporter by
content hash. It records a deterministic accepted-identity set and accepted
instruction/body-byte totals plus the denominator identity/count/totals. This
is the evidence used at session boundaries: the orchestrator holds the
universe/denominator fixed and enforces accepted-identity and instruction
monotonicity, while retaining body-byte totals for the record. Console
percentages alone are not a checkpoint.

The verifier's schema-4 masked result is deliberately narrower than semantic
target proof: paired operand shape and original HIGHLOW import identity are
machine-checked, while non-import data/rel32 target identity remains
provisional until reviewed. Record that review in the dossier's completed
checklist and passed `promotion_review`; the promotion gate verifies that
structured review, its warning disposition and current nested binary/map
provenance, plus either the current runner's schema-1 focused artifact or the
one-row schema-1 Product-reanchor artifact, instead of treating a mask-only
pass or generic result file as self-explanatory.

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
