# OtHandleChangePaceAction_0002b3d0 WIP Notes

## Target

- Function: `OtHandleChangePaceAction_0002b3d0`
- Original: `Oregon32.exe` VA `0x0042b3d0`, RVA `0x0002b3d0`
- Size: `0x23c` bytes
- Current manifest symbol: `_OtHandleChangePaceAction_0002b3d0_Wip`
- Owned WIP source:
  `src/otwin/_recovery/trail/handle_change_pace_action_20260603_wip.cpp`

## Retained Candidate

- Guard:
  `/DOTWIN_ENABLE_HANDLE_CHANGE_PACE_ACTION_20260603_WIP=1`
- Symbol:
  `?OtHandleChangePaceAction_20260603@TrailDialogState_0042b3d0_20260603@@QAEXPAX@Z`
- Candidate RVA: `0x0005a430`
- Final raw residual: `111/572`
- Default-disabled build: succeeded; the candidate symbol is absent from the
  default-disabled map.

The retained source mirrors the byte-closed rations action pattern: modal dialog,
visible pace-button swap, journey pace mutation, diary message formatting, MIDI
pace-theme restart, and final post-action gate.

## Verification

Focused enabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-pace-final-20260603 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_HANDLE_CHANGE_PACE_ACTION_20260603_WIP=1
```

Focused diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002b3d0 -Size 0x23c `
  -CandidatePath artifacts\otmatch\vc40-pace-final-20260603\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40-pace-final-20260603\otwin-match-candidates.map `
  -CandidateSymbol "?OtHandleChangePaceAction_20260603@TrailDialogState_0042b3d0_20260603@@QAEXPAX@Z" `
  -DumpHex
```

Default-disabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-pace-disabled-20260603 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Default-disabled map check:

```powershell
rg "HandleChangePaceAction_20260603" `
  artifacts/otmatch/vc40-pace-disabled-20260603/otwin-match-candidates.map
```

Result: symbol absent.

## Raw Diff Offsets

```text
0x7, 0x8, 0x9, 0xa, 0x2f, 0x30, 0x31, 0x32,
0x34, 0x35, 0x36, 0x37, 0x3b, 0x3c, 0x3d,
0x52, 0x53, 0x54, 0x55, 0x62, 0x63, 0x64,
0x65, 0x6d, 0x6e, 0x6f, 0x70, 0x7f, 0x80,
0x81, 0x82, 0xab, 0xac, 0xad, 0xae, 0xb0,
0xb1, 0xb2, 0xb3, 0xbb, 0xbc, 0xbd, 0xbe,
0xc2, 0xc3, 0xc4, 0xc5, 0xef, 0xf0, 0xf1,
0xf2, 0x100, 0x101, 0x102, 0x103, 0x107,
0x108, 0x109, 0x10a, 0x10d, 0x10e, 0x10f,
0x110, 0x118, 0x119, 0x14c, 0x14d, 0x14e,
0x14f, 0x15d, 0x161, 0x164, 0x165, 0x166,
0x167, 0x16b, 0x16c, 0x16d, 0x16e, 0x1d9,
0x1da, 0x1db, 0x1dc, 0x1df, 0x1e0, 0x1e1,
0x1e2, 0x1e8, 0x1e9, 0x1ea, 0x1eb, 0x1f0,
0x1f1, 0x1f8, 0x1f9, 0x1fe, 0x1ff, 0x200,
0x201, 0x210, 0x211, 0x212, 0x213, 0x218,
0x219, 0x21a, 0x21b, 0x22b, 0x22c, 0x22d,
0x22e
```

## Mask Assessment

Not mask-closed. Offsets `0x15d` and `0x161` are hard instruction bytes:

```text
original:  66 39 44 24 10 7d 07
candidate: 66 3b 44 24 10 7e 07
```

The original compares saved old pace from `[esp+10]` against `ax` and branches
with `jge`; VC4 keeps the semantically equivalent reversed compare and `jle`.
That opcode/branch drift is not legal mask material.

Mask-eligible operand ranges, if the hard branch drift were solved:

```text
7-10 47-50 52-55 59-62 82-85 98-101 109-112 127-130
171-174 176-179 187-190 194-197 239-242 256-259
263-266 269-272 279-282 332-335 356-359 363-366
473-476 479-482 488-491 496-499 510-513 528-531
536-539 555-558
```

These ranges are absolute global/string/IAT operands or rel32 direct/member-call
operands only. They are not sufficient for promotion because of the hard
compare/branch bytes above.

## 2026-06-04 Follow-Up Attempt

Artifact directory: `a/hcpa1`.

The current shared workspace could not produce a new linked candidate DLL:

```text
LINK : fatal error LNK1141: failure during build of exports file
```

The failure occurs after compiling the WIP object and is treated as the
workspace-wide link blocker seen in other active lanes, not as a pace-specific
compile failure.

Re-ran the byte diff against the existing linked artifact
`artifacts/otmatch/vc40-pace-final-20260603`:

```text
Symbol: ?OtHandleChangePaceAction_20260603@TrailDialogState_0042b3d0_20260603@@QAEXPAX@Z
Candidate RVA: 0x0005a430
Raw residual: 111/572
```

Standalone VC4 object checks:

- Enabled compile:
  `a/hcpa1/restored-enabled.obj`
- Disabled compile:
  `a/hcpa1/restored-disabled.obj`
- Disabled object check:
  `HandleChangePaceAction_20260603` symbol absent.

The restored enabled object still has the same hard residual window:

```text
candidate: 0000015C: 66 3B 44 24 10  cmp ax,word ptr [esp+10h]
candidate: 00000161: 7E 07           jle 0000016A
original:  0042B52C: 66 39 44 24 10  cmp word ptr [esp+10h],ax
original:  0042B531: 7D 07           jge 0042B53A
```

Source-shape variants tried inside the owned WIP TU, then reverted:

- `!(old_pace >= current_pace)`: canonicalized back to
  `cmp ax,[old]; jle`.
- Swapped `old_pace >= current_pace` arms: changed the branch to `jg`, still
  with `cmp ax,[old]`.
- Named `short current_pace` local: no movement.
- `volatile short old_pace`: shifted nearby offsets and still kept
  `cmp ax,[old]; jle`.
- Signed difference form `(old_pace - current_pace) < 0`: regressed to
  `movsx/movsx/sub/jns`.
- Ternary/pointer-selected direction text: regressed the shared branch layout.
- TU-local C2 flag sweep: `/d2norecy`, `/d2norisc`, `/d2noimmreg`,
  `/d2nosched`, `/d2sched1`, `/d2cost0`, and `/d2cost1` all kept the same
  compare direction. `/d2norecy` and `/d2norisc` shifted the block earlier but
  did not reduce the hard residual.
- Command-line `/O2` and `/Ox` also kept the same compare direction.

No byte-identical or mask-only-valid variant was found. The best retained
state remains the existing readable WIP source at `111/572` raw residual, with
only offsets `0x15d` and `0x161` outside the legal address-operand masks.
