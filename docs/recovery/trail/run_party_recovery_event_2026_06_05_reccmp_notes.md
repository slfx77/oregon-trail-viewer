# OtRunPartyRecoveryEvent reccmp WIP - 2026-06-05

Target: `OtRunPartyRecoveryEvent`, `Oregon32.exe` RVA `0x000165f0`,
size `0x8b`.

Current manifest candidate:
`@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4`.

Scratch artifacts:

- Baseline before new probes:
  `a\party_recovery_20260605_reccmp_agent\baseline`
- Default-disabled WIP verification build:
  `a\party_recovery_20260605_reccmp_agent\post-wip-default`
- Probe batches:
  `a\party_recovery_20260605_reccmp_agent\probe1`,
  `a\party_recovery_20260605_reccmp_agent\probe2`,
  `a\party_recovery_20260605_reccmp_agent\probe3`
- Reccmp report:
  `a\party_recovery_20260605_reccmp_agent\reccmp-active`

## Baseline

The focused reccmp wrapper run selected only this symbol:

```text
@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4 (0x4165f0) is 61.18% similar to the original
Implemented:  100.00%  (1 / 1)
Accuracy:     61.18%
Progress:     61.18%
```

Report path:
`a\party_recovery_20260605_reccmp_agent\reccmp-active\otmatch-reccmp-report.json`.

The active byte/disasm diff against the default-disabled build remains:

```text
artifact: a\party_recovery_20260605_reccmp_agent\post-wip-default\otwin-match-candidates.dll
symbol:   @OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4
raw diff: 113/139
```

The active candidate still has the cached selected-slot form:

```asm
movsx eax,di
lea   ebp,[esi+eax*4+2a]
cmp   [ebp],ebx
...
mov   [ebp],0
...
jl    loop ; one-byte displacement drift follows the shorter cached-slot body
```

Original keeps the index in `EBP` and the constant one in `EBX`:

```asm
mov   ebx,1
movsx ebp,di
cmp   [esi+ebp*4+2a],ebx
...
mov   [esi+ebp*4+2a],0
...
cmp   [esi+6],bx
```

This is not maskable: opcode/register encodings, addressing mode, and branch
displacement differ before considering relocation, global, IAT, or direct-call
operands.

## New Probe Results

Default-disabled probe source:
`src\otwin\_recovery\trail\run_party_recovery_event_20260605_reccmp_wip.cpp`.

Probe batch 1:

| Symbol suffix | Raw diff | Result |
| --- | ---: | --- |
| `OneAfterIndex_20260605_ReccmpWip` | `107/139` | Scaled operands, but `EBP=1`, `EBX=index`, plus extra post-format `movsx ecx,bx`. |
| `RawOneAfterIndex_20260605_ReccmpWip` | `107/139` | Same swapped-register scaled family. |
| `VolatileOne_20260605_ReccmpWip` | `131/139` | Regressed; stack/volatile-local shape. |
| `AliasCallSplit_20260605_ReccmpWip` | `114/139` | Regressed; source split did not recover original allocation. |
| `HelperPending_20260605_ReccmpWip` | `125/139` | Regressed; helper boundary changed body shape. |

Probe batch 2:

| Symbol suffix | Raw diff | Result |
| --- | ---: | --- |
| `PendingPointer_20260605_ReccmpWip` | `131/139` | Regressed pointer alias shape. |
| `VolatilePointerOne_20260605_ReccmpWip` | `131/139` | Regressed volatile pointer shape. |
| `VolatileBaseOne_20260605_ReccmpWip` | `105/139` | Best raw count, but same non-maskable cached selected-slot shape as active candidate. |

Probe batch 3:

| Symbol suffix | Raw diff | Result |
| --- | ---: | --- |
| `RegisterOnePlain_20260605_ReccmpWip` | `106/139` | Did not close; retained non-original register/slot scheduling. |
| `ReversedCompare_20260605_ReccmpWip` | `106/139` | Compare source order did not affect the hard residual. |
| `NeGoto_20260605_ReccmpWip` | `106/139` | Explicit branch shape did not recover original roles. |

Best new raw-count symbol:
`?OtRunPartyRecoveryEventVolatileBaseOne_20260605_ReccmpWip@TrailEventRunner_004165f0_20260605_reccmp@@QAEXXZ`.

Best useful diagnostic family remains the older scaled-operand family represented
by `OneAfterIndex_20260605_ReccmpWip`, but it is non-promotable because it
keeps `EBP` as the constant and uses `EBX`/`ECX` for the member index.

## Mask Status

No legal masks are proposed.

Non-maskable blockers:

- Active/best raw-count form caches the selected pending slot in `EBP` instead
  of preserving `EBP` as the sign-extended member index.
- Scaled-operand probe family swaps register roles: `EBP=1`, `EBX=index`, then
  an extra post-format `movsx ecx,bx` before the clear.
- Branch displacement drift follows real instruction-length/body-shape drift.
- Residual includes opcode/register/addressing-mode differences, not only
  relocation, IAT, global, direct-call, jump-table, or EH address operands.

## Commands

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\party_recovery_20260605_reccmp_agent\baseline -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\party_recovery_20260605_reccmp_agent\post-wip-default -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x165f0 -Size 0x8b -CandidatePath a\party_recovery_20260605_reccmp_agent\post-wip-default\otwin-match-candidates.dll -CandidateMapPath a\party_recovery_20260605_reccmp_agent\post-wip-default\otwin-match-candidates.map -CandidateSymbol "@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4" -DumpHex
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x165f0 -Size 0x8b -CandidatePath a\party_recovery_20260605_reccmp_agent\post-wip-default\otwin-match-candidates.dll -CandidateMapPath a\party_recovery_20260605_reccmp_agent\post-wip-default\otwin-match-candidates.map -CandidateSymbol "@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4"
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\run-reccmp-report.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -CandidatePath a\party_recovery_20260605_reccmp_agent\post-wip-default\otwin-match-candidates.dll -CandidateMapPath a\party_recovery_20260605_reccmp_agent\post-wip-default\otwin-match-candidates.map -OutputDirectory a\party_recovery_20260605_reccmp_agent\reccmp-active -ReccmpPath "$env:TEMP\otwin-tool-spike\reccmp-venv\Scripts\reccmp-reccmp.exe" -NamePattern "OtRunPartyRecoveryEvent" -FullJson
```

Result: no byte-identical or legal-mask-only semantic candidate found in this
pass.
