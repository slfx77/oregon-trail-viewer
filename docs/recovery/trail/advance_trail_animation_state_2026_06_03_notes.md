# OtAdvanceTrailAnimationState_0002d490 WIP Notes

Date: 2026-06-03

Target:

- Manifest row: `OtAdvanceTrailAnimationState_0002d490`
- Original: `Oregon32.exe`, VA `0x0042d490`, RVA `0x0002d490`, size `0x140`
- Current manifest symbol: `_OtAdvanceTrailAnimationState_0002d490_Wip`
- Current row status: WIP semantic conversion
- New isolated WIP TU: `src/otwin/_recovery/trail/advance_trail_animation_state_20260603_wip.cpp`
- Enable macro: `OTWIN_ENABLE_ADVANCE_TRAIL_ANIMATION_STATE_20260603_WIP`

Scope:

- No manifest, backlog, generated exact scaffold, or shared product TU edits.
- The new TU is default-disabled. A default build in `a\atasd` still selects
  `_OtAdvanceTrailAnimationState_0002d490_Wip` at candidate RVA `0x0004e4a0`
  and measures the existing `310 / 320` residual.

Focused candidate build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\atas1 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_ADVANCE_TRAIL_ANIMATION_STATE_20260603_WIP=1
```

Best measured candidate:

- Symbol:
  `?OtAdvanceTrailAnimationStateWip3_20260603_RealCpp@TrailAnimationState_0002d490_20260603@@QAEXPAX@Z`
- Artifact dir: `a\atas1`
- Candidate RVA: `0x00052ef0`
- Raw diff: `161 / 320`
- Diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002d490 -Size 0x140 `
  -CandidatePath a\atas1\otwin-match-candidates.dll `
  -CandidateMapPath a\atas1\otwin-match-candidates.map `
  -CandidateSymbol "?OtAdvanceTrailAnimationStateWip3_20260603_RealCpp@TrailAnimationState_0002d490_20260603@@QAEXPAX@Z" `
  -DumpHex
```

Raw diff offsets:

```text
0x9, 0xa, 0xb, 0x19, 0x1a, 0x1f, 0x20, 0x21, 0x22, 0x51, 0x52,
0x5d, 0x5e, 0x5f, 0x60, 0x75, 0x76, 0x77, 0x78, 0x8f, 0x90,
0x91, 0x92, 0x98, 0x9d, 0x9e, 0xa2, 0xb0, 0xb1, 0xb2, 0xb3,
0xb5, 0xb7, 0xb8, 0xb9, 0xba, 0xbf, 0xc0, 0xc1, 0xc2, 0xc3,
0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xcb, 0xcc, 0xcd,
0xce, 0xcf, 0xd0, 0xd1, 0xd2, 0xd4, 0xd5, 0xd6, 0xd7, 0xd8,
0xd9, 0xda, 0xdb, 0xdc, 0xdd, 0xde, 0xdf, 0xe0, 0xe1, 0xe2,
0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xeb, 0xec,
0xed, 0xee, 0xef, 0xf0, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6,
0xf7, 0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe, 0xff, 0x100,
0x101, 0x102, 0x103, 0x104, 0x105, 0x106, 0x107, 0x108, 0x109,
0x10c, 0x10d, 0x10e, 0x10f, 0x110, 0x111, 0x112, 0x113, 0x114,
0x115, 0x116, 0x117, 0x119, 0x11a, 0x11b, 0x11c, 0x11d, 0x11e,
0x11f, 0x120, 0x121, 0x122, 0x123, 0x124, 0x125, 0x126, 0x127,
0x128, 0x129, 0x12a, 0x12b, 0x12c, 0x12d, 0x12e, 0x12f, 0x130,
0x131, 0x132, 0x133, 0x134, 0x135, 0x136, 0x137, 0x138, 0x139,
0x13a, 0x13b, 0x13c, 0x13d, 0x13e, 0x13f
```

Legal mask candidates before the structural blocker:

- `0x08-0x0b`: direct call displacement to `OtRecomputeTrailTravelMetrics`
- `0x19-0x1c`: direct call displacement to `OtComputeTrailProgressRange`
- `0x1f-0x22`: abs32 global `g_trailProgressStopPending`
- `0x51-0x54`: direct call displacement to `OtCheckForTrailStopTransition`
- `0x5d-0x60`: abs32 global `g_trailProgressStopPending`
- `0x75-0x78`: abs32 global `g_journeyState`
- `0x8f-0x92`: abs32 global `g_activeRouteDescriptor`
- `0x9d-0xa0`: direct call displacement to `OtHandleTrailSceneStop`
- `0xb0-0xb3`: direct call displacement to `OtAdvanceRiverCrossingState`
- `0xb7-0xba`: abs32 global `g_journeyState`

These are legal only if the instruction stream is otherwise aligned. They are
address/import/direct-call operands, not opcode, branch, or stack-layout drift.

Non-maskable blockers:

- Wip1, Wip2, Wip4, Wip5, Wip6, and Wip8 keep the readable route flag test but
  VC4 folds the original `66 8b 40 5a; a8 30` into the shorter
  `f6 40 5a 30` at offsets `0xbb-0xbe`. The two-byte length deficit shifts
  later branch targets and the full tail, so this is not mask-valid.
- Wip3 forces a word load, but emits an extra 16-bit mask/compare sequence:
  `66 8b 40 5a; 66 8b c8; 66 81 e1 cf ff; 66 3b c8`. Original is
  `66 8b 40 5a; a8 30`. This is real instruction-shape drift, not an address
  operand.
- Wip7 forces the word load by making the route flag local volatile, but VC4
  grows the stack frame from `sub esp,8` to `sub esp,0c`, shifts the two stack
  locals and owner argument loads, then tests a spilled stack byte:
  `66 89 44 24 0a; f6 44 24 0a 30`. The stack-frame and stack-offset changes
  are not maskable.

Other measured candidates:

- Wip1: candidate RVA `0x00052c70`, raw diff `169 / 320`
- Wip2: candidate RVA `0x00052db0`, raw diff `168 / 320`
- Wip4: candidate RVA `0x00053040`, raw diff `169 / 320`
- Wip5: candidate RVA `0x00053180`, raw diff `169 / 320`
- Wip6: candidate RVA `0x000532c0`, raw diff `168 / 320`
- Wip7: candidate RVA `0x00053400`, raw diff `167 / 320`
- Wip8: candidate RVA `0x00053550`, raw diff `169 / 320`

Conclusion:

No promotable closure found. The best raw residual is Wip3 at `161 / 320`, but
the remaining differences include non-maskable instruction-shape and branch
target drift. The new disabled TU preserves all focused source-shape attempts
for the next pass.

## 2026-06-04 Codex continuation

Scope honored:

- Edited only `src/otwin/_recovery/trail/advance_trail_animation_state_20260603_wip.cpp`
  and this note.
- Scratch/build outputs used only `a\advtrailanim_codex_20260604_*`.
- No manifest, backlog, generated exact scaffold, or product TU edits.

