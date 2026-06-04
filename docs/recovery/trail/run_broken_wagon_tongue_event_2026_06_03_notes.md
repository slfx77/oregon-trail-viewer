# OtRunBrokenWagonTongueEvent recovery notes - 2026-06-03

Scope: `OtRunBrokenWagonTongueEvent` at `Oregon32.exe` VA `0x00417350`,
RVA `0x00017350`, size `0x71`.

Workspace baseline:

- Existing dirty WIP files in app, graphics, river, trail illness, restore,
  broken-wagon wheel, and other lanes were treated as other-worker baseline.
- This pass did not edit the manifest, backlog, exact scaffold, product TUs,
  or sibling WIP files.
- Prior tongue source-only floor in
  `broken_wagon_tongue_event_20260603_wip.cpp` was `58/113` raw residual
  for `?ProbeL_20260603@TrailEventRunner_BrokenWagonTongue_20260603@@QAEXXZ`.

Source probe:

- Added default-disabled WIP TU:
  `src/otwin/_recovery/trail/run_broken_wagon_tongue_event_20260603_wip.cpp`.
- Enable with:
  `/DOTWIN_ENABLE_RUN_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP`.
- Built from `O:\` with short output paths under `a\...`.

Commands used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\rbt3 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_RUN_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00017350 -Size 0x71 -CandidatePath a\rbt3\otwin-match-candidates.dll -CandidateMapPath a\rbt3\otwin-match-candidates.map -CandidateSymbol "?OtRunBrokenWagonTongueEventProbeB_20260603@TrailEventRunner_RunBrokenWagonTongue_20260603@@QAEXXZ" -DumpHex
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00017350 -Size 0x71 -CandidatePath a\rbt1\otwin-match-candidates.dll -CandidateMapPath a\rbt1\otwin-match-candidates.map -CandidateSymbol "?OtRunBrokenWagonTongueEventProbeJ_20260603@TrailEventRunner_RunBrokenWagonTongue_20260603@@QAEXXZ"
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\rbt4 -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath a\rbt4\otwin-match-candidates.dll -CandidateMapPath a\rbt4\otwin-match-candidates.map -CandidateLcmtPath a\rbt4\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath a\rbt4\otwin-match-candidates-lcmt.map -CandidateDllcrtPath a\rbt4\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath a\rbt4\otwin-match-candidates-dllcrt.map -SummaryOnly
```

Final enabled probe scan from `a\rbt3`:

| Probe | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| ProbeA | `0x0005fad0` | `59/113` |
| ProbeB | `0x0005fb40` | `38/113` |
| ProbeC | `0x0005fbc0` | `59/113` |
| ProbeD | `0x0005fc30` | `59/113` |
| ProbeE | `0x0005fca0` | `59/113` |
| ProbeF | `0x0005fd10` | `59/113` |
| ProbeG | `0x0005fd80` | `62/113` |
| ProbeH | `0x0005fdf0` | `90/113` |
| ProbeI | `0x0005fe60` | `103/113` |
| ProbeJ | `0x0005fee0` | `38/113` |
| ProbeK | `0x0005ff60` | `59/113` |
| ProbeL | `0x0005ffd0` | `59/113` |

Best measured probe:

- Symbol:
  `?OtRunBrokenWagonTongueEventProbeB_20260603@TrailEventRunner_RunBrokenWagonTongue_20260603@@QAEXXZ`
- Artifact:
  `a\rbt3\otwin-match-candidates.dll`
- Candidate RVA: `0x0005fb40`
- Raw diff offsets:
  `0x02, 0x03, 0x04, 0x05, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x38, 0x39, 0x3a, 0x40, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x64, 0x69`.

ProbeJ tied `38/113` with the same instruction-shape blockers and was kept
as an alternate source shape. ProbeB is the clearer retained best because it
matches the sibling register-spare pattern used by axle/wheel probes.

Legal mask ranges if the hard bytes ever close:

- `0x02-0x05`: `g_appInstance` absolute address operand.
- `0x0c-0x0f`: `g_trailEventTempText` immediate address.
- `0x18-0x1b`: `LoadStringA` IAT operand.
- `0x20-0x23`: source `g_journeyState` absolute address operand.
- `0x26-0x2d`: `g_trailEventTextArgument` store address plus
  `g_trailEventTempText` immediate value.
- `0x38-0x3b`: direct-call displacement to
  `OtResolveBrokenSupplyEventDependency_RealCpp`; only `0x38-0x3a` differ in
  this layout because one displacement byte happens to match.
- `0x41-0x44`: tail `g_journeyState` absolute address operand. Offset `0x40`
  is not maskable because it is the ModR/M register byte.

Remaining non-maskable blockers:

- `0x30` and `0x35`: original uses `mov ax,[ecx+0a2h]` and `push eax`;
  ProbeB emits `mov dx,[ecx+0a2h]` and `push edx`.
- `0x40`: original reloads `g_journeyState` into `edx`; ProbeB reloads it
  into `edi`.
- `0x46`, `0x4a`, and `0x64`: original uses `edi` for `&route_stop_flags`;
  ProbeB uses `edx`.
- `0x69`: original stores final tongue count through `[edx+0a2h]`; ProbeB
  stores through `[edi+0a2h]`.

The branch schedule, `SI` route-stop value, `CX` spare-mask value, xor, final
decrement, and epilogue are otherwise aligned. The residual is therefore real
register/addressing-mode drift, not a mask-valid semantic body.

Discarded experiment:

- Temporary ProbeM/ProbeN pre-call variants tried to force the resolver
  argument through `AX/EAX`, but in `a\rbt2` they perturbed the whole TU and
  degraded ProbeB from `38/113` to `103/113`. They were removed from source.

Final guardrail:

- Default-disabled build:
  `a\rbt4\otwin-match-candidates.dll`.
- The default-disabled map has no
  `TrailEventRunner_RunBrokenWagonTongue_20260603` probe symbols.
- Manifest summary on the dirty workspace default-disabled build was
  `160/856` failures, including the pre-existing broken-wagon WIP rows.

Conclusion:

No byte-closed or mask-valid body was found. The best retained source-only WIP
is ProbeB at `38/113` raw residual, a substantial improvement over the prior
`58/113` tongue source-only floor, but the remaining bytes are not legal
relocation/import/direct-call masks.
