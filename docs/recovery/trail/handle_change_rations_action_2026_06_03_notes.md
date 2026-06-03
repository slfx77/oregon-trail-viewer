# OtHandleChangeRationsAction_0002b610 WIP Notes

## Target

- Function: `OtHandleChangeRationsAction_0002b610`
- Original: `Oregon32.exe` VA `0x0042b610`, RVA `0x0002b610`
- Size: `0x1c3` bytes
- Current manifest symbol:
  `?OtHandleChangeRationsAction_20260603@TrailDialogState_0042b610_20260603@@QAEXPAX@Z`
- Current manifest note: semantic recovery close on 2026-06-03.
- Generated exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`
- Existing shared WIP source: `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`

## Dossier

- Primary Ghidra decompile: `tools/ghidra/otwin32/output/fortysecond_graphics_decompile.c`
- Alternate decompile anchor: `tools/ghidra/otwin32/output/fortyfirst_graphics_decompile.c`
- Caller context: `tools/ghidra/otwin32/output/onehundredfortyeighth_audio_entrypoints_neighborhood.txt`

Recovered behavior:

- Save current journey ration level from `g_journeyState + 0x90`.
- Run the rations modal dialog through the shared dialog launcher with template `0xf3`; the dialog writes a signed short local.
- If the selected value is non-negative, call the visible-ration-button swap helper and write the new ration level back to `g_journeyState + 0x90`.
- If the ration level changed, clear a `100` byte diary buffer and a `28` byte ration text buffer.
- Prefix the diary text with `"I decided to ration the food in "` for a solo party or `"We decided to ration the food in "` for a party.
- Load resource string `0x50 + ration_level` into the ration text buffer, lower-case it, append it to the diary text, append `" portions."`, then post the diary text through the state pointer at `+0xa0c`.
- After the diary block, if the audio/post-action gates are set and journey route-stop flags at `+0x5a` are zero, call the post-action object at `state +0x788`.

Important layout notes:

- `JourneyState +0x5a`: route-stop flags.
- `JourneyState +0x90`: ration level.
- `TrailDialogState +0x788`: post-action dependency object.
- `TrailDialogState +0xa0c`: diary/journal object.
- `TrailDialogState +0xa1c`: delayed post-action gate pointer.

## WIP Source

New isolated source:

- `src/otwin/_recovery/trail/handle_change_rations_action_20260603_wip.cpp`

The TU is manifest-selected by default after promotion. It can still be
disabled for focused comparison builds with:

```text
/DOTWIN_ENABLE_HANDLE_CHANGE_RATIONS_ACTION_20260603_WIP=0
```

Focused candidate symbol:

```text
?OtHandleChangeRationsAction_20260603@TrailDialogState_0042b610_20260603@@QAEXPAX@Z
```

## Validation

Commands used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-rations-disabled-20260603 `
  -DefaultOptimization /Od -SemanticOptimization /O1

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002b610 -Size 0x1c3 `
  -CandidatePath artifacts\otmatch\vc40-rations-disabled-20260603\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40-rations-disabled-20260603\otwin-match-candidates.map `
  -CandidateSymbol _OtHandleChangeRationsAction_0002b610_Wip

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-rations-probe3-20260603 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_HANDLE_CHANGE_RATIONS_ACTION_20260603_WIP=1

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002b610 -Size 0x1c3 `
  -CandidatePath artifacts\otmatch\vc40-rations-probe3-20260603\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40-rations-probe3-20260603\otwin-match-candidates.map `
  -CandidateSymbol "?OtHandleChangeRationsAction_20260603@TrailDialogState_0042b610_20260603@@QAEXPAX@Z"
