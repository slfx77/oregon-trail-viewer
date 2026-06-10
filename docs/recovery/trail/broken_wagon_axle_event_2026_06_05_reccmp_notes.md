# Broken Wagon Axle Event Reccmp Notes - 2026-06-05

## Scope

Assigned function: `OtRunBrokenWagonAxleEvent`, original RVA `0x000172d0`, size `0x71`.

Current manifest target at the start of this pass:
`?OtRunBrokenWagonAxleEventAlt1_004172d0_RealCpp@TrailEventRunner_004172d0@@QAEXXZ`

Current verified baseline was preserved. No manifest, backlog, product TU, or exact scaffold edits were made.

New checkpoint TU:
`src/otwin/_recovery/trail/broken_wagon_axle_event_20260605_reccmp_wip.cpp`

The checkpoint TU is guarded by `OTWIN_ENABLE_BROKEN_WAGON_AXLE_EVENT_20260605_RECCMP_WIP`, defaulting to `0`.

## Verification Commands

Default-disabled guardrail:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc `
  -VcToolsRoot C:\msdev `
  -OutputDirectory a\axle_reccmp25\def `
  -DefaultOptimization /Od `
  -SemanticOptimization /O1
```

Focused enabled probe builds:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc `
  -VcToolsRoot C:\msdev `
  -OutputDirectory a\axle_reccmp25\p3 `
  -DefaultOptimization /Od `
  -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_BROKEN_WAGON_AXLE_EVENT_20260605_RECCMP_WIP=1
```

Best probe diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalExe build\otvdm\OregonTrailSource\OREGON32.EXE `
  -CandidateExe a\axle_reccmp25\p3\OregonTrailSource\OREGON32.EXE `
  -OriginalRva 0x000172d0 `
  -Size 0x71 `
  -CandidateSymbol "?OtRunBrokenWagonAxleEventReccmpB_20260605@TrailEventRunner_BrokenWagonAxleReccmp_20260605@@QAEXXZ" `
  -DumpHex
```

## Results

Default-disabled build `a\axle_reccmp25\def` kept the baseline at `726/856` with `130` WIP mismatches. The manifest axle target remained `101/113`, matching the incoming baseline.

Best enabled checkpoint from `a\axle_reccmp25\p3`:

`?OtRunBrokenWagonAxleEventReccmpB_20260605@TrailEventRunner_BrokenWagonAxleReccmp_20260605@@QAEXXZ`

Candidate RVA: `0x00057ba0`

Raw residual: `41/113`

Other final-batch probes:

- `ReccmpK_20260605`: `101/113`
- `ReccmpL_20260605`: `109/113`
- `ReccmpA/C/D/E/F/G/H/I/J_20260605`: `103/113`

An earlier p2 enabled build had `ReccmpA/B/C/D/H_20260605` tied at `41/113`, but adding the live-return/ushort probes perturbed code layout and only `ReccmpB_20260605` retained the `41/113` shape in the final checkpoint build.

## Best Raw Diff

Raw differing offsets for `ReccmpB_20260605`:

```text
0x2, 0x3, 0x4, 0x5,
0xc, 0xd, 0xe, 0xf,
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
0x4d,
0x50,
0x5b,
0x64,
0x69
```

Legal mask candidates:

- `0x02-0x05`: `g_appInstance` absolute address operand.
- `0x0c-0x0f`: `g_trailEventTempText` immediate address operand.
- `0x18-0x1b`: `LoadStringA` IAT operand.
- `0x20-0x23`: first `g_journeyState` absolute address operand.
- `0x26-0x29`: `g_trailEventTextArgument` absolute store address operand.
- `0x2a-0x2d`: `g_trailEventTempText` immediate address operand.
- `0x38-0x3b`: direct-call displacement to `OtResolveBrokenSupplyEventDependency_RealCpp`; only `0x38-0x3a` differ in this build because one displacement byte happens to match.

Potential second `g_journeyState` operand bytes are `0x41-0x44`, but this range is not independently closeable because the opcode/register byte at `0x40` also differs.

## Non-Maskable Drift

The best checkpoint is not byte-identical and not legal-mask-only. Remaining non-maskable bytes are register/opcode/addressing choices:

- `0x30`: original emits `mov ax, word ptr [ecx+000000A0h]`; candidate emits `mov dx, word ptr [ecx+000000A0h]`.
- `0x35`: original pushes `eax`; candidate pushes `edx`.
- `0x40`: original reloads `g_journeyState` into `ecx`; candidate reloads it into `edi`.
- `0x46` and `0x4a`: original computes and reads the route-stop flags through `edi`; candidate uses `edx`.
- `0x4d`, `0x50`, and `0x5b`: original keeps the spare route-stop mask in `dx`; candidate keeps it in `cx`.
- `0x64`: original stores the route-stop flags through `[edi]`; candidate stores through `[edx]`.
- `0x69`: original writes the final axle count through `[ecx+000000A0h]`; candidate writes through `[edi+000000A0h]`.

These bytes are not address, IAT, or direct-call operands, so they cannot be legalized by masks.

## Conclusion

No byte-identical or legal-mask-only candidate was found in this pass. The best retained checkpoint is `ReccmpB_20260605` at `41/113`, which matches the known hard shape from the prior axle probe family: the call setup and branch structure are close, but VC4 continues to allocate the supply count and post-call globals into the wrong registers for a promotable semantic candidate.
