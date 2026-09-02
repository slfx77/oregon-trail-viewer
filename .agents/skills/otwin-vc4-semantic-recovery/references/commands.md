# Commands

Run these from the repository root.

## Baseline Build

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -TuMetadataPath tools\otmatch\vc4-tu-metadata.csv `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -Rebuild
```

`-Rebuild` bypasses object and link reuse for this invocation, recompiles the
complete candidate graph, and refreshes cache/state entries; it does not delete
the shared cache. Use this for baseline and final gates. `-OutputDirectory`
must be beneath a Git-ignored repository `a/` or `artifacts/` root and may not
traverse an existing reparse point.

`tools/otmatch/vc4-tu-metadata.csv` is the centralized source of reviewed
per-TU `/GX` and `/Oy-` exceptions. Each row must name an existing
`src/otwin/**/*.cpp` in the default candidate graph and include a reason. Its
hash participates in the focused-build context and recovery gate, while each
row's flags participate in that TU's object-cache fingerprint. Do not replace
it with scattered pragmas or broad `-ExtraCompileFlags` exceptions.

Subsequent lane builds are content-addressed. Force the edited TU while still
allowing every other source/header/flag/toolchain change to invalidate normally:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -TuMetadataPath tools\otmatch\vc4-tu-metadata.csv `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ChangedSource src\otwin\<subsystem>\<candidate>.cpp
```

`-ChangedSource` must name a TU in the candidate graph. It forces that TU even
when its content key is unchanged, while every other TU still invalidates from
its source/include closure, effective flags/environment, and toolchain content.
Linking is skipped only when the ordered link inputs and every recorded output
hash still agree.

Use `-CleanObjectCache` only for an intentional reset: it removes a
marker-owned repository cache and implies a rebuild. `-DisableIncrementalCache`
bypasses both object/link reuse and publication without deleting the cache. Run
the asset-free cache/variant contract with
`tools\otmatch\test-build-cache-contract.ps1`.

## Full Manifest Match

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateLcmtPath artifacts\otmatch\vc40\otwin-match-candidates-lcmt.dll `
  -CandidateLcmtMapPath artifacts\otmatch\vc40\otwin-match-candidates-lcmt.map `
  -CandidateDllcrtPath artifacts\otmatch\vc40\otwin-match-candidates-dllcrt.dll `
  -CandidateDllcrtMapPath artifacts\otmatch\vc40\otwin-match-candidates-dllcrt.map `
  -ResultsCsvPath artifacts\otmatch\vc40\function-match-results.csv `
  -SummaryOnly
```

Expected active baseline: `726` pass, `130` allowed WIP, and one uncredited
promotion-ready WIP, with zero regressions or verifier errors. The command exits zero
because every mismatch is explicitly declared `expected_status=wip`; it exits
nonzero if a row expected to match regresses. All passing rows are either
`implementation_kind=cpp` or `implementation_kind=toolchain-lib`; no ASM row
receives progress credit. This baseline is 32,383/64,499 instructions, or
50.21% provisional policy-compliant masked instruction coverage.

The result CSV uses schema version 4 and binds every row to SHA-256 hashes of
the manifest, original PE, selected candidate PE, and candidate map. Re-run the
matcher after any build or manifest change. The metrics reporter checks those
hashes against the files currently on disk and rejects stale results.

For masked rows, schema 4 also requires complete operands at matching function
offsets with the same kind in the original and candidate. It validates
original-side HIGHLOW import identity when the original target is an import.
Non-import HIGHLOW/data target identity and non-import rel32 target identity are
not proven by this check; they remain dossier/disassembly review items.

## One-Symbol Diff

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x<rva> -Size <size> `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateSymbol _SymbolName `
  -Mask "<manifest mask, if any>" `
  -DumpHex
```

Omit `-Mask` for an unmasked row. With a mask, the command reports raw and hard
difference counts, compared bytes, and hard offsets. This is focused telemetry;
it does not perform the schema-4 paired-operand/import checks and therefore
cannot replace `match-functions.ps1`.

