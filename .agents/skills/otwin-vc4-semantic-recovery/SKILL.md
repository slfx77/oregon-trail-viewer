---
name: otwin-vc4-semantic-recovery
description: Recover readable semantic C++ for OTWINRe while preserving Visual C++ 4.0 byte matches. Use when Codex is promoting functions out of src/otwin/_exact scaffolds, preparing function dossiers for subagents, shaping VC4 source to match original Oregon32.exe/OREGON32.DLL bytes, updating tools/otmatch/functions.vc40-real-cpp.csv rows, or validating exact-to-semantic work with the otmatch pipeline.
---

# OTWIN VC4 Semantic Recovery

## Overview

Use this skill for the OTWINRe exact-to-semantic cleanup track: replace exact/scaffolded VC4 match rows with readable subsystem C++ without losing byte identity. The matching target is the original Win32 game binaries, and the current scaffolded source is only a byte target, not the semantic destination.

Original game binaries and extracted resources are local, ignored verification
inputs; never add them to a commit. Accepted decompiled source is ordinary,
readable Visual C++ 4.0-compatible C++; never ASM, `_emit`, or embedded
instruction bytes.

Core sources of truth:

- `docs/exact-to-semantic-backlog.md`: current cleanup queue, residuals, caveats.
- `docs/coaxing-playbook.md`: VC4 source-shaping levers and historical failures.
- `docs/recovery-session-playbook.md`: five-point cadence, stop-loss, gates, and artifact retention.
- `docs/decompilation-handoff.md`: repo workflow and constraints.
- `src/otwin/_exact/README.md`: exact-staging policy.
- `tools/otmatch/functions.vc40-real-cpp.csv`: accepted match manifest.

## Workflow

1. Establish the baseline before semantic edits.
   - Check `git status --short --branch`; preserve and classify existing user changes, but do not begin a percentage push until tooling is committed and clean.
   - Execute the recovery-wave baseline: clean candidate build, full matcher, strict masks/metrics/Product audit, and strict Product links. See `references/commands.md`.
   - Treat the baseline ledger and schema-1 metrics summary as the session
     boundary. Promotion and final phases must descend from that clean commit,
     retain the same gate semantics, manifest universe, and denominator, and
     never lose an accepted identity or accepted instruction.
   - Use one session ID at a time. The orchestrator locks it exclusively and a
     successful execution must finish with the same Git content state and the
     same recomputed gate/input snapshot with which it began.
   - Generate the WIP portfolio from every `expected_status=wip` row. Plan at least 150% of the instruction deficit to the next five-point checkpoint and exclude rows frozen in `tools/otmatch/frozen-wip.csv`.

2. Prepare a function dossier before editing.
   - Identify manifest row, original RVA/size, current exact symbol, scaffold location, Ghidra decompile output, existing trial source, dependencies, masks, and prior residual notes.
   - Prefer named `Ot*` rows with clear behavior. Defer anonymous `FUN_*`, `switchD_*`, big dialog procs, and Audio/MCI rows unless explicitly directed.
   - Use `references/subagent-lanes.md` for the initial lane-to-Ghidra-output index; extend it when a new lane is investigated.

3. Isolate WIP.
   - Put partial attempts in one-function WIP TUs or `_notes.cpp` files until they byte-close.
   - Do not add partial functions to shared subsystem TUs that already contain matching functions; VC4 may change sibling codegen at translation-unit scope.
   - Never hand-edit generated scaffold files under `src/otwin/_exact/generated/` except when intentionally regenerating them; accepted promotion rows usually point at exact promotion TUs or generated symbols through the manifest.

4. Shape semantic C++ against bytes.
   - Write readable C++ in the owning subsystem when possible.
   - Use VC4-friendly C++ only; keep source compatible with old MSVC.
   - Compare one symbol at a time with `diff-symbol-bytes.ps1`.
   - Reuse the content-addressed candidate cache. Force the edited TU with
     `-ChangedSource`, or use `invoke-source-shape-variants.ps1`; other sources
     still invalidate from their own contents and dependencies. Use `-Rebuild`
     for full gates, not as an inner-loop cache deletion. Do not run the full
     matcher for every source spelling. Candidate/checkpoint outputs belong only
     under Git-ignored, non-reparse `a/` or `artifacts/` paths.
   - When raw byte offsets are hard to reason about, use `diff-symbol-disasm.ps1` to pair the byte diff with `dumpbin /DISASM` snippets for the original RVA and candidate object symbol.
   - Use masks only for relocation/IAT/direct-call address bytes, not for real semantic or instruction-shape mismatches.
   - See `references/vc4-patterns.md` before changing expression structure, variable order, globals, branches, or pragmas.
   - Stop a lane after 30–45 focused minutes or eight meaningful policy-clean
     variants without structural improvement. A queue-excluding `frozen=true`
     entry requires at least eight meaningful variants; record a time-only stop
     as `frozen=false` until that evidence threshold is honestly met. Record the
     freeze date and bind a true freeze to its dossier and best-source hashes,
     baseline original hash, schema-3 mask-aware per-function candidate hash,
     and `strict-linked` hard-difference/compared-byte counts. Keep the full
     baseline candidate-file hash as historical provenance only. Record a
     diagnostic note plus a concrete evidence-based revisit condition. A stale
     stable binding or promotion-ready row requires review; a smaller byte
     count alone is insufficient.

5. Promote only after closure.
   - Main agent owns promotion edits: manifest row, scaffold removal or dereference, backlog update, and full verification.
   - A promoted row must still pass the full manifest match. In the active WIP-drain phase, the expected full result is not necessarily `856/856`; verify that the only failures are deliberate `WIP semantic conversion*` rows and that the WIP count decreases by exactly the number of promoted rows.
   - If it cannot close, preserve the readable understanding in a `_notes.cpp` file or backlog note and keep the exact scaffold as the accepted target.
   - Integrate reviewed closures in named promotion waves, run the complete wave gate, and commit each passing wave. The final phase must receive and satisfy the requested instruction-percentage threshold.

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
