# Broken Wagon Tongue Event Reccmp Notes - 2026-06-05

## Scope

Assigned function: `OtRunBrokenWagonTongueEvent`, original `Oregon32.exe`
RVA `0x00017350`, size `0x71`.

Current manifest target at the start of this pass:
`?OtRunBrokenWagonTongueEventAlt1_00417350_RealCpp@TrailEventRunner_00417350@@QAEXXZ`

Incoming dirty-baseline measurements:

- Dashboard row: `101/113` raw residual for the manifest Alt1 target.
- Reccmp joined sidecar row:
  `0.5217391304347826` matching for the manifest Alt1 target.
- Older retained source probes, especially 2026-06-03 ProbeB/ProbeJ, were
  documented at `38/113`.

No manifest, backlog, product TU, exact scaffold, generated file, or sibling
WIP lane was edited.

New checkpoint TU:
`src/otwin/_recovery/trail/broken_wagon_tongue_event_20260605_reccmp_wip.cpp`

The checkpoint TU is guarded by
`OTWIN_ENABLE_BROKEN_WAGON_TONGUE_EVENT_20260605_RECCMP_WIP`, defaulting to
`0`.

## Verification Commands

Enabled focused build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc `
  -VcToolsRoot C:\msdev `
  -OutputDirectory a\tgr1 `
  -DefaultOptimization /Od `
  -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_BROKEN_WAGON_TONGUE_EVENT_20260605_RECCMP_WIP=1
```

Best probe diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00017350 `
  -Size 0x71 `
  -CandidatePath a\tgr1\otwin-match-candidates.dll `
  -CandidateMapPath a\tgr1\otwin-match-candidates.map `
  -CandidateSymbol "?OtRunBrokenWagonTongueEventReccmpB_20260605@TrailEventRunner_BrokenWagonTongueReccmp_20260605@@QAEXXZ" `
  -DumpHex
```

Reccmp sidecar for the best probe used a local one-row manifest at
`a\tgr1\tongue-reccmp-manifest.csv`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\run-reccmp-report.ps1 `
  -ManifestPath a\tgr1\tongue-reccmp-manifest.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath a\tgr1\otwin-match-candidates.dll `
  -CandidatePdbPath a\tgr1\otwin-match-candidates.pdb `
  -CandidateMapPath a\tgr1\otwin-match-candidates.map `
  -OutputDirectory a\tgr1\reccmp-tongue-b `
  -ReccmpPath .venv-reccmp\Scripts\reccmp-reccmp.exe `
  -NamePattern OtRunBrokenWagonTongueEvent
```

Default-disabled guardrail:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc `
  -VcToolsRoot C:\msdev `
  -OutputDirectory a\tgrd `
  -DefaultOptimization /Od `
  -SemanticOptimization /O1
