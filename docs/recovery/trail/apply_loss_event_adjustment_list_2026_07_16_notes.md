# `OtApplyLossEventAdjustmentList_0001a660` Product WIP, 2026-07-16

## Outcome

The loss-adjustment routine is now represented by a typed Product `thiscall`
method in `src/otwin/trail/apply_loss_event_adjustment_list.cpp`. The former
`cdecl` approximation and its factoring helper were removed from
`trail_daily_state_runtime.cpp`. Existing array-based Product callers remain
reachable through a small ABI bridge in `trail_event_dependency_bridges.cpp`.

The recovered method is ordinary semantic C++: it clamps every requested loss,
updates shortage flags and wagon-part counts, applies the two-part food loss,
deducts cash, filters already-dead party members, and applies new deaths. It
contains no assembly, byte emission, volatile shaping, or register annotations.

## VC4 result

- Original size: `0x300` bytes, 198 instructions.
- Product candidate size: `0x300` bytes, also 198 instructions.
- Candidate symbol:
  `?OtApplyLossEventAdjustmentList_0041a660_ProductWip@LossEventAdjustmentList_0041a660_ProductWip@@QAEXXZ`.
- Candidate object:
  `src_otwin_trail_apply_loss_event_adjustment_list.obj`.
- Raw residual: `228/768`, down from `265/768` for the first typed Product
  candidate, `731/768` for the former Product `cdecl` candidate, and `570/768`
  for the best June recovery-only `thiscall` WIP.
- Strict mask: 22 aligned `g_journeyState` absolute-address operands, 88 bytes.
- Strict masked residual: `140/680` compared bytes, or `79.41%` matched. This
  is 41 fewer hard differences and 5.87 percentage points better than the
  first typed Product candidate.
- With every original and candidate `g_journeyState` relocation normalized
  for diagnosis: `134/768` differences, or `82.55%` matched.
- First hard difference: `+0xa9`.

The strict original-image mask audit accepts every retained range. Four
candidate address operands in the wagon-shortage region are deliberately not
masked because their loads do not align with address operands in the original;
they remain honest structural differences. Three shortage-block address loads
now align and are covered by newly validated masks; two formerly aligned loads
shifted and their masks were removed.

## Declaration-order sweep

The six genuine method locals were exhaustively compiled in all 720 declaration
orders. No locals, operations, or dependencies were added. The selected order
keeps the candidate at the exact original size and instruction count while
reducing the isolated, honestly masked structural residual from `177/684` to
`137/680`. The linked Product candidate measures `140/680`; the three-byte
difference is from real values in unaligned address operands rather than hidden
structure.

## Exact and aligned regions

- The clamp prefix is exact through `+0xa8` after address relocation.
- The candidate has the original total size and remains instruction-layout
  aligned through the food and party-member tail.
- The wheel-shortage block has the target operation and load order; only the
  `SI`/`DI` roles for the remaining count and shortage flag are reversed.
- The food body differs only in an equivalent comparison orientation once
  aligned address operands are ignored.
- The first party-member loop is now byte-exact.

| Region | Strict differences | Compared bytes |
| --- | ---: | ---: |
| Clamp prefix `+0x000..+0x0a8` | 0 | 137 |
| Oxen shortage `+0x0a9..+0x0fb` | 34 | 79 |
| Clothing and bullets `+0x0fc..+0x11b` | 9 | 28 |
| Wheel shortage `+0x11c..+0x15c` | 8 | 57 |
| Axle shortage `+0x15d..+0x19d` | 51 | 61 |
| Tongue shortage `+0x19e..+0x1de` | 29 | 61 |
| Food and cash `+0x1df..+0x271` | 2 | 127 |
| First party loop `+0x272..+0x2c7` | 0 | 78 |
| Second party loop `+0x2c8..+0x2ff` | 7 | 52 |

## Remaining blockers

The first oxen-shortage block retains load-order and VC4 register-role drift.
The axle and tongue blocks remain the largest load-order/register-allocation
clusters. The second party-member loop now assigns the dead-state constant and
member index to the opposite `ESI`/`EDI` roles; changing the six method-local
orders swaps both party loops together, so no declaration order closes both.
These are compiler-shape differences; the row remains `wip` and no structural
bytes are hidden by masks.

## Verification

The following checks were run from the repository root:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wave50_apply_loss_agent\product_order428 -DefaultOptimization /Od -SemanticOptimization /O1

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0001a660 -Size 0x300 -CandidatePath a\wave50_apply_loss_agent\product_order428\otwin-match-candidates.dll -CandidateMapPath a\wave50_apply_loss_agent\product_order428\otwin-match-candidates.map -CandidateSymbol "?OtApplyLossEventAdjustmentList_0041a660_ProductWip@LossEventAdjustmentList_0041a660_ProductWip@@QAEXXZ"

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath a\wave50_apply_loss_agent\product_order428\otwin-match-candidates.dll -CandidateMapPath a\wave50_apply_loss_agent\product_order428\otwin-match-candidates.map -CandidateLcmtPath a\wave50_apply_loss_agent\product_order428\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath a\wave50_apply_loss_agent\product_order428\otwin-match-candidates-lcmt.map -CandidateDllcrtPath a\wave50_apply_loss_agent\product_order428\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath a\wave50_apply_loss_agent\product_order428\otwin-match-candidates-dllcrt.map -ResultsCsvPath a\wave50_apply_loss_agent\match_order428.csv -SummaryOnly -AllowMismatches

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\audit-function-masks.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -ResultsCsvPath a\wave50_apply_loss_agent\mask_audit_order428.csv -RequireValidated

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\audit-vc4-product-sources.ps1 -SummaryOnly
```

The exhaustive VC4 candidate graph linked successfully, the matcher reported
no verifier errors, the strict mask audit reported zero mask debt, and the
Product source-policy audit reported zero prohibited constructs.

## `55pct-v4` linked-provenance refresh

Unrelated semantic store-dialog changes relinked the Product image without
changing this source or its VC4 object (`8658034434a0057ffd474fe715e62548bcbf944325a2c90368dff31c45c5da2f`).
The hard-offset set remains 140/680 (228/768 raw); only linked operand values
changed. The refreshed candidate PE is
`1b627c36c75942dbd447b32fcce2c2128c2f436ec67eb1bcd62267428c0b7a4d`,
and the mask-aware function SHA-256 is
`b1cd90d9e6e3cfa9f2f873f11806258c51714980572cdbc778b3cf22f6e6316a`.
This is provenance-only rebinding; the freeze disposition is unchanged.
