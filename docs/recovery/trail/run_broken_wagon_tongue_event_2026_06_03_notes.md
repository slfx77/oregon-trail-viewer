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

## 2026-06-04 follow-up

Scope remained limited to:

- `src/otwin/_recovery/trail/run_broken_wagon_tongue_event_20260603_wip.cpp`
- `docs/recovery/trail/run_broken_wagon_tongue_event_2026_06_03_notes.md`

No manifest, backlog, exact scaffold, generated file, product TU, or sibling
WIP lane was edited.

Fresh default-disabled baseline:

- Build artifact: `a\tongue_20260604_default\otwin-match-candidates.dll`
- Built from `O:\` after `subst O: C:\Users\mmc99\source\repos\OTWINRe`
  because launching the build from the long `C:\...` path hit the Windows
  `link.exe` command-line length limit.
- Default-disabled map has no
  `TrailEventRunner_RunBrokenWagonTongue_20260603` symbols.
- Full manifest summary:
  `Function match failures: 156/856`.
- Current manifest symbol:
  `?OtRunBrokenWagonTongueEventAlt1_00417350_RealCpp@TrailEventRunner_00417350@@QAEXXZ`
  at candidate RVA `0x000546b0`, residual `101/113`.

Fresh enabled retained-probe scan:

- Build artifact: `a\tongue_20260604_run_base\otwin-match-candidates.dll`
- Enabled with
  `/DOTWIN_ENABLE_RUN_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP`.

| Probe | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| ProbeA | `0x0005fed0` | `59/113` |
| ProbeB | `0x0005ff40` | `38/113` |
| ProbeC | `0x0005ffc0` | `59/113` |
| ProbeD | `0x00060030` | `59/113` |
| ProbeE | `0x000600a0` | `59/113` |
| ProbeF | `0x00060110` | `59/113` |
| ProbeG | `0x00060180` | `62/113` |
| ProbeH | `0x000601f0` | `90/113` |
| ProbeI | `0x00060260` | `103/113` |
| ProbeJ | `0x000602e0` | `38/113` |
| ProbeK | `0x00060360` | `59/113` |
| ProbeL | `0x000603d0` | `59/113` |

Final retained-source verification:

- Build artifact: `a\tongue_20260604_final_enabled\otwin-match-candidates.dll`
- ProbeB:
  `?OtRunBrokenWagonTongueEventProbeB_20260603@TrailEventRunner_RunBrokenWagonTongue_20260603@@QAEXXZ`,
  candidate RVA `0x0005ff40`, residual `38/113`.
- ProbeJ:
  `?OtRunBrokenWagonTongueEventProbeJ_20260603@TrailEventRunner_RunBrokenWagonTongue_20260603@@QAEXXZ`,
  candidate RVA `0x000602e0`, residual `38/113`.
- Both tied probes have the same raw diff offsets:
  `0x02, 0x03, 0x04, 0x05, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x38, 0x39, 0x3a, 0x40, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x64, 0x69`.

2026-06-04 discarded source probes:

- Temporary ProbeM-ProbeP artifact:
  `a\tongue_20260604_probe_m_to_p\otwin-match-candidates.dll`.
  ProbeM `103/113`, ProbeN `103/113`, ProbeO `101/113`, ProbeP `103/113`.
  This batch also perturbed retained ProbeB to `57/113` and ProbeJ to
  `103/113`, so the source was not retained.
- Temporary ProbeQ-ProbeR artifact:
  `a\tongue_20260604_probe_q_r\otwin-match-candidates.dll`.
  ProbeQ `103/113`, ProbeR `103/113`; retained ProbeB stayed at `38/113`.
  This batch was also removed.
- One transient ProbeB shape in `a\tongue_20260604_probe_m_to_p` did reload
  `g_journeyState` into `edx` and compute `&route_stop_flags` in `edi`, but it
  flipped the route/mask registers to `mov cx,[edi]`, `mov si,cx`,
  `and si,8`, which worsened the residual. ProbeQ/ProbeR attempted to preserve
  the `edx`/`edi` tail while forcing route flags back into `si`; both degraded
  to `103/113`.

Hard blockers remain unchanged:

- `0x30` and `0x35`: original `mov ax,[ecx+0a2h]` / `push eax`; retained
  ProbeB/ProbeJ emit `mov dx,[ecx+0a2h]` / `push edx`.
- `0x40`, `0x46`, `0x4a`, `0x64`, and `0x69`: retained ProbeB/ProbeJ still
  swap the tail journey pointer and route-stop pointer registers relative to
  the original (`edi`/`edx` instead of `edx`/`edi`).

Conclusion for this pass:

No byte-identical or mask-only-valid semantic candidate was found. The best
documented retained candidate remains ProbeB, with ProbeJ as an equivalent tied
shape, both at `38/113` raw residual in the fresh 2026-06-04 enabled artifact.

## 2026-06-04 Codex continuation

Scope remained limited to:

- `src/otwin/_recovery/trail/run_broken_wagon_tongue_event_20260603_wip.cpp`
- `docs/recovery/trail/run_broken_wagon_tongue_event_2026_06_03_notes.md`

No manifest, backlog, exact scaffold, generated file, product TU, or sibling
WIP lane was edited.

Fresh enabled retained-probe verification:

- Build artifact: `a\tongue_codex_20260604_base\otwin-match-candidates.dll`
- Built from `O:\` with
  `/DOTWIN_ENABLE_RUN_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP`.
- Current manifest symbol
  `?OtRunBrokenWagonTongueEventAlt1_00417350_RealCpp@TrailEventRunner_00417350@@QAEXXZ`
  measured candidate RVA `0x00054820`, residual `101/113`.
- ProbeB:
  `?OtRunBrokenWagonTongueEventProbeB_20260603@TrailEventRunner_RunBrokenWagonTongue_20260603@@QAEXXZ`,
  candidate RVA `0x000600b0`, residual `38/113`.
- ProbeJ:
  `?OtRunBrokenWagonTongueEventProbeJ_20260603@TrailEventRunner_RunBrokenWagonTongue_20260603@@QAEXXZ`,
  candidate RVA `0x00060450`, residual `38/113`.
- Both tied probes have the same raw diff offsets:
  `0x02, 0x03, 0x04, 0x05, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x38, 0x39, 0x3a, 0x40, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x64, 0x69`.

Additional discarded source-only probes:

- Scratch object probe directory:
  `a\tongue_codex_20260604_objprobe`.
- Temporary ProbeM-ProbeV shapes were added, compiled at object level, and
  removed before check-in because none improved the retained A-L source set.
- ProbeM/ProbeN/ProbeO kept the resolver setup as `mov dx,[ecx+0a2h]` /
  `push edx` and moved the tail to `journey ecx`, `flags edx`,
  `route_stop_flags si`, `spare_flag di`; this fixed neither hard blocker.
- ProbeP produced `flags edi`, but shifted `journey` to `esi`, route flags to
  `cx`, spare mask to `dx`, and used the shorter byte-xor tail.
- ProbeQ/ProbeS direct/register supply-expression shapes still used
  `DX/EDX` for the resolver argument and shifted the tail to `journey ecx`,
  `flags esi`, `route_stop_flags di`, `spare_flag dx`.
- ProbeT/ProbeV collapsed back to the retained ProbeB tail shape:
  `journey edi`, `flags edx`, `route_stop_flags si`, `spare_flag cx`.
- A temporary ABI-equivalent `int supply_count` resolver prototype was also
  tested and reverted. It emitted `movsx edx,[ecx+0a2h]` for ProbeB/ProbeT
  and an explicit zero-extend schedule for the unsigned probe, not the original
  `mov ax,[ecx+0a2h]` / `push eax` pair.

Hard blockers remain unchanged:

- `0x30` and `0x35`: retained ProbeB/ProbeJ still emit
  `mov dx,[ecx+0a2h]` / `push edx`; original emits
  `mov ax,[ecx+0a2h]` / `push eax`.
- `0x40`, `0x46`, `0x4a`, `0x64`, and `0x69`: retained ProbeB/ProbeJ still
  swap the tail journey pointer and route-stop pointer registers relative to
  the original (`edi`/`edx` instead of `edx`/`edi`).

The remaining bytes are opcode/register/addressing-mode differences, not legal
relocation, IAT, or direct-call masks.

## 2026-06-04 agent continuation

Scope remained limited to:

- `src/otwin/_recovery/trail/run_broken_wagon_tongue_event_20260603_wip.cpp`
- `docs/recovery/trail/run_broken_wagon_tongue_event_2026_06_03_notes.md`

No manifest, backlog, exact scaffold, generated file, product TU, or sibling
WIP lane was edited. Temporary source probes were added only inside the owned
WIP TU and removed before handoff because none beat the retained `38/113`
floor.

Build path note:

- `O:\` was available.
- The first enabled build to
  `a\tongue_20260604_agent\enabled_base` compiled but failed at link with
  `LINK : fatal error LNK1141: failure during build of exports file`.
- Retrying with short output paths (`a\tg*`) linked successfully. This appears
  to be a VC4 link/export path-length sensitivity, not a source issue.

Fresh enabled retained-probe verification:

- Build artifact: `a\tg7\otwin-match-candidates.dll`
- Built from `O:\` with
  `/DOTWIN_ENABLE_RUN_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP=1`.
- ProbeB:
  `?OtRunBrokenWagonTongueEventProbeB_20260603@TrailEventRunner_RunBrokenWagonTongue_20260603@@QAEXXZ`,
  candidate RVA `0x000603d0`, residual `38/113`.
- ProbeJ:
  `?OtRunBrokenWagonTongueEventProbeJ_20260603@TrailEventRunner_RunBrokenWagonTongue_20260603@@QAEXXZ`,
  candidate RVA `0x00060770`, residual `38/113`.
- ProbeB/ProbeJ raw diff offsets:
  `0x02, 0x03, 0x04, 0x05, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x38, 0x39, 0x3a, 0x40, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x64, 0x69`.

Discarded source-probe batches:

- `a\tg4`: temporary ProbeM-ProbeR with the normal LoadStringA IAT extern.
  Residuals were ProbeM `102/113`, ProbeN `101/113`, ProbeO `103/113`,
  ProbeP `103/113`, ProbeQ `102/113`, ProbeR `101/113`. These shapes also
  hoisted the LoadStringA IAT into `EDI` and emitted `call edi`, so they were
  structurally worse.
- `a\tg5`: same probes with a temporary extra-probe-only `volatile`
  LoadStringA IAT declaration. Residuals were ProbeM `92/113`, ProbeN
  `46/113`, ProbeO `38/113`, ProbeP `77/113`, ProbeQ `90/113`, ProbeR
  `45/113`. ProbeO tied the current floor and fixed the tail journey register
  / final store (`EDX`), but still emitted `DX/EDX` for the resolver argument
  and moved the route-stop pointer/value to `ESI/DI` instead of original
  `EDI/SI`.
- `a\tg6`: second tail-declaration pass under the same temporary volatile IAT
  declaration. Residuals were ProbeM `41/113`, ProbeN `41/113`, ProbeO
  `38/113`, ProbeP `41/113`, ProbeQ `38/113`, ProbeR `41/113`. No shape beat
  ProbeB/ProbeJ.

Default-disabled verification:

- Build artifact: `a\tgd\otwin-match-candidates.dll`
- Default-disabled map has no
  `TrailEventRunner_RunBrokenWagonTongue_20260603` symbols.
- Full manifest summary on the current dirty workspace default-disabled build:
  `Function match failures: 160/856`, including the existing
  `OtRunBrokenWagonTongueEvent` WIP row.

Commands used:

```powershell
if (-not (Get-PSDrive -Name O -ErrorAction SilentlyContinue)) { subst O: C:\Users\mmc99\source\repos\OTWINRe }

