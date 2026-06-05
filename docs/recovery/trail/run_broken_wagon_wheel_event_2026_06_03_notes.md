# OtRunBrokenWagonWheelEvent recovery notes - 2026-06-03

Scope: `OtRunBrokenWagonWheelEvent` at `0x004173d0`, size `0x70`.

Workspace baseline:

- `git status --short --branch` already showed unrelated dirty recovery and
  manifest work. This pass did not edit the manifest, backlog, exact scaffold,
  or promotion sources.
- Full manifest summary from `artifacts/otmatch/vc40` was already failing
  `171/856`; `OtRunBrokenWagonWheelEvent` was one of the existing WIP
  mismatches. Treat that as active workspace state, not a clean regression from
  this probe.
- Existing retained best before this pass:
  `?OtRunBrokenWagonWheelEventAlt23_004173d0_RealCpp@TrailEventRunner_004173d0@@QAEXXZ`,
  candidate RVA `0x00054f90`, raw residual `39/112`.

Source probe:

- Added default-disabled WIP TU:
  `src/otwin/_recovery/trail/run_broken_wagon_wheel_event_20260603_wip.cpp`.
- Enable with:
  `/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP=1`.
- The first default-disabled build used a long output directory and reached
  the new TU but failed at link with `The filename or extension is too long`.
  Short output paths were used for the real measurements.

Commands used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\bw03d -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\bw03e3 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP=1
```

Final enabled probe scan:

| Probe | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| `ProbeA` | `0x0005ed60` | `42/112` |
| `ProbeB` | `0x0005edd0` | `39/112` |
| `ProbeC` | `0x0005ee40` | `39/112` |
| `ProbeD` | `0x0005eeb0` | `55/112` |
| `ProbeE` | `0x0005ef30` | `39/112` |
| `ProbeF` | `0x0005efa0` | `63/112` |
| `ProbeG` | `0x0005f010` | `38/112` |
| `ProbeH` | `0x0005f080` | `63/112` |
| `ProbeI` | `0x0005f0f0` | `42/112` |
| `ProbeJ` | `0x0005f160` | `78/112` |
| `ProbeK` | `0x0005f1d0` | `76/112` |
| `ProbeL` | `0x0005f240` | `78/112` |

Best measured probe:

- Symbol:
  `?OtRunBrokenWagonWheelEventProbeG_20260603@TrailEventRunner_BrokenWagonWheel_20260603@@QAEXXZ`
- Artifact:
  `artifacts/otmatch/bw03e3/otwin-match-candidates.dll`
- Candidate RVA: `0x0005f010`
- Raw diff offsets:
  `0x02, 0x03, 0x04, 0x05, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x39, 0x3a, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x4d, 0x50, 0x5b, 0x63`.

Legal mask ranges if the hard bytes ever close:

- `0x02-0x05`: `g_appInstance` absolute address operand.
- `0x0c-0x0f`: `g_trailEventTempText` immediate address pushed for
  `LoadStringA`.
- `0x18-0x1b`: `LoadStringA` IAT operand.
- `0x20-0x23`: `g_journeyState` absolute address operand.
- `0x26-0x2d`: `g_trailEventTextArgument` store address plus
  `g_trailEventTempText` immediate value.
- `0x38-0x3b`: direct call displacement to
  `OtResolveBrokenSupplyEventDependency_RealCpp`; the raw diff only reports
  `0x39-0x3a` here because two displacement bytes happen to match in this
  layout.
- `0x41-0x44`: tail reload of `g_journeyState`.

Remaining non-maskable bytes after those legal masks:

- `0x30`: original `mov ax,[ecx+9eh]`; Probe G emits
  `mov dx,[ecx+9eh]`.
- `0x35`: original `push eax`; Probe G emits `push edx`.
- `0x46`: original computes the route-stop flag pointer in `esi`; Probe G
  uses `ecx`.
- `0x4a`: original reads flags from `[esi]`; Probe G reads from `[ecx]`.
- `0x4d`: original copies `dx` into `cx`; Probe G copies `dx` into `si`.
- `0x50`: original masks `cx`; Probe G masks `si`.
- `0x5b`: original tests `cx`; Probe G tests `si`.
- `0x63`: original stores flags through `[esi]`; Probe G stores through
  `[ecx]`.

Conclusion:

No promotable closure was found. Probe G ties the same source shape as the
older best except for a coincidental direct-call displacement byte, so the real
blocker remains the same allocator split: the resolver argument wants
`AX/EAX`, and the tail wants `EDI=journey`, `ESI=&route_stop_flags`,
`DX=route_stop_flags`, `CX=spare_mask`. Probe D can move the spare mask into
`CX`, but only by moving the flag pointer and route flags to the wrong
registers, so it is not useful for promotion.

Final guardrail:

- Default-disabled rebuild after all edits:
  `artifacts/otmatch/bw03df/otwin-match-candidates.dll`.
- Full manifest summary remained at the pre-existing workspace state:
  `171/856` failures, including the existing `OtRunBrokenWagonWheelEvent`
  WIP row.
- One-symbol diff for the manifest-adjacent retained best
  `?OtRunBrokenWagonWheelEventAlt23_004173d0_RealCpp@TrailEventRunner_004173d0@@QAEXXZ`
  stayed at `39/112` raw residual, confirming the new TU is inert without the
  enable macro.

## Follow-up pass - 2026-06-03

Scope:

- Stayed on `OtRunBrokenWagonWheelEvent` only.
- Did not edit `tools/otmatch/functions.vc40-real-cpp.csv`,
  `docs/exact-to-semantic-backlog.md`, exact scaffolds, or promotion sources.
- Current manifest row in this dirty tree:
  `"OtRunBrokenWagonWheelEvent","Oregon32.exe","0x004173d0","0x000173d0","0x00000070","","","?OtRunBrokenWagonWheelEventAlt12_004173d0_RealCpp@TrailEventRunner_004173d0@@QAEXXZ","","","WIP semantic conversion replacing the _emit scaffold; measured 36/112 residual on 2026-05-24 and needs broken-supply source-shape follow-up."`

Baseline/current verification:

- The normal long output path still fails in this dirty tree at link with
  `The filename or extension is too long`; short `a\...` output paths are
  required while many WIP TUs are present.
- Default-disabled build before this pass:
  `a\wgw0\otwin-match-candidates.dll`; full manifest summary was
  `408/856` failures and included `OtRunBrokenWagonWheelEvent`.
- Default-disabled build after this pass:
  `a\wgw5\otwin-match-candidates.dll`; full manifest summary was
  `407/856` failures and still included `OtRunBrokenWagonWheelEvent`.
  Treat both counts as dirty-workspace state, not a clean signal from this
  guarded WIP TU.
- Current manifest-adjacent candidate
  `?OtRunBrokenWagonWheelEventAlt12_004173d0_RealCpp@TrailEventRunner_004173d0@@QAEXXZ`
  at `a\wgw5` is `103/112` raw residual, candidate RVA `0x00055250`.

Commands used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wgw0 -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath a\wgw0\otwin-match-candidates.dll -CandidateMapPath a\wgw0\otwin-match-candidates.map -CandidateLcmtPath a\wgw0\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath a\wgw0\otwin-match-candidates-lcmt.map -CandidateDllcrtPath a\wgw0\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath a\wgw0\otwin-match-candidates-dllcrt.map -SummaryOnly
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wgw1 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP=1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wgw4 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP=1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wgw5 -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000173d0 -Size 0x70 -CandidatePath a\wgw5\otwin-match-candidates.dll -CandidateMapPath a\wgw5\otwin-match-candidates.map -CandidateSymbol "?OtRunBrokenWagonWheelEventAlt12_004173d0_RealCpp@TrailEventRunner_004173d0@@QAEXXZ" -DumpHex
```

