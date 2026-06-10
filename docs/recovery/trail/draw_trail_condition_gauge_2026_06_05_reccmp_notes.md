# OtDrawTrailConditionGauge_0002ad80 Reccmp WIP Notes

Date: 2026-06-05

Target:
- Function: `OtDrawTrailConditionGauge_0002ad80` / `_OtDrawTrailConditionGauge_0002ad80_Wip`
- Program: `Oregon32.exe`
- RVA: `0x0002ad80`
- Size: `0x000001f4` bytes

Write scope honored: this note and `src/otwin/_recovery/trail/draw_trail_condition_gauge_20260605_reccmp_wip.cpp` only. The shared manifest, product sources, exact generated sources, and backlog were not edited.

## Starting Context

Manifest row, `tools/otmatch/functions.vc40-real-cpp.csv`, is still scaffold-like:

```csv
"OtDrawTrailConditionGauge_0002ad80","Oregon32.exe","0x0042ad80","0x0002ad80","0x000001f4","","","_OtDrawTrailConditionGauge_0002ad80_Wip","","","WIP semantic conversion replacing the _emit scaffold; measured 494/500 residual on 2026-05-21 in the drain-to-100 scaffold rewrite and needs source-shape follow-up."
```

Nearby recovery context showed the 2026-06-03 WIP was a semantic member-function probe. Its best result was `a\dtcg5`, symbol `?OtDrawTrailConditionGaugePtrRegister_0042ad80_RealCpp@TrailConditionGaugeState_0042ad80_20260603@@QAEXPAX@Z`, with a raw residual of `288 / 500`.

Ghidra and exact scaffold bytes agree on this high-level behavior:
- Blit the gauge bitmap at `this + 0x980`.
- Create/select a white solid pen, draw a vertical condition marker, then restore/delete the pen.
- Select the status font, set transparent background and centered text alignment.
- Clear a 40-byte local text buffer and load resource string `condition + 0x80`.
- Fill the label rectangle using gauge/status panel coordinates.
- Choose a text color based on trail condition values `5..0`, draw the string centered, then restore text color and font.

## WIP Source

Added default-disabled probes behind:

```cpp
#if defined(OTWIN_ENABLE_DRAW_TRAIL_CONDITION_GAUGE_20260605_RECCMP_WIP)
```

Source file:

```text
src/otwin/_recovery/trail/draw_trail_condition_gauge_20260605_reccmp_wip.cpp
```

Unique globals/probes were used so this lane does not collide with other recovery work:
- `g_journeyState_0042ad80_20260605`
- `g_resourceModule_0042ad80_20260605`
- `g_statusPanelBrush_0042ad80_20260605`
- `g_statusPanelFont_0042ad80_20260605`
- `PTR_FillRect_0042ad80_20260605`
- `PTR_SetTextColor_0042ad80_20260605`
- `PTR_LoadStringA_0042ad80_20260605`

Probe symbols:
- `?OtDrawTrailConditionGaugeDirect_0042ad80_20260605_RealCpp@TrailConditionGaugeState_0042ad80_20260605@@QAEXPAX@Z`
- `?OtDrawTrailConditionGaugePtrCalls_0042ad80_20260605_RealCpp@TrailConditionGaugeState_0042ad80_20260605@@QAEXPAX@Z`
- `?OtDrawTrailConditionGaugeRegisterSchedule_0042ad80_20260605_RealCpp@TrailConditionGaugeState_0042ad80_20260605@@QAEXPAX@Z`
- `?OtDrawTrailConditionGaugePtrRegister_0042ad80_20260605_RealCpp@TrailConditionGaugeState_0042ad80_20260605@@QAEXPAX@Z`
- `?OtDrawTrailConditionGaugeOldPenRegister_0042ad80_20260605_RealCpp@TrailConditionGaugeState_0042ad80_20260605@@QAEXPAX@Z`

## Build And Diff Commands

Build command shape:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc `
  -VcToolsRoot C:\msdev `
  -OutputDirectory a\draw_trail_condition_gauge_20260605_reccmp_probe3 `
  -DefaultOptimization /Od `
  -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_DRAW_TRAIL_CONDITION_GAUGE_20260605_RECCMP_WIP
```

Focused best-symbol diff commands:

```powershell
$artifact = 'a\draw_trail_condition_gauge_20260605_reccmp_probe3'
$symbol = '?OtDrawTrailConditionGaugeOldPenRegister_0042ad80_20260605_RealCpp@TrailConditionGaugeState_0042ad80_20260605@@QAEXPAX@Z'

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002ad80 `
  -Size 0x1f4 `
  -CandidatePath "$artifact\otwin-match-candidates.dll" `
  -CandidateMapPath "$artifact\otwin-match-candidates.map" `
  -CandidateSymbol $symbol `
  -DumpHex

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002ad80 `
  -Size 0x1f4 `
  -CandidatePath "$artifact\otwin-match-candidates.dll" `
  -CandidateMapPath "$artifact\otwin-match-candidates.map" `
  -CandidateSymbol $symbol
```

