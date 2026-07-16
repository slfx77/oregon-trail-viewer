# Decompilation Status — 2026-07-15

This is the repository checkpoint after returning to the project, auditing the
June work, establishing policy-compliant masked metrics, closing the canonical
strict Product link, and completing the 40% recovery session on 2026-07-15. It
distinguishes binary inventory, function-level byte evidence, linkability, and
whole-image identity.

## Verified state

- Target compiler: Microsoft Visual C++ 4.0, `CL 10.00.5270`, 32-bit x86.
- Manifest: 857 function ranges: 788 in `Oregon32.exe`, 69 in
  `OREGON32.DLL`.
- Active candidate result: **715/857 pass** and **142/857 explicit WIP**, with
  zero verifier errors, unexpected regressions, or promotion-ready rows.
- Last scaffold-backed result: **856/856** on 2026-05-21, against the
  then-856-row manifest.
- The DLL has no current WIP failures. All 142 active mismatches are in the
  EXE recovery queue.
- Provisional policy-compliant masked instruction coverage is
  **26,150/64,499 (40.54%)**. Body byte coverage is 79,431/207,728 (38.24%).
  Function count is 715/857 (83.43%), but is retained as a queue metric because
  it overweights small functions.
- The EXE contributes 646/788 matching functions, 23,397/61,746 instructions,
  and 71,666/199,963 body bytes. The DLL contributes all 69 functions,
  2,753/2,753 instructions, and 7,765/7,765 body bytes.

The correct headline is therefore: the current inventory is fully classified,
the strict Product graph has reached symbol closure, and semantic recovery is
at a verified 40.54% instruction checkpoint. The next scheduled progress review
is 45%. None of those statements claims that the product image is runnable or
byte-identical.

## 40% recovery session

Ten Product C++ functions moved from WIP to verified match, adding 1,607
instructions and 5,121 body bytes:

- `OtRunFoodSpoilageEvent`, `OtRefreshTrailTravelView`, and
  `OtSyncTrailActionControls`;
- ford, float, and ferry crossing outcome resolution;
- `OtProcessRiverCrossingChoice` and `OtFinalizeRiverCrossingChoice`;
- `OtSampleSpriteBufferPixel`, which is raw byte-exact without a mask; and
- `OtLayoutGeneralStoreControls`, the 482-instruction checkpoint closer.

The already-matching dialog-unit scaling helper also moved from a recovery-only
translation unit into the Product tree. Exploratory source shaping improved the
application message pump and river-crossing state constructor, but both remain
explicit WIPs and receive no progress credit.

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
  (including comment-only hits): 18 `_exact`, 16 `_recovery`, and zero
  product-tier files. It is source cleanup debt, and the strict product graph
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

The unselected ASM translation units remain repository cleanup debt, but they
no longer block the canonical Product graph: that explicit graph contains no
ASM, `_exact`, or recovery objects and now reaches strict symbol closure.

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
- The current provenance audit covers 14,618 masked bytes across 656 rows.
  Eighty-three rows retain conservative partial-range mask debt and remain an
  explicit review queue. There are no full-function masks or wholly unexplained
  ranges.
- Progress metrics consume the machine matcher results instead of treating
  manifest membership as evidence of a match.
- The generated mask-audit and Ghidra metric CSVs are content-joined to the
  manifest but are not yet independently hash-bound to their source images and
  generator revisions. Regenerate them at every checkpoint; provenance binding
  remains a verifier-hardening follow-up.

The mask audit is deliberately a first-stage shape audit: it reads the
original image's relocations and conservatively scans for direct-control
operand patterns. It does not decode instruction boundaries or prove that a
candidate operand resolves to the same target. Excluding all 83 debt rows
leaves a mask-shape-audited lower bound of 19,786/64,499 instructions (30.68%);
61,315/207,728 body bytes (29.52%) across 632 functions are included in that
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

Latest verification state, refreshed on 2026-07-15 (host-side checks below were
retained from the 2026-07-14 checkpoint):

- VC4 candidate build: succeeded.
- Full manifest comparison: 715 pass, 142 deliberate WIP mismatches, zero
  errors or regressions.
- Verification contract regression suite: passed all cases.
- Mask provenance audit: completed; strict `-RequireValidated` intentionally
  remains red until the 83-row partial-evidence queue is drained.
- Product source-policy audit: 165 manifest roots / 180 quoted-include closure,
  with zero null anchors, empty/trivial/sink-only dependencies, recovery
  includes, or ASM-bearing Product files.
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
- Canonical strict no-ASM EXE graph: links with VC4 without `/FORCE`, using 165
  Product objects plus one synthetic CRT anchor, with zero recovery objects,
  zero `_exact` objects, and zero unresolved symbols. This proves symbol and
  compiler closure only. The synthetic `WinMain` returns 0, so the image is
  incomplete and non-runnable as a game.
- Strict Product EXE positional comparison: the 3,909,632-byte candidate agrees
  with 852,270/3,994,624 original whole-file positions (21.335425%). Its
  `.text` section agrees at 5,770/220,672 bytes (2.614740%). These
  layout-sensitive measurements do not imply semantic completeness or byte
  identity. The whole-file count can vary by a few VC4 linker timestamp bytes.

## Recommended continuation

1. Pause at the completed 40% checkpoint. The next recovery session targets
   45% and requires another 2,875 verified instructions from the 142-row WIP
   queue.
2. Review and drain the 83 partial mask-provenance rows.
3. Remove the product-tier audio layout pad and convert brittle blank-symbol
   candidate RVAs to stable symbol anchors before deleting bulk exact files.
4. Continue replacing historical unselected ASM translation units with
   isolated semantic C++ and keep one function per translation unit while
   shaping VC4 code generation.