Focused measurements:

| Probe | Candidate RVA | Raw residual | Notes |
| --- | ---: | ---: | --- |
| `ProbeB` | `0x0005fb40` in `a\wgw1` | `39/112` | Current best existing WIP shape before edits; correct control flow but uses `DX/EDX` for the resolver argument and `ECX/SI` for the tail flag pointer/mask. |
| `ProbeD` | `0x0005fc20` in `a\wgw1` | `55/112` | Moves the spare mask into `CX`, but shifts the flag pointer and route flags to the wrong registers and grows the tail. |
| `ProbeP` | `0x000601f0` in `a\wgw4` | `43/112` | New isolated tail-probe class; keeps the same tail register split as `ProbeB` and worsens pre-call scheduling. |

New source-shape probes retained:

- `ProbeM` through `ProbeP` live in
  `src/otwin/_recovery/trail/run_broken_wagon_wheel_event_20260603_wip.cpp`
  under the existing default-disabled macro.
- `ProbeM`, `ProbeN`, and `ProbeO` regressed to `102/112` or `103/112`
  because VC4 cached the `LoadStringA` function pointer and changed the
  prologue/call shape.
- A local volatile function-pointer experiment was measured at `a\wgw3` and
  discarded from source; it restored neither the old `39/112` shape nor the
  desired tail allocation.

Legal mask ranges if the hard bytes ever close:

- Decimal `2-5`: `g_appInstance` absolute address operand.
- Decimal `12-15`: `g_trailEventTempText` immediate address.
- Decimal `24-27`: `LoadStringA` IAT/function-pointer operand.
- Decimal `32-35`: `g_journeyState` absolute address operand.
- Decimal `38-45`: `g_trailEventTextArgument` store address plus
  `g_trailEventTempText` immediate value.