Saved focused outputs:
- `a\draw_trail_condition_gauge_20260605_reccmp_probe3\draw_trail_condition_gauge_best_bytes.txt`
- `a\draw_trail_condition_gauge_20260605_reccmp_probe3\draw_trail_condition_gauge_best_disasm.txt`

## Candidate Results

| Artifact | Probe | Candidate RVA | Raw residual |
| --- | --- | ---: | ---: |
| `a\draw_trail_condition_gauge_20260605_reccmp_probe1` | `Direct` | `0x00060e60` | `432 / 500` |
| `a\draw_trail_condition_gauge_20260605_reccmp_probe1` | `PtrCalls` | `0x00061060` | `402 / 500` |
| `a\draw_trail_condition_gauge_20260605_reccmp_probe1` | `RegisterSchedule` | `0x00061260` | `307 / 500` |
| `a\draw_trail_condition_gauge_20260605_reccmp_probe2` | `PtrRegister` | `0x00061460` | `285 / 500` |
| `a\draw_trail_condition_gauge_20260605_reccmp_probe3` | `OldPenRegister` | `0x00061660` | `284 / 500` |

Best raw candidate:

```text
Artifact: a\draw_trail_condition_gauge_20260605_reccmp_probe3
Symbol: ?OtDrawTrailConditionGaugeOldPenRegister_0042ad80_20260605_RealCpp@TrailConditionGaugeState_0042ad80_20260605@@QAEXPAX@Z
Candidate RVA: 0x00061660
Raw residual: 284 / 500
```

## Scratch Reccmp

A one-row scratch manifest was generated under the artifact directory:

```text
a\draw_trail_condition_gauge_20260605_reccmp_probe3\draw_trail_condition_gauge_20260605_reccmp_manifest.csv
```

The shared manifest was not edited.

Scratch reccmp command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\run-reccmp-report.ps1 `
  -ManifestPath a\draw_trail_condition_gauge_20260605_reccmp_probe3\draw_trail_condition_gauge_20260605_reccmp_manifest.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath a\draw_trail_condition_gauge_20260605_reccmp_probe3\otwin-match-candidates.dll `
  -CandidateMapPath a\draw_trail_condition_gauge_20260605_reccmp_probe3\otwin-match-candidates.map `
  -OutputDirectory a\draw_trail_condition_gauge_20260605_reccmp_probe3\reccmp `
  -Program Oregon32.exe `
  -FullJson
```

Result: blocked before similarity measurement because `reccmp-reccmp` was not available on `PATH` and `RECCMP_RECCMP` was not set.

Generated before failure:
- `a\draw_trail_condition_gauge_20260605_reccmp_probe3\reccmp\annotations\otmatch-reccmp-annotations.cpp`
- `a\draw_trail_condition_gauge_20260605_reccmp_probe3\reccmp\otmatch-reccmp-selection.csv`

## Mask Decision

Do not promote this candidate. The remaining differences are not legal relocation/IAT/global/direct-call/jump-table operand-only differences.

There are some maskable address operands around imported calls and lane-local globals, but they are dominated by opcode, register-allocation, branch/schedule, stack-offset, and local-lifetime mismatches.

## Non-Maskable Blockers

Original prologue:

```asm
sub esp, 38h
push ebx
push esi
push edi
mov ebx, ecx
mov esi, [esp+48h]
push ebp
```

Best WIP prologue:

```asm
sub esp, 38h
push ebx
push esi
mov esi, [esp+44h]
push edi
push ebp
push 0
mov ebp, ecx
```

This shifts the argument load and keeps `this` in `ebp` instead of original `ebx`.

Other blockers:
- Created pen lifetime uses `ebx` in the best WIP, while original pins the pen in `ebp`.
- Original member accesses are `[ebx+...]`; best WIP member accesses are mostly `[ebp+...]`.
- Marker arithmetic is structurally different. Original starts with `edx = 9`, loads the journey pointer into `ecx`, loads condition through `eax`, and uses `edx` for the scaled offset. Best WIP uses different register roles and reloads coordinates differently.
- Original `DeleteObject` path is `push ebp; mov ebp, [IAT DeleteObject]; call ebp`; best WIP pushes `ebx` and calls directly through the imported pointer.
- Original saves the old font into `ebp`; best WIP saves it into `ebx`.
- Original loads `LoadStringA` through an IAT-backed function pointer into `edi`; best WIP calls through the lane-local `PTR_LoadStringA_0042ad80_20260605` global pointer.
- Label rectangle construction is scheduled differently, including store order and coordinate reloads around the `FillRect` call setup.
- Tail color/text drawing is semantically close, but old color/font preservation uses different registers, so the residual is not an operand-mask-only mismatch.

## Next Shape To Try

The closest path is still a member-style semantic function, but the source must force the original lifetime split more tightly:
- `this` in `ebx`
- input DC in `esi`
- created pen and later old font in `ebp`
- old pen and temporary `LoadStringA` pointer in `edi`

The current C++ shapes get the right frame size and much of the call order, but VC4 keeps choosing an incompatible callee-save allocation. The next lane should experiment with narrower helper boundaries or small inline-assembly probes only around the prologue/marker/restore schedule if allowed by that lane's rules.
