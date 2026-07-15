# Decompilation Status — 2026-07-14

This is the repository checkpoint after returning to the project, auditing the
June work, and establishing the first policy-compliant masked checkpoint.
It distinguishes binary inventory, function-level byte evidence, and
whole-image identity.

## Verified state

- Target compiler: Microsoft Visual C++ 4.0, `CL 10.00.5270`, 32-bit x86.
- Manifest: 856 function ranges: 787 in `Oregon32.exe`, 69 in
  `OREGON32.DLL`.
- Active candidate result: **721/856 pass** and **135/856 explicit WIP**, with
  zero verifier errors, unexpected regressions, or promotion-ready rows.
- Last scaffold-backed result: **856/856** on 2026-05-21.
- The DLL has no current WIP failures. All 135 active mismatches are in the
  EXE recovery queue.
- Provisional policy-compliant masked instruction coverage is
  **25,859/64,236 (40.26%)**. Body
  byte coverage is 78,639/206,819 (38.02%). Function count is 721/856
  (84.23%), but is retained as a queue metric because it overweights small
  functions.

The correct headline is therefore: the current inventory is fully classified,
and the decompilation has crossed the 40% instruction checkpoint. That is not
a claim that the product image is 40% byte-identical or runnable.

## No-ASM and compiler hygiene

The desired product policy is now explicit: recovered source is pure C++ that
Visual C++ 4.0 accepts. ASM, naked functions, and emitted instruction bytes are
not acceptable decompiled product source.

The verification baseline now meets that policy:

- No manifest row selects `implementation_kind=asm`, so ASM receives zero
  progress credit.
- Nine formerly ASM-backed rows now match as pure C++; four were deliberately
  demoted to explicit pure-C++ WIP rather than preserving false exactness.
- A source-provenance follow-up found two more rows whose raw candidate RVAs
  actually landed inside a naked `_emit` scaffold. They are now unmasked
  pure-C++ WIPs and receive no credit.
- A conservative token scan finds 34 source files containing assembly tokens
  (including comment-only hits): 17 `_exact`, 16 `_recovery`, and one
  product-tier file. It is source cleanup debt, and the strict product graph
  excludes every such file plus all of `_exact`.
- Nineteen credited functions have ordinary C++ bodies but still share a
  translation unit with an unrelated legacy ASM sibling. They are valid
  function-recovery credit, but those whole translation units are excluded
  from the no-ASM product graph until the C++ bodies are isolated.
- The previously unused C++11 graphics primitive headers were rewritten in
  VC4-compatible C++ during this cleanup and syntax-checked with the original
  compiler.
- The June 10 leaderboard probe is pure C++ and all 12 variants compile under
  VC4; none closes the remaining two non-maskable bytes.

The next source-hygiene milestone is to remove or replace those unselected ASM
translation units as their hard-coded link anchors are converted to symbols.

## Verification contract and mask audit

- Every manifest row now declares `expected_status` (`match` or `wip`) and
  `implementation_kind` (`cpp`, `asm`, or `toolchain-lib`).
- The matcher writes a machine-readable result for every row, fails malformed
  or ambiguous rows, and fails any unexpected regression. An explicit WIP is
  allowed to differ; a WIP that closes is reported as `promotion_ready`.
- Result schema version 2 records SHA-256 hashes for the manifest, original
  PE, selected candidate PE, and candidate map. The metrics reporter checks
  those hashes against the current files and refuses stale verification data.
- Full-function masks are rejected. Masks may only normalize address-bearing
  operands such as relocations, imports, and direct control transfers.
- The provenance audit found 3,667 ranges covering 14,424 bytes. It fully
  shape-audits 567 masked rows; 96 rows have conservative partial-range
  evidence and remain an explicit review queue. There are no full-function or
  wholly unexplained ranges.
- Progress metrics consume the machine matcher results instead of treating
  manifest membership as evidence of a match.
- The generated mask-audit and Ghidra metric CSVs are content-joined to the
  manifest but are not yet independently hash-bound to their source images and
  generator revisions. Regenerate them at every checkpoint; provenance binding
  remains a verifier-hardening follow-up.

The mask audit is deliberately a first-stage shape audit: it reads the
original image's relocations and conservatively scans for direct-control
operand patterns. It does not decode instruction boundaries or prove that a
candidate operand resolves to the same target. Excluding all 96 partial rows
leaves a mask-shape-audited lower bound of 18,612/64,236 instructions (28.97%);
57,767/206,819 body bytes (27.93%) across 625 functions are included in that
lower bound. It remains operand-shape evidence, not candidate-target proof;
only an exact whole-PE comparison is the final 1:1 gate.

## Asset hygiene

- No original game assets or binaries are tracked in `HEAD` or reachable Git
  history.
- `Sample/` and extracted `resources/otwin32/` payloads are ignored.
- The former top-level `a/` scratch tree contained 1.16 GiB of reproducible
  compiler output and an unignored byte-identical copy of `Oregon32.exe`. It is
  now explicitly ignored and was removed during this cleanup.
- Native binary/link outputs are ignored globally as an additional guard.

## Build verification

Run on 2026-07-14:

- VC4 candidate build: succeeded.
- Full manifest comparison: 721 pass, 135 deliberate WIP mismatches, zero
  errors or regressions.
- Verification contract regression suite: passed all cases.
- Mask provenance audit: completed; strict `-RequireValidated` intentionally
  remains red until the 96-row partial-evidence queue is drained.
- Enabled leaderboard probe build: succeeded; all 12 symbols measured.
- Host CMake tools: built successfully in a Visual Studio developer shell;
  `ctest` passed 1/1.
- OregonTrailViewer: built successfully; 152/152 tests passed. One pre-existing
  analyzer warning remains for an empty exception catch in the batch converter.
- Product DLL WIP: links with VC4 as a 23,601,152-byte PE. Whole-file positional
  agreement is 23,599,012/23,601,152 bytes (99.990933%); 2,140 bytes differ.
  `.rdata`, `.data`, and `.reloc` are exact; the remaining differences are four
  `.text` bytes, eight import bytes, 2,124 resource-directory timestamp bytes,
  and the PE timestamp. This minimal CRT/resource target is resource-dominated
  and does not establish that recovered DLL source is complete.
- Strict no-ASM EXE graph: does **not** link yet. It stops on 75 unresolved
  pure-C++ dependencies and deletes partial output. The explicitly unsafe,
  non-runnable `/FORCE:UNRESOLVED` diagnostic is about 21.32% positionally
  equal to the original whole file; this is a diagnostic, not completion.

## Recommended continuation

1. Work the 135-row pure-C++ WIP queue toward the 45% checkpoint; another
   3,048 verified instructions are required.
2. Review and drain the 96 partial mask-provenance rows.
3. Remove the product-tier audio layout pad and convert brittle blank-symbol
   candidate RVAs to stable symbol anchors before deleting bulk exact files.
4. Continue replacing historical unselected ASM translation units with
   isolated semantic C++ and keep one function per translation unit while
   shaping VC4 code generation.
