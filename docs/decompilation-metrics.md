# Decompilation Metrics

The five-point cadence headline is **policy-compliant masked instruction
coverage** across `Oregon32.exe` and `OREGON32.DLL`:

- the VC4 matcher must actually report `match` for the row;
- `expected_status` must be `match`; a matching WIP remains uncredited until
  its source and dependencies are reviewed and promoted;
- `implementation_kind` must be `cpp` or `toolchain-lib`, never `asm`;
- credited `cpp` must be reachable from the canonical Product graph, while a
  credited `toolchain-lib` row must identify a genuine VC4 library body;
- at least one byte must be compared after masks; and
- the numerator is the Ghidra instruction count for fully closed functions.

Function count remains a queue metric, not the headline. The remaining WIP
functions are much larger than the already-closed functions, so function count
materially overstates recovery progress. Masked matches measure normalized
code shape. The headline is provisional until every masked operand's identity
is proven in both images; it is not whole-PE identity.

## Authoritative workflow

Build the VC4 comparison fixtures, write machine-readable matcher results, and
then report progress:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -DefaultOptimization /Od -SemanticOptimization /O1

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

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\audit-function-masks.ps1 `
  -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" `
  -ResultsCsvPath artifacts\otmatch\vc40\mask-audit.csv `
  -RequireValidated

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\report-progress-metrics.ps1 `
  -VerifierResultsPath artifacts\otmatch\vc40\function-match-results.csv `
  -MaskAuditResultsPath artifacts\otmatch\vc40\mask-audit.csv `
  -RequireProductReachability
```

Refresh the Ghidra denominators only when function discovery changes:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\ghidra\otwin32\run_function_metrics.ps1
```

The matcher emits schema-v2 results with SHA-256 hashes of the manifest,
original PE, selected candidate PE, and candidate map. The reporter verifies
those hashes against the current files and rejects stale builds/results. It
also rejects missing, duplicate, extra, or inconsistent verifier and mask-audit
rows. It never infers match status from the presence of a manifest row.

The generated mask-audit and Ghidra metric CSVs are content-joined to the
manifest but do not yet carry their own source-image/generator provenance
hashes. Regenerate both inputs for each checkpoint. Binding those artifacts to
their original images and generator revisions remains verification hardening
debt; this is another reason the percentages are provisional.

## Verified 45% checkpoint — 2026-07-16

| Scope | Policy functions | Policy instructions | Policy body bytes |
|---|---:|---:|---:|
| `Oregon32.exe` | 403/788 (51.14%) | 26,359/61,746 (42.69%) | 81,205/199,963 (40.61%) |
| `OREGON32.DLL` | 69/69 (100.00%) | 2,753/2,753 (100.00%) | 7,765/7,765 (100.00%) |
| **Combined** | **472/857 (55.08%)** | **29,112/64,499 (45.14%)** | **88,970/207,728 (42.83%)** |

The fresh matcher reports 477 byte matches, 380 expected WIP mismatches, and
zero verifier errors. Five of those matches are still WIP promotion candidates
and receive no policy credit. The 472 accepted rows comprise 271
Product-reachable C++ functions and 201 genuine original-toolchain library
functions. No Product-unreachable C++, ASM, or zero-byte comparison contributes
to the score.

This checkpoint deliberately made the function count less flattering. The
session promoted 28 substantial semantic functions worth 5,020 instructions
and demoted 271 rows worth 2,058 instructions whose previous credit depended on
legacy exact fragments, compiler thunks, recovery-only placement, or fake/
shape-only dependencies. The net instruction gain is 2,962. The final demotion
removed a display-capability match that depended on an unreferenced
translation-unit context predecessor; the Product audit now rejects such
compiler-entropy markers. Seven DLL rows were also reattributed from handwritten
C++ aliases to their actual VC4
`LIBCMT` identities; that correction changes attribution, not coverage.

The promoted work spans application/dialog setup, trail-event construction and
dispatch, journal and leaderboard handling, hunt lifecycle/setup, river-loss
handling, graphics loading, and trail-game initialization. In particular,
`OtInitTrailEventDialog`, `OtInitWelcomeDialog`, `OtInitTitleDialog`,
`OtInitWhoAmIDialog`, `OtInitTrailGameDialog`, and
`OtSetupInitHuntDialog` now close from readable Product C++. The hunt-state
constructor is an authentic Product dependency but remains an explicit WIP and
receives no match credit.

The strict mask audit now validates all 4,582 ranges and all 18,428 masked bytes
across 678 masked manifest rows. There are zero partial or unexplained ranges,
zero rows with mask debt, and no full-function masks. Across the 477 actual
matcher passes, 74,466 of 91,534 range bytes are compared directly (81.35%);
the other 17,068 bytes are normalized address/control operands. This proves
operand shape only, not that every candidate operand resolves to the same
semantic target, so the headline remains provisional.

## Five-point cadence

Each five percentage points is approximately 3,225 of the 64,499 discovered
instructions. Integer checkpoints use `ceil(total * percent / 100)`.

| Checkpoint | Required instructions | Additional from checkpoint |
|---:|---:|---:|
| 45% | 29,025 | reached by 87 |
| 50% | 32,250 | 3,138 |
| 55% | 35,475 | 6,363 |
| 60% | 38,700 | 9,588 |

The 45% gate is complete. Pause here for review and cleanup before beginning
the 45-to-50% session; the next target requires 3,138 additional accepted
instructions.

At every provisional masked checkpoint, pause for a clean VC4 rebuild, fresh
schema-v2 matcher results, zero unexpected matcher regressions/errors, mask and
ASM review, per-program metrics, asset hygiene, whole-PE product-target
comparison where available, documentation cleanup, and a deliberate commit.

## Separate whole-binary gate

Function coverage cannot prove a 1:1 binary. Product targets are verified
separately through PE header and section contracts, ordered imports, raw
resource identity, per-section byte diffs, whole-file byte diffs, and final
SHA-256 equality. Masks are never used for the final whole-file gate.

At this checkpoint the canonical pure-C++/no-ASM EXE graph links under VC4
without `/FORCE`, using 206 Product objects plus one synthetic CRT anchor, zero
recovery objects, and zero unresolved references. This establishes strict
symbol closure only: the synthetic `WinMain` returns zero, so the image is not
a runnable or complete reconstruction. The candidate is 3,910,144 bytes versus
the original's 3,994,624 and matches 852,510 positional bytes (21.341433%);
`.text` matches only 5,707/220,672 positions (2.586191%). Its SHA-256 differs,
its section layout differs, and its import order differs.

The independently rebuilt DLL product-WIP is 23,601,152 bytes and matches
23,599,012 positions (99.990933%). That image is overwhelmingly resource data;
its result is a useful reconstruction diagnostic, not a recovered-source
completion score. A fresh VC4 link can shift timestamp bytes, while final 1:1
acceptance requires exact bytes and equal SHA-256 with no masks.
