# Decompilation Status — 2026-07-16

This checkpoint records the completed 50% recovery session after a fresh VC4
build, full function match, strict mask audit, Product-reachability audit,
strict EXE/DLL links, whole-PE comparisons, source-policy review, and asset
hygiene review.

## Headline

The current policy-compliant masked instruction score is
**32,383/64,499 (50.21%)**. This is the five-point cadence metric. It is a
function-level source-recovery measurement, not a claim that 50.21% of the
final executable bytes are already in their final positions.

| Scope | Accepted functions | Instructions | Body bytes |
|---|---:|---:|---:|
| `Oregon32.exe` | 657/788 (83.38%) | 29,630/61,746 (47.99%) | 92,522/199,963 (46.27%) |
| `OREGON32.DLL` | 69/69 (100.00%) | 2,753/2,753 (100.00%) | 7,765/7,765 (100.00%) |
| **Combined** | **726/857 (84.71%)** | **32,383/64,499 (50.21%)** | **100,287/207,728 (48.28%)** |

The authoritative fresh matcher reports 727 byte matches, 130 expected WIP
mismatches, and zero errors. One matching WIP row,
`OtMfcSehUnwindFunclet_00422080`, is deliberately excluded from policy
coverage pending a valid Product promotion. Accepted coverage consists of 525
Product-reachable C++ rows and 201 genuine VC4 toolchain-library rows. No ASM,
Product-unreachable C++, WIP row, or zero-byte comparison receives credit.

## 50% recovery work

Relative to the reviewed 45% checkpoint, accepted coverage increased by 254
rows, 3,271 instructions, and 11,317 body bytes. This pass converted the large
set of already-understood Product dependencies and compiler-generated C++
lifecycle fragments into explicit, reachable source evidence, while retaining
honest WIP status wherever clean VC4 C++ did not reproduce the original bytes.

The final source-shaping wave added these notable exact Product routines:

- `OtRecordHuntOutcomeMessage` (253 instructions);
- `OtToggleMenuItemCheckState` (31 instructions);
- `OtRollHuntTargetSpawnChance` (68 instructions);
- `OtAdvanceWeatherState` (124 instructions);
- `OtRiver_TickRaftAnimation` (60 instructions); and
- `OtPaintHuntResultsText` (483 instructions), the checkpoint closer.

The paint routine is a complete readable reconstruction of the hunt-results
text and drawing flow. Two one-argument `const` summary predicates were the
semantic source shape that made VC4 retain the original load and comparison
order. Its 1,428-byte body matches after excluding 31 validated four-byte
address/call operands.

Several near matches remain honest WIPs. `OtTrailDivideDialogProc` is exact in
size and instruction schedule but retains three non-maskable register-selection
bytes. `OtAdvanceHuntTargets`, `OtSetupInitHuntDialog`,
`OtUpdateTrailViewportRouteStripState`, and the loss-adjustment and palette
lanes likewise remain uncredited because their clean Product forms do not yet
close exactly. No ASM, `volatile`, fake dependency, or compiler-entropy nudge
was accepted to cross the threshold.

## Verification and mask contract

- Manifest inventory: 857/857 rows validated, 788 EXE and 69 DLL.
- Fresh matcher: 726 policy passes, 130 allowed WIPs, one uncredited
  promotion-ready WIP, and zero verifier errors.
- Mask layout: 691 masked rows and 166 maskless rows.
- Strict audit: all 4,793 ranges and all 19,272 masked bytes validated; zero
  partial ranges, unexplained bytes, debt rows, or full-function masks.
- Actual matches: 53 raw and 674 masked. The verifier compares
  82,796/101,552 accepted range bytes directly (81.53%).
- Product reachability: all 525 accepted C++ rows resolve to the canonical
  Product graph; zero accepted C++ rows are Product-unreachable.
- Product source audit: 225 manifest roots / 248-file quoted-include closure,
  with no null anchors, empty/trivial/sink-only dependencies, recovery
  includes, `volatile` shaping, absolute code pointers, or compiler-entropy
  markers.
- The strict Product link independently scans the complete selected source
  closure and reports zero ASM-bearing sources.

The matcher binds schema-version-3 results to SHA-256 hashes of the manifest,
original images, candidate images, and maps. Contract tests prove that stale
inputs, invalid implementation kinds, full-function masks, impossible
maskless matches, and masked-import identity mismatches are rejected.

Mask validation establishes original-image operand shape. Paired HIGHLOW
imports are also identity-checked, but most rel32 and data operands are not yet
proven to resolve to the same semantic target. The 50.21% score therefore
remains provisional until target-identity verification is complete.

## Can it compile to an executable?

Yes for strict VC4 linkability, no for a runnable Oregon Trail reconstruction.
The canonical Product EXE links without `/FORCE` from 225 Product objects plus
one synthetic CRT entry anchor, with zero recovery objects, zero `_exact`
objects, and zero unresolved symbols.

The synthetic `WinMain` immediately returns 0. The image is therefore a
compiler/linker closure artifact, not a playable executable.

Fresh whole-image EXE comparison:

- original: 3,994,624 bytes,
  SHA-256 `c81585430a7918f64e4f1af13177c4b533a42179b508c43bb2ab5bcced24c35f`;
- candidate: 3,928,064 bytes,
  SHA-256 `0015137a29f61b816fb61cad29cb638db9520a8823d0932cc5602f05080b83a3`;
- positional agreement: 867,719/3,994,624 bytes (21.722170%); and
- `.text` positional agreement: 6,495/220,672 bytes (2.943282%).

The EXE has seven sections rather than six, a different entry point and import
order, shifted section layout, and a different hash. It remains far from the
final 1:1 gate despite crossing 50% function-level instruction coverage.

The independently rebuilt Product DLL is 23,601,152 bytes and matches
23,599,012 positions (99.990933%). Its `.rdata`, `.data`, and `.reloc`
sections are exact, while four `.text` bytes, eight import bytes, 2,124
resource-directory bytes, and the PE timestamp still differ. Because this
image is resource-dominated, that percentage is not a source-completion claim.

## Repository and build hygiene

- No original game binary, media, or extracted asset is tracked or pending.
- `Sample/`, `a/`, build artifacts, and extracted `resources/otwin32/`
  payloads remain ignored; only the resource workflow README is tracked.
- The pending work is confined to decompilation source, recovery notes, and
  verification tooling. No Viewer feature changes are mixed into the commit.
- The VC4 candidate build, strict Product EXE and DLL links, full matcher,
  strict mask audit, source-policy audit, and both verification contract suites
  pass.
- The host CMake build passes; `ctest` passes 1/1.
- OregonTrailViewer passes 152/152 tests.

## Next checkpoint

Pause and review at 50% before beginning the next recovery session. The 55%
threshold is 35,475 accepted instructions, requiring 3,092 more. Whole-PE
identity, runnability, non-import operand-target verification, and historical
unselected ASM/register cleanup remain separate tracked obligations.