- Decimal `56-59`: direct call displacement to
  `OtResolveBrokenSupplyEventDependency_RealCpp`.
- Decimal `65-68`: tail reload of `g_journeyState`.

Conclusion:

Not promotable. The best semantic source shape in this pass remains
`39/112` raw residual before masks, with non-maskable register allocation
still at the resolver argument (`AX/EAX` wanted, `DX/EDX` emitted) and the
spare-flag tail (`ESI` pointer and `CX` mask wanted, `ECX` pointer and `SI`
mask emitted).

## Worker pass - 2026-06-03 late

Scope:

- Stayed inside the assigned WIP TU and this notes file only.
- Built from `O:\` with short outputs under `a\wgw6` through `a\wgw9`.
- Did not promote or edit manifest/backlog/exact/shared subsystem files.

Focused measurements:

| Probe | Artifact | Candidate RVA | Raw residual | Notes |
| --- | --- | ---: | ---: | --- |
| `ProbeB` | `a\wgw9` | `0x0005fb40` | `39/112` | Best retained candidate. Keeps the original instruction schedule and direct `LoadStringA` call form, but still has the hard register split. |
| `ProbeD` | `a\wgw6` | `0x0005fc40` | `55/112` | Gets the spare mask into `CX`, but uses `EDX/SI` for the flag pointer/value and grows the tail. |
| `ProbeG` | `a\wgw6` | `0x0005fdb0` | `103/112` | In this layout VC4 cached `LoadStringA` into `EDI`, destroying the useful direct-call shape. |
| `ProbeP` | `a\wgw6` | `0x000601f0` | `43/112` | Tail-class isolation still uses the same non-target tail registers and worsens pre-call scheduling. |
| `ProbeQ` | `a\wgw7` | `0x00060060` | `78/112` | `register short supply_count` reaches `AX/EAX`, but loads `g_journeyState` before `push 2` and regresses the tail. |
| `ProbeR` | `a\wgw7` | `0x000600d0` | `78/112` | Same early-load shape as `ProbeQ`. |
| `ProbeS` | `a\wgw7` | `0x00060140` | `78/112` | Same early-load shape as `ProbeQ`. |
| `ProbeT` | `a\wgw7` | `0x000601b0` | `78/112` | Scoped `register supply_count` also takes the early-load shape. |
| `ProbeU` | `a\wgw8` | `0x00060200` | `78/112` | Reusing `wheels` as the pre-call supply local reaches `AX/EAX`, but keeps the early-load schedule and bad tail. |
| `ProbeV` | `a\wgw8` | `0x00060270` | `78/112` | Comma-expression assignment to `wheels` matches `ProbeU`. |
| `ProbeW` | `a\wgw9` | `0x000602c0` | `78/112` | Unsigned supply expression keeps the early-load regression. |
| `ProbeX` | `a\wgw9` | `0x00060330` | `78/112` | Unsigned pointer expression keeps the early-load regression. |

Best raw byte diff:

- Symbol:
  `?OtRunBrokenWagonWheelEventProbeB_20260603@TrailEventRunner_BrokenWagonWheel_20260603@@QAEXXZ`
- Artifact:
  `a\wgw9\otwin-match-candidates.dll`
- Raw diff offsets:
  `0x02, 0x03, 0x04, 0x05, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x38, 0x39, 0x3a, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x4d, 0x50, 0x5b, 0x63`.

Legal mask ranges if the hard bytes close:

- Decimal `2-5`: `g_appInstance` absolute address operand.
- Decimal `12-15`: `g_trailEventTempText` immediate address.
- Decimal `24-27`: `LoadStringA` IAT operand.
- Decimal `32-35`: `g_journeyState` absolute address operand.
- Decimal `38-45`: `g_trailEventTextArgument` store address plus
  `g_trailEventTempText` immediate value.
- Decimal `56-59`: direct call displacement to
  `OtResolveBrokenSupplyEventDependency_RealCpp`.
- Decimal `65-68`: tail reload of `g_journeyState`.

Hard blocker:

- The best scheduled source shape (`ProbeB`) still emits `mov dx,[ecx+9eh]`
  and `push edx` where the original emits `mov ax,[ecx+9eh]` and `push eax`.
- The same best shape emits `ECX=&route_stop_flags` and `SI=spare_mask`
  where the original emits `ESI=&route_stop_flags` and `CX=spare_mask`.
- The source forms that reached `AX/EAX` (`ProbeQ` through `ProbeX`) all moved
  the `g_journeyState` load ahead of the shortage-flag push and regressed the
  tail, so none is a mask-valid semantic body.

Conclusion:

No byte-close or mask-valid semantic body found. Best residual remains
`39/112` raw on `ProbeB`; after legal masks, the blocker is still real
instruction/register allocation, not relocation noise.

## Worker pass - 2026-06-04

Scope:

- Stayed on `OtRunBrokenWagonWheelEvent` only.
- Edited only
  `src/otwin/_recovery/trail/run_broken_wagon_wheel_event_20260603_wip.cpp`
  and this notes file.
- Did not edit manifest, backlog, exact scaffold, product source, or generated
  files.
- Built from `O:\` because the same build from the long `C:\Users\...` path
  still fails at link with `The filename or extension is too long`.

Baseline/default-disabled verification:

- Default-disabled build before edits:
  `a\wheel_20260604_base_o\otwin-match-candidates.dll`.
- Default-disabled full manifest summary was the existing dirty workspace
  state: `156/856` failures, including `OtRunBrokenWagonWheelEvent`.
- Manifest-row candidate
  `?OtRunBrokenWagonWheelEventAlt12_004173d0_RealCpp@TrailEventRunner_004173d0@@QAEXXZ`
  remained `103/112` raw residual at candidate RVA `0x00055250`.
- Retained adjacent Alt candidate
  `?OtRunBrokenWagonWheelEventAlt23_004173d0_RealCpp@TrailEventRunner_004173d0@@QAEXXZ`
  remained `39/112` raw residual at candidate RVA `0x00055780`.

Enabled WIP probe verification:

- Enabled build:
  `a\wheel_20260604_guard_enabled\otwin-match-candidates.dll`
  with `/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP=1`.
- Best raw residual:
  `?OtRunBrokenWagonWheelEventProbeN_20260603@TrailEventRunner_BrokenWagonWheelTail_20260603@@QAEXXZ`,
  candidate RVA `0x00060810`, `38/112` raw residual.
- `ProbeN` is not a better semantic/code-shape candidate than `ProbeB`; the
  one-byte raw improvement is a coincidental direct-call displacement byte.
  Disassembly is otherwise the same hard-miss shape as `ProbeB`.
- Stable clearer reference:
  `?OtRunBrokenWagonWheelEventProbeB_20260603@TrailEventRunner_BrokenWagonWheel_20260603@@QAEXXZ`,
  candidate RVA `0x0005ff40`, `39/112` raw residual.
- Confirmed the June 4 extra symbols (`ProbeY`, `ProbeAA`, etc.) are absent
  from the normal enabled map unless the second macro below is enabled.

June 4 extra probes:

- Added a second default-disabled guard:
  `/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_EXTRA_WIP=1`.
- Extra probes `ProbeY` through `ProbeAF` are retained behind that guard to
  document the stopped source-shape attempts without perturbing normal 20260603
  WIP probe layout.
- Measured in `a\wheel_20260604_probe2` before adding the second guard:

| Probe | Candidate RVA | Raw residual | Notes |
| --- | ---: | ---: | --- |
| `ProbeY` | `0x000607f0` | `45/112` | Cast-to-int supply expression sign-extends and moves the source load before `push 2`. |
| `ProbeZ` | `0x00060860` | `103/112` | Non-register event form destroys the useful direct `LoadStringA` schedule. |
| `ProbeAA` | `0x000608e0` | `39/112` | Ties `ProbeB`; same `DX/EDX` supply and `ECX/SI` tail hard miss. |
| `ProbeAB` | `0x00060950` | `103/112` | `+ 0` supply coercion destroys the useful shape. |
| `ProbeAC` | `0x000609d0` | `42/112` | Tail tweak does not reach target tail registers. |
| `ProbeAD` | `0x00060a40` | `103/112` | Spare-local ordering regresses the direct-call shape. |
| `ProbeAE` | `0x00060ac0` | `103/112` | Register spare-local ordering regresses the direct-call shape. |
| `ProbeAF` | `0x00060b40` | `55/112` | Char-pointer tail gets the `CX` mask family but wrong pointer/value registers and longer tail. |

Final default-disabled guardrail:

- Final default-disabled build:
  `a\wheel_20260604_final_disabled\otwin-match-candidates.dll`.
- Final default-disabled full manifest summary remained `156/856` failures,
  including `OtRunBrokenWagonWheelEvent`.
- Final default-disabled `Alt12` residual remained `103/112`; `Alt23`
  remained `39/112`.

Hard blocker:

- Legal masks are still only the relocation/IAT/direct-call/data-address
  ranges previously listed.
- After those legal masks, the remaining bytes are real instruction/register
  allocation:
  - target `mov ax,[ecx+9eh]` / `push eax`; useful probes emit
    `mov dx,[ecx+9eh]` / `push edx`;
  - target `ESI=&route_stop_flags`, `DX=route_stop_flags`, `CX=spare_mask`;
    useful probes emit `ECX=&route_stop_flags`, `DX=route_stop_flags`,
    `SI=spare_mask`.
- Source forms that reach `AX/EAX` for the resolver argument still schedule the
  `g_journeyState` load before `push 2` and/or regress the tail, so they are
  not mask-only-valid.

Conclusion:

No byte-identical or mask-only-valid semantic body found. Best raw residual for
the guarded WIP build is `38/112` on `ProbeN`, but the promotable assessment is
unchanged from `ProbeB`: the remaining non-maskable drift is real VC4 allocator
shape, not relocation noise.

## 2026-06-04 continuation - Codex pass

Scope stayed limited to:

- `src/otwin/_recovery/trail/run_broken_wagon_wheel_event_20260603_wip.cpp`
- `docs/recovery/trail/run_broken_wagon_wheel_event_2026_06_03_notes.md`

No manifest, backlog, exact scaffold, generated file, product TU, or sibling
broken-wagon WIP lane was edited.

Source changes:

- Added extra guarded probes `ProbeAG` through `ProbeAN` under the existing
  default-disabled
  `OTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_EXTRA_WIP` block.
- The normal guard remains
  `OTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP`; `ProbeAG` through
  `ProbeAN` are absent unless both guards are enabled.
- Temporary `ProbeAO` through `ProbeAR` result/register-pressure variants were
  tried and removed because they perturbed the extra-probe layout and regressed
  the best residual to `39/112`.

Focused builds from `O:\`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wheel_codex_final_extra -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_EXTRA_WIP=1') }"
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wheel_codex_final_enabled03 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP=1 }"
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wheel_codex_final_disabled -DefaultOptimization /Od -SemanticOptimization /O1
```

