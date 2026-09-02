---
name: otwin-vc4-semantic-recovery
description: Recover readable semantic C++ for OTWINRe while preserving Visual C++ 4.0 byte matches. Use when Codex is promoting functions out of src/otwin/_exact scaffolds, preparing function dossiers for subagents, shaping VC4 source to match original Oregon32.exe/OREGON32.DLL bytes, updating tools/otmatch/functions.vc40-real-cpp.csv rows, or validating exact-to-semantic work with the otmatch pipeline.
---

# OTWIN VC4 Semantic Recovery

## Overview

Use this skill for the OTWINRe exact-to-semantic cleanup track: replace exact/scaffolded VC4 match rows with readable subsystem C++ without losing byte identity. The matching target is the original Win32 game binaries, and the current scaffolded source is only a byte target, not the semantic destination.

Original game binaries and extracted resources are local, ignored verification
inputs; never add them to a commit. Accepted decompiled source is ordinary,
readable Visual C++ 4.0-compatible C++; never ASM, naked functions, `_emit`,
or embedded instruction bytes. Do not manufacture dependencies, dead work,
`volatile` shaping, or translation-unit entropy to steer code generation.

Core sources of truth:

- `docs/exact-to-semantic-backlog.md`: current cleanup queue, residuals, caveats.
- `docs/coaxing-playbook.md`: VC4 source-shaping levers and historical failures.
- `docs/recovery-session-playbook.md`: five-point cadence, stop-loss, gates, and artifact retention.
- `docs/decompilation-handoff.md`: repo workflow and constraints.
- `src/otwin/_exact/README.md`: exact-staging policy.
- `tools/otmatch/functions.vc40-real-cpp.csv`: accepted match manifest.
- `tools/otmatch/vc4-tu-metadata.csv`: reviewed per-TU VC4 flag exceptions.

## Workflow

1. Establish the baseline before semantic edits.
   - Check `git status --short --branch`; preserve and classify existing user changes, but do not begin a percentage push until tooling is committed and clean.
   - Execute the recovery-wave baseline: clean candidate build, full matcher, strict masks/metrics/Product audit, and strict Product links. See `references/commands.md`.
   - Treat the schema-4 verifier CSV, baseline ledger, and schema-2 metrics
     summary as the session boundary. Promotion and final phases must descend
     from that clean commit, retain the same gate semantics, manifest universe,
     and denominator, and
     never lose an accepted identity or accepted instruction.
   - Regenerate Ghidra function metrics for each checkpoint. Every row must
     expose canonical half-open `body_ranges`; the reporter rejects malformed,
     out-of-envelope, unowned-entry, union-length, or cross-function overlap and
     binds the resulting ownership digest/count into the metrics summary.
   - Use one session ID at a time. The orchestrator locks it exclusively and a
     successful execution must finish with the same Git content state and the
     same recomputed gate/input snapshot with which it began.
   - Generate the WIP portfolio from every `expected_status=wip` row. The first
     scan emits hash-bound session-lane and readiness ledger templates. Review
     readiness and dependencies before queueing: normal planning admits only
     `readiness=ready` plus `dependency_state=ready`, assigns primary/alternate
     pairs, and gives every ineligible or unresolved row a zero queue score.
     `-AllowHeuristicReadiness` and `-AllowIncompleteAssignments` are diagnostic
     compatibility switches, not session policy.
   - At a new clean checkpoint, use
     `carry-forward-recovery-ledgers.ps1` to reproduce unchanged reviewed
     readiness decisions and stable paused/frozen/closed lane states. Inspect
     its audit; drifted rows remain at fail-closed current-template defaults and
     active rows are never carried. Always choose a new ignored output
     directory; the helper atomically publishes the whole ledger/audit set and
     rejects overwrite attempts.
   - Plan at least 150% of the instruction deficit to the next five-point
     checkpoint and exclude rows frozen in `tools/otmatch/frozen-wip.csv` or
     paused/frozen/closed in the current session ledger.