```

Results:

- Default-disabled build succeeded in `artifacts/otmatch/vc40-rations-disabled-20260603`.
- Current manifest WIP symbol `_OtHandleChangeRationsAction_0002b610_Wip` remains `446/451` raw bytes, candidate RVA `0x0004e390`.
- Probe 1, first readable semantic source, built in `artifacts/otmatch/vc40-rations-probe1-20260603`; result `397/451`, candidate RVA `0x0005a430`.
- Probe 2 changed `old_rations` to an `int`, used `-1 < selected_rations`, and used VC4-intrinsic `memset` for the two buffers; result `361/451`, candidate RVA `0x0005a430`.
- Probe 3 changed the ration-button swap dependency to a member-style call so VC4 emits the original dead `mov ecx, ebx` before the call; result `84/451`, candidate RVA `0x0005a430`.
- A later default-disabled rebuild into fresh output directories `vc40-rations-disabled-final-20260603` and `vc40-rations-disabled-final2-20260603` failed at link with `LINK : fatal error LNK1141: failure during build of exports file`. The earlier disabled build still verifies that the TU is inert without the enable macro, but this final disabled rerun is not a passing verification result.

Probe 3 raw byte-diff offsets before masks:

```text
0x7, 0x8, 0x9, 0xa, 0x2a, 0x2b, 0x2c, 0x2d,
0x2f, 0x30, 0x31, 0x32, 0x37, 0x38, 0x4d, 0x4e,
0x4f, 0x50, 0x5d, 0x5e, 0x5f, 0x60, 0x68, 0x69,
0x6a, 0x6b, 0x74, 0x75, 0x76, 0x77, 0xa2, 0xa3,
0xa4, 0xa5, 0xa7, 0xa8, 0xa9, 0xaa, 0xb2, 0xb3,
0xb4, 0xb5, 0xb9, 0xba, 0xbb, 0xbc, 0xe6, 0xe7,
0xe8, 0xe9, 0xf7, 0xf8, 0xf9, 0xfa, 0xff, 0x100,
0x101, 0x102, 0x109, 0x10a, 0x142, 0x143, 0x144,
0x145, 0x17f, 0x180, 0x181, 0x182, 0x185, 0x186,
0x187, 0x188, 0x197, 0x198, 0x199, 0x19a, 0x19f,
0x1a0, 0x1a1, 0x1a2, 0x1b2, 0x1b3, 0x1b4, 0x1b5
```

## Mask Assessment

Probe 3 is closed modulo legal address-operand masks. A local coverage check confirmed that all `84` raw diff offsets sit inside the proposed operand ranges below.

Proposed mask ranges:

```text
0x007-0x00a  g_journeyState load
0x02a-0x02d  g_resourceModule load
0x02f-0x032  rations dialog procedure address
0x036-0x039  direct call to shared dialog launcher
0x04d-0x050  g_journeyState load
0x05d-0x060  member-call dependency for ration-button swap
0x068-0x06b  g_journeyState load
0x074-0x077  g_journeyState load
0x0a2-0x0a5  g_journeyState load
0x0a7-0x0aa  member-call dependency for living-party count
0x0b2-0x0b5  party-prefix string address
0x0b9-0x0bc  solo-prefix string address
0x0e6-0x0e9  g_journeyState load
0x0f7-0x0fa  g_resourceModule load
0x0ff-0x102  LoadStringA IAT slot
0x109-0x10c  direct call to _strlwr
0x142-0x145  portions-suffix string address
0x17f-0x182  member-call dependency for diary append
0x185-0x188  first post-action gate global
0x197-0x19a  second post-action gate global
0x19f-0x1a2  g_journeyState load
0x1b2-0x1b5  member-call dependency for final post-action/audio cue
```

Why the masks are legal:

- The global loads and global compares are absolute data-address operands whose candidate DLL addresses cannot equal the original executable addresses.
- The dialog procedure and string addresses are absolute immediate operands for candidate-local data/code symbols.
- The `LoadStringA` difference is the four-byte IAT slot operand.
- The direct-call and member-call differences are rel32 call target operands. The opcodes, register choices, argument setup, branches, stack frame, local offsets, string-copy loops, IAT-call shape, and epilogue match after probe 3.

No opcode, register, branch, EH, stack-layout, or scheduler differences remain after the proposed masks.

## Promotion

- Promoted on 2026-06-03 after main-agent focused verification in
  `artifacts/otmatch/rat3`.
- Main verification repeated the byte and disassembly diffs against candidate
  RVA `0x0005a430`; the result remained `84/451`, all covered by legal
  address-operand masks.
- Manifest mask ranges:
  `7-10 42-45 47-50 54-57 77-80 93-96 104-107 116-119 162-165 167-170 178-181 185-188 230-233 247-250 255-258 265-268 322-325 383-386 389-392 407-410 415-418 434-437`.