For fast full-manifest scoring, run `bash harness-match.sh`. It uses the pinned
decomp-harness revision and reports whole-program coverage against the Ghidra
inventory. Gate parity with:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\test-decomp-harness-parity.ps1
```

The schema-4 `match-functions.ps1`, mask audit, and metrics reporter remain the
acceptance authority; the harness CSV does not carry their full provenance,
Product-reachability, or mask-audit contract.

## One-Symbol Diff With Disassembly

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x<rva> -Size <size> `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateSymbol _SymbolName `
  -ResultsJsonPath artifacts\otmatch\sessions\55pct\lanes\<lane>\instruction-shape.json `
  -SummaryOnly
```

This runs the authoritative raw focused `diff-symbol-bytes.ps1` comparison and
adds `dumpbin /DISASM` instruction alignment and mismatch-island context for the
original PE range and candidate object symbol. `-ResultsJsonPath` preserves a
schema-1 diagnostic artifact with input hashes, raw offsets/child output,
instructions, alignment, and islands; `-SummaryOnly` affects only console
verbosity. Instruction-shape normalization grants no acceptance credit and
never changes the raw count. Keep schema-4 `match-functions.ps1` as the full
acceptance authority. Validate this contract with
`tools\otmatch\test-diff-symbol-disasm-contract.ps1`.

## Function Dossier

Generate one exact-identity dossier from the baseline checkpoint before editing:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\generate-function-dossier.ps1 `
  -FunctionName <FunctionName> -Program Oregon32.exe `
  -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv `
  -VerifierResultsPath artifacts\otmatch\sessions\55pct\checkpoints\baseline\vc40\function-match-results.csv `
  -ProgressMetricsSummaryPath artifacts\otmatch\sessions\55pct\checkpoints\baseline\vc40\progress-metrics-summary.json `
  -MaskAuditResultsPath artifacts\otmatch\sessions\55pct\checkpoints\baseline\vc40\mask-audit.csv `
  -FrozenWipPath tools\otmatch\frozen-wip.csv `
  -ExeProductSourceManifestPath tools\otmatch\vc4-exe-product-sources.txt `
  -TuMetadataPath tools\otmatch\vc4-tu-metadata.csv `
  -OutputDirectory artifacts\otmatch\sessions\55pct\dossiers
```

Use `-Program Oregon32.dll` for a DLL identity. Add
`-SessionLaneLedgerPath` and `-ReadinessLedgerPath` only for reviewed ledgers
bound to this checkpoint; do not pass untouched seed templates as evidence.
The generator publishes hash-bound schema-1 JSON and Markdown under an ignored,
non-reparse `a/` or `artifacts/` directory. It consumes text metadata only,
never original PE/resource bytes, and records verifier/mask state, source and
Product/TU context, Ghidra anchors/calls, prior notes, recovery state, warnings,
and a semantic/type/ABI/mask checklist. It is a planning/review artifact, not a
match result. Validate changes with
`tools\otmatch\test-function-dossier-contract.ps1`.

The generated JSON deliberately fails closed: its `promotion_review` is
`pending`, review booleans are false, and warning disposition is unresolved.
After a candidate closes, regenerate the dossier against the current accepted
schema-4 result and current metrics, original PE, candidate PE, and candidate
map. In a reviewed copy, finish every checklist entry (the mask-target item may
be `not-applicable` only for a maskless row), set `promotion_review.status` to
`passed`, bind the current source path/SHA-256, record reviewer/time and nonblank
semantic/type-layout/ABI/mask notes, and resolve exactly the generated warning
set. The JSON's current dossier-generator provenance and nested verifier
`original_file`, `candidate_file`, and `candidate_map` path/hash/length evidence
are rehashed by the promotion gate. The Markdown rendering cannot be promoted.

## Focused Source-Shape Variants

Prepare four to eight meaningful, policy-clean hypotheses per batch so setup and
restoration are amortized. Store only their schema-1 variant specification in
the ignored lane directory; do not hand-copy identity, RVA, size, mask, symbol,
or source hashes into the executable plan:

```json
{
  "schemaVersion": 1,
  "variants": [
    {
      "name": "typed-owner-before-count",
      "hypothesis": "The original local declaration order controls VC4 register allocation.",
      "meaningful": true,
      "replacements": [
        { "old": "<exact current text>", "new": "<policy-clean variant text>" }
      ]
    }
  ]
}
```

The snippet shows one entry for brevity; add three to seven independently
justified entries. Generate the plan against the exact current manifest and
source snapshot:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\new-source-shape-plan.ps1 `
  -Program Oregon32.exe `
  -FunctionName <exact-manifest-function-name> `
  -SourcePath src\otwin\<subsystem>\<candidate>.cpp `
  -CheckpointId wave-1000 `
  -PriorBoundaryRunId <run_id-from-prior-passed-boundary> `
  -VariantSpecPath artifacts\otmatch\sessions\55pct\lanes\<lane>\variant-spec.json `
  -OutputPath artifacts\otmatch\sessions\55pct\lanes\<lane>\source-shape-plan.json