Final focused results:

| Configuration | Best symbol | Candidate RVA | Raw residual |
| --- | --- | ---: | ---: |
| 20260603 guard only | `?OtRunBrokenWagonWheelEventProbeN_20260603@TrailEventRunner_BrokenWagonWheelTail_20260603@@QAEXXZ` | `0x00060810` | `38/112` |
| 20260603 + 20260604 extra guards | `?OtRunBrokenWagonWheelEventProbeAK_20260603@TrailEventRunner_BrokenWagonWheel_20260603@@QAEXXZ` | `0x00060d10` | `38/112` |
| 20260603 + 20260604 extra guards | `?OtRunBrokenWagonWheelEventProbeZ_20260603@TrailEventRunner_BrokenWagonWheel_20260603@@QAEXXZ` | `0x00060810` | `38/112` |

`ProbeAK` is not a better promotable code shape than `ProbeN`; it emits the
same hard-miss instruction family:

- target `mov ax,[ecx+9eh]` / `push eax`; `ProbeAK` still emits
  `mov dx,[ecx+9eh]` / `push edx`;
- target `ESI=&route_stop_flags`, `DX=route_stop_flags`,
  `CX=spare_mask`; `ProbeAK` still emits `ECX=&route_stop_flags`,
  `DX=route_stop_flags`, `SI=spare_mask`.