2. Prepare a function dossier before editing.
   - Run `generate-function-dossier.ps1` for the exact program/name identity.
     Supply the checkpoint verifier and, when available, its metrics summary,
     mask audit, reviewed session/readiness ledgers, Product source manifest,
     frozen ledger, and TU metadata. Keep its JSON/Markdown output under an
     ignored `a/` or `artifacts/` directory.
   - Review the dossier's manifest row, original RVA/size, current exact symbol,
     source candidates, Ghidra anchors/call hints, Product reachability,
     dependencies, masks, prior residual notes, and semantic/type/ABI/mask
     checklist. It is hash-bound planning evidence, not proof of a match.
   - The generated schema-1 JSON deliberately has a pending, fail-closed
     `promotion_review`. For promotion, regenerate it against the current
     accepted schema-4 verifier result, complete every checklist item, and make
     a reviewed JSON copy that binds the exact source path/hash, reviewer and
     review time, nonblank semantic/type-layout/ABI/mask findings, and an exact
     disposition of every generated warning. Its nested original PE, candidate
     PE, and candidate-map path/hash/length provenance must still name the
     current files; Markdown output is never promotion evidence.
   - Prefer named `Ot*` rows with clear behavior. Defer anonymous `FUN_*`, `switchD_*`, big dialog procs, and Audio/MCI rows unless explicitly directed.
   - Use `references/subagent-lanes.md` for the initial lane-to-Ghidra-output index; extend it when a new lane is investigated.

3. Isolate WIP.
   - Put partial attempts in one-function WIP TUs or `_notes.cpp` files until they byte-close.
   - Do not add partial functions to shared subsystem TUs that already contain matching functions; VC4 may change sibling codegen at translation-unit scope.
   - Never hand-edit generated scaffold files under `src/otwin/_exact/generated/` except when intentionally regenerating them; accepted promotion rows usually point at exact promotion TUs or generated symbols through the manifest.
   - Keep reviewed TU-specific `/GX` and `/Oy-` requirements centralized in
     `tools/otmatch/vc4-tu-metadata.csv`. Do not scatter new pragma or global
     flag exceptions through the source. The build validates that metadata
     against the default candidate graph and includes its hash in build/cache
     boundaries.