& .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\tg7 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags '/DOTWIN_ENABLE_RUN_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP=1'

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00017350 -Size 0x71 -CandidatePath a\tg7\otwin-match-candidates.dll -CandidateMapPath a\tg7\otwin-match-candidates.map -CandidateSymbol "?OtRunBrokenWagonTongueEventProbeB_20260603@TrailEventRunner_RunBrokenWagonTongue_20260603@@QAEXXZ" -DumpHex

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00017350 -Size 0x71 -CandidatePath a\tg7\otwin-match-candidates.dll -CandidateMapPath a\tg7\otwin-match-candidates.map -CandidateSymbol "?OtRunBrokenWagonTongueEventProbeJ_20260603@TrailEventRunner_RunBrokenWagonTongue_20260603@@QAEXXZ"

& .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\tgd -DefaultOptimization /Od -SemanticOptimization /O1

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath a\tgd\otwin-match-candidates.dll -CandidateMapPath a\tgd\otwin-match-candidates.map -CandidateLcmtPath a\tgd\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath a\tgd\otwin-match-candidates-lcmt.map -CandidateDllcrtPath a\tgd\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath a\tgd\otwin-match-candidates-dllcrt.map -SummaryOnly
```

Current blocker:

- The best retained symbol remains ProbeB. Its residual is not mask-valid:
  `0x30`/`0x35` are still `mov dx,[ecx+0a2h]` / `push edx` instead of
  original `mov ax,[ecx+0a2h]` / `push eax`, and `0x40`, `0x46`, `0x4a`,
  `0x64`, `0x69` still reflect the tail journey/flag pointer swap
  (`EDI/EDX` instead of original `EDX/EDI`).
- The best discarded tie (ProbeO in `a\tg5`) showed the opposite tradeoff:
  it fixed `EDX` for the tail journey/final store but moved the route-stop
  pointer/value to `ESI/DI`. No source shape found in this pass combined
  `AX/EAX` resolver argument setup with `EDX/EDI/SI/CX` tail allocation.

## 2026-06-04 worker continuation

Scope remained limited to:

- `src/otwin/_recovery/trail/run_broken_wagon_tongue_event_20260603_wip.cpp`
- `docs/recovery/trail/run_broken_wagon_tongue_event_2026_06_03_notes.md`

No manifest, backlog, exact scaffold, generated file, product TU, or sibling
WIP lane was edited. Temporary ProbeM-ProbeR source shapes were added only
inside the owned WIP TU and removed before handoff because none improved the
retained ProbeB/ProbeJ floor.

Build path note:

- A direct build to
  `a\broken_tongue_20260604_worker\base_enabled` failed at link launch with
  `The filename or extension is too long`.
- To keep physical artifacts under the requested worker tree while avoiding
  VC4 link command-line limits, short junctions were used:
  `a\btg0 -> a\broken_tongue_20260604_worker\b0`,
  `a\btg1 -> a\broken_tongue_20260604_worker\b1_worker_probes`,
  `a\btg2 -> a\broken_tongue_20260604_worker\b2_final_enabled`, and
  `a\btg3 -> a\broken_tongue_20260604_worker\b3_default_disabled`.

Fresh enabled baseline:

- Artifact: `a\broken_tongue_20260604_worker\b0\otwin-match-candidates.dll`
  (`a\btg0` during the build).
- Built from `O:\` with
  `/DOTWIN_ENABLE_RUN_BROKEN_WAGON_TONGUE_EVENT_20260603_WIP=1`.
- ProbeB:
  `?OtRunBrokenWagonTongueEventProbeB_20260603@TrailEventRunner_RunBrokenWagonTongue_20260603@@QAEXXZ`,
  candidate RVA `0x000606e0`, residual `38/113`.

Discarded worker probes:

- Artifact: `a\broken_tongue_20260604_worker\b1_worker_probes\otwin-match-candidates.dll`
  (`a\btg1` during the build).
- Temporary ProbeM-ProbeR tried `register short` supply locals and
  `int`/byte-pointer tail-address forms to combine the target
  `AX/EAX` resolver argument with the target `EDX/EDI` tail.
- Results: ProbeM `103/113`, ProbeN `103/113`, ProbeO `103/113`,
  ProbeP `59/113`, ProbeQ `103/113`, ProbeR `103/113`.
- ProbeB remained `38/113` in the same artifact. No temporary source shape
  closed either hard register-allocation blocker.

Final retained-source verification:

- Artifact: `a\broken_tongue_20260604_worker\b2_final_enabled\otwin-match-candidates.dll`
  (`a\btg2` during the build).
- ProbeB:
  `?OtRunBrokenWagonTongueEventProbeB_20260603@TrailEventRunner_RunBrokenWagonTongue_20260603@@QAEXXZ`,
  candidate RVA `0x000606e0`, residual `38/113`.
- ProbeJ:
  `?OtRunBrokenWagonTongueEventProbeJ_20260603@TrailEventRunner_RunBrokenWagonTongue_20260603@@QAEXXZ`,
  candidate RVA `0x00060a80`, residual `38/113`.
- ProbeB/ProbeJ raw diff offsets:
  `0x02, 0x03, 0x04, 0x05, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x38, 0x39, 0x3a, 0x40, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x64, 0x69`.

Maskable ranges still match the prior analysis:

- `0x02-0x05`: `g_appInstance` absolute address operand.
- `0x0c-0x0f`: `g_trailEventTempText` immediate address.
- `0x18-0x1b`: `LoadStringA` IAT operand.
- `0x20-0x23`: source `g_journeyState` absolute address operand.
- `0x26-0x2d`: `g_trailEventTextArgument` store address plus
  `g_trailEventTempText` immediate value.
- `0x38-0x3b`: direct-call displacement to
  `OtResolveBrokenSupplyEventDependency_RealCpp`; only `0x38-0x3a` differ in
  the final layout because one displacement byte happens to match.
- `0x41-0x44`: tail `g_journeyState` absolute address operand. Offset `0x40`
  remains non-maskable because it is the opcode/ModR/M register selection.

Hard blockers remain:

- `0x30` and `0x35`: retained ProbeB/ProbeJ emit
  `mov dx,[ecx+0a2h]` / `push edx`; original emits
  `mov ax,[ecx+0a2h]` / `push eax`.
- `0x40`, `0x46`, `0x4a`, `0x64`, and `0x69`: retained ProbeB/ProbeJ still
  swap the tail journey pointer and route-stop pointer registers relative to
  the original (`EDI/EDX` instead of original `EDX/EDI`).

Default-disabled verification:

- Artifact: `a\broken_tongue_20260604_worker\b3_default_disabled\otwin-match-candidates.dll`
  (`a\btg3` during the build).
- The default-disabled map has no
  `TrailEventRunner_RunBrokenWagonTongue_20260603` probe symbols.
- Full manifest summary on the current dirty workspace default-disabled build:
  `Function match failures: 158/856`, including the existing
  `OtRunBrokenWagonTongueEvent` WIP row.

Conclusion:

No byte-identical or mask-only-valid semantic candidate was found. The best
retained candidate remains ProbeB, with ProbeJ as an equivalent tied shape, at
`38/113` raw residual. The remaining differences are real instruction/register
selection mismatches, not legal relocation, IAT, or direct-call operand bytes.
