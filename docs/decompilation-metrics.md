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

## Verified baseline — 2026-07-15

| Scope | Policy functions | Policy instructions | Policy body bytes |
|---|---:|---:|---:|
| `Oregon32.exe` | 636/788 (80.71%) | 21,790/61,746 (35.29%) | 66,545/199,963 (33.28%) |
| `OREGON32.DLL` | 69/69 (100.00%) | 2,753/2,753 (100.00%) | 7,765/7,765 (100.00%) |
| **Combined** | **705/857 (82.26%)** | **24,543/64,499 (38.05%)** | **74,310/207,728 (35.77%)** |

All 705 passing rows are policy-compliant: 511 select recovered C++ and 194
select original-toolchain library implementations. No manifest row selects
ASM, no row compares zero bytes, and the fresh verifier run contains zero
errors or unexpected regressions. The 152 mismatches are explicit, unmasked
WIPs. This includes implementations deliberately retargeted to the canonical
Product graph when that move changed genuine VC4 opcode or register shape;
they receive no byte-match credit until their source shape is recovered.

Current manifest mask debt is 13,514 bytes across 647 rows. Passing rows use
13,498 accepted masked bytes; 61,689 of their 75,187 bytes are actually
compared (82.05%). The mask audit records 3,200 full, 223 partial, and zero
unexplained operand ranges. There are no full-function masks; the 83 rows
containing partial evidence remain an explicit review queue, not silent proof
of equivalence.

Excluding all 83 partial-evidence rows gives a conservative
**mask-shape-audited lower bound** of 18,179/64,499 instructions (28.18%) and
56,194/207,728 body bytes (27.05%) across 622 functions. This lower bound only
shows that each retained mask aligns with an address-shaped field in the
original image. The current audit does not decode instruction boundaries or
prove that the candidate operand resolves to the same import, function, or
data object, so even this is not a final semantic-target proof.

## Five-point cadence

Each five percentage points is approximately 3,225 of the 64,499 discovered
instructions. Integer checkpoints use `ceil(total * percent / 100)`.

| Checkpoint | Required instructions | Additional from baseline |
|---:|---:|---:|
| 40% | 25,800 | 1,257 |
| 45% | 29,025 | 4,482 |
| 50% | 32,250 | 7,707 |
| 55% | 35,475 | 10,932 |

The earlier provisional 40% checkpoint did not survive the canonical Product
retarget audit: several accepted matcher/recovery call surfaces were replaced
with real Product implementations and now honestly report WIP. The next review
gate is therefore 40%, not 45%.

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
without `/FORCE`, using 161 Product objects plus one synthetic CRT anchor, zero
recovery objects, and zero unresolved references. This establishes strict
symbol closure only: the synthetic `WinMain` returns zero, so the image is not
a runnable or complete reconstruction. It is 3,907,584 bytes versus the
original's 3,994,624 and matches 830,774 positional bytes (20.797302%); `.text`
matches only 5,619/220,672 bytes (2.546313%). The DLL product-WIP separately
matches 23,599,012/23,601,152 whole-file positions (99.990933%); because that
image is resource-dominated, both results are reconstruction diagnostics rather
than recovered-source completion. A fresh VC4 link can shift the whole-file
count by a few timestamp bytes; the `.text` figure is unchanged.
