# Sync Trail Action Controls WIP Notes - 2026-06-05

## Scope

- Target row: `OtSyncTrailActionControls_0002d080` / `_OtSyncTrailActionControls_0002d080_Wip`.
- Original binary: `Oregon32.exe`, RVA `0x0002d080`, size `0x317` bytes.
- Added a default-disabled one-function WIP in `src/otwin/_recovery/trail/sync_trail_action_controls_20260605_wip.cpp`.
- Guard macro: `OTWIN_ENABLE_SYNC_TRAIL_ACTION_CONTROLS_20260605_WIP`, default `0`.
- The manifest/root row symbol was not changed. The opt-in probe symbol is `@OtSyncTrailActionControls_0002d080_Wip@16` so it can model ECX-this/`ret 8` without colliding with the existing root scaffold `_OtSyncTrailActionControls_0002d080_Wip`.
- Protected files were intentionally left untouched: no edits to `tools/otmatch/functions.vc40-real-cpp.csv`, `docs/exact-to-semantic-backlog.md`, product TUs, or generated exact scaffolds.

## Original Shape

- This is a thiscall-shaped routine: `ecx` is the trail/dialog state, two stack args follow, and the function returns with `ret 8`.
- State offsets used by the original:
  - `this + 0xa1c`: travel submode.
  - `this + 0xa20`: river crossing mode.
- Preserved register roles in the closest source-shaped probes:
  - `ebx`: state/this.
  - `esi`: cached `GetDlgItem` pointer.
  - `edi`: dialog/window argument.
  - `ebp`: repaint/update argument.
- The first large branch disables the main action controls when river crossing mode is `1` or `2`; otherwise it enables them.
- Ration radio target comes from `g_journeyState->ration_level` at `+0x90`: `0xfd7`, `0xfd8`, or `0xfd9`.
- Pace radio target comes from `g_journeyState->pace_level` at `+0x92`: `0xfde`, `0xfdf`, or `0xfe0`.
- After the pace control, the original sets:
  - `0xfe1` enabled unless river crossing mode is `1` or `2`.
  - `0xfda` enabled only when travel submode is `1` or `2`, `g_trailProgressStopPending` is nonzero, and either `g_activeRouteDescriptor->stop_kind == 2` or `g_journeyState->current_terrain == 0`.
  - `0xfd2`/`0xfd3` as continue/stop style controls: both disabled during river mode `1`/`2`; otherwise `0xfd2` is enabled only for travel submode `1`, and `0xfd3` is enabled for the other non-river modes.

## Builds And Diffs

Default-disabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40_sync_controls_default -DefaultOptimization /Od -SemanticOptimization /O1
```

- Result: build succeeded with existing unrelated warnings.
- The opt-in symbol `@OtSyncTrailActionControls_0002d080_Wip@16` is absent from the default-disabled map.
- Existing root scaffold baseline in the default artifact:
  - Artifact: `artifacts\otmatch\vc40_sync_controls_default\otwin-match-candidates.dll`
  - Symbol: `_OtSyncTrailActionControls_0002d080_Wip`
  - Candidate RVA: `0x00051450`
  - Focused raw residual: `776 / 791`

Final retained source-faithful opt-in probe:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40_sync_controls_probe7 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_SYNC_TRAIL_ACTION_CONTROLS_20260605_WIP=1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x2d080 -Size 0x317 -CandidatePath artifacts\otmatch\vc40_sync_controls_probe7\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\vc40_sync_controls_probe7\otwin-match-candidates.map -CandidateSymbol "@OtSyncTrailActionControls_0002d080_Wip@16"
```

- Result: build succeeded with existing unrelated warnings.
- Artifact: `artifacts\otmatch\vc40_sync_controls_probe7\otwin-match-candidates.dll`
- Symbol: `@OtSyncTrailActionControls_0002d080_Wip@16`
- Candidate RVA: `0x00068860`
- Candidate object: `src_otwin__recovery_trail_sync_trail_action_controls_20260605_wip.obj`
- Focused raw residual: `714 / 791`
- Candidate text size in object disassembly: `0x2e9`, shorter than the `0x317` original window.

Best raw byte-shape probe observed during iteration:

- Artifact: `artifacts\otmatch\vc40_sync_controls_probe6\otwin-match-candidates.dll`
- Symbol: `@OtSyncTrailActionControls_0002d080_Wip@16`
- Candidate RVA: `0x00068860`
- Focused raw residual: `704 / 791`
- This probe was not retained as the final source shape because it folded the post-pace FDA/FD2/FD3 tail under the river-mode branch instead of keeping the original decision ladder.

## Mask Audit

This is not byte-identical and not legal-mask-only.

Maskable relocation-like differences include:

- `GetDlgItem` import slot load.
- Absolute global references for `g_journeyState`, `g_activeRouteDescriptor`, and `g_trailProgressStopPending`.
- Direct `call rel32` targets for the known exact helper `_OtSetControlEnabledState_WorkerPromotion_RealCpp@12`.

Non-maskable hard differences:

- The original emits `mov ecx, ebx` immediately before every call to `OtSetControlEnabledState` (`8b cb`). The C declaration for the exact helper links as a stdcall-style direct call and does not emit that thiscall setup. This missing two-byte instruction before each helper call is the dominant shift and cannot be treated as a legal relocation mask.
- A C++ member-call alias was investigated but not kept: VC4 `link.exe` rejected `/alternatename` with `LNK4044`, then left the member-call symbol unresolved (`LNK2001`). Adding a thunk/helper definition would violate this task's one-function WIP scope, and product/exact scaffolds were out of scope.
- The final source-faithful probe therefore matches the broad branch/register/control-selection shape, but every helper-call site is still short by the missing ECX setup.
- The final candidate body is shorter than the original comparison window, so the tail of the focused 791-byte comparison falls into post-function bytes.

## Verdict

Blocked for byte closure in pure scoped source. The retained WIP documents the semantic control-flow shape and compiles only when explicitly enabled, but the best source-faithful focused residual is `714 / 791`, and the best raw probe observed was `704 / 791`. The remaining hard blocker is the non-maskable missing `mov ecx, ebx` before the exact helper calls.

## Product Closure - 2026-07-16

The earlier isolated-probe verdict above is retained as recovery history, but
it no longer describes the Product implementation. The canonical member
dependency now emits the required `mov ecx, ebx` call setup, and the Product
source in `src/otwin/app/utility_stubs.cpp` expresses each dialog lookup through
the typed address of the genuine `GetDlgItem` import. This lets VC4 retain the
IAT target in `ESI` across the repeated lookups without a mutable source proxy.

Two fresh isolated VC4 `/O1` builds produced the original `0x317`-byte body.
The focused schema-3 verifier reported a match in both builds: all 663
non-masked bytes are exact, while the remaining 128 raw differences are the
existing 32 import, global-address, and direct-call operands. A focused
`audit-function-masks.ps1 -RequireValidated` run classified all 32 ranges as
full known operands, with zero partial or unexplained bytes and zero mask debt.

The Product row is therefore suitable for promotion from `wip` to `match`
without changing its symbol, object, or mask.
