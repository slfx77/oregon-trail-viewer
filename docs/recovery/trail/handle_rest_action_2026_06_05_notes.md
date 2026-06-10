# OtHandleRestAction_0002b7e0 2026-06-05 Notes

## Scope

- Target: `OtHandleRestAction_0002b7e0`
- Original: `Oregon32.exe` VA `0x0042b7e0`, RVA `0x0002b7e0`
- Size: `0x19b` bytes
- Manifest candidate remains `_OtHandleRestAction_0002b7e0_Wip`
- Editable WIP TU: `src/otwin/_recovery/trail/handle_rest_action_20260603_wip.cpp`
- No manifest, backlog, product source, or generated exact scaffold edits were made.

## Baseline

Fresh default-disabled full build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\handle_rest_action_20260605_base `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Manifest summary for that artifact:

```text
Function match failures: 136/856
```

Focused manifest-symbol diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002b7e0 -Size 0x19b `
  -CandidatePath a\handle_rest_action_20260605_base\otwin-match-candidates.dll `
  -CandidateMapPath a\handle_rest_action_20260605_base\otwin-match-candidates.map `
  -CandidateSymbol _OtHandleRestAction_0002b7e0_Wip
```

Result:

```text
Candidate RVA: 0x00051410
Differences: 403 / 411
```

## Scratch Harness

Created focused scratch harness under:

```text
a/handle_rest_action_20260605_probe/
```

Files:

```text
a/handle_rest_action_20260605_probe/one.cpp
a/handle_rest_action_20260605_probe/globals.cpp
a/handle_rest_action_20260605_probe/build_one.ps1
a/handle_rest_action_20260605_probe/diff_one.ps1
```

The harness includes the default-disabled WIP TU, forces the target member
function to be emitted via `_OtHandleRestAction_20260605_ForceEmit`, and links a
tiny VC4 DLL for focused `diff-symbol-bytes.ps1` / `diff-symbol-disasm.ps1`
checks.

Control command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File a\handle_rest_action_20260605_probe\build_one.ps1 `
  -Shape 25 -VolatileJourney 1 -DelayPragmas 0 -VolatileDelayField 0 `
  -Name s25v1

powershell -NoProfile -ExecutionPolicy Bypass `
  -File a\handle_rest_action_20260605_probe\diff_one.ps1 `
  -Name s25v1
```

Control result:

```text
Artifact DLL: a/handle_rest_action_20260605_probe/s25v1/s25v1.dll
Artifact MAP: a/handle_rest_action_20260605_probe/s25v1/s25v1.map
Candidate symbol:
?OtHandleRestAction_20260603@TrailDialogState_0042b7e0_20260603@@QAEXPAX@Z
Candidate RVA: 0x00001000
Differences: 89 / 411
```

Raw diff offsets:

```text
0x19-0x1c, 0x1e-0x21, 0x25-0x28, 0x4a-0x4d,
0x56-0x5d, 0x5f-0x67, 0x69-0x6d, 0x70, 0x77,
0x87-0x8a, 0x8d-0x90, 0x92-0x95, 0x9d-0xa0,
0xa4-0xa7, 0xdd-0xde, 0x116-0x119, 0x11d-0x120,
0x15a-0x15d, 0x160-0x163, 0x173-0x175,
0x17a-0x17d, 0x18d-0x190
```

## 2026-06-05 Probes

Added default-disabled source-shape cases:

```text
OTWIN_HANDLE_REST_DELAY_SHAPE_20260603 == 66..75
```

Intent:

- `66..68`: direct `journey->delay_days` writes with explicit short locals and
  assignment ordering.
- `69..73`: compound-add and raw-offset forms to encourage direct
  `[journey+0x94]` short add.
- `74..75`: fold the following progress reset/update call into the shape block
  to test whether the call argument hoist changes register allocation.

Sweep command pattern:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File a\handle_rest_action_20260605_probe\build_one.ps1 `
  -Shape <shape> -VolatileJourney 1 -Name s<shape>v1

powershell -NoProfile -ExecutionPolicy Bypass `
  -File a\handle_rest_action_20260605_probe\diff_one.ps1 `
  -Name s<shape>v1
```

Results:

```text
shape 66: 305 / 411
shape 67: 305 / 411
shape 68: 305 / 411
shape 69: 305 / 411
shape 70: 305 / 411
shape 71: 305 / 411
shape 72: 305 / 411
shape 73: 305 / 411
shape 74: 305 / 411
shape 75: 305 / 411
```

None improve or tie the existing `shape 25` best candidate.

## Residual

Best readable candidate remains:

```text
a/handle_rest_action_20260605_probe/s25v1/s25v1.dll
a/handle_rest_action_20260605_probe/s25v1/s25v1.map
?OtHandleRestAction_20260603@TrailDialogState_0042b7e0_20260603@@QAEXPAX@Z
89 / 411 raw byte differences
```

Hard residual block:

```text
original:
A1 <g_journeyState>
8B 54 24 10
83 BB 48 0A 00 00 01
76 02
66 42
66 01 90 94 00 00 00
55
80 48 5A 10

best candidate shape 25:
8B 0D <g_journeyState>
8B 44 24 10
83 BB 48 0A 00 00 01
76 01
40
66 01 81 94 00 00 00
55
80 49 5A 10
```

This is still a real opcode/register/code-size mismatch:

- Original uses `EAX` for `g_journeyState`.
- Original uses `EDX/DX` for the rest-day count.
- Original emits `inc dx` and direct `add word ptr [eax+94h], dx`.
- Best readable shape uses `ECX` for `g_journeyState` and `EAX/AX` for the
  count.

The new `66..75` shapes fall into the previously known `305/411` family instead
of combining the `EAX/direct-member` and `DX` properties.

## Legal Mask Audit

No masks are proposed.

The remaining non-address bytes at approximately `0x5a-0x77` are opcode,
register-allocation, branch-displacement, and instruction-size differences.
Those are not legal relocation/IAT/global/direct-call/jump-table/EH address
operands.

If that hard delay block were closed, the remaining ranges would be legal in
principle as address or direct-call operands:

```text
0x19-0x1c   g_resourceModule absolute address
0x1e-0x21   rest dialog proc immediate address
0x25-0x28   modal-dialog helper rel32
0x4a-0x4d   g_journeyState absolute address for progress call
0x56-0x59   trail-progress helper rel32
0x87-0x8a   trail-mode updater rel32
0x8d-0x90   g_journeyState absolute address for living-party count
0x92-0x95   living-party count rel32
0x9d-0xa0   party-rest prefix literal address
0xa4-0xa7   solo-rest prefix literal address
0xdd-0xe0   _itoa rel32
0x116-0x119 days suffix literal address
0x11d-0x120 one-day literal address
0x15a-0x15d diary append rel32
0x160-0x163 delayed-UI global absolute address
0x172-0x175 post-rest gate global absolute address
0x17a-0x17d g_journeyState absolute address for final flag test
0x18d-0x190 post-rest action rel32
```

Because the hard delay block remains, this candidate is not mask-valid and is
not promotable.

## Final Validation

Final default-disabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\handle_rest_action_20260605_final `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Result: build succeeded.

Final manifest summary:

```text
Function match failures: 135/856
```

Final focused manifest-symbol diff:

```text
Candidate RVA: 0x00051410
Differences: 403 / 411
```

The final full build still uses the root manifest WIP and is unaffected by the
new default-disabled readable probe cases.
