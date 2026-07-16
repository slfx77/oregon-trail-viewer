# Decompilation Status — 2026-07-16

This checkpoint records the completed 45% recovery session after a fresh VC4
build, full function match, strict mask audit, Product-reachability audit,
strict EXE/DLL links, whole-PE comparisons, source-policy review, and asset
hygiene review.

## Headline

The current policy-compliant masked instruction score is
**29,112/64,499 (45.14%)**. This is the five-point cadence metric. It is a
function-level source-recovery measurement, not a statement that 45.14% of the
final executable bytes are in their final positions.

| Scope | Accepted functions | Instructions | Body bytes |
|---|---:|---:|---:|
| `Oregon32.exe` | 403/788 (51.14%) | 26,359/61,746 (42.69%) | 81,205/199,963 (40.61%) |
| `OREGON32.DLL` | 69/69 (100.00%) | 2,753/2,753 (100.00%) | 7,765/7,765 (100.00%) |
| **Combined** | **472/857 (55.08%)** | **29,112/64,499 (45.14%)** | **88,970/207,728 (42.83%)** |

The authoritative fresh matcher reports 477 matches, 380 expected WIP
mismatches, and zero errors. Five matching WIP rows are promotion candidates
but are deliberately excluded from policy coverage. Accepted coverage consists
of 271 Product-reachable C++ rows and 201 genuine VC4 toolchain-library rows.
No ASM, Product-unreachable C++, WIP row, or zero-byte comparison receives
credit.

## Why the function count fell while instruction coverage rose

The previous checkpoint over-credited many tiny rows. This audit made the
metric stricter instead of preserving a flattering function percentage:

- 28 substantial semantic functions were promoted, adding 5,020 instructions
  and 16,638 body bytes;
- 271 rows were demoted, removing 2,058 instructions and 7,099 body bytes of
  prior credit; and
- the net change is +2,962 instructions and +9,539 body bytes.

Most demotions are small compiler/EH/positioned-bitmap fragments that lacked an
acceptable Product source. Other demotions include semantic candidates that no
longer matched after canonical Product retargeting, and two menu dispatchers
whose exact shape depended on fake dependencies. They remain readable WIPs and
receive no credit until they close honestly.

The final demotion was `OtProbeIndexedDisplayCapability`: its byte match relied
on an unreferenced duplicate predecessor changing VC4 register allocation via
translation-unit context. The predecessor is gone, the clean semantic body is
an unmasked WIP, and the Product audit now rejects compiler-entropy markers and
`/d2` shaping disclosures.

Seven DLL rows were corrected from handwritten C++ aliases to their real VC4
`LIBCMT` identities: `__lockexit`, `__unlockexit`, `__heap_term`,
`___initmbctable`, `___set_app_type`, `_DllMain@12`, and `__errno`. This changes
source attribution, not coverage.

## 45% recovery work

The promoted Product C++ spans several subsystems:

- dialog initialization: trail event, welcome, title, who-am-I, trail game,
  and hunt setup;
- trail runtime: event-table construction, random-event rolling, journal
  append/window setup, game-date and party-health updates, pace/action control,
  timed transitions, and supporting event state;
- hunt runtime: result-dialog handling, falling-target removal, redraw, and
  setup/lifecycle dependencies;
- application/graphics: control positioning and enable state, leaderboard and
  store totals, foreground clipping, and raw indexed-bitmap construction; and
- river runtime: loss-list and ox-loss processing.

`OtSetupInitHuntDialog` contributes 158 accepted instructions. Its recovered
hunt-state constructor is an authentic Product dependency and closes the strict
link, but the constructor itself remains WIP and receives no byte-match credit.

## Verification and mask contract

- Manifest inventory: 857/857 rows validated, 788 EXE and 69 DLL.
- Mask layout: 678 masked rows and 179 maskless rows.
- Strict audit: all 4,582 ranges and all 18,428 masked bytes validated; zero
  partial ranges, unexplained bytes, debt rows, or full-function masks.
- Actual matching ranges: 52 raw matches and 425 masked matches. The verifier
  compares 74,466/91,534 range bytes directly (81.35%).
- Product reachability: all 271 accepted C++ rows resolve to the canonical
  Product graph; zero accepted C++ rows are Product-unreachable.
- Product source audit: 206 manifest roots / 229-file quoted-include closure,
  with no ASM, volatile shaping, null callbacks/help pointers, absolute pointer
  anchors, recovery includes, or empty/trivial/sink-only dependencies.
  Compiler-entropy markers are also rejected and currently zero.

Mask validation establishes that excluded bytes have an original-image address
or direct-control operand shape. It does not yet prove every candidate operand
resolves to the same import, function, or data object. The 45.14% score is
therefore provisional until target-identity verification is added.

## Can it compile to an executable?

Yes for strict VC4 linkability, no for a runnable Oregon Trail reconstruction.
The canonical Product EXE links without `/FORCE` from 206 Product objects plus
one synthetic CRT entry anchor, with zero recovery objects, zero `_exact`
objects, and zero unresolved symbols. This closes the earlier unresolved-
dependency feasibility question for the current Product graph.

The synthetic `WinMain` immediately returns 0. The linked image is therefore a
compiler/linker closure artifact, not a playable executable.

Fresh whole-image EXE comparison:

- original: 3,994,624 bytes,
  SHA-256 `c81585430a7918f64e4f1af13177c4b533a42179b508c43bb2ab5bcced24c35f`;
- candidate: 3,910,144 bytes,
  SHA-256 `6a0c36a2c24cb49b08c367f4d222b156ba9cedf8a3710d9b1b57a4df89d71f28`;
- positional agreement: 852,510/3,994,624 bytes (21.341433%); and
- `.text` positional agreement: 5,707/220,672 bytes (2.586191%).

The EXE section count/layout, entry point, imports, and SHA-256 differ. This is
far from the final 1:1 gate even though function-level semantic recovery has
crossed 45%.

The independently rebuilt Product DLL is 23,601,152 bytes and matches
23,599,012 positions (99.990933%). Its `.rdata`, `.data`, and `.reloc` sections
are exact, but the image still differs in `.text`, imports, resource-directory
timestamps, and the PE timestamp. Because it is resource-dominated, that high
percentage is not a source-recovery completion claim.

## Repository and build hygiene

- No original game binary or asset is tracked in the current tree or found by
  the suspicious-name/extension scan of reachable Git history.
- `Sample/` and extracted `resources/otwin32/` payloads remain ignored; only the
  resource workflow README is tracked.
- The working changes are confined to decompilation documentation,
  `src/otwin/`, and `tools/otmatch/`; no Viewer project changes are mixed in.
- VC4 candidate build, strict Product EXE and DLL links, matcher, strict mask
  audit, source-policy audit, and metrics contract tests pass.
- Host CMake build passes; `ctest` passes 1/1.
- OregonTrailViewer passes 152/152 tests. One pre-existing analyzer warning for
  an empty exception catch remains.

## Next checkpoint

Pause and review at 45% before beginning the next recovery session. The 50%
threshold is 32,250 accepted instructions, requiring 3,138 more. Whole-PE
identity, runnability, operand-target verification, and remaining historical
ASM/scaffold cleanup stay separate tracked obligations.
