# OtRunIllnessEvent_00017b90 WIP Notes

## Target

- Function: `OtRunIllnessEvent_00017b90`
- Original: `Oregon32.exe` VA `0x00417b90`, RVA `0x00017b90`
- Size: `0x24c` bytes
- Current manifest symbol:
  `?OtRunIllnessEvent_RealCpp@TrailEventRunner_00417b90_20260603@@QAEXXZ`
- Isolated WIP source:
  `src/otwin/_recovery/trail/run_illness_event_20260603_wip.cpp`
- Promoted product source:
  `src/otwin/trail/illness_event_20260603.cpp`

## Current Status

The WIP TU was added default-disabled behind:

```text
/DOTWIN_ENABLE_RUN_ILLNESS_EVENT_20260603_WIP=1
```

Candidate symbols present in the source:

```text
?OtRunIllnessEvent_20260603_Wip@TrailEventRunner_00417b90_20260603@@QAEXXZ
?OtRunIllnessEventAlt2_20260603_Wip@TrailEventRunner_00417b90_20260603@@QAEXXZ
```

`Alt2` is the intended first candidate because it keeps the prime-context
member call at the original first-call position after `this` is copied to the
event local.

2026-06-03 continuation: `Alt2` now has matching instruction shape under a
focused VC4 object/link probe. It is mask-only-valid, not byte-identical.

- Candidate symbol:
  `?OtRunIllnessEventAlt2_20260603_Wip@TrailEventRunner_00417b90_20260603@@QAEXXZ`
- Focused candidate RVA: `0x00001260`
- Raw diff: `138 / 588`
- Legal decimal mask ranges:
  `10-13 18-21 23-26 33-36 66-69 78-81 84-87 113-116 128-131 157-160 206-209 232-235 237-240 243-246 248-251 265-268 277-280 290-293 295-298 320-323 332-335 358-361 371-374 388-391 408-411 435-438 446-449 472-475 483-486 493-496 498-501 509-512 529-532 534-537 551-554 563-566 576-579`
- Mask legality: every range covers the four operand bytes of either a direct
  `rel32` call, an absolute global/data address, a pushed absolute buffer
  address, a method-this absolute immediate, or the `FF 15` IAT target for
  `SendMessageA`. No opcode, register selector, stack displacement, branch
  condition, or branch displacement byte is included in the proposed masks.

The integrator promoted the matching source shape as
`src/otwin/trail/illness_event_20260603.cpp`, with product symbol:

```text
?OtRunIllnessEvent_RealCpp@TrailEventRunner_00417b90_20260603@@QAEXXZ
```

Normal match-candidate link verification from `O:\a\illness-promote2` measured
`142 / 588` raw diff for that product symbol. The extra four raw byte
differences versus the focused object are still inside the same legal operand
mask ranges above; no opcode, register, stack displacement, or branch byte is
masked.

Raw diff offsets from `diff-symbol-bytes.ps1 -DumpHex`:

```text
0xa, 0xb, 0x12, 0x13, 0x14, 0x15, 0x17, 0x18, 0x19, 0x1a,
0x21, 0x22, 0x42, 0x43, 0x44, 0x45, 0x4e, 0x4f, 0x50, 0x51,
0x54, 0x55, 0x56, 0x57, 0x71, 0x72, 0x73, 0x74, 0x80, 0x81,
0x82, 0x83, 0x9d, 0x9e, 0x9f, 0xa0, 0xce, 0xcf, 0xe8, 0xe9,
0xea, 0xeb, 0xed, 0xee, 0xef, 0xf0, 0xf3, 0xf4, 0xf5, 0xf6,
0xf8, 0xf9, 0xfa, 0xfb, 0x109, 0x10a, 0x10b, 0x10c, 0x115,
0x116, 0x117, 0x118, 0x122, 0x123, 0x124, 0x125, 0x127,
0x128, 0x129, 0x12a, 0x140, 0x141, 0x14c, 0x14d, 0x14e,
0x14f, 0x166, 0x167, 0x173, 0x174, 0x175, 0x176, 0x184,
0x185, 0x186, 0x187, 0x198, 0x199, 0x19a, 0x19b, 0x1b3,
0x1b4, 0x1b5, 0x1b6, 0x1be, 0x1bf, 0x1c0, 0x1c1, 0x1d8,
0x1d9, 0x1da, 0x1db, 0x1e3, 0x1e4, 0x1e5, 0x1e6, 0x1ed,
0x1ee, 0x1ef, 0x1f0, 0x1f2, 0x1f3, 0x1f4, 0x1f5, 0x1fd,
0x1fe, 0x1ff, 0x200, 0x211, 0x212, 0x213, 0x214, 0x216,
0x217, 0x218, 0x219, 0x227, 0x228, 0x229, 0x22a, 0x233,
0x234, 0x235, 0x236, 0x240, 0x241, 0x242, 0x243
```

## Validation Context

The pre-edit/default baseline build was attempted with:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-run-illness-baseline-20260603 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

It compiled the current source set, then failed at the final link step with:

```text
LINK : fatal error LNK1141: failure during build of exports file
```

That failure was present before this WIP TU existed and appears to be shared
worktree state, not an illness-WIP result.

The enabled aggregate build was attempted from `O:\` with:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-run-illness-enabled-20260603-codex `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RUN_ILLNESS_EVENT_20260603_WIP=1
```

It compiled the enabled WIP TU but the aggregate final link failed with:

```text
Program 'link.exe' failed to run: The filename or extension is too long
```

Focused validation therefore used the single compiled WIP object:

```powershell
C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF `
  /DEBUG /FORCE:UNRESOLVED `
  /MAP:artifacts\otmatch\vc40-run-illness-focused-20260603-codex\run-illness-focused.map `
  /PDB:artifacts\otmatch\vc40-run-illness-focused-20260603-codex\run-illness-focused.pdb `
  /OUT:artifacts\otmatch\vc40-run-illness-focused-20260603-codex\run-illness-focused.dll `
  artifacts\otmatch\vc40-run-illness-enabled-20260603-codex\src_otwin__recovery_trail_run_illness_event_20260603_wip.obj
```

The expected unresolved externals in the focused link are dependency calls and
globals outside this isolated TU.

## Promotion

No byte-shape blocker remains. The manifest row now points at the product
source symbol with the decimal mask ranges above.

Main integration promoted the closure as product-tree source:

- Source: `src/otwin/trail/illness_event_20260603.cpp`
- Manifest symbol:
  `?OtRunIllnessEvent_RealCpp@TrailEventRunner_00417b90_20260603@@QAEXXZ`
- Manifest mask:
  `10-13 18-21 23-26 33-36 66-69 78-81 84-87 113-116 128-131 157-160 206-209 232-235 237-240 243-246 248-251 265-268 277-280 290-293 295-298 320-323 332-335 358-361 371-374 388-391 408-411 435-438 446-449 472-475 483-486 493-496 498-501 509-512 529-532 534-537 551-554 563-566 576-579`

Verification from `O:\`:

```text
diff-symbol-bytes OtRunIllnessEvent_00017b90: 142 / 588 raw differences,
all covered by legal operand masks.
match-functions.ps1 -SummaryOnly -AllowMismatches against
a\illness-promote2: match 697, mismatch 159.
```

The layout-sensitive `write_char` row was re-anchored to candidate RVA
`0x00073860`. `OtMfcSehUnwindFunclet_00422080` was re-anchored to the
semantic constructor-tail window at candidate RVA `0x0006af60`.