The one-byte raw improvement in the extra-guard layout versus the pre-pass
both-guard build is still a direct-call displacement coincidence, not a
mask-valid semantic close.

Default-disabled guardrail:

- Build artifact:
  `a\wheel_codex_final_disabled\otwin-match-candidates.dll`.
- The default-disabled map contains no
  `TrailEventRunner_BrokenWagonWheel_20260603` or
  `TrailEventRunner_BrokenWagonWheelTail_20260603` probe symbols.
- Current manifest symbol
  `?OtRunBrokenWagonWheelEventAlt12_004173d0_RealCpp@TrailEventRunner_004173d0@@QAEXXZ`
  remains at candidate RVA `0x00055250`, `103/112` raw residual in this dirty
  tree.
- Retained adjacent `Alt23` remains at candidate RVA `0x00055780`,
  `39/112` raw residual.
- Full manifest summary on the shared WIP tree:
  `Function match failures: 158/856`, including
  `OtRunBrokenWagonWheelEvent`.

Raw diff offsets for the best measured guarded candidates:

`0x02, 0x03, 0x04, 0x05, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x39, 0x3a, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x4d, 0x50, 0x5b, 0x63`.

Legal mask ranges if the hard bytes close:

- Decimal `2-5`: `g_appInstance` absolute address operand.
- Decimal `12-15`: `g_trailEventTempText` immediate address.
- Decimal `24-27`: `LoadStringA` IAT operand.
- Decimal `32-35`: source `g_journeyState` absolute address operand.
- Decimal `38-45`: `g_trailEventTextArgument` store address plus
  `g_trailEventTempText` immediate value.
- Decimal `56-59`: direct-call displacement to
  `OtResolveBrokenSupplyEventDependency_RealCpp`; in the measured best only
  bytes `0x39-0x3a` differ because two displacement bytes happen to match.
- Decimal `65-68`: tail `g_journeyState` absolute address operand.

Conclusion:

