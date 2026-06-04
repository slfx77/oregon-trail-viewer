# OtDrawTrailConditionGauge 2026-06-03 WIP notes

Target: `OtDrawTrailConditionGauge_0002ad80`, Oregon32.exe VA
`0x0042ad80`, RVA `0x0002ad80`, size `0x000001f4`.

Current manifest symbol: `_OtDrawTrailConditionGauge_0002ad80_Wip`.
Manifest/backlog/generated files were not edited.

## Source added

- `src/otwin/_recovery/trail/draw_trail_condition_gauge_20260603_wip.cpp`
- Default disabled behind
  `OTWIN_ENABLE_DRAW_TRAIL_CONDITION_GAUGE_20260603_WIP`.

The source reconstructs the Ghidra semantic shape:

- blit the positioned gauge bitmap at `this + 0x980`;
- create/select a pen and draw the vertical condition marker;
- restore/delete the pen;
- select the status font, transparent background, centered text alignment;
- clear/load the condition label string from `g_journeyState + 0x52`;
- fill the label rectangle;
- map condition id `5..0` to the original color constants;
- center `TextOutA`, restore text color and font.

## Builds

All focused builds used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\<dir> `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_DRAW_TRAIL_CONDITION_GAUGE_20260603_WIP
```

Artifact directories:

- `a\dtcg1`: initial direct and literal decompile shapes.
- `a\dtcg2`: register-targeted shape.
- `a\dtcg3`: register-targeted/direct-delete shape.
- `a\dtcg4`: register-targeted/direct-delete/saved-object-register shape.

## Candidate results

Diff command template:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002ad80 -Size 0x1f4 `
  -CandidatePath a\<dir>\otwin-match-candidates.dll `
  -CandidateMapPath a\<dir>\otwin-match-candidates.map `
  -CandidateSymbol "<symbol>" `
  -DumpHex