4. Shape semantic C++ against bytes.
   - Write readable C++ in the owning subsystem when possible.
   - Use VC4-friendly C++ only; keep source compatible with old MSVC.
   - Compare one symbol at a time with `diff-symbol-bytes.ps1`. Pass the
     manifest mask when present so the result reports raw and hard residuals,
     but keep the full schema-4 matcher as the authoritative mask verifier.
   - Reuse the content-addressed candidate cache. Force the edited TU with
     `-ChangedSource`, or preferably use `invoke-source-shape-variants.ps1` for
     a hypothesis-driven plan. Batch four to eight meaningful policy-clean
     variants, then generate the executable plan with
     `new-source-shape-plan.ps1`; do not hand-copy manifest identity, source, or
     anchor metadata. A promotion-producing plan identifies the exact `program`
     and manifest `name`, the intended `checkpointId`, and its
     `priorBoundaryRunId`; each attempted spelling records a nonblank hypothesis
     and whether it is meaningful. While holding the exclusive candidate-graph
     lock, the variant runner automatically reruns generated-plan preflight
     before deleting evidence or building. Generator/manifest/source/anchor
     drift fails closed. The runner validates the full graph once,
     then compiles exactly one changed TU and relinks only the main candidate for
     each variant. It checkpoints hypothesis, meaningfulness, source/candidate
     identity, raw/hard residuals, offsets, and build/diff/total timings after
     every trial to the full CSV while keeping console output compact. It stops
     at the configured time, no-improvement, focused-build, or focused-diff
     boundary. The default 15-second build and 30-second diff budgets catch a
     slow pipeline after one durable trial without treating a historically
     healthy slow diff as a broken object cache. The evidence JSON records
     focused setup, baseline diff, variant-loop, per-trial, restoration, and
     runner timing; it does not include manual review or dossier time.
     It restores the exact source bytes, performs a non-trusting focused rebuild,
     and requires the exact focused-object hash plus canonical candidate
     DLL/map content to reproduce the initial boundary. Canonicalization
     ignores only documented VC4 linker timestamp fields and the three reserved
     bytes of validated `IMAGE_DEBUG_MISC` records. Beside the diagnostic
     result CSV it emits a schema-1 `*.evidence.json` artifact (derived from the
     CSV path by default). Promotion accepts only that JSON from the current
     runner, bound to the exact identity/checkpoint/source, with a meaningful
     nonblank-hypothesis trial at zero hard residual and a passing non-trusting
     restoration. `-NoRestoreBuild` is diagnostic only. Do not call the build
     script's hidden focused switches directly.
   - A manifest-only reanchor may use
     `invoke-product-reanchor-evidence.ps1` only when one Oregon32.exe WIP row
     moves from its recovery RVA/symbol to an already-existing, byte-exact
     symbol in a Product-listed TU. The current row must use the main candidate
     image and a symbol/object locator. Its whole half-open byte range
     `[base+offset, base+offset+size)` must remain before the next public in the
     qualified Product object's VC4 map interval. The Product source must be
     unchanged from a prior passed boundary whose start and end both bind the
     same clean commit. Generate the evidence, commit the one-row manifest
     promotion, and execute its wave only from that clean committed current
     worktree. Run and pass one reanchor wave at a time. Product-reanchor
     evidence cannot share a promotion document with another row or with
     source-shape evidence; the orchestrator independently recomputes
     containment from both the evidence build map and the promotion
     checkpoint's metrics-bound schema-4 map/result at validation and end
     boundaries.
   - Use one ignored `-WarmBaselineProofPath` per stable lane boundary. A missing
     proof takes the cold normal seed plus two fixed-point relinks (three setup
     calls) and is published only after successful restoration. A current proof
     validates every source/configuration/graph/output/runner/build/original
     binding and uses one non-trusting focused setup call. A stale or corrupt
     existing proof fails closed; after an intentional boundary change,
     archive/remove it or choose a new path and run cold. Omitting the parameter
     disables proof reuse and publication. The warm proof is not promotion
     evidence.
   - Other sources still invalidate from their own contents and dependencies.
     Use `-Rebuild` for full gates, not as an inner-loop cache deletion. Do not
     run the full matcher for every source spelling. Candidate/checkpoint
     outputs belong only under Git-ignored, non-reparse `a/` or `artifacts/`
     paths.
   - When raw byte offsets are hard to reason about, use
     `diff-symbol-disasm.ps1 -ResultsJsonPath <ignored-path>.json -SummaryOnly`
     to retain input hashes, raw offsets, instructions, alignment, and mismatch
     islands. This is diagnostic evidence with zero acceptance credit;
     `diff-symbol-bytes.ps1` remains the raw focused authority and the schema-4
     matcher remains the full acceptance authority.
   - If a lane is waiting for the exclusive graph lock, inspect it with
     `get-candidate-graph-lock-status.ps1` (add `-AsJson` for machine output).
     The helper reports owner, active plan, and age without changing the lock;
     do not infer a held lock from the lock file's existence.
   - Use masks only for complete relocation/IAT/direct-call or branch address
     operands, not for real semantic or instruction-shape mismatches. Schema 4
     requires an operand with the same offset, width, and kind in original and
     candidate bytes, requires rel32 targets to land in executable sections,
     and verifies original-side HIGHLOW import identities.
     It does **not** prove non-import HIGHLOW/data target identity or compare
     non-import rel32 target identity; those remain explicit dossier/manual
     review items even when paired operand shape passes. The original-side mask
     audit remains a separate required gate.
   - See `references/vc4-patterns.md` before changing expression structure, variable order, globals, branches, or pragmas.
   - Stop a lane after 30–45 focused minutes or eight meaningful policy-clean
     variants without structural improvement. A queue-excluding `frozen=true`
     entry requires at least eight meaningful variants; record a time-only stop
     as `frozen=false` until that evidence threshold is honestly met. Record the
     freeze date and bind a true freeze to its dossier and best-source hashes,
     baseline original hash, schema-4 mask-aware per-function candidate hash,
     and `strict-linked` hard-difference/compared-byte counts. Keep the full
     baseline candidate-file hash as historical provenance only. Record a
     diagnostic note plus a concrete evidence-based revisit condition. A stale
     stable binding or promotion-ready row requires review; a smaller byte
     count alone is insufficient.