Not promotable. The best guarded source remains `38/112` raw residual, but the
remaining non-maskable bytes are real VC4 allocator/register-shape mismatches,
not legal relocation, IAT, global-address, or direct-call operand noise.

## 2026-06-04 continuation - agent scratch pass

Scope stayed limited to this notes file and temporary edits in:

- `src/otwin/_recovery/trail/run_broken_wagon_wheel_event_20260603_wip.cpp`

The temporary source probes were removed before final verification because none
beat or tied the retained best in a useful way. No manifest, backlog, exact
scaffold, generated file, product source, or sibling WIP lane was edited.

Build notes:

- Built from `O:\`.
- Scratch root: `a\wheel_20260604_agent`.
- The first default-disabled build using
  `a\wheel_20260604_agent\base_disabled` failed at link with `LNK1141:
  failure during build of exports file`; shortening the output path to
  `a\wheel_20260604_agent\b` linked cleanly.

Baseline/default-disabled verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wheel_20260604_agent\b -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath a\wheel_20260604_agent\b\otwin-match-candidates.dll -CandidateMapPath a\wheel_20260604_agent\b\otwin-match-candidates.map -CandidateLcmtPath a\wheel_20260604_agent\b\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath a\wheel_20260604_agent\b\otwin-match-candidates-lcmt.map -CandidateDllcrtPath a\wheel_20260604_agent\b\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath a\wheel_20260604_agent\b\otwin-match-candidates-dllcrt.map -SummaryOnly
```

- Full manifest summary in the shared WIP tree:
  `Function match failures: 153/856`, including
  `OtRunBrokenWagonWheelEvent`.
- Manifest-row symbol
  `?OtRunBrokenWagonWheelEventAlt12_004173d0_RealCpp@TrailEventRunner_004173d0@@QAEXXZ`:
  candidate RVA `0x000553c0`, raw residual `103/112`.
- Retained adjacent symbol
  `?OtRunBrokenWagonWheelEventAlt23_004173d0_RealCpp@TrailEventRunner_004173d0@@QAEXXZ`:
  candidate RVA `0x000558f0`, raw residual `39/112`.

Existing guarded-probe measurement before temporary edits:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wheel_20260604_agent\e -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_EXTRA_WIP=1') }"
```

Best existing guarded candidates in that layout:

| Probe | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| `ProbeG` | `0x00060610` | `38/112` |
| `ProbeAA` | `0x00060d10` | `38/112` |
| `ProbeAL` | `0x00061210` | `38/112` |

Representative best symbol:

`?OtRunBrokenWagonWheelEventProbeG_20260603@TrailEventRunner_BrokenWagonWheel_20260603@@QAEXXZ`

Raw diff offsets for `ProbeG`:

`0x02, 0x03, 0x04, 0x05, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x39, 0x3a, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x4d, 0x50, 0x5b, 0x63`.

Legal mask ranges remain:

- Decimal `2-5`: `g_appInstance` absolute address operand.
- Decimal `12-15`: `g_trailEventTempText` immediate address.
- Decimal `24-27`: `LoadStringA` IAT operand.
- Decimal `32-35`: source `g_journeyState` absolute address operand.
- Decimal `38-45`: `g_trailEventTextArgument` store address plus
  `g_trailEventTempText` immediate value.
- Decimal `56-59`: direct-call displacement to
  `OtResolveBrokenSupplyEventDependency_RealCpp`; in this layout only
  `0x39-0x3a` differ because two displacement bytes happen to match.
- Decimal `65-68`: tail `g_journeyState` absolute address operand.

Remaining non-maskable bytes:

- `0x30`: target `mov ax,[ecx+9eh]`; `ProbeG` emits
  `mov dx,[ecx+9eh]`.
- `0x35`: target `push eax`; `ProbeG` emits `push edx`.
- `0x46`: target `lea esi,[edi+5ah]`; `ProbeG` emits
  `lea ecx,[edi+5ah]`.
- `0x4a`: target reads flags from `[esi]`; `ProbeG` reads from `[ecx]`.
- `0x4d`: target copies `dx` into `cx`; `ProbeG` copies `dx` into `si`.
- `0x50`: target masks `cx`; `ProbeG` masks `si`.
- `0x5b`: target tests `cx`; `ProbeG` tests `si`.
- `0x63`: target stores flags through `[esi]`; `ProbeG` stores through
  `[ecx]`.

Temporary probes tried and removed:

- `ProbeAO`/`ProbeAR`: resolver called through a source-level function-pointer
  cast with an `unsigned short` supply argument.
- `ProbeAP`: resolver called through an `int` supply-argument cast.
- `ProbeAQ`/`ProbeAR`: direct `__declspec(dllimport) LoadStringA` call form.
- `ProbeAS`-`ProbeAV`: tail declaration-order variants aimed at `ESI/CX`.
- `ProbeAW`/`ProbeAX`: unsigned field lvalue variants for the supply count.
- `ProbeAY`/`ProbeAZ`: compact assignment-in-condition spare-mask tails.

Focused temporary-probe results:

| Build | Probe results |
| --- | --- |
| `a\wheel_20260604_agent\p1`, `20260603_WIP + agent guard` | `ProbeAO`, `ProbeAP`, `ProbeAS`, `ProbeAT`, `ProbeAU`, `ProbeAV`: `78/112`; `ProbeAQ`, `ProbeAR`: `101/112`. |
| `a\wheel_20260604_agent\p2`, `20260603_WIP + EXTRA_WIP + agent guard` | `ProbeAO`, `ProbeAQ`, `ProbeAR`, `ProbeAS`, `ProbeAT`, `ProbeAU`: `39/112`; `ProbeAP`: `41/112`; `ProbeAV`: `55/112`. |
| `a\wheel_20260604_agent\p3`, `20260603_WIP + EXTRA_WIP + agent guard` after adding `ProbeAW`-`ProbeAZ` | `ProbeAW`: `103/112`; `ProbeAX`: `102/112`; `ProbeAY`: `103/112`; `ProbeAZ`: `103/112`. |

Backend flag spike:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wheel_20260604_agent\d2nr -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_EXTRA_WIP=1','/d2norecy') }"
```