```

`-OriginalRva` may replace or accompany `-FunctionName`. Omit `-SourcePath` when
the manifest's `candidate_object` maps uniquely. For a single replacement,
omit `-VariantSpecPath` and pass `-VariantName`, `-Hypothesis`, `-OldText` (or
`-OldTextPath`), and `-NewText` (or `-NewTextPath`). The output must be an
ignored `.json` beneath repository `a/` or `artifacts/`. The generator binds its
own hash, the current manifest and row, source bytes, and exact one-occurrence
anchors. Add `-Force` only when intentionally regenerating the same output path.
Manual preflight is available for a fast check:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\new-source-shape-plan.ps1 `
  -PreflightOnly `
  -PlanPath artifacts\otmatch\sessions\55pct\lanes\<lane>\source-shape-plan.json
```

Run the generated plan against one stable candidate directory:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\invoke-source-shape-variants.ps1 `
  -PlanPath artifacts\otmatch\sessions\55pct\lanes\<lane>\source-shape-plan.json `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -BuildOutputDirectory artifacts\otmatch\sessions\55pct\lanes\<lane>\vc40 `
  -ResultCsvPath artifacts\otmatch\sessions\55pct\lanes\<lane>\focused-results.csv `
  -WarmBaselineProofPath artifacts\otmatch\sessions\55pct\lanes\<lane>\warm-baseline.json `
  -Toolchain LegacyMsvc `
  -StopLossMinutes 45 -MaxNoImprovementVariants 8 `
  -MaximumFocusedBuildSeconds 15 -MaximumFocusedDiffSeconds 30
```

The runner takes the exclusive candidate-graph lock and automatically reruns
generated-plan preflight while holding it, before deleting old evidence or
starting a build. Generator, manifest/row, source, or anchor drift fails closed;
regenerate the plan. It then compiles exactly the plan's TU and relinks only the
main candidate for each trial. Interactive output stays compact. The
checkpointed CSV is the full diagnostic record: hypothesis, meaningfulness,
source hash, resolved symbol/RVA, raw/hard residuals and offset lists, plus
baseline/build/diff/total timings.

With `-WarmBaselineProofPath`, a missing proof selects the cold path: one normal
seed plus two fixed-point focused relinks (three setup build calls). After
successful non-trusting restoration the runner atomically publishes the
schema-1 proof. A later run at the same exact source/configuration/graph/output/
runner/build/original boundary validates the proof and uses one non-trusting
focused setup call. The asset-free contract measured three cold calls versus one warm
call. An existing corrupt or stale proof fails closed and does not fall back to
cold. After an intentional retained-source or configuration change, archive or
remove the ignored proof (or choose a new path) and let the next cold run publish
its replacement. The proof path must be a distinct ignored `.json` under `a/`
or `artifacts/`; publication requires successful restoration. Omitting the
parameter disables proof reuse/publication.

