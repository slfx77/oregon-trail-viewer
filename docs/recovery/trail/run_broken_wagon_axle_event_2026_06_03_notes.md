# OtRunBrokenWagonAxleEvent recovery notes - 2026-06-03

Scope: `OtRunBrokenWagonAxleEvent` at Oregon32.exe VA `0x004172d0`,
RVA `0x000172d0`, size `0x71`.

Workspace baseline:

- Existing dirty manifest/backlog/recovery/product files were treated as
  other-agent baseline. This pass did not edit the manifest, backlog, generated
  exact files, or shared product translation units.
- Current manifest symbol remains
  `?OtRunBrokenWagonAxleEventAlt1_004172d0_RealCpp@TrailEventRunner_004172d0@@QAEXXZ`.
- Default-disabled guardrail build:
  `artifacts/otmatch/bwa03d/otwin-match-candidates.dll`.
  In that build the manifest symbol is still `101/113`, and retained `Alt8`
  is still `57/113`, confirming the new guarded TU is inert by default.

Source probe:

- Added default-disabled WIP TU:
  `src/otwin/_recovery/trail/run_broken_wagon_axle_event_20260603_wip.cpp`.
- Enable with:
  `/DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260603_WIP=1`.

Commands used from the short `R:\` subst path to avoid link command-line
length failures:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\bwa03e4 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260603_WIP=1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000172d0 -Size 0x71 -CandidatePath artifacts\otmatch\bwa03e4\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\bwa03e4\otwin-match-candidates.map -CandidateSymbol "?OtRunBrokenWagonAxleEventProbeE_20260603@TrailEventRunner_BrokenWagonAxle_20260603@@QAEXXZ" -DumpHex
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000172d0 -Size 0x71 -CandidatePath artifacts\otmatch\bwa03e4\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\bwa03e4\otwin-match-candidates.map -CandidateSymbol "?OtRunBrokenWagonAxleEventProbeE_20260603@TrailEventRunner_BrokenWagonAxle_20260603@@QAEXXZ"
```

Final enabled probe scan from `artifacts/otmatch/bwa03e4`:

| Probe | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| ProbeA | `0x0005eeb0` | `59/113` |
| ProbeB | `0x0005ef20` | `59/113` |
| ProbeC | `0x0005ef90` | `59/113` |
| ProbeD | `0x0005f000` | `63/113` |
| ProbeE | `0x0005f070` | `41/113` |
| ProbeF | `0x0005f0f0` | `59/113` |
| ProbeG | `0x0005f160` | `92/113` |
| ProbeH | `0x0005f1d0` | `90/113` |
| ProbeI | `0x0005f240` | `65/113` |
| ProbeJ | `0x0005f2b0` | `93/113` |
| ProbeK | `0x0005f330` | `59/113` |
| ProbeL | `0x0005f3a0` | `58/113` |

Best measured probe:

- Symbol:
  `?OtRunBrokenWagonAxleEventProbeE_20260603@TrailEventRunner_BrokenWagonAxle_20260603@@QAEXXZ`
- Artifact:
  `artifacts/otmatch/bwa03e4/otwin-match-candidates.dll`
- Candidate RVA: `0x0005f070`
- Raw diff offsets:
  `0x02, 0x03, 0x04, 0x05, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x38, 0x39, 0x3a, 0x40, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x4d, 0x50, 0x5b, 0x64, 0x69`.

Legal mask ranges if the hard bytes close:

- `0x02-0x05`: absolute address operand for `g_appInstance`.
- `0x0c-0x0f`: immediate address operand for `g_trailEventTempText`.
- `0x18-0x1b`: `LoadStringA` IAT operand.
- `0x20-0x23`: absolute address operand for `g_journeyState`.
- `0x26-0x29`: absolute address operand for `g_trailEventTextArgument`.
- `0x2a-0x2d`: immediate address operand for `g_trailEventTempText`.
- `0x38-0x3b`: direct-call displacement to
  `OtResolveBrokenSupplyEventDependency_RealCpp`; only `0x38-0x3a`
  differ in `bwa03e4` because one displacement byte happens to match.
- `0x41-0x44`: absolute address operand for the tail `g_journeyState`
  reload. Offset `0x40` is the ModRM byte and is not maskable.

Remaining non-maskable blockers after those legal masks:

- `0x30` and `0x35`: original loads the supply count with
  `mov ax,[ecx+0a0h]` and pushes `eax`; ProbeE emits
  `mov dx,[ecx+0a0h]` and pushes `edx`.
- `0x40`: original reloads `g_journeyState` into `ecx`; ProbeE reloads it
  into `edi`.
- `0x46` and `0x4a`: original computes the route-stop flag pointer in `edi`
  and reads from `[edi]`; ProbeE computes it in `edx` and reads from `[edx]`.
- `0x4d`, `0x50`, and `0x5b`: original uses `dx` for the masked spare flag;
  ProbeE uses `cx`.
- `0x64`: original stores route-stop flags through `[edi]`; ProbeE stores
  through `[edx]`.
- `0x69`: original writes the final axle count through `[ecx+0a0h]`; ProbeE
  writes through `[edi+0a0h]`.

Conclusion:

No promotable closure was found. ProbeE is a useful improvement over retained
Alt8 (`41/113` raw versus `57/113`) because the tail keeps route-stop flags in
`si` and matches the branch sizes, but it still has real register and
addressing-mode drift. These bytes are not legal relocation, import, or
direct-call masks.

One additional tail-order probe temporarily degraded ProbeE to `103/113`,
matching prior notes that adding more functions in this lane can perturb VC4
allocation. Those extra probes were removed so the retained WIP preserves the
measured `41/113` shape.

Changed files owned by this pass:

- `src/otwin/_recovery/trail/run_broken_wagon_axle_event_20260603_wip.cpp`
- `docs/recovery/trail/run_broken_wagon_axle_event_2026_06_03_notes.md`

## 2026-06-03 parallel pass follow-up

Builds were run from the short `O:\` path, with outputs under `a\...`.
Other dirty worker files were left untouched.

Retained WIP verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\bwa-axle-20260603-final -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260603_WIP=1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000172d0 -Size 0x71 -CandidatePath a\bwa-axle-20260603-final\otwin-match-candidates.dll -CandidateMapPath a\bwa-axle-20260603-final\otwin-match-candidates.map -CandidateSymbol "?OtRunBrokenWagonAxleEventProbeE_20260603@TrailEventRunner_BrokenWagonAxle_20260603@@QAEXXZ" -DumpHex
```

Final retained best remains:

- Symbol:
  `?OtRunBrokenWagonAxleEventProbeE_20260603@TrailEventRunner_BrokenWagonAxle_20260603@@QAEXXZ`
- Artifact:
  `a/bwa-axle-20260603-final/otwin-match-candidates.dll`
- Candidate RVA: `0x0005fc90`
- Raw residual: `41/113`
- Raw diff offsets:
  `0x02, 0x03, 0x04, 0x05, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x38, 0x39, 0x3a, 0x40, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x4d, 0x50, 0x5b, 0x64, 0x69`.

Temporary tail/lifetime probes M-Q were tried by appending live candidates after
ProbeL, then removed to preserve the stable WIP shape. Each used ProbeE's
resolver setup and varied the post-call tail declarations or final axle store:
route flags as a register local, spare flag as register/non-register, explicit
`char* + 0x5a` flag pointer arithmetic, and final store through
`g_journeyState->wagon_axles`. In
`a/bwa-axle-20260603-probes-mq`, all of ProbeM, ProbeN, ProbeO, ProbeP, and
ProbeQ measured `103/113`. The same appended-probe build also degraded ProbeE
to `103/113`, confirming this lane's TU-layout sensitivity rather than exposing
a better semantic body.

The hard blocker is unchanged: after legal relocation/IAT/direct-call masks,
ProbeE still has real opcode/register drift at the resolver supply-count load
and the tail allocation. The original uses `AX/EAX` for the supply push, reloads
`g_journeyState` into `ECX`, uses `EDI` for `route_stop_flags`, keeps route
flags in `SI`, keeps the spare mask in `DX`, stores flags through `[EDI]`, and
stores the final axle count through `[ECX+0xa0]`. ProbeE still uses `DX/EDX`
for the supply push, reloads the journey into `EDI`, computes the flag pointer
in `EDX`, uses `CX` for the spare mask, stores flags through `[EDX]`, and
stores the final axle count through `[EDI+0xa0]`.

No byte-close or mask-valid semantic body was found in this follow-up. No new
source probe was retained.