`/d2norecy` regressed this lane. The best guarded result in that artifact was
`ProbeP` at `43/112`; most useful scheduled probes regressed to `88/112` or
worse.

Conclusion:

No byte-close, mask-only-valid body, or strictly better readable WIP probe was
found. The best raw residual remains `38/112`, and not all residual bytes are
legal masks. The next blocker is still the coupled VC4 allocator choice:
source forms that preserve the original argument schedule choose `DX/EDX` for
the resolver supply argument and `ECX/SI` for the tail flag pointer/mask, while
forms that reach `AX/EAX` hoist the journey load or lengthen the tail.

Final guardrail after removing temporary probes:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wheel_20260604_agent\f -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath a\wheel_20260604_agent\f\otwin-match-candidates.dll -CandidateMapPath a\wheel_20260604_agent\f\otwin-match-candidates.map -CandidateLcmtPath a\wheel_20260604_agent\f\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath a\wheel_20260604_agent\f\otwin-match-candidates-lcmt.map -CandidateDllcrtPath a\wheel_20260604_agent\f\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath a\wheel_20260604_agent\f\otwin-match-candidates-dllcrt.map -SummaryOnly
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\wheel_20260604_agent\g -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_EXTRA_WIP=1') }"
```

- Default-disabled final artifact:
  `a\wheel_20260604_agent\f\otwin-match-candidates.dll`.
- Default-disabled map contains no
  `TrailEventRunner_BrokenWagonWheel_20260603` or
  `TrailEventRunner_BrokenWagonWheelTail_20260603` probe symbols.
- Final default-disabled full manifest summary stayed at
  `Function match failures: 153/856`, including
  `OtRunBrokenWagonWheelEvent`.
- Final default-disabled `Alt12`: candidate RVA `0x000553c0`,
  `103/112` raw residual.
- Final default-disabled `Alt23`: candidate RVA `0x000558f0`,
  `39/112` raw residual.
- Final enabled WIP artifact:
  `a\wheel_20260604_agent\g\otwin-match-candidates.dll`.
- Final enabled WIP best symbols:
  `ProbeG` at candidate RVA `0x00060610`, `ProbeAA` at
  `0x00060d10`, and `ProbeAL` at `0x00061210`; each is `38/112`.

## 2026-06-04 continuation - broken_wheel_20260604_worker

Scope stayed limited to:

- `src/otwin/_recovery/trail/run_broken_wagon_wheel_event_20260603_wip.cpp`
- `docs/recovery/trail/run_broken_wagon_wheel_event_2026_06_03_notes.md`

No manifest, backlog, product source, exact scaffold, generated file, build
script, or sibling WIP lane was edited.

Source changes:

- Added a default-disabled guard:
  `/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_WORKER_WIP=1`.
- Added worker probes `ProbeBA` through `ProbeBH` behind that guard.
- Added an explicit `#pragma optimize("a", on)` before the worker guard; the
  existing tail probes already restored the same pragma state afterward.

Fresh builds from `O:\`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\broken_wheel_20260604_worker\b -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\broken_wheel_20260604_worker\e0 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_EXTRA_WIP=1') }"
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\broken_wheel_20260604_worker\p3 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_WORKER_WIP=1') }"
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\broken_wheel_20260604_worker\f -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\broken_wheel_20260604_worker\g -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP=1 }"
```

Default-disabled guardrail:

- Artifact:
  `a\broken_wheel_20260604_worker\f\otwin-match-candidates.dll`.
