# Decompilation Metrics

The five-point cadence headline is **policy-compliant masked instruction
coverage** across `Oregon32.exe` and `OREGON32.DLL`:

- the VC4 matcher must actually report `match` for the row;
- `implementation_kind` must be `cpp` or `toolchain-lib`, never `asm`;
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
  -ResultsCsvPath artifacts\otmatch\vc40\mask-audit.csv

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\report-progress-metrics.ps1 `
  -VerifierResultsPath artifacts\otmatch\vc40\function-match-results.csv `
  -MaskAuditResultsPath artifacts\otmatch\vc40\mask-audit.csv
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

## Verified baseline — 2026-07-14

| Scope | Policy functions | Policy instructions | Policy body bytes |
|---|---:|---:|---:|
| `Oregon32.exe` | 652/787 (82.85%) | 23,106/61,483 (37.58%) | 70,874/199,054 (35.61%) |
| `OREGON32.DLL` | 69/69 (100.00%) | 2,753/2,753 (100.00%) | 7,765/7,765 (100.00%) |
| **Combined** | **721/856 (84.23%)** | **25,859/64,236 (40.26%)** | **78,639/206,819 (38.02%)** |

All 721 passing rows are policy-compliant: 530 select recovered C++ and 191
select original-toolchain library implementations. No manifest row selects
ASM. Nine formerly ASM-backed rows now match as pure C++; four intentionally
remain explicit pure-C++ WIPs while their code generation is recovered.
The provenance review also found two rows whose raw candidate RVAs landed
inside a naked `_emit` scaffold despite being labeled C++; both are now
unmasked pure-C++ WIPs and receive no credit.

Current manifest mask debt is 14,424 bytes across 663 rows. Passing rows use
14,408 accepted masked bytes; 65,108 of their 79,516 bytes are actually
compared (81.88%). The mask audit records full, partial, and unexplained
operand evidence for every range. There are no wholly unexplained mask ranges
and no full-function masks; rows containing partial evidence remain an
explicit review queue, not silent proof of equivalence.

Excluding all 96 partial-evidence rows gives a conservative
**mask-shape-audited lower bound** of 18,612/64,236 instructions (28.97%) and
57,767/206,819 body bytes (27.93%) across 625 functions. This lower bound only
shows that each retained mask aligns with an address-shaped field in the
original image. The current audit does not decode instruction boundaries or
prove that the candidate operand resolves to the same import, function, or
data object, so even this is not a final semantic-target proof.

## Five-point cadence

Each five percentage points is approximately 3,212 of the 64,236 discovered
instructions. Integer checkpoints use `ceil(total * percent / 100)`.

| Checkpoint | Required instructions | Additional from baseline |
|---:|---:|---:|
| 40% | 25,695 | achieved (+164) |
| 45% | 28,907 | 3,048 |
| 50% | 32,118 | 6,259 |
| 55% | 35,330 | 9,471 |

At every provisional masked checkpoint, pause for a clean VC4 rebuild, fresh
schema-v2 matcher results, zero unexpected matcher regressions/errors, mask and
ASM review, per-program metrics, asset hygiene, whole-PE product-target
comparison where available, documentation cleanup, and a deliberate commit.

## Separate whole-binary gate

Function coverage cannot prove a 1:1 binary. Product targets are verified
separately through PE header and section contracts, ordered imports, raw
resource identity, per-section byte diffs, whole-file byte diffs, and final
SHA-256 equality. Masks are never used for the final whole-file gate.

At this checkpoint the strict pure-C++/no-ASM EXE graph fails to link with 75
unresolved dependencies. An explicitly unsafe `/FORCE:UNRESOLVED` diagnostic
is non-runnable and only about 21.32% positionally equal to the original whole
file. The DLL product-WIP links and has 23,599,012/23,601,152 matching
whole-file positions (99.990933%); because the image is resource-dominated,
that result is a reconstruction diagnostic rather than recovered-source
completion.