```

## Results

Best enabled checkpoint from `a\tgr1`:

`?OtRunBrokenWagonTongueEventReccmpB_20260605@TrailEventRunner_BrokenWagonTongueReccmp_20260605@@QAEXXZ`

Candidate RVA: `0x000586c0`

Raw residual: `38/113`

Reccmp:

- JSON: `a\tgr1\reccmp-tongue-b\otmatch-reccmp-report.json`
- HTML: `a\tgr1\reccmp-tongue-b\otmatch-reccmp-report.html`
- Matching: `0.6176470588235294` (`61.76%`)
- Reccmp reported the function as not aligned.

`ReccmpF_20260605` tied the best probe with identical bytes:

`?OtRunBrokenWagonTongueEventReccmpF_20260605@TrailEventRunner_BrokenWagonTongueReccmp_20260605@@QAEXXZ`

Candidate RVA: `0x000588b0`

Raw residual: `38/113`

Final enabled probe scan from `a\tgr1`:

| Probe | Candidate RVA | Raw residual |
| --- | ---: | ---: |
| `ReccmpB_20260605` | `0x000586c0` | `38/113` |
| `ReccmpF_20260605` | `0x000588b0` | `38/113` |
| `ReccmpD_20260605` | `0x000587c0` | `59/113` |
| `ReccmpK_20260605` | `0x00058b30` | `59/113` |
| `ReccmpM_20260605` | `0x00058c20` | `59/113` |
| `ReccmpO_20260605` | `0x00058d10` | `59/113` |
| `ReccmpH_20260605` | `0x000589c0` | `65/113` |
| `ReccmpA/C/E/I/J/L/N/P_20260605` | see map | `103/113` |
| `ReccmpG_20260605` | `0x00058930` | `112/113` |

Backend flag spike:

- Artifact: `a\tgr2nr`
- Extra flag: `/d2norecy`
- Result: no movement. `ReccmpB_20260605` and `ReccmpF_20260605` stayed at
  `38/113`, and the probe ranking was unchanged.

## Best Raw Diff

Raw differing offsets for `ReccmpB_20260605`:

```text
0x02, 0x03, 0x04, 0x05,
0x0c, 0x0d, 0x0e, 0x0f,
0x18, 0x19, 0x1a, 0x1b,
0x20, 0x21, 0x22, 0x23,
0x26, 0x27, 0x28, 0x29,
0x2a, 0x2b, 0x2c, 0x2d,
0x30,
0x35,
0x38, 0x39, 0x3a,
0x40, 0x41, 0x42, 0x43, 0x44,
0x46,
0x4a,
0x64,
0x69
```

Legal mask candidates if the hard bytes ever close:

- `0x02-0x05`: `g_appInstance` absolute address operand.
- `0x0c-0x0f`: `g_trailEventTempText` immediate address operand.
- `0x18-0x1b`: `LoadStringA` IAT operand.
- `0x20-0x23`: first `g_journeyState` absolute address operand.
- `0x26-0x29`: `g_trailEventTextArgument` absolute store address operand.
- `0x2a-0x2d`: `g_trailEventTempText` immediate address operand.
- `0x38-0x3b`: direct-call displacement to
  `OtResolveBrokenSupplyEventDependency_RealCpp`; only `0x38-0x3a` differ
  in this link because one displacement byte happens to match.
- `0x41-0x44`: second `g_journeyState` absolute address operand. This range
  is not independently promotable because offset `0x40` is the non-maskable
  register/opcode byte for the same instruction.

## Non-Maskable Drift

The best checkpoint is not byte-identical and not legal-mask-only. Remaining
non-maskable bytes are opcode/register/addressing choices:

- `0x30`: original emits `mov ax, word ptr [ecx+000000A2h]`; candidate emits
  `mov dx, word ptr [ecx+000000A2h]`.
- `0x35`: original pushes `eax`; candidate pushes `edx`.
- `0x40`: original reloads `g_journeyState` into `edx`; candidate reloads it
  into `edi`.
- `0x46` and `0x4a`: original computes and reads the route-stop flags through
  `edi`; candidate uses `edx`.
- `0x64`: original stores updated route-stop flags through `[edi]`; candidate
  stores through `[edx]`.
- `0x69`: original writes the final tongue count through `[edx+000000A2h]`;
  candidate writes through `[edi+000000A2h]`.

The aligned candidate shape otherwise preserves the direct `LoadStringA` IAT
call, argument push order, route-stop value in `si`, spare mask in `cx`, branch
orientation, xor/decrement tail, and epilogue.

## Default-Disabled Guardrail

Artifact: `a\tgrd\otwin-match-candidates.dll`

Checks:

- `a\tgrd\otwin-match-candidates.map` contains no
  `TrailEventRunner_BrokenWagonTongueReccmp_20260605` or
  `OtRunBrokenWagonTongueEventReccmp*` symbols.
- Current manifest Alt1 target in the disabled artifact stayed at
  `101/113`, candidate RVA `0x000586b0`.
- Full manifest summary on the current dirty workspace default-disabled build:
  `match: 726`, `mismatch: 130`; the mismatches are the existing WIP semantic
  conversion rows.

## Conclusion

No byte-identical or legal-mask-only candidate was found. The retained
checkpoint is `ReccmpB_20260605` at `38/113`, tying the older 2026-06-03
ProbeB/ProbeJ floor but not improving it. The blocker remains the same
register-allocation wall: VC4 keeps the resolver supply argument in `DX/EDX`
instead of `AX/EAX`, then swaps the tail journey pointer and route-stop pointer
registers (`EDI/EDX` instead of original `EDX/EDI`). These are not legal mask
bytes.
