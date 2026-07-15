# Decompilation Status — 2026-07-14

This is the current repository checkpoint after returning to the project and
auditing the June work. It distinguishes binary inventory coverage from
readable, compiler-verified decompilation.

## Verified state

- Target compiler: Microsoft Visual C++ 4.0, `CL 10.00.5270`, 32-bit x86.
- Manifest: 856 function ranges: 787 in `Oregon32.exe`, 69 in
  `OREGON32.DLL`.
- Active candidate result: **728/856 match**; the 128 failures are all rows
  labeled `WIP semantic conversion*`.
- Last scaffold-backed result: **856/856** on 2026-05-21.
- The DLL has no current WIP failures. All 128 active mismatches are in the
  EXE recovery queue.
- The manifest inventory covers 64,236 instructions, but the progress-metrics
  report's 856/856 figure is inventory coverage. It is not a claim that all
  source currently reproduces the original bytes.

The correct headline is therefore: the binary has been fully inventoried, and
85.05% of manifest rows currently byte-close, but the semantic/no-ASM recovery
is not complete.

## No-ASM and compiler hygiene

The desired product policy is now explicit: recovered source is pure C++ that
Visual C++ 4.0 accepts. ASM, naked functions, and emitted instruction bytes are
not acceptable decompiled product source.

The current tree does not yet fully meet that policy:

- 13 matching manifest rows still select ASM-backed symbols: 11 legacy exact
  workers and two recovery hybrids.
- The default build compiles 1,102 ASM functions in total. Most are obsolete
  exact scaffolds retained for link layout, but they are still cleanup debt.
- The previously unused C++11 graphics primitive headers were rewritten in
  VC4-compatible C++ during this cleanup and syntax-checked with the original
  compiler.
- The June 10 leaderboard probe is pure C++ and all 12 variants compile under
  VC4; none closes the remaining two non-maskable bytes.

Subtracting the 13 selected ASM-backed rows gives a current strict no-ASM match
count of **715/856 (83.53%)**. The next hygiene milestone is to redirect those
13 rows to readable C++ WIPs, then remove the unselected exact scaffolds as
their hard-coded link anchors are converted to symbols or re-anchored.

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
- Full manifest comparison: 728 match, 128 deliberate WIP mismatches.
- Enabled leaderboard probe build: succeeded; all 12 symbols measured.
- Host CMake tools: built successfully in a Visual Studio developer shell;
  `ctest` passed 1/1.
- OregonTrailViewer: built successfully; 152/152 tests passed. One pre-existing
  analyzer warning remains for an empty exception catch in the batch converter.

## Recommended continuation

1. Redirect and drain the 13 selected ASM-backed rows using isolated pure-C++
   WIPs, accepting temporary manifest mismatches when necessary.
2. Remove the product-tier audio layout pad and convert brittle blank-symbol
   candidate RVAs to stable symbol anchors before deleting bulk exact files.
3. Work the 128-row WIP queue from the residual dashboard, keeping one function
   per translation unit until it closes.
