# VC4 Semantic-Recovery Playbook

## Purpose

This playbook describes the promotion standard for readable C++ that must
reproduce the original Oregon Trail machine code under Visual C++ 4.0. A
candidate counts toward decompilation progress only when its remaining byte
differences are fully explained address operands and the normal verifier and
mask audit both pass.

The following are separate claims and must remain separate in reports:

- function-level masked instruction coverage;
- strict Product-graph linkability;
- positional whole-PE similarity; and
- eventual 1:1 PE identity.

A function-level masked match does not establish whole-executable identity.

## Promotion policy

A promoted implementation must satisfy all of these conditions:

- ordinary, readable C++ accepted by Visual C++ 4.0;
- no inline assembly, naked functions, `_emit`, or embedded instruction bytes;
- no synthetic `volatile`, self-assignment, dead use, dummy branch, or other
  irrelevant operation added only to move code generation;
- no translation-unit entropy, neighboring-function perturbation, or link-order
  dependence used as evidence of a stable source match;
- no undocumented `/d2` backend switches;
- no mask over opcodes, ModR/M bytes, branch displacements caused by different
  control flow, immediates, or otherwise unexplained data;
- every mask range independently validated as a complete DIR32/HIGHLOW, REL32,
  or imported-function address operand; and
- the implementation is reachable from the strict Product source graph rather
  than borrowed from recovery scaffolding.

Historical probes that violate these rules may remain as research evidence,
but they are not promotion candidates and receive no progress credit.
Original PEs, CD assets, extracted resources, compiler files, and generated
comparison artifacts remain local ignored inputs and are never committed.

## Function recovery loop

1. Identify the original function boundary, ABI, parameter widths, class/member
   form, structure offsets, imports, globals, calls, and observable behavior.
2. Read the existing dossier and source probes. Treat Ghidra output as evidence,
   not as source: remove synthetic temporaries while preserving meaningful
   evaluation and control-flow order.
3. Write the smallest readable semantic implementation in the Product tree or
   in an isolated scratch translation unit. Use the standard VC4 candidate
   flags, normally `/Gd /Zl /GX /O1` with only documented, justified
   per-function optimization pragmas already supported by original-code
   evidence.
4. Compare the unmasked bytes and disassembly. Classify every difference as one
   of:
   - a legitimate address operand;
   - an ABI/type/layout error;
   - a semantic or control-flow error; or
   - a compiler allocation/scheduling blocker.
5. Refine only meaningful source choices. Stop when the remaining difference
   would require a prohibited shaping technique.
6. Before promotion, build the full candidate set, run the focused matcher with
   validated masks required, run the complete manifest matcher, and verify that
   no previously accepted row regressed.
7. Keep an honest WIP row and a concise blocker dossier when the clean source
   does not close. A close-but-hard residual is useful research, but it is not a
   match.

Apply the session stop-loss from
[recovery-session-playbook.md](recovery-session-playbook.md): stop a lane
after 30–45 minutes or eight meaningful policy-clean variants without
structural improvement. Revisit it only when its dossier gains new type,
layout, ABI, call-context, or original-source evidence. A smaller byte count by
itself is not new evidence. Stop on either threshold, but set `frozen=true` in
the queue ledger only after at least eight meaningful variants; a time-only
stop remains documented as `frozen=false`. Record the freeze date and bind the
frozen row to the evidence/source paths and hashes, baseline original hash,
schema-3 mask-aware per-function candidate hash, and `strict-linked`
hard-difference/compared-byte counts. The whole candidate-file hash is
historical provenance only. Evidence/source, original, function-hash, or
residual drift--or a promotion-ready verifier result--makes the freeze stale.

## Legitimate source choices to test

These choices often affect VC4 code generation while still expressing the
program honestly:

- correct `__cdecl`, `__stdcall`, `__fastcall`, or member-function ABI;
- correct signedness and byte, short, or integer width;
- actual class layout, packing, array bounds, and field offsets;
- member function versus free function;
- declaration order for genuinely live locals;
- `register` on meaningful live locals where it remains readable;
- direct imported API calls versus a real function-pointer field;
- natural branch orientation and equivalent readable boolean expressions;
- meaningful temporary versus directly nested expression;
- authentic address-taking of a field used across reads and writes;
- compiler intrinsics when the original compiler demonstrably inlined the same
  library operation; and
- documented `#pragma optimize("s"/"t", ...)` only when the function or
  surrounding original code provides evidence for that optimization mode.

These are hypotheses, not automatic permissions. The resulting implementation
must still be the clearest plausible source for the observed behavior.

## Non-promotable research techniques

The following techniques were historically useful for learning about VC4, but
they cannot establish a source-level match under the current policy:

- force-included entropy headers or unrelated declarations;
- adding, removing, or reordering neighboring functions solely to alter the
  allocator;
- undocumented C2 `/d2...` switches;
- `volatile` added only to prevent optimization or force reloads;
- opaque sinks, dummy reads, self-assignments, unreachable paths, redundant
  tests, or unused stack objects;
- compiler/linker padding whose only purpose is to preserve a hard-coded
  candidate RVA; and
- widening masks until a structurally different body passes.

If one of these produces an exact body, record it as diagnostic evidence about
the blocker and then return to a clean implementation. Do not promote it.

## Mask rules

Start without a mask. Add a range only after disassembly and relocation/import
evidence identify the complete address operand. Ranges must not be off by one,
must not partially cover an operand, and must not include surrounding opcode or
register bytes.

Run:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\audit-function-masks.ps1 `
  -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -RequireValidated
```

Any partial, unexplained, or whole-function mask blocks promotion.

## Verification gate

For each promotion:

1. Build the complete VC4 candidate set with the standard pipeline.
2. Run a focused matcher for the changed row with validated masks required.
3. Run the full manifest matcher and require zero regressions and zero errors.
4. Run the mask provenance audit.
5. Run `audit-vc4-product-sources.ps1` and build the strict Product EXE and DLL
   without recovery objects, unresolved symbols, or `/FORCE`.
6. Run `git diff HEAD --check`, the recovery-wave repository-boundary audit,
   and inspect the staged diff.
7. Report provisional instruction coverage separately from whole-PE comparison.

The authoritative commands and current expected counts live in
[`../.agents/skills/otwin-vc4-semantic-recovery/references/commands.md`](../.agents/skills/otwin-vc4-semantic-recovery/references/commands.md).
The phase/gate cadence and artifact-retention policy live in
[recovery-session-playbook.md](recovery-session-playbook.md).
Recovery-wave execution serializes a session and accepts a checkpoint only when
its ending Git content state and recomputed gate/input hashes still equal the
starting evidence.

## When a function does not close

Document:

- the best clean source form and compiler flags;
- original and candidate sizes and instruction counts;
- validated address operands;
- exact unmaskable offsets and disassembly differences;
- source variants already tried; and
- the reason further work would cross the promotion-policy boundary.

Leave the manifest row as `expected_status=wip`. Prefer moving a readable WIP
into the Product tree when it improves the executable dependency graph, but do
not award byte-match progress until the row actually passes.