- The map contains no `TrailEventRunner_BrokenWagonWheel_20260603`,
  `ProbeBA`, or `ProbeBH` symbols.
- Full manifest summary in the shared WIP tree:
  `Function match failures: 151/856`, including
  `OtRunBrokenWagonWheelEvent`.
- Manifest-row `Alt12`: candidate RVA `0x000553c0`, `103/112` raw.
- Retained adjacent `Alt23`: candidate RVA `0x000558f0`, `39/112` raw.

Worker probe results:

| Probe | Artifact | Candidate RVA | Raw residual | Notes |
| --- | --- | ---: | ---: | --- |
| `ProbeBA` | `a\broken_wheel_20260604_worker\p3` | `0x00060f90` | `39/112` | Ties the old hard-miss family. |
| `ProbeBE` | `a\broken_wheel_20260604_worker\p3` | `0x00061180` | `39/112` | Ties the old hard-miss family. |
| `ProbeBG` | `a\broken_wheel_20260604_worker\p3` | `0x00061270` | `39/112` | Ties the old hard-miss family. |
| `ProbeBB` | `a\broken_wheel_20260604_worker\p3` | `0x00061000` | `103/112` | Regressed. |
| `ProbeBC` | `a\broken_wheel_20260604_worker\p3` | `0x00061080` | `55/112` | Regressed. |
| `ProbeBD` | `a\broken_wheel_20260604_worker\p3` | `0x00061100` | `103/112` | Regressed. |
| `ProbeBF` | `a\broken_wheel_20260604_worker\p3` | `0x000611f0` | `103/112` | Regressed. |
| `ProbeBH` | `a\broken_wheel_20260604_worker\p3` | `0x000612e0` | `103/112` | Regressed. |

The worker guard perturbs sibling WIP probe codegen when enabled, so the
normal retained evidence should continue to use the plain `20260603_WIP`
artifact below.

Plain `20260603_WIP` final measurement:

- Artifact:
  `a\broken_wheel_20260604_worker\g\otwin-match-candidates.dll`.
- Representative best symbol:
  `?OtRunBrokenWagonWheelEventProbeB_20260603@TrailEventRunner_BrokenWagonWheel_20260603@@QAEXXZ`.
- Candidate RVA: `0x00060800`.
- Raw residual: `38/112`.
- Other tied `38/112` symbols in this artifact include `ProbeC`, `ProbeE`,
  `ProbeG`, `ProbeM`, `ProbeN`, and `ProbeO`.

Raw diff offsets for `ProbeB` in `a\broken_wheel_20260604_worker\g`:

`0x03, 0x04, 0x05, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x38, 0x39, 0x3a, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x4d, 0x50, 0x5b, 0x63`.

Legal mask ranges if the hard bytes close:

- Decimal `2-5`: `g_appInstance` absolute address operand. In the measured
  `ProbeB` layout, byte `0x02` happens to match.
- Decimal `12-15`: `g_trailEventTempText` immediate address.
- Decimal `24-27`: `LoadStringA` IAT operand.
- Decimal `32-35`: source `g_journeyState` absolute address operand.
- Decimal `38-45`: `g_trailEventTextArgument` store address plus
  `g_trailEventTempText` immediate value.
- Decimal `56-59`: direct call displacement to
  `OtResolveBrokenSupplyEventDependency_RealCpp`; in this layout bytes
  `0x39-0x3a` differ while bytes `0x38` and `0x3b` happen to match.
- Decimal `65-68`: tail `g_journeyState` absolute address operand.

Remaining non-maskable bytes for `ProbeB`:

- `0x30`: target `mov ax,[ecx+9eh]`; candidate emits
  `mov dx,[ecx+9eh]`.
- `0x35`: target `push eax`; candidate emits `push edx`.
- `0x46`: target `lea esi,[edi+5ah]`; candidate emits
  `lea ecx,[edi+5ah]`.
- `0x4a`: target reads flags from `[esi]`; candidate reads from `[ecx]`.
- `0x4d`: target copies `dx` into `cx`; candidate copies `dx` into `si`.
- `0x50`: target masks `cx`; candidate masks `si`.
- `0x5b`: target tests `cx`; candidate tests `si`.
- `0x63`: target stores flags through `[esi]`; candidate stores through
  `[ecx]`.

Conclusion:

No byte-identical or mask-valid semantic candidate was found. The best
plain-guard source remains `38/112` raw only because two relocation/direct-call
bytes happen to match in this layout; the non-maskable allocator split is still
real codegen drift: target wants `AX/EAX` for the resolver argument and
`EDI=journey`, `ESI=&route_stop_flags`, `DX=route_stop_flags`, `CX=spare_mask`
for the tail, while the useful source family emits `DX/EDX` for the resolver
argument and `ECX/SI` for the tail pointer/mask.
