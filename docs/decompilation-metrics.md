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

## Verified 40% checkpoint — 2026-07-15

| Scope | Policy functions | Policy instructions | Policy body bytes |
|---|---:|---:|---:|
| `Oregon32.exe` | 646/788 (81.98%) | 23,397/61,746 (37.89%) | 71,666/199,963 (35.84%) |
| `OREGON32.DLL` | 69/69 (100.00%) | 2,753/2,753 (100.00%) | 7,765/7,765 (100.00%) |
| **Combined** | **715/857 (83.43%)** | **26,150/64,499 (40.54%)** | **79,431/207,728 (38.24%)** |

All 715 passing rows are policy-compliant: 521 select recovered C++ and 194
select original-toolchain library implementations. No manifest row selects
ASM, no row compares zero bytes, and the fresh verifier run contains zero
errors or unexpected regressions. The 142 mismatches are explicit WIPs and
their remaining residual bytes receive no credit. This includes implementations
deliberately retargeted to the canonical Product graph when that move changed
genuine VC4 opcode or register shape;
they receive no byte-match credit until their source shape is recovered.

The checkpoint added ten pure-C++ closures worth 1,607 instructions:
food-spoilage dispatch, three river outcomes, river-choice processing and its
finalizer, trail-view refresh, trail-action control sync, sprite-buffer pixel
sampling, and general-store control layout. The sampler is raw byte-exact; the
other nine use only audited address or direct-call operand masks.

Current manifest mask debt is 14,618 bytes across 656 rows. Passing rows use
14,602 accepted masked bytes; 65,706 of their 80,308 bytes are actually
compared (81.82%). The mask audit records 3,474 full, 223 partial, and zero
unexplained operand ranges. There are no full-function masks; the 83 rows
containing partial evidence remain an explicit review queue, not silent proof
of equivalence.

Excluding all 83 partial-evidence rows gives a conservative
**mask-shape-audited lower bound** of 19,786/64,499 instructions (30.68%) and
61,315/207,728 body bytes (29.52%) across 632 functions. This lower bound only
shows that each retained mask aligns with an address-shaped field in the
original image. The current audit does not decode instruction boundaries or
prove that the candidate operand resolves to the same import, function, or
data object, so even this is not a final semantic-target proof.

## Five-point cadence

Each five percentage points is approximately 3,225 of the 64,499 discovered
instructions. Integer checkpoints use `ceil(total * percent / 100)`.

| Checkpoint | Required instructions | Additional from checkpoint |
|---:|---:|---:|
| 40% | 25,800 | reached by 350 |
| 45% | 29,025 | 2,875 |
| 50% | 32,250 | 6,100 |
| 55% | 35,475 | 9,325 |

The earlier provisional 40% checkpoint did not survive the canonical Product
retarget audit: several accepted matcher/recovery call surfaces were replaced
with real Product implementations and honestly reported WIP. This recovery
session regained and independently verified the 40% gate; the next scheduled
review is 45%.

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
without `/FORCE`, using 165 Product objects plus one synthetic CRT anchor, zero
recovery objects, and zero unresolved references. This establishes strict
symbol closure only: the synthetic `WinMain` returns zero, so the image is not
a runnable or complete reconstruction. It is 3,909,632 bytes versus the
original's 3,994,624 and matches 852,270 positional bytes (21.335425%); `.text`
matches only 5,770/220,672 bytes (2.614740%). The DLL product-WIP separately
matches 23,599,012/23,601,152 whole-file positions (99.990933%); because that
image is resource-dominated, both results are reconstruction diagnostics rather
than recovered-source completion. A fresh VC4 link can shift the whole-file
count by a few timestamp bytes; the `.text` figure is unchanged.
