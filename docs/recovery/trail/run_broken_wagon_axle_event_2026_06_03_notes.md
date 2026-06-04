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
