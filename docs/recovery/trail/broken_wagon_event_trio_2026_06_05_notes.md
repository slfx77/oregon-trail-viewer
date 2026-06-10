# Broken wagon event trio notes - 2026-06-05

Scope: `OtRunBrokenWagonAxleEvent` at RVA `0x000172d0`,
`OtRunBrokenWagonTongueEvent` at `0x00017350`, and
`OtRunBrokenWagonWheelEvent` at `0x000173d0`.

Files intentionally left alone: manifest/backlog/build scripts/exact/generated.
The existing dirty `tools/otmatch/scan-wip-residuals.ps1` was treated as
someone else's baseline.

## Fresh default baseline

Built:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\broken-wagon-20260605\base -DefaultOptimization /Od -SemanticOptimization /O1
```

Manifest summary:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath artifacts\otmatch\broken-wagon-20260605\base\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\broken-wagon-20260605\base\otwin-match-candidates.map -CandidateLcmtPath artifacts\otmatch\broken-wagon-20260605\base\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath artifacts\otmatch\broken-wagon-20260605\base\otwin-match-candidates-lcmt.map -CandidateDllcrtPath artifacts\otmatch\broken-wagon-20260605\base\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath artifacts\otmatch\broken-wagon-20260605\base\otwin-match-candidates-dllcrt.map -SummaryOnly
```

Result: `Function match failures: 150/856`, including the three broken-wagon
rows.

Default manifest symbols:

| Function | Manifest symbol | Raw residual |
| --- | --- | ---: |
| Axle | `?OtRunBrokenWagonAxleEventAlt1_004172d0_RealCpp@TrailEventRunner_004172d0@@QAEXXZ` | `101/113` |
| Tongue | `?OtRunBrokenWagonTongueEventAlt1_00417350_RealCpp@TrailEventRunner_00417350@@QAEXXZ` | `101/113` |
| Wheel | `?OtRunBrokenWagonWheelEventAlt12_004173d0_RealCpp@TrailEventRunner_004173d0@@QAEXXZ` | `103/112` |

Retained default-source alternatives checked before adding probes:

| Function | Better retained symbol | Raw residual |
| --- | --- | ---: |
| Axle | `?OtRunBrokenWagonAxleEventAlt8_004172d0_RealCpp@TrailEventRunner_004172d0@@QAEXXZ` | `57/113` |
| Tongue | `?OtRunBrokenWagonTongueEventAlt6_00417350_RealCpp@TrailEventRunner_00417350@@QAEXXZ` | `59/113` |
| Tongue | `?OtRunBrokenWagonTongueEventAlt8_00417350_RealCpp@TrailEventRunner_00417350@@QAEXXZ` | `59/113` |
| Wheel | `?OtRunBrokenWagonWheelEventAlt23_004173d0_RealCpp@TrailEventRunner_004173d0@@QAEXXZ` | `39/112` |
| Wheel | `?OtRunBrokenWagonWheelEventAlt17_004173d0_RealCpp@TrailEventRunner_004173d0@@QAEXXZ` | `39/112` |

## Existing guarded probes

Built all already-retained broken-wagon probe guards:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\broken-wagon-20260605\existing-probes -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260603_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_EXTRA_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_CODEX_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_AGENT_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_WORKER_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP=1','/DOTWIN_ENABLE_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260603_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_EXTRA_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_WHEEL_EVENT_20260604_WORKER_WIP=1') }"
```

Read-only ranking over present symbols found:

| Function | Best symbol(s) in this build | Raw residual |
| --- | --- | ---: |
| Axle | `?OtRunBrokenWagonAxleEventProbeAK_20260604@TrailEventRunner_BrokenWagonAxle_20260603@@QAEXXZ` | `41/113` |
| Tongue | `?OtRunBrokenWagonTongueEventProbeB_20260603@TrailEventRunner_RunBrokenWagonTongue_20260603@@QAEXXZ` | `38/113` |
| Tongue | `?OtRunBrokenWagonTongueEventProbeJ_20260603@TrailEventRunner_RunBrokenWagonTongue_20260603@@QAEXXZ` | `38/113` |
| Wheel | `?OtRunBrokenWagonWheelEventAlt17_004173d0_RealCpp@TrailEventRunner_004173d0@@QAEXXZ` | `38/112` |
| Wheel | `?OtRunBrokenWagonWheelEventProbeAL_20260603@TrailEventRunner_BrokenWagonWheel_20260603@@QAEXXZ` | `38/112` |

The wheel `38/112` count is layout-sensitive: in the default-disabled build,
`Alt17` is `39/112`; the existing-probes build happens to match one more
direct-call displacement byte. This is not a semantic improvement.

## Mask legality

No candidate is byte-identical or mask-only-valid.

Common legal ranges if hard bytes ever close:

- `0x02-0x05`: `g_appInstance` absolute address operand.
- `0x0c-0x0f`: `g_trailEventTempText` immediate address.
- `0x18-0x1b`: `LoadStringA` IAT operand.
- `0x20-0x23`: source `g_journeyState` absolute address operand.
- `0x26-0x2d`: `g_trailEventTextArgument` store address plus
  `g_trailEventTempText` immediate value.
- `0x38-0x3b`: direct-call displacement to
  `OtResolveBrokenSupplyEventDependency_RealCpp`; some bytes happen to match
  in some layouts.
- `0x41-0x44`: tail `g_journeyState` absolute address operand, only when the
  opcode/ModR/M at `0x40` already matches.

Remaining non-maskable bytes in the best measured bodies:

| Function | Non-maskable hard offsets | Reason |
| --- | --- | --- |
| Axle | `0x30`, `0x35`, `0x40`, `0x46`, `0x4a`, `0x4d`, `0x50`, `0x5b`, `0x64`, `0x69` | Candidate still uses `DX/EDX` for the resolver supply argument and `EDI/EDX/SI/CX` for the tail; target wants `AX/EAX` and `ECX/EDI/SI/DX`. |
| Tongue | `0x30`, `0x35`, `0x40`, `0x46`, `0x4a`, `0x64`, `0x69` | Candidate still uses `DX/EDX` for the resolver supply argument and swaps tail journey/flag pointer registers (`EDI/EDX` vs target `EDX/EDI`). |
| Wheel | `0x30`, `0x35`, `0x46`, `0x4a`, `0x4d`, `0x50`, `0x5b`, `0x63` | Candidate still uses `DX/EDX` for the resolver supply argument and `ECX/SI` for the tail pointer/mask; target wants `AX/EAX` and `ESI/CX`. |

## 2026-06-05 temporary probe

A short-lived tongue batch `ProbeS`-`ProbeV` was tried behind a temporary
`OTWIN_ENABLE_RUN_BROKEN_WAGON_TONGUE_EVENT_20260605_PROBES` guard. It seeded
the `tongues` local from `LoadStringA`'s `EAX` return and varied only the tail
declarations. Build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\broken-wagon-20260605\tongue-20260605-probes -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_RUN_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_TONGUE_EVENT_20260605_PROBES=1') }"
```

All four temporary probes regressed to `103/113`, so the batch was removed and
no 2026-06-05 source probe is retained.