```

Measured candidates:

| Artifact | Symbol | Candidate RVA | Raw diff |
| --- | --- | ---: | ---: |
| `a\dtcg1` | `?OtDrawTrailConditionGauge_0042ad80_RealCpp@TrailConditionGaugeState_0042ad80_20260603@@QAEXPAX@Z` | `0x000584c0` | `353 / 500` |
| `a\dtcg1` | `?OtDrawTrailConditionGaugeLiteral_0042ad80_RealCpp@TrailConditionGaugeState_0042ad80_20260603@@QAEXPAX@Z` | `0x000586c0` | `353 / 500` |
| `a\dtcg2` | `?OtDrawTrailConditionGaugeRegister_0042ad80_RealCpp@TrailConditionGaugeState_0042ad80_20260603@@QAEXPAX@Z` | `0x000588c0` | `362 / 500` |
| `a\dtcg3` | `?OtDrawTrailConditionGaugeRegisterDirect_0042ad80_RealCpp@TrailConditionGaugeState_0042ad80_20260603@@QAEXPAX@Z` | `0x00058ac0` | `357 / 500` |
| `a\dtcg4` | `?OtDrawTrailConditionGaugeRegisterObject_0042ad80_RealCpp@TrailConditionGaugeState_0042ad80_20260603@@QAEXPAX@Z` | `0x00058cc0` | `357 / 500` |

The first two variants have the lowest raw byte diff but use the wrong
function-wide register allocation (`this` in `ebp`, old GDI objects in
`ebx`/`edi`). The later register-targeted variants recover the original
`this`/`dc` prologue shape:

```asm
push ebx
push esi
push edi
mov  ebx, ecx
mov  esi, [esp+...]
push ebp
```

but still fail to close.

## Non-maskable blockers

No candidate is promotable or mask-valid. Remaining residuals are not limited
to address/import/direct-call operands.

Main blockers:

- Frame size drift: the register-targeted variants emit `sub esp, 3Ch` and
  `ret` cleanup from that frame, while the original uses `sub esp, 38h`.
  This shifts the local buffer/rect references from `[esp+20h]` and
  `[esp+24h]` to `[esp+24h]` and `[esp+28h]`. Stack-frame drift is not
  maskable.
- Pen/save-object register inversion: original keeps the created pen in `ebp`
  and the first selected object in `edi`:
  `push eax; mov ebp,eax; ... mov edi,eax`. The readable C++ shapes tend to
  choose `edi` for the pen and `ebp` for the selected object.
- Gauge-marker arithmetic schedule differs: original uses
  `mov edx,9; mov ecx,[g_journeyState]; movsx eax,[ecx+52h]; sub edx,eax;
  lea edx,[edx+edx*4]; add eax,edx`. VC4 source variants instead compute in
  `eax`/`edx` with different load order. This is instruction/register drift,
  not an address relocation.
- Label rectangle construction schedule differs: original forms
  `top` and `bottom` through `ecx`/`edx` and stores in a specific order.
  Candidate variants either reload `state->label_bottom_base` or store after
  push setup, causing many non-maskable stack and scheduling differences.
- Saved font and old text color lifetimes differ. The closest source still
  spills the selected font to the stack and later uses `ebx` as a function
  pointer for `SetTextColor`, while the original keeps old font/color in
  registers and uses direct import calls.

## Mask status

No legal mask range is proposed. Although several four-byte differences are
ordinary import/global/direct-call operands, the surrounding instruction shape
does not match, and the residual includes opcode, register, stack-layout, and
branch-schedule differences.

Best preserved WIP:

- Semantic readability: `OtDrawTrailConditionGauge_0042ad80_RealCpp`.
- Register-shape exploration: `OtDrawTrailConditionGaugeRegisterDirect_0042ad80_RealCpp`
  and `OtDrawTrailConditionGaugeRegisterObject_0042ad80_RealCpp`.

## 2026-06-04 follow-up

Scope stayed within the disabled WIP TU and this note file. Manifest,
backlog, product source, and generated exact scaffolds were not edited.

Baseline:

- Built default-disabled candidates from `O:\` into `a\dtcg1` to avoid VC4
  link path-length failures.
- Full manifest summary remained the expected WIP baseline:
  `699/856`, `157` failures.

Additional disabled WIP variants added:

- `OtDrawTrailConditionGaugePtrText_0042ad80_RealCpp`
- `OtDrawTrailConditionGaugeFrameProbe_0042ad80_RealCpp`
- `OtDrawTrailConditionGaugeScheduleProbe_0042ad80_RealCpp`
- `OtDrawTrailConditionGaugePtrDirect_0042ad80_RealCpp`
- `OtDrawTrailConditionGaugePtrRegister_0042ad80_RealCpp`

The useful lever was replacing the `LoadStringA`/`SetTextColor` calls in
selected probes with local WIP global function-pointer calls:
`PTR_LoadStringA_0042ad80` and `PTR_SetTextColor_0042ad80`. This stops VC4
from adding the saved-font spill in the closest probe, so the best new shape
uses the original `sub esp, 38h` frame and aligns the local text buffer at
`[esp+20h]`.

Measured follow-up candidates:

| Artifact | Symbol | Candidate RVA | Raw diff |
| --- | --- | ---: | ---: |
| `a\dtcg2` | `?OtDrawTrailConditionGauge_0042ad80_RealCpp@TrailConditionGaugeState_0042ad80_20260603@@QAEXPAX@Z` | `0x00058c90` | `332 / 500` |
| `a\dtcg2` | `?OtDrawTrailConditionGaugeLiteral_0042ad80_RealCpp@TrailConditionGaugeState_0042ad80_20260603@@QAEXPAX@Z` | `0x00058e90` | `332 / 500` |
| `a\dtcg2` | `?OtDrawTrailConditionGaugeRegisterDirect_0042ad80_RealCpp@TrailConditionGaugeState_0042ad80_20260603@@QAEXPAX@Z` | `0x00059290` | `357 / 500` |
| `a\dtcg3` | `?OtDrawTrailConditionGaugePtrText_0042ad80_RealCpp@TrailConditionGaugeState_0042ad80_20260603@@QAEXPAX@Z` | `0x00059690` | `289 / 500` |
| `a\dtcg3` | `?OtDrawTrailConditionGaugeFrameProbe_0042ad80_RealCpp@TrailConditionGaugeState_0042ad80_20260603@@QAEXPAX@Z` | `0x00059890` | `427 / 500` |
| `a\dtcg3` | `?OtDrawTrailConditionGaugeScheduleProbe_0042ad80_RealCpp@TrailConditionGaugeState_0042ad80_20260603@@QAEXPAX@Z` | `0x00059a90` | `375 / 500` |
| `a\dtcg4` | `?OtDrawTrailConditionGaugePtrDirect_0042ad80_RealCpp@TrailConditionGaugeState_0042ad80_20260603@@QAEXPAX@Z` | `0x00059c80` | `432 / 500` |
| `a\dtcg5` | `?OtDrawTrailConditionGaugePtrRegister_0042ad80_RealCpp@TrailConditionGaugeState_0042ad80_20260603@@QAEXPAX@Z` | `0x00059e70` | `288 / 500` |

Best current raw residual:

- Artifact: `a\dtcg5`
- Symbol:
  `?OtDrawTrailConditionGaugePtrRegister_0042ad80_RealCpp@TrailConditionGaugeState_0042ad80_20260603@@QAEXPAX@Z`
- Candidate RVA: `0x00059e70`
- Raw residual: `288 / 500`

Not mask-valid:

- The best probe recovers the `0x38` stack frame, but it loses the original
  prologue register roles. Original starts `ebx=this`, `esi=dc`; best probe
  keeps `ebp=this`, `ebx=dc`, with `esi` used first for the pen and later for
  the saved font.
- Pen/saved-object allocation is still inverted versus the original. Original
  keeps the created pen in `ebp` and the first selected object in `edi`; best
  probe uses `esi`/`edi` and then recycles `esi`.
- The gauge-marker arithmetic remains scheduled as `eax`/`edx` work in the
  candidate, while the original uses `edx=9`, `ecx=g_journeyState`,
  `eax=condition`, then `lea edx,[edx+edx*4]`.
- Label rectangle construction still differs. The original computes top and
  bottom from one `label_bottom_base` load and stores bottom after the brush
  push; probes either reload or store in a different order.
- `PTR_LoadStringA_0042ad80` and `PTR_SetTextColor_0042ad80` introduce
  direct-call address operands that would be mask-shaped in isolation, but the
  surrounding opcode/register/schedule differences are real codegen drift.

No legal mask range is proposed.