At exit the runner restores the exact source bytes, runs a non-trusting focused
build, and requires the exact focused object hash plus canonical candidate
DLL/map content to reproduce the initial boundary. Canonicalization ignores only
documented VC4 linker timestamp fields and the three reserved bytes of validated
`IMAGE_DEBUG_MISC` records. `-NoRestoreBuild` is diagnostic only and must not be
used for promotion evidence. Do not invoke the build script's hidden focused
switches directly. By default the runner replaces the result extension with
`.evidence.json`; the example above therefore emits
`focused-results.evidence.json`. Only this schema-1 JSON can be bound as a
focused promotion result. It records current runner script provenance, exact
identity and checkpoint/prior-boundary bindings, the selected source hash, a
meaningful nonblank-hypothesis trial with zero hard residual, and the passing
non-trusting source/object/canonical-DLL/map restoration boundary. The CSV,
warm proof, disassembly JSON, or another generic JSON file is not acceptance
evidence. Validate the plan/lock and warm-proof paths with
`tools\otmatch\test-source-shape-plan-contract.ps1` and
`tools\otmatch\test-source-shape-warm-baseline-contract.ps1`.

## Candidate-Graph Lock Status

When a source-shape runner is waiting for the exclusive graph lock, inspect the
current holder without mutating the lock:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\get-candidate-graph-lock-status.ps1

# Machine-readable form:
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\get-candidate-graph-lock-status.ps1 -AsJson
```

The default lock path is `artifacts\otmatch\.candidate-graph.lock`. The report
includes status, owner/PID, active plan when recoverable, process age, and owner
resolution. The file may persist while unlocked; do not infer ownership from
its existence or delete it as an unlock mechanism.

## Ranked WIP Portfolio

After the full matcher, use the exact same candidate/map and verifier results:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\scan-wip-residuals.ps1 `
  -CandidatePath artifacts\otmatch\sessions\55pct\checkpoints\baseline\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\sessions\55pct\checkpoints\baseline\vc40\otwin-match-candidates.map `
  -VerifierResultsPath artifacts\otmatch\sessions\55pct\checkpoints\baseline\vc40\function-match-results.csv `
  -OutputDirectory artifacts\otmatch\sessions\55pct\checkpoints\baseline\vc40 `
  -Top 40
```

This first pass deliberately fails closed after publishing the dashboard,
assignments, `session-lane-ledger.template.json`, and
`readiness-ledger.template.json`. Review the readiness rows, copy the reviewed
documents to stable session names, and rerun with their checkpoint bindings:

When a prior checkpoint already has reviewed ledgers, reproduce only unchanged
decisions before rerunning the scanner:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\carry-forward-recovery-ledgers.ps1 `
  -PreviousDashboardPath <prior-checkpoint>\wip-residual-dashboard.csv `
  -PreviousReadinessLedgerPath <prior-session>\readiness-ledger.json `
  -PreviousSessionLaneLedgerPath <prior-session>\session-lane-ledger.json `
  -CurrentDashboardPath <current-checkpoint>\wip-residual-dashboard.csv `
  -CurrentReadinessTemplatePath <current-checkpoint>\readiness-ledger.template.json `
  -CurrentSessionLaneTemplatePath <current-checkpoint>\session-lane-ledger.template.json `
  -OutputDirectory <current-session>\reviewed-ledgers
```

Inspect `carry-forward-audit.md`. Changed row identity, size, reachability,
implementation kind, verifier/residual/yield, mask-aware function content, or
evidence/source bindings leaves the current fail-closed template decision in
place. Active lanes are never carried. `-OutputDirectory` must name a new,
nonexistent ignored directory; the four ledger/audit files publish together by
one atomic directory rename, and `-Force` is intentionally rejected.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\scan-wip-residuals.ps1 `
  -CandidatePath artifacts\otmatch\sessions\55pct\checkpoints\baseline\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\sessions\55pct\checkpoints\baseline\vc40\otwin-match-candidates.map `
  -VerifierResultsPath artifacts\otmatch\sessions\55pct\checkpoints\baseline\vc40\function-match-results.csv `
  -OutputDirectory artifacts\otmatch\sessions\55pct\checkpoints\baseline\vc40 `
  -ReadinessLedgerPath artifacts\otmatch\sessions\55pct\readiness-ledger.json `
  -SessionLaneLedgerPath artifacts\otmatch\sessions\55pct\session-lane-ledger.json `
  -Top 40