## 2026-06-04 continuation

Scope stayed on the owned axle WIP TU and this notes file. Sibling broken-wagon
source/notes were read for shape comparison only; no sibling files, manifest,
backlog, exact scaffold, or product-tree files were edited.

Added a second default-disabled guard inside
`src/otwin/_recovery/trail/run_broken_wagon_axle_event_20260603_wip.cpp`:

- Existing guard:
  `/DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260603_WIP=1`
- New extra-probe guard:
  `/DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_EXTRA_WIP=1`

The extra guard is nested so the stable ProbeA-L lane is still unchanged when
only the 20260603 guard is enabled.

Final default-disabled verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\axle_20260604_final_default -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000172d0 -Size 0x71 -CandidatePath a\axle_20260604_final_default\otwin-match-candidates.dll -CandidateMapPath a\axle_20260604_final_default\otwin-match-candidates.map -CandidateSymbol "?OtRunBrokenWagonAxleEventAlt1_004172d0_RealCpp@TrailEventRunner_004172d0@@QAEXXZ" -DumpHex
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath a\axle_20260604_final_default\otwin-match-candidates.dll -CandidateMapPath a\axle_20260604_final_default\otwin-match-candidates.map -CandidateLcmtPath a\axle_20260604_final_default\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath a\axle_20260604_final_default\otwin-match-candidates-lcmt.map -CandidateDllcrtPath a\axle_20260604_final_default\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath a\axle_20260604_final_default\otwin-match-candidates-dllcrt.map -SummaryOnly -AllowMismatches
```

Results:

- Current manifest symbol:
  `?OtRunBrokenWagonAxleEventAlt1_004172d0_RealCpp@TrailEventRunner_004172d0@@QAEXXZ`
- Artifact:
  `a/axle_20260604_final_default/otwin-match-candidates.dll`
- Candidate RVA: `0x00053b90`
- Raw residual: `101/113`
- Full manifest summary in this shared WIP tree: `700` match, `156` mismatch.
  `OtRunBrokenWagonAxleEvent` remains one of the WIP mismatches.

Stable retained ProbeE verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\axle_20260604_final_probeE -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260603_WIP=1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000172d0 -Size 0x71 -CandidatePath a\axle_20260604_final_probeE\otwin-match-candidates.dll -CandidateMapPath a\axle_20260604_final_probeE\otwin-match-candidates.map -CandidateSymbol "?OtRunBrokenWagonAxleEventProbeE_20260603@TrailEventRunner_BrokenWagonAxle_20260603@@QAEXXZ" -DumpHex
```

Results:

- Stable retained best symbol:
  `?OtRunBrokenWagonAxleEventProbeE_20260603@TrailEventRunner_BrokenWagonAxle_20260603@@QAEXXZ`
- Artifact:
  `a/axle_20260604_final_probeE/otwin-match-candidates.dll`
- Candidate RVA: `0x00060090`
- Raw residual: `41/113`
- Raw diff offsets:
  `0x02, 0x03, 0x04, 0x05, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x38, 0x39, 0x3a, 0x40, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x4d, 0x50, 0x5b, 0x64, 0x69`.

