# OtDestroyHuntDialogState 0x00412730 Recovery Notes

Target:

- Original: `Oregon32.exe` RVA `0x00012730`, size `0x13f`
- Existing manifest row: `_OtDestroyHuntDialogState_00012730_Wip`
- Prior shared-WIP residual in this checkout: `308/319`

Allowed WIP source:

- `src/otwin/_recovery/hunt/destroy_hunt_dialog_state_20260602_wip.cpp`
- Default-disabled behind `OTWIN_ENABLE_DESTROY_HUNT_DIALOG_STATE_WIP`

## Candidate

Best candidate symbol:

```text
??1HuntDialogState_00412730_DestroyWip@@QAE@XZ
```

Source shape:

- VC4 C++ destructor for a packed hunt dialog state.
- Four embedded `HuntPositionedBitmap_00412730` members at offsets
  `0xbc`, `0xe4`, `0x10c`, and `0x134` reproduce the original `/GX`
  EH prolog, state byte transitions, and compiler cleanup calls.
- The destructor body stops async hunt sound, releases 20 sprite blitters,
  releases target/sound/projectile RCDATA resources, frees the shared
  global-memory scratch buffer, destroys the custom hunt cursor, and frees
  the transient raw indexed frame buffer.

Build requirement if promoted:

```text
/GX is required for this TU
```

The normal build script currently only enables `/GX` for selected files. This
candidate was validated with a one-symbol LegacyMsvc build using `/O1 /GX` and
`OTWIN_ENABLE_DESTROY_HUNT_DIALOG_STATE_WIP`. The source is default-disabled
so the non-promoted WIP does not move normal link order.

## Verification

Current shared WIP baseline:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00012730 -Size 0x13f `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateSymbol _OtDestroyHuntDialogState_00012730_Wip

Differences: 308 / 319
```

Isolated candidate result:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00012730 -Size 0x13f `
  -CandidatePath artifacts\otmatch\destroy_hunt_12730\destroy_hunt_candidate.dll `
  -CandidateMapPath artifacts\otmatch\destroy_hunt_12730\destroy_hunt_candidate.map `
  -CandidateSymbol "??1HuntDialogState_00412730_DestroyWip@@QAE@XZ"

Differences: 33 / 319
```

Full manifest summary after rebuilding the normal candidate DLLs with this WIP
left default-disabled:

```text
Function match failures: 186/856
```

The manifest still points `OtDestroyHuntDialogState_00012730` at the old shared
`_OtDestroyHuntDialogState_00012730_Wip` symbol, so this target remains a
manifest failure until the main agent promotes the isolated candidate and masks.

Raw diff offsets:

```text
0x0d, 0x0e, 0x0f,
0x2e, 0x2f, 0x30, 0x31,
0x44, 0x45,
0x4a, 0x4b, 0x4c,
0x67, 0x68, 0x69, 0x6a,
0xca, 0xcb, 0xcc, 0xcd,
0xd7, 0xd8, 0xd9, 0xda,
0xe7, 0xe8, 0xe9, 0xea,
0xfb, 0xfc,
0x101, 0x102, 0x103
```

Proposed mask ranges:

```text
0x0c-0x0f    EH handler immediate pushed at function prolog
0x2e-0x31    sndPlaySoundA IAT operand
0x44-0x47    direct call operand to sprite-blitter destructor helper
0x4a-0x4d    direct call operand to operator delete
0x67-0x6a    FreeResource IAT operand cached into ESI
0xca-0xcd    GlobalUnlock IAT operand
0xd7-0xda    GlobalFree IAT operand
0xe7-0xea    DestroyCursor IAT operand
0xfb-0xfe    direct call operand to raw-indexed-bitmap destructor helper
0x101-0x104  direct call operand to operator delete
```

Every raw diff falls inside one of those ranges. The unchanged bytes around
the ranges confirm the instruction opcodes, ModR/M bytes, stack frame layout,
branch shape, cleanup-state writes, and register allocation match the original.
Some operands have coincidentally matching high/low bytes, so the mask ranges
cover the full 4-byte operand even where fewer than four bytes differ.

## Repo-Wide Build Note

`tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc ...` returned
nonzero once in this dirty checkout before this WIP was enabled. The transient
blocker was outside this task's write scope: an existing untracked
`src/otwin/_recovery/zzzz/mfc_seh_unwind_recovery.cpp` produced:

```text
LINK : fatal error LNK1104: cannot open file "...src_otwin__recovery_zzzz_mfc_seh_unwind_recovery.obj"
```

Rerunning the normal LegacyMsvc build after adding this default-disabled WIP
completed successfully and compiled
`destroy_hunt_dialog_state_20260602_wip.cpp` without enabling the candidate
symbol. I did not rename, delete, or otherwise alter the unrelated dirty
`zzzz` file.