```

The session ledger is optional until a lane has been attempted; an empty
checkpoint-bound template is valid. The readiness template covers every WIP
identity but defaults to `needs-implementation` with incomplete dependencies,
so replaying it selects zero rows and zero instructions. Mark a row `ready`
only with `dependency_state=ready`, a reason, and hash-bound text evidence.

The queue includes every `expected_status=wip` row, joins Ghidra instruction
yield to current schema-4 verifier provenance and the checkpoint's schema-2
metrics summary, and admits only explicitly ready rows. Product-unreachable,
verifier-blocked (including an invalid paired mask), non-policy, zero-yield,
durably frozen, or session-paused/frozen/closed rows receive a zero queue score
and cannot contribute. Normal output requires primary/alternate pairs and a
portfolio worth 150% of the next five-point instruction deficit. It fails with
retained diagnostics if readiness is missing, assignments are incomplete, or
the viable queue is too small. `-AllowHeuristicReadiness`,
`-AllowIncompleteAssignments`, and `-AllowPortfolioShortfall` are explicit
diagnostic-only escapes; they do not establish a session-ready portfolio.

Both schema-1 session ledgers bind the manifest, verifier, metrics summary,
candidate DLL/map, and original EXE/DLL hashes and must share a session ID.
Session rows bind hypothesis, active/tool time, meaningful variants,
evidence/source, and the current schema-4 `strict-linked` residual. Keep these
current-session states separate from durable `frozen-wip.csv` entries.

The frozen ledger is required unless explicitly disabled for a diagnostic.
Frozen entries record a freeze date and bind evidence/source paths/hashes, the
original hash, the schema-4 mask-aware per-function candidate
hash (`baseline_candidate_function_sha256`), `strict-linked`
hard-difference/compared-byte counts, and at least eight meaningful variants.
Evidence/source, original, function-hash, or residual drift--or a
promotion-ready row--fails closed. `baseline_candidate_sha256` is retained only
as historical whole-file provenance and may change as other functions are
promoted. Weakening the five-point/1.5x floor requires an
explicit diagnostic-only override. Dashboard output must stay beneath a
Git-ignored, non-reparse `a/` or `artifacts/` path. Run
`tools\otmatch\test-wip-queue-contract.ps1` after scanner changes.

## Mask Provenance

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\audit-function-masks.ps1 `
  -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -ResultsCsvPath artifacts\otmatch\vc40\mask-audit.csv
```

Review all partial or unexplained ranges. Use `-RequireValidated` only when the
known partial-mask debt has been drained; full-function masks always fail.

This audit validates the original-side operand provenance. It does not replace
schema-4 paired validation in the full matcher. Every manifest range must fully
cover a recognized four-byte operand on both sides at the same offset with the
same kind; partial, shifted, missing, ambiguous, or kind-mismatched operands
fail, and every recognized rel32 target must land in an executable section. For
an original HIGHLOW operand that resolves through the import table, the
candidate must resolve to the same DLL and symbol/ordinal. Non-import
HIGHLOW/data target identity and non-import rel32 target identity remain
unproven and require manual dossier/disassembly review.

## Metrics

Run the mask audit above before reporting metrics. The reporter requires both
machine-readable inputs and verifies that their row metadata exactly matches
the current manifest.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\report-progress-metrics.ps1 `
  -VerifierResultsPath artifacts\otmatch\vc40\function-match-results.csv `
  -MaskAuditResultsPath artifacts\otmatch\vc40\mask-audit.csv `
  -RequireProductReachability `
  -SummaryJsonPath artifacts\otmatch\vc40\progress-metrics-summary.json
```

Add `-RequireInstructionPercent <checkpoint>` for a promotion/final milestone
gate. The atomically replaced schema-2 summary binds the manifest, verifier,
mask audit, Product source list, Ghidra metrics, and reporter contents. It also
records the ordinal accepted-identity set and strict instruction/body-byte
totals against a hash-bound denominator. Its destination must be a Git-ignored,
non-reparse `a/` or `artifacts/` path. After destination safety/alias checks,
the reporter removes any old summary before report validation, parses immutable
byte snapshots, and rehashes every consumed input before publishing. A later
failure therefore leaves no old success at that path.