Extra-probe build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\axle_20260604_extra3 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260603_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_EXTRA_WIP=1') }"
```

Extra-probe scan from `a/axle_20260604_extra3`:

| Probe | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| ProbeM | `0x00060450` | `103/113` |
| ProbeN | `0x000604d0` | `41/113` |
| ProbeO | `0x00060550` | `103/113` |
| ProbeP | `0x000605d0` | `41/113` |
| ProbeQ | `0x00060650` | `41/113` |
| ProbeR | `0x000606d0` | `41/113` |
| ProbeS | `0x00060750` | `103/113` |
| ProbeT | `0x000607d0` | `59/113` |
| ProbeU | `0x00060840` | `103/113` |
| ProbeV | `0x000608c0` | `59/113` |
| ProbeW | `0x00060930` | `59/113` |
| ProbeX | `0x000609a0` | `59/113` |
| ProbeY | `0x00060a10` | `58/113` |
| ProbeZ | `0x00060a80` | `103/113` |

ProbeN, ProbeP, ProbeQ, and ProbeR tie the `41/113` floor but emit the same
non-maskable shape as ProbeE: `DX/EDX` for the resolver supply push, `EDI` as
the tail journey pointer, `EDX` as the route-stop flag pointer, and `CX` as the
spare-mask register. ProbeY is the next best extra tail variant at `58/113`,
but it returns to the shorter/worse tail family.

Legal mask ranges are unchanged from the ProbeE analysis above. No
byte-identical or mask-only-valid product candidate was found. The remaining
hard blockers are still:

- `AX/EAX` wanted for the pre-call wagon-axle load and push, but all useful
  scheduled shapes still emit `DX/EDX`.
- Tail reload wants `ECX=g_journeyState`, `EDI=&route_stop_flags`,
  `SI=route_stop_flags`, and `DX=spare_mask`; the tied `41/113` shapes still
  emit `EDI=g_journeyState`, `EDX=&route_stop_flags`, `SI=route_stop_flags`,
  and `CX=spare_mask`.

## 2026-06-04 Codex extra probe pass

Scope stayed limited to
`src/otwin/_recovery/trail/run_broken_wagon_axle_event_20260603_wip.cpp`.
No manifest, backlog, exact scaffold, generated file, product TU, or sibling
broken-wagon lane was edited.

Added a second disabled probe guard,
`OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_CODEX_WIP`, containing
`ProbeAA` through `ProbeAF` plus fast-tail variants. These probes are absent
unless both the 20260603 WIP guard and the Codex guard are enabled.

Best verified symbol remains:

```text
?OtRunBrokenWagonAxleEventProbeE_20260603@TrailEventRunner_BrokenWagonAxle_20260603@@QAEXXZ
artifact: a\axle_codex_base
candidate RVA: 0x00060200
raw residual: 41/113
```

The new probe batch in `a\axle_codex_probe1` did not improve the row:

```text
ProbeAA-ProbeAD, ProbeAF, FastProbeA: 103/113
ProbeAE, FastProbeB:                 101/113
```

Enabling the new guard also perturbed `ProbeE` to the bad `103/113` layout in
that artifact. No byte-identical or mask-only-valid readable candidate was
found. The remaining non-maskable bytes are still the resolver argument
`DX/EDX` versus target `AX/EAX`, and the tail register/addressing split versus
the original route-stop flag pointer and spare-mask allocation.

## 2026-06-04 agent continuation

Scope stayed limited to the owned axle WIP TU and this notes file. The
manifest, backlog, exact scaffolds, product TUs, generated files, and sibling
broken-wagon WIP lanes were not edited. Builds were run from `O:\` with output
under `a\axle_20260604_agent`.

Added a third disabled probe guard:

```text
OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_AGENT_WIP
```

The guard contains `ProbeAG` through `ProbeAQ`. It is nested behind the
existing 20260603 WIP guard, so the added probes are absent unless both macros
are explicitly enabled. The direct `LoadStringA` import declaration used by
these probes is also inside the new guard; an unguarded declaration was tested
and temporarily perturbed the stable `ProbeE` layout to `103/113`, so it was
not left active for normal 20260603 WIP builds.

Final stable retained-probe verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\axle_20260604_agent\fpe2 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260603_WIP=1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000172d0 -Size 0x71 -CandidatePath a\axle_20260604_agent\fpe2\otwin-match-candidates.dll -CandidateMapPath a\axle_20260604_agent\fpe2\otwin-match-candidates.map -CandidateSymbol "?OtRunBrokenWagonAxleEventProbeE_20260603@TrailEventRunner_BrokenWagonAxle_20260603@@QAEXXZ" -DumpHex
```

Result:

- Best retained symbol:
  `?OtRunBrokenWagonAxleEventProbeE_20260603@TrailEventRunner_BrokenWagonAxle_20260603@@QAEXXZ`
- Artifact:
  `a\axle_20260604_agent\fpe2\otwin-match-candidates.dll`
- Candidate RVA: `0x00060520`
- Raw residual: `41/113`
- Raw diff offsets:
  `0x02, 0x03, 0x04, 0x05, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x38, 0x39, 0x3a, 0x40, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x4d, 0x50, 0x5b, 0x64, 0x69`.