Focused enabled builds:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\advtrailanim_codex_20260604_p3 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_ADVANCE_TRAIL_ANIMATION_STATE_20260603_WIP=1
```

`a\advtrailanim_codex_20260604_probes1` hit `LNK1141`; rerunning the same
source in shorter `a\advtrailanim_codex_20260604_p1` passed, matching the
known VC4/link path-length sensitivity. Later enabled builds
`a\advtrailanim_codex_20260604_p2` and `a\advtrailanim_codex_20260604_p3`
also passed.

Default-disabled guardrail:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\advtrailanim_codex_20260604_d0 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

The default build passed. Diffing the manifest-selected
`_OtAdvanceTrailAnimationState_0002d490_Wip` in that build produced candidate
RVA `0x0004e9e0` and raw diff `308 / 320`, confirming this WIP TU remains
inactive without `OTWIN_ENABLE_ADVANCE_TRAIL_ANIMATION_STATE_20260603_WIP`.
The residual differs slightly from the older `310 / 320` note because the
worktree/link layout has moved; the selected symbol remains the same
placeholder WIP, not a semantic candidate from this TU.

Final measured candidates in `a\advtrailanim_codex_20260604_p3`:

```text
Wip1:  RVA 0x00053390, raw diff 169 / 320
Wip2:  RVA 0x000534d0, raw diff 169 / 320
Wip3:  RVA 0x00053610, raw diff 162 / 320
Wip4:  RVA 0x00053760, raw diff 169 / 320
Wip5:  RVA 0x000538a0, raw diff 168 / 320
Wip6:  RVA 0x000539e0, raw diff 169 / 320
Wip7:  RVA 0x00053b20, raw diff 167 / 320
Wip8:  RVA 0x00053c70, raw diff 169 / 320
Wip9:  RVA 0x00053db0, raw diff 169 / 320
Wip10: RVA 0x00053ef0, raw diff 166 / 320
Wip11: RVA 0x00054030, raw diff 166 / 320
Wip12: RVA 0x00054170, raw diff 169 / 320
```

Final best candidate remains:

- Symbol:
  `?OtAdvanceTrailAnimationStateWip3_20260603_RealCpp@TrailAnimationState_0002d490_20260603@@QAEXPAX@Z`
- Artifact dir: `a\advtrailanim_codex_20260604_p3`
- Candidate RVA: `0x00053610`
- Raw diff: `162 / 320`
- Diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002d490 -Size 0x140 `
  -CandidatePath a\advtrailanim_codex_20260604_p3\otwin-match-candidates.dll `
  -CandidateMapPath a\advtrailanim_codex_20260604_p3\otwin-match-candidates.map `
  -CandidateSymbol "?OtAdvanceTrailAnimationStateWip3_20260603_RealCpp@TrailAnimationState_0002d490_20260603@@QAEXPAX@Z" `
  -DumpHex
```

Final Wip3 raw diff offsets:

```text
0x8, 0x9, 0xa, 0xb, 0x19, 0x1a, 0x1f, 0x20, 0x21, 0x22,
0x51, 0x52, 0x5d, 0x5e, 0x5f, 0x60, 0x75, 0x76, 0x77, 0x78,
0x8f, 0x90, 0x91, 0x92, 0x98, 0x9d, 0x9e, 0xa2, 0xb0, 0xb1,
0xb2, 0xb3, 0xb5, 0xb7, 0xb8, 0xb9, 0xba, 0xbf, 0xc0, 0xc1,
0xc2, 0xc3, 0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xcb,
0xcc, 0xcd, 0xce, 0xcf, 0xd0, 0xd1, 0xd2, 0xd4, 0xd5, 0xd6,
0xd7, 0xd8, 0xd9, 0xda, 0xdb, 0xdc, 0xdd, 0xde, 0xdf, 0xe0,
0xe1, 0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea,
0xeb, 0xec, 0xed, 0xee, 0xef, 0xf0, 0xf1, 0xf2, 0xf3, 0xf4,
0xf5, 0xf6, 0xf7, 0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe,
0xff, 0x100, 0x101, 0x102, 0x103, 0x104, 0x105, 0x106, 0x107,
0x108, 0x109, 0x10c, 0x10d, 0x10e, 0x10f, 0x110, 0x111, 0x112,
0x113, 0x114, 0x115, 0x116, 0x117, 0x119, 0x11a, 0x11b, 0x11c,
0x11d, 0x11e, 0x11f, 0x120, 0x121, 0x122, 0x123, 0x124, 0x125,
0x126, 0x127, 0x128, 0x129, 0x12a, 0x12b, 0x12c, 0x12d, 0x12e,
0x12f, 0x130, 0x131, 0x132, 0x133, 0x134, 0x135, 0x136, 0x137,
0x138, 0x139, 0x13a, 0x13b, 0x13c, 0x13d, 0x13e, 0x13f
```

Legal mask ranges before the structural blocker are unchanged:

- `0x08-0x0b`: direct call displacement to `OtRecomputeTrailTravelMetrics`
- `0x19-0x1c`: direct call displacement to `OtComputeTrailProgressRange`
- `0x1f-0x22`: abs32 global `g_trailProgressStopPending`
- `0x51-0x54`: direct call displacement to `OtCheckForTrailStopTransition`
- `0x5d-0x60`: abs32 global `g_trailProgressStopPending`
- `0x75-0x78`: abs32 global `g_journeyState`
- `0x8f-0x92`: abs32 global `g_activeRouteDescriptor`
- `0x9d-0xa0`: direct call displacement to `OtHandleTrailSceneStop`
- `0xb0-0xb3`: direct call displacement to `OtAdvanceRiverCrossingState`
- `0xb7-0xba`: abs32 global `g_journeyState`

These ranges are legal only after instruction alignment is restored. The
current Wip3 blocker remains non-maskable:

```text
Original 0xbb-0xc0: 66 8b 40 5a a8 30
Candidate 0xbb-0xca: 66 8b 40 5a 66 8b c8 66 81 e1 cf ff 66 3b c8
```

That is `mov ax, word ptr [eax+5Ah]; test al,30h` versus a longer copied
word/mask/compare sequence. It shifts the branch targets at `0x98`, `0xa2`,
and `0xb5` and the full tail, so no mask-valid closure exists.

New default-disabled probes retained in the WIP TU:

- `OtRouteFlagWordLowByteBranchProbe1_20260604_2d490` through
  `OtRouteFlagWordLowByteBranchProbe4_20260604_2d490`: branch-form direct,
  local, cast, and pointer-offset route flag tests.
- `OtRouteFlagWordLowByteBranchProbe5_20260604_2d490` through
  `OtRouteFlagWordLowByteBranchProbe7_20260604_2d490`: inline helper with
  `unsigned short` parameter, both set and clear forms.
- `OtRouteFlagWordLowByteBranchProbe8_20260604_2d490` through
  `OtRouteFlagWordLowByteBranchProbe10_20260604_2d490`: assignment inside the
  branch condition.

All ten new branch probes compile to `test byte ptr [reg+5Ah],30h` plus a
short branch, not the target `mov ax, word ptr [reg+5Ah]; test al,30h`. They
are useful negative probes for the next pass; no full Wip13+ function was kept.

Conclusion for this pass:

No semantic closure found. Wip3 is still the best full-function shape, but it
is not promotable because the route-flag test remains non-maskable. The WIP TU
stays default-disabled and contains only source-shape probes/variants; no naked
asm or hybrid closure was introduced.

## 2026-06-04 worker lane continuation

Scope honored:

- Edited only `src/otwin/_recovery/trail/advance_trail_animation_state_20260603_wip.cpp`
  and this note.
- Scratch/build outputs used only `a\advance_anim_20260604_worker`.
- No manifest, backlog, product, generated, or exact files were edited.
- No `_emit`, naked asm, or hybrid closure was introduced.