Refresh Ghidra denominators only when function discovery changes:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\ghidra\otwin32\run_function_metrics.ps1
```

## Product-WIP and Whole-PE Checks

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otresdump\dump-otwin32.ps1 -PreserveResourceOrder

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-vc4-products.ps1 `
  -Target Oregon32Dll -VcToolsRoot C:\MSDEV

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\compare-pe-images.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -CandidatePath artifacts\otmatch\vc4-products\OREGON32-DLL-product-wip.dll `
  -ResultsJsonPath artifacts\otmatch\vc4-products\oregon32-dll-pe.json `
  -ResultsCsvPath artifacts\otmatch\vc4-products\oregon32-dll-pe.csv

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\audit-vc4-product-sources.ps1 -SummaryOnly

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-vc4-products.ps1 `
  -Target Oregon32Exe -ExeGraph Product -VcToolsRoot C:\MSDEV

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\compare-pe-images.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath artifacts\otmatch\vc4-products\Oregon32-EXE-product-wip.exe `
  -ResultsJsonPath artifacts\otmatch\vc4-products\Oregon32-EXE-product-wip.compare.json `
  -ResultsCsvPath artifacts\otmatch\vc4-products\Oregon32-EXE-product-wip.compare.csv
```

The DLL product-WIP links and currently agrees with the original at
23,599,012/23,601,152 whole-file positions (99.990933%); it is not yet proof
that recovered DLL source is complete. The canonical no-ASM EXE graph links
strictly under VC4 with 225 Product objects plus one synthetic CRT anchor,
zero recovery objects, zero unresolved references, and no `/FORCE`. Its
synthetic `WinMain` immediately returns zero, so the result is a non-runnable
linkability artifact rather than a game reconstruction. The 3,928,064-byte
candidate matches 867,719/3,994,624 whole-file positions (21.722170%) and
6,495/220,672 `.text` bytes (2.943282%); these layout-sensitive diagnostics
do not establish byte identity. Add `-RequireExact` to the comparator only for
the final exact-image gate.

## Session Gate Orchestrator

The orchestrator is plan-only unless `-Execute` is present. Run it only from a
clean committed tooling checkpoint:

```powershell
# Full clean baseline and cache population.
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\invoke-recovery-wave.ps1 `
  -Phase baseline -SessionId 55pct -Execute

# Internal reviewed wave; use a distinct durable checkpoint id.
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\invoke-recovery-wave.ps1 `
  -Phase promotion-wave -SessionId 55pct -CheckpointId wave-1000 `
  -MinimumInstructionGain 1000 `
  -PromotionEvidencePath artifacts/otmatch/sessions/55pct/wave-1000-evidence.json `
  -Execute

# Final gate cannot pass below the requested five-point milestone.
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\invoke-recovery-wave.ps1 `
  -Phase final -SessionId 55pct -CheckpointId final `
  -MinimumInstructionPercent 55 -Execute