Agent-probe build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\axle_20260604_agent\p1 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260603_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_AGENT_WIP=1') }"
```

Agent-probe scan from `a\axle_20260604_agent\p1`:

| Probe | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| ProbeE | `0x00060520` | `41/113` |
| ProbeAG | `0x000608e0` | `103/113` |
| ProbeAH | `0x00060960` | `41/113` |
| ProbeAI | `0x000609e0` | `103/113` |
| ProbeAJ | `0x00060a60` | `41/113` |
| ProbeAK | `0x00060ae0` | `41/113` |
| ProbeAL | `0x00060b60` | `103/113` |
| ProbeAM | `0x00060be0` | `59/113` |
| ProbeAN | `0x00060c50` | `103/113` |
| ProbeAO | `0x00060cd0` | `59/113` |
| ProbeAP | `0x00060d40` | `103/113` |
| ProbeAQ | `0x00060dc0` | `59/113` |

The tied `41/113` agent probes collapse to the same hard-miss byte shape as
`ProbeE`: `mov dx,[ecx+0a0h]` / `push edx`, then tail
`EDI=g_journeyState`, `EDX=&route_stop_flags`, `SI=route_stop_flags`, and
`CX=spare_mask`. The direct-call/register-pressure probes can move some tail
roles independently, but only by caching `LoadStringA` through `EDI` or by
shortening the tail branch family, which regresses the raw diff to `59/113` or
`103/113`.

Default-disabled guardrail:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\axle_20260604_agent\def -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000172d0 -Size 0x71 -CandidatePath a\axle_20260604_agent\def\otwin-match-candidates.dll -CandidateMapPath a\axle_20260604_agent\def\otwin-match-candidates.map -CandidateSymbol "?OtRunBrokenWagonAxleEventAlt1_004172d0_RealCpp@TrailEventRunner_004172d0@@QAEXXZ" -DumpHex
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath a\axle_20260604_agent\def\otwin-match-candidates.dll -CandidateMapPath a\axle_20260604_agent\def\otwin-match-candidates.map -CandidateLcmtPath a\axle_20260604_agent\def\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath a\axle_20260604_agent\def\otwin-match-candidates-lcmt.map -CandidateDllcrtPath a\axle_20260604_agent\def\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath a\axle_20260604_agent\def\otwin-match-candidates-dllcrt.map -SummaryOnly -AllowMismatches
```

Results:

- Manifest symbol:
  `?OtRunBrokenWagonAxleEventAlt1_004172d0_RealCpp@TrailEventRunner_004172d0@@QAEXXZ`
- Default-disabled artifact:
  `a\axle_20260604_agent\def\otwin-match-candidates.dll`
- Candidate RVA: `0x00053d00`
- Raw residual: `101/113`
- Full manifest summary in this shared WIP tree: `703` match, `153`
  mismatch. `OtRunBrokenWagonAxleEvent` remains one of the expected WIP
  mismatches.

One base-only rebuild to `a\axle_20260604_agent\final_probeE2` failed with
`LINK : fatal error LNK1141: failure during build of exports file`; the same
command succeeded when rerun to the shorter `a\axle_20260604_agent\fpe2`
output path.

Legal mask ranges remain unchanged from the `ProbeE` analysis. The raw
residual is not mask-only legal: after relocation, IAT, absolute-data, and
direct-call masks, the remaining bytes are still real instruction/register
drift at the resolver supply push and the tail register allocation. No
byte-identical or mask-only-valid semantic candidate was found in this pass.

## 2026-06-04 worker continuation

Scope stayed limited to the owned axle WIP TU and this notes file. The
manifest, backlog, exact scaffolds, generated files, product TUs, build
scripts, and sibling recovery lanes were not edited. Builds were run from
`O:\` into `a\broken_axle_20260604_worker\...`.

Added a fourth disabled probe guard:

```text
OTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_WORKER_WIP
```

The guard contains `ProbeAR` through `ProbeAX`, nested behind the existing
20260603 WIP guard. These probes tried to keep ProbeE's good argument order
while varying the tail lifetimes around `g_journeyState`, `route_stop_flags`,
and the pre-call supply local.

Baseline/default-disabled verification:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\broken_axle_20260604_worker\d2 -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000172d0 -Size 0x71 -CandidatePath a\broken_axle_20260604_worker\d2\otwin-match-candidates.dll -CandidateMapPath a\broken_axle_20260604_worker\d2\otwin-match-candidates.map -CandidateSymbol "?OtRunBrokenWagonAxleEventAlt1_004172d0_RealCpp@TrailEventRunner_004172d0@@QAEXXZ" -DumpHex
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath a\broken_axle_20260604_worker\d2\otwin-match-candidates.dll -CandidateMapPath a\broken_axle_20260604_worker\d2\otwin-match-candidates.map -CandidateLcmtPath a\broken_axle_20260604_worker\d2\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath a\broken_axle_20260604_worker\d2\otwin-match-candidates-lcmt.map -CandidateDllcrtPath a\broken_axle_20260604_worker\d2\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath a\broken_axle_20260604_worker\d2\otwin-match-candidates-dllcrt.map -SummaryOnly -AllowMismatches
```