5. Promote only after closure.
   - Main agent owns promotion edits: manifest row, scaffold removal or dereference, backlog update, and full verification.
   - A promoted row must still pass the full manifest match. In the active WIP-drain phase, the expected full result is not necessarily `856/856`; verify that the only failures are deliberate `WIP semantic conversion*` rows and that the WIP count decreases by exactly the number of promoted rows.
   - If it cannot close, preserve the readable understanding in a `_notes.cpp` file or backlog note and keep the exact scaffold as the accepted target.
   - Integrate reviewed closures in named promotion waves, run the complete wave
     gate, and commit each passing wave. Every promotion wave declares a
     positive `-MinimumInstructionGain` against the prior passed ancestral
     boundary. When new accepted identities are introduced, bind the exact set
     with `-PromotionEvidencePath`: each schema-1 outer entry must hash a
     reviewed schema-1 dossier JSON, the current source file, and a schema-1
     focused `*.evidence.json`. This is normally the current source-shape
     runner artifact with a meaningful zero-hard trial and passing restoration.
     The one-entry Product-reanchor exception uses the current generator's
     artifact with zero raw/hard differences, no source mutation, and both its
     evidence-build and checkpoint-build map-containment proofs. The outer
     semantic, type, ABI, and mask booleans remain required, while the gate also
     validates the dossier's completed checklist/review/warning disposition
     and current nested binary/map provenance.
     Generic text, Markdown, and CSV results are not promotion evidence. The
     schema-4 recovery-wave ledger revalidates all bindings at execution end.
   - The final phase must receive and satisfy the requested
     instruction-percentage threshold. Unlike a promotion wave, it may use a
     zero minimum gain; any newly accepted identity still requires the same
     exact promotion evidence as a wave.

## Scoring: decomp-harness

`bash harness-match.sh` is the fast scorer through **decomp-harness**
(https://github.com/slfx77/decomp-harness). The wrapper pins a full upstream
commit, checks that checkout is clean, and binds every multi-image CLI input
explicitly; `match-manifest` does not consume `harness.toml`. Set
`HARNESS_ROOT` when the pinned checkout is elsewhere. An unpinned checkout is
diagnostic-only and requires `HARNESS_ALLOW_UNPINNED=1`.

The candidate build is unchanged and still `build-match-candidates.ps1`;
`bash harness-match.sh --build` invokes it through WSL interop, so MSVC 4.0
runs without Wine. The native schema-4 matcher and metrics reporter remain the
acceptance authority.

```bash
bash harness-match.sh            # score current candidates
bash harness-match.sh --build    # rebuild candidates first
```

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\test-decomp-harness-parity.ps1
```

It defaults to the authoritative 857-row `tools/otmatch/functions.vc40-real-cpp.csv`
across BOTH programs. `tools/otmatch/functions.csv` is a 19-row legacy anchor
set on an older schema — a smoke test, never a coverage measurement.

**Two denominators, never merged:**

- *manifest-policy* — of policy-eligible manifest rows, how many agree. This
  can read 100% while WIP debt remains and says nothing about how much of the
  game is recovered. Do not quote it as progress.
- *whole-program* — credited functions over the full Ghidra inventory
  (`tools/ghidra/otwin32/output/function_metrics_oregon32_{exe,dll}.csv`).
  **This is the five-point cadence headline** in `docs/decompilation-metrics.md`.

Full parity evaluation (2026-09-01): 739 `match`, 117 `wip`, one
`unexpected-match`/promotion-ready WIP, zero errors, and zero unexpected
mismatches. Exactly 739 rows receive credit and all 118 WIP rows remain
uncredited. Whole-program coverage is 739/857 functions (86.23%),
34,970/64,499 instructions (54.22%), and 108,785/207,728 body bytes (52.37%).
The result CSV's decoded manifest-envelope counts are diagnostic and must not
replace the Ghidra body-range denominator.

`test-decomp-harness-parity.ps1` compares the fast scorer row-for-row with the
native verifier. `report-progress-metrics.ps1` remains the acceptance authority
for provenance, Product reachability, mask audit, and promotion policy.

## Subagents

Use subagents for parallel dossiers and disjoint WIP lanes only when the user has authorized subagent work. Tell workers they are not alone in the codebase and must not revert edits from others.

Safe subagent assignments:

- Explorer: produce a dossier for a function or lane; no edits.
- Worker: edit only one assigned WIP TU or one clearly owned subsystem slice; no manifest/backlog/scaffold promotion edits.
- Main agent: integrate, review, run full verification, and serialize promotion.

See `references/subagent-lanes.md` for the initial lanes and deferred work.

## External Tools

The repo-native Ghidra and `tools/otmatch` pipeline is authoritative. External tools are spike-only unless the user explicitly approves integration.

- First spike target: `reccmp` for old MSVC x86 comparison support.
- Possible sidecar: `objdiff` for object-level comparison.
- Secondary only: `asm-differ`, `decomp-permuter`, `m2c`, RetDec, Reko.
- Do not upload original bytes or proprietary decompile text to hosted services.

See `references/external-tools.md` for the first-pass research and local spike outcome.