```

Every promotion wave requires a positive `-MinimumInstructionGain`, measured
against the latest passed ancestral checkpoint. If the current strict accepted
set adds identities, `-PromotionEvidencePath` is mandatory for a promotion wave
or final run. Use a repository-relative schema-1 JSON document with the exact
new identity set and no extra properties:

```json
{
  "schema_version": 1,
  "checkpoint_id": "wave-1000",
  "prior_boundary_run_id": "<run_id from the prior passed boundary>",
  "promotions": [
    {
      "identity": "oregon32.exe|0x<lowercase-rva>",
      "dossier_path": "artifacts/otmatch/sessions/55pct/dossiers/<function>-dossier.json",
      "dossier_sha256": "<64 lowercase hex characters>",
      "source_path": "src/otwin/<subsystem>/<source>.cpp",
      "source_sha256": "<64 lowercase hex characters>",
      "focused_result_path": "artifacts/otmatch/sessions/55pct/lanes/<lane>/focused-results.evidence.json",
      "focused_result_sha256": "<64 lowercase hex characters>",
      "semantic_review_passed": true,
      "type_review_passed": true,
      "abi_review_passed": true,
      "mask_review_passed": true
    }
  ]
}
```

Identities use canonical lowercase `<program>|0x<rva>` form with minimal RVA
hex (no leading zero except `0x0`). The dossier, source, and focused result must
be distinct, repository-contained files; the source must remain under `src/`.
The dossier must be a reviewed schema-1 generator JSON with a current accepted
pure-C++ manifest/verifier row, completed checklist, passed `promotion_review`,
exact warning disposition, current source/TU/Product evidence, and current
nested original/candidate/map provenance. The focused result normally must be
the schema-1 `otwin-source-shape-evidence` JSON from the current runner, for
this identity, checkpoint, prior boundary, source, and dossier candidate
symbol; it must contain a meaningful zero-hard-residual trial and passing
non-trusting restoration. The one-row Product-reanchor exception below instead
uses an `otwin-product-reanchor-evidence` artifact. The orchestrator verifies
either artifact's contents, all hashes, the exact identity delta, and every
outer review boolean, then revalidates the bindings at the end boundary. The
four outer `*_review_passed` booleans shown above are
still mandatory even though the dossier carries the detailed review. Manual
review and the automated match/Product gates remain authoritative. Evidence is
unnecessary only when the phase adds no accepted identities. Unlike a promotion
wave, a final run may use zero instruction gain; if it carries new promotions,
provide exact evidence and set an intentional gain threshold. Baseline rejects
a promotion-evidence path, and plan mode does not validate evidence contents
until `-Execute`.

For the narrower case where the readable Product TU is already unchanged and
contains an exact occurrence, first edit exactly one Oregon32.exe manifest row
from its recovery RVA/symbol to the Product symbol/object, then generate the
focused-result artifact with:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\invoke-product-reanchor-evidence.ps1 `
  -FunctionName <exact-manifest-name> -Program Oregon32.exe `
  -SourcePath src\otwin\<subsystem>\<product-tu>.cpp `
  -CheckpointId <one-row-wave> `
  -PriorBoundaryRunId <latest-passed-run-id> `
  -SessionLedgerPath artifacts\otmatch\sessions\55pct\session-ledger.json `
  -BuildOutputDirectory artifacts\otmatch\sessions\55pct\lanes\<row>\reanchor-vc40 `
  -OutputPath artifacts\otmatch\sessions\55pct\lanes\<row>\product-reanchor.evidence.json
```

This mode requires a prior passed boundary whose start and end bind the same
clean commit. The manifest must be the sole tracked delta from that boundary,
and only the locator/status/notes fields needed for the reanchor may change.
The entire half-open candidate range `[base+offset, base+offset+size)` must be
bounded by the next public in the qualified Product object's VC4 map interval.
A fresh normal rebuild, zero-raw/zero-hard diff, schema-4 match, validated
masks, and Product-source audit are required, and source mutation is recorded
as not applicable. Its promotion document must contain exactly that one row;
do not mix it with source-shape evidence. Commit the row, start the promotion
execution from a clean worktree at that current commit, and pass the wave
before starting the next reanchor. The orchestrator recomputes containment
from both the evidence-build map and the promotion checkpoint's metrics-bound
schema-4 map/result during validation and again at the end boundary.
Validate the contract with
`tools\otmatch\test-product-reanchor-evidence-contract.ps1`.

Use the one-symbol diff for each variant before a wave. Baseline/final rebuild
the complete graph with `-Rebuild`; promotion waves may reuse cached objects.
An executed baseline refuses a dirty worktree. Promotion/final executions
require a passed baseline whose commit is an ancestor of current `HEAD`, the
same hash-bound gate semantics, and no accepted-coverage regression relative
to the baseline or latest passed ancestral checkpoint. An exclusive per-session
lock serializes ledger/checkpoint activity. A would-be successful execution
recomputes and compares its ending Git content state and gate/input snapshot
with the start.
The schema-4 ledger also records the requested/measured instruction gain, exact
new identity set, promotion-evidence document and file bindings, and end
revalidation. It hashes gate scripts, the runner, originals and metrics,
manifest/Product list, VC4 `BIN`/`INCLUDE`/`LIB` plus available ATL/MFC trees,
and the ignored Product-resource tree. Older ledgers are rejected; start a new
session ID at a clean baseline after a schema change. Output must remain below
a Git-ignored, non-reparse `a/` or `artifacts/` root. These hashes are evidence,
not assets to commit. Validate orchestration with
`tools\otmatch\test-recovery-wave-contract.ps1`.