Results:

- Manifest symbol:
  `?OtRunBrokenWagonAxleEventAlt1_004172d0_RealCpp@TrailEventRunner_004172d0@@QAEXXZ`
- Default-disabled artifact:
  `a\broken_axle_20260604_worker\d2\otwin-match-candidates.dll`
- Candidate RVA: `0x00053d00`
- Raw residual: `101/113`
- Full manifest summary in this shared WIP tree: `705` match, `151`
  mismatch. `OtRunBrokenWagonAxleEvent` remains one of the expected WIP
  mismatches.

Stable retained-probe verification after adding the disabled worker guard:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\broken_axle_20260604_worker\b2 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260603_WIP=1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000172d0 -Size 0x71 -CandidatePath a\broken_axle_20260604_worker\b2\otwin-match-candidates.dll -CandidateMapPath a\broken_axle_20260604_worker\b2\otwin-match-candidates.map -CandidateSymbol "?OtRunBrokenWagonAxleEventProbeE_20260603@TrailEventRunner_BrokenWagonAxle_20260603@@QAEXXZ" -DumpHex
```

Result:

- Best retained symbol:
  `?OtRunBrokenWagonAxleEventProbeE_20260603@TrailEventRunner_BrokenWagonAxle_20260603@@QAEXXZ`
- Artifact:
  `a\broken_axle_20260604_worker\b2\otwin-match-candidates.dll`
- Candidate RVA: `0x00060830`
- Raw residual: `41/113`
- Raw diff offsets:
  `0x02, 0x03, 0x04, 0x05, 0x0c, 0x0d, 0x0e, 0x0f, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x38, 0x39, 0x3a, 0x40, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x4d, 0x50, 0x5b, 0x64, 0x69`.

Worker-probe build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { .\tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\broken_axle_20260604_worker\p -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260603_WIP=1','/DOTWIN_ENABLE_RUN_BROKEN_WAGON_AXLE_EVENT_20260604_WORKER_WIP=1') }"
```

Worker-probe scan from `a\broken_axle_20260604_worker\p`:

| Probe | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| ProbeE | `0x00060850` | `103/113` |
| ProbeAR | `0x00060c20` | `103/113` |
| ProbeAS | `0x00060ca0` | `103/113` |
| ProbeAT | `0x00060d20` | `103/113` |
| ProbeAU | `0x00060da0` | `103/113` |
| ProbeAV | `0x00060e20` | `103/113` |
| ProbeAW | `0x00060ea0` | `103/113` |
| ProbeAX | `0x00060f20` | `103/113` |

Enabling the worker guard perturbs the whole lane into the bad `103/113`
layout. With the guard disabled, ProbeE remains stable at `41/113`, so the
new guard is retained only as a default-disabled negative probe batch.

One enabled WIP rebuild to
`a\broken_axle_20260604_worker\base_wip` failed with
`LINK : fatal error LNK1141: failure during build of exports file`; the same
command succeeded when rerun to the shorter
`a\broken_axle_20260604_worker\b` and `b2` paths.

No byte-identical or mask-only-valid semantic candidate was found. Legal mask
ranges remain the ProbeE ranges already listed above, and the remaining raw
residual is not mask-only legal. The hard blockers are unchanged:

- The original wants `mov ax,[ecx+0a0h]` followed by `push eax`; the stable
  semantic body still emits `mov dx,[ecx+0a0h]` followed by `push edx`.
- The original tail wants `ECX=g_journeyState`, `EDI=&route_stop_flags`,
  `SI=route_stop_flags`, and `DX=spare_mask`; the stable semantic body still
  emits `EDI=g_journeyState`, `EDX=&route_stop_flags`, `SI=route_stop_flags`,
  and `CX=spare_mask`.