Focused enabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\advance_anim_20260604_worker\p2 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_ADVANCE_TRAIL_ANIMATION_STATE_20260603_WIP=1
```

Default-disabled guardrail:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\advance_anim_20260604_worker\d0 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

The default build passed. Diffing the manifest-selected
`_OtAdvanceTrailAnimationState_0002d490_Wip` in that build produced candidate
RVA `0x0004e9e0` and raw diff `308 / 320`, confirming this TU still remains
inactive unless the WIP enable macro is supplied.

New default-disabled probes retained in the WIP TU:

- `OtRouteFlagWordLowByteBranchProbe11_20260604_2d490`: low-byte local after a
  word route flag load.
- `OtRouteFlagWordLowByteBranchProbe12_20260604_2d490`: address-of-local
  low-byte test.
- `OtRouteFlagWordLowByteBranchProbe13_20260604_2d490` through
  `OtRouteFlagWordLowByteBranchProbe16_20260604_2d490`: inline helper,
  negated helper, double-not, and reversed set/clear forms.

Probe results:

- Probes 11, 13, 14, 15, and 16 all folded to
  `test byte ptr [ecx+5Ah],30h`, not the target word load.
- Probe 12 forced a word load, but only by spilling:
  `66 8b 40 5a; 66 89 44 24 02; f6 44 24 02 30`. The stack spill/test is not
  useful for the full function.

Final measured candidates in `a\advance_anim_20260604_worker\p2`:

```text
Wip1:  RVA 0x00053460, raw diff 169 / 320
Wip2:  RVA 0x000535a0, raw diff 168 / 320
Wip3:  RVA 0x000536e0, raw diff 162 / 320
Wip4:  RVA 0x00053830, raw diff 168 / 320
Wip5:  RVA 0x00053970, raw diff 169 / 320
Wip6:  RVA 0x00053ab0, raw diff 169 / 320
Wip7:  RVA 0x00053bf0, raw diff 166 / 320
Wip8:  RVA 0x00053d40, raw diff 169 / 320
Wip9:  RVA 0x00053e80, raw diff 169 / 320
Wip10: RVA 0x00053fc0, raw diff 167 / 320
Wip11: RVA 0x00054100, raw diff 166 / 320
Wip12: RVA 0x00054240, raw diff 169 / 320
Wip13: RVA 0x00054380, raw diff 175 / 320
Wip14: RVA 0x000544c0, raw diff 169 / 320
Wip15: RVA 0x00054600, raw diff 168 / 320
Wip16: RVA 0x0005473e, raw diff 278 / 320
```

Best candidate remains:

- Symbol:
  `?OtAdvanceTrailAnimationStateWip3_20260603_RealCpp@TrailAnimationState_0002d490_20260603@@QAEXPAX@Z`
- Artifact dir: `a\advance_anim_20260604_worker\p2`
- Candidate RVA: `0x000536e0`
- Raw diff: `162 / 320`

Legal mask ranges before the structural blocker are unchanged:

- `0x08-0x0b`: direct call displacement to `OtRecomputeTrailTravelMetrics`
- `0x19-0x1c`: direct call displacement to `OtComputeTrailProgressRange`
- `0x1f-0x22`: abs32 global `g_trailProgressStopPending`
- `0x51-0x54`: direct call displacement to `OtCheckForTrailStopTransition`
- `0x5d-0x60`: abs32 global `g_trailProgressStopPending`
- `0x75-0x78`: abs32 global `g_journeyState`
- `0x8f-0x92`: abs32 global `g_activeRouteDescriptor`
- `0x9d-0xa0`: direct call displacement to `OtHandleTrailSceneStop`
- `0xb0-0xb3`: direct call displacement to `OtAdvanceRiverCrossingState`
- `0xb7-0xba`: abs32 global `g_journeyState`

These ranges are address/import/direct-call operands and are legal only after
the instruction stream is otherwise aligned.

Remaining Wip3 hard blocker:

```text
Original 0xbb-0xc0: 66 8b 40 5a a8 30
Candidate 0xbb-0xca: 66 8b 40 5a 66 8b c8 66 81 e1 cf ff 66 3b c8
```

This is still `mov ax, word ptr [eax+5Ah]; test al,30h` versus a longer
word-copy/mask/compare sequence. It shifts the branch targets at `0x98`,
`0xa2`, and `0xb5` and the full tail, so no mask-valid closure exists.

New full-function variants:

- Wip13 tried address-of-local low-byte source in the full function. VC4
  optimized it back to `test byte ptr [eax+5Ah],30h`, raw diff `175 / 320`.
- Wip14 tried an inline helper taking `unsigned char`. VC4 folded it to
  `test byte ptr [eax+5Ah],30h`, raw diff `169 / 320`.
- Wip15 tried an explicit low-byte local and double-negated set test. VC4
  folded it to `test byte ptr [eax+5Ah],30h`, raw diff `168 / 320`.
- Wip16 wrapped the Wip1 route shape in `#pragma optimize("t", off)`. It still
  emitted the memory-byte test and also introduced broad frame/scheduling drift,
  raw diff `278 / 320`.

Conclusion for this worker pass:

No byte-identical or legal-mask-only candidate was found. Wip3 remains the best
semantic shape at `162 / 320`, but the route-stop flag source still cannot be
made to emit the original `mov ax,[journey+5Ah]; test al,30h` without either
folding to the shorter memory-byte test or expanding into a non-maskable
word/mask/compare sequence.
