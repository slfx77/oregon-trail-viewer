# OtRunPartyRecoveryEvent WIP - 2026-06-03

Target: `OtRunPartyRecoveryEvent`, `Oregon32.exe` RVA `0x000165f0`,
VA `0x004165f0`, size `0x8b` / 139 bytes.

Active manifest symbol at start/end of this pass:
`@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4`.

No manifest, backlog, exact scaffold, or product-source files were edited.

## Dossier

Tracked context:

- Current manifest row:
  `tools/otmatch/functions.vc40-real-cpp.csv`, WIP semantic conversion.
- Current active WIP source:
  `src/otwin/_recovery/trail/party_recovery_event_wip.cpp`.
- Prior extra probes:
  `src/otwin/_recovery/trail/party_recovery_event_extra_wip.cpp`.
- Existing notes:
  `docs/recovery/trail/party_recovery_event_notes.md` and
  `docs/recovery/trail/party_recovery_event_extra_2026_05_25_notes.md`.
- Ghidra decompile:
  `tools/ghidra/otwin32/output/ninetysixth_graphics_decompile.c`.
- Readable product-shaped body:
  `src/otwin/trail/event_handlers.cpp`.

Behavior:

- Prime the active trail-event context.
- Iterate party member slots `0..4`.
- For each recovery-pending flag at `event + 0x2a + index * 4` equal to `1`:
  set the text argument to `g_journeyState->party_member_names[index]`,
  format string `0x2c8`, clear the pending flag, and post the trail-event
  dialog message if the party has living members or `message_count == 1`.

## New WIP Artifact

Added default-disabled probe TU:

`src/otwin/_recovery/trail/run_party_recovery_event_20260603_wip.cpp`.

Default build compiles an empty object unless one of these macros is supplied:

- `OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_GHIDRA`
- `OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_INDEX_AFTER_CALL`
- `OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_OFFSET_MACRO`
- `OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_VOLATILE_SLOT`
- `OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_OPAQUE_RUNNER`
- `OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_VOLATILE_THIS`
- `OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_REGISTER_INDEX`
- `OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_RECOMPUTE_CLEAR`
- `OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_DIRECT_VOLATILE`
- `OTWIN_ENABLE_RUN_PARTY_RECOVERY_20260603_DIRECT_VOLATILE_ONE`

## Validation

Initial long-path baseline build succeeded before this TU existed, but after
adding one more recovery source file the normal long repo path hit the VC4 link
command-length limit. Focused builds were run through a temporary `R:` subst
drive pointing at the same workspace.

Default-disabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\prdef -DefaultOptimization /Od -SemanticOptimization /O1
```

Result: build succeeded.

Default-disabled manifest check:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath artifacts\prdef\otwin-match-candidates.dll -CandidateMapPath artifacts\prdef\otwin-match-candidates.map -CandidateLcmtPath artifacts\prdef\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath artifacts\prdef\otwin-match-candidates-lcmt.map -CandidateDllcrtPath artifacts\prdef\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath artifacts\prdef\otwin-match-candidates-dllcrt.map -SummaryOnly
```

Result: current shared worktree baseline remains `171/856` manifest failures,
including `OtRunPartyRecoveryEvent`.

Active WIP diff in the default-disabled build:

- Symbol: `@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4`
- Candidate RVA: `0x0005e160`
- Raw diff: `113/139`

## Probe Results

Focused build `artifacts\prall2` enabled the first eight macros together.

| Symbol | Candidate RVA | Raw diff |
| --- | ---: | ---: |
| `?OtRunPartyRecoveryEventGhidra_20260603_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `0x0005ed70` | `113/139` |
| `?OtRunPartyRecoveryEventIndexAfterCall_20260603_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `0x0005ee00` | `113/139` |
| `?OtRunPartyRecoveryEventOffsetMacro_20260603_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `0x0005ee90` | `120/139` |
| `?OtRunPartyRecoveryEventVolatileSlot_20260603_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `0x0005ef20` | `113/139` |
| `?OtRunPartyRecoveryEventOpaqueRunner_20260603_Wip@TrailEventRunnerOpaque_004165f0_20260603@@QAEXXZ` | `0x0005efb0` | `112/139` |
| `?OtRunPartyRecoveryEventVolatileThis_20260603_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `0x0005f040` | `136/139` |
| `?OtRunPartyRecoveryEventRegisterIndex_20260603_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `0x0005f0f0` | `113/139` |
| `?OtRunPartyRecoveryEventRecomputeClear_20260603_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `0x0005f180` | `113/139` |

Focused build `artifacts\prvol` enabled the final two direct-volatile macros.

| Symbol | Candidate RVA | Raw diff |
| --- | ---: | ---: |
| `?OtRunPartyRecoveryEventDirectVolatile_20260603_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `0x0005ed70` | `113/139` |
| `?OtRunPartyRecoveryEventDirectVolatileOne_20260603_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `0x0005ee00` | `113/139` |

The `OpaqueRunner` 112/139 result is the best raw count, but it is not a real
closure movement. Its one-byte improvement is a coincidental call-displacement
match at offset `0x10`; the non-maskable loop body remains unchanged.

Best raw diff offsets for `OpaqueRunner`:

```text
0xf, 0x15, 0x16, 0x17, 0x18, 0x1a, 0x1b, 0x1c,
0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24,
0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c,
0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34,
0x35, 0x36, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d,
0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45,
0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x50, 0x51,
0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59,
0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f, 0x60, 0x61,
0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69,
0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f, 0x70, 0x71,
0x72, 0x73, 0x74, 0x75, 0x77, 0x78, 0x79, 0x7a,
0x7b, 0x7c, 0x7d, 0x7e, 0x7f, 0x80, 0x81, 0x82,
0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a
```

## Blocker

The original loop starts:

```asm
0f bf ef          movsx ebp,di
39 5c ae 2a       cmp   [esi+ebp*4+2a],ebx
75 62             jne   skip
8d 44 6d 00       lea   eax,[ebp+ebp*2]
```

The best new probe still emits:

```asm
0f bf c7          movsx eax,di
8d 6c 86 2a       lea   ebp,[esi+eax*4+2a]
39 5d 00          cmp   [ebp],ebx
75 60             jne   skip
8d 04 40          lea   eax,[eax+eax*2]
```

The same register-role drift appears after the format call:

```asm
; original
c7 44 ae 2a 00 00 00 00    mov [esi+ebp*4+2a],0

; best probe
c7 45 00 00 00 00 00       mov [ebp],0
```

This is opcode/register/instruction-length drift, not relocation, IAT,
direct-call, global, or member-call drift. It also leaves the candidate one
byte longer than the original (`ret` lands at candidate offset `0x8b` instead
of original offset `0x8a`). Because the hard drift occurs before the later
global/call operands, mask ranges would be premature and cannot close the row.

No promotable semantic closure found in this pass. The readable body that
should be promoted if this allocator issue is solved remains the existing
product-shaped implementation in `src/otwin/trail/event_handlers.cpp`.

## 2026-06-03 Fresh Extern/Allocator Probe Pass

Scope constraints:

- Owned only `OtRunPartyRecoveryEvent`, `Oregon32.exe` RVA `0x000165f0`.
- Did not edit the manifest, backlog, exact scaffold, or product source.
- Added one default-disabled isolated probe TU:
  `src/otwin/_recovery/trail/run_party_recovery_event_fresh_20260603_wip.cpp`.

Build setup:

- Normal long-path build still hits the VC4 linker command-length limit.
- Short-path `R:\` build progressed past path length but the current shared
  dirty WIP set now fails full candidate link with `LINK : fatal error LNK1141`.
- For this function pass, individual probe objects were compiled with VC4 `/O1`
  and linked into focused comparison DLLs with `/FORCE:UNRESOLVED`; this is
  object/symbol shape validation only, not a full manifest acceptance build.
- The new TU was also compiled with no macros defined and produced the expected
  default-disabled empty object.

Fresh probes:

| Symbol | Focused raw diff | Result |
| --- | ---: | --- |
| `?OtRunPartyRecoveryEventExternTyped_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `106/139` | Tie; same cached pending-slot pointer shape. |
| `?OtRunPartyRecoveryEventExternRaw_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `106/139` | Tie; raw-offset expression normalized to same shape. |
| `?OtRunPartyRecoveryEventRegisterOne_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `106/139` | Tie; `register one` did not move index into `EBP`. |
| `?OtRunPartyRecoveryEventVolatileField_20260603_Wip@TrailEventRunnerVolatile_004165f0_fresh@@QAEXXZ` | `106/139` | Tie; volatile field did not prevent slot-address caching. |
| `?OtRunPartyRecoveryEventVolatileBaseOne_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `131/139` | Regressed to base-in-`EBX` plus immediate-one compares. |
| `?OtRunPartyRecoveryEventPendingOffset_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `106/139` | Tie; offset local still becomes cached slot address. |
| `?OtRunPartyRecoveryEventReloadIndexClear_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `106/139` | Tie; explicit reload does not survive optimization as original. |
| `?OtRunPartyRecoveryEventIndexAlias_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `106/139` | Tie; split name/clear indexes collapse to same code. |
| `?OtRunPartyRecoveryEventBaseOffsetAlias_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `106/139` | Tie; event-base alias still caches selected slot. |
| `?OtRunPartyRecoveryEventSizeTyped_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `121/139` | Regressed under `optimize("s", on)`. |
| `?OtRunPartyRecoveryEventSizeRaw_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `121/139` | Regressed under `optimize("s", on)`. |

Focused active WIP comparison in the same forced-link setup:

- Symbol: `@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4`
- Candidate RVA: `0x00001010`
- Raw diff: `106/139`

The lower focused raw count versus earlier full-candidate `113/139` reports is
an artifact of the forced comparison link's local layout and unresolved
relocation operands. The hard instruction-shape class is unchanged.

Best tied fresh disassembly still starts the loop as:

```asm
0f bf c7          movsx eax,di
8d 6c 86 2a       lea   ebp,[esi+eax*4+2a]
39 5d 00          cmp   [ebp],ebx
75 60             jne   skip
8d 04 40          lea   eax,[eax+eax*2]
```

Original remains:

```asm
0f bf ef          movsx ebp,di
39 5c ae 2a       cmp   [esi+ebp*4+2a],ebx
75 62             jne   skip
8d 44 6d 00       lea   eax,[ebp+ebp*2]
```

After formatting text, tied fresh probes still clear through the cached slot:

```asm
c7 45 00 00 00 00 00    mov [ebp],0
```

Original clears with the scaled indexed operand:

```asm
c7 44 ae 2a 00 00 00 00 mov [esi+ebp*4+2a],0
```

Mask status:

- No mask is proposed.
- The remaining differences are not limited to relocation, IAT, direct-call,
  or global-address operands.
- The blocker is opcode/register/instruction-length drift in the loop body:
  VC4 keeps choosing `EBP` for `&party_member_event_pending[index]` while the
  original keeps `EBP` as the sign-extended member index and uses scaled memory
  operands for both compare and clear.

Result: not byte-closed.

## 2026-06-03 Continuation Pass

Scope constraints:

- Continued only `OtRunPartyRecoveryEvent`, `Oregon32.exe` RVA `0x000165f0`.
- Wrote only the assigned fresh WIP TU and this notes file.
- No manifest, backlog, exact scaffold, generated scaffold, or product source
  promotion edits.

Build setup:

- `O:\` was available and the full candidate build succeeded there, avoiding
  the prior long-path/link-command issue.
- Default baseline output:
  `a\partyrecovery_current_20260603`.
- Probe batch outputs:
  `a\partyrecovery_probe2_20260603`,
  `a\partyrecovery_probe3_20260603`.
- Diagnostic backend-flag output:
  `a\partyrecovery_norecy_20260603`.

Default full-build measurement:

| Symbol | Candidate RVA | Raw diff |
| --- | ---: | ---: |
| `@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4` | `0x0005eee0` | `113/139` |

Added default-disabled fresh probes in
`src/otwin/_recovery/trail/run_party_recovery_event_fresh_20260603_wip.cpp`.
The fresh TU now also defines empty local dependency stubs so macro-enabled
full builds link normally instead of requiring `/FORCE:UNRESOLVED`.

Probe batch 2:

| Symbol | Candidate RVA | Raw diff | Result |
| --- | ---: | ---: | --- |
| `?OtRunPartyRecoveryEventDirectShortSubscript_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `0x0005fd30` | `113/139` | Tie; same cached pending-slot pointer. |
| `?OtRunPartyRecoveryEventShortCastSubscript_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `0x0005fdc0` | `113/139` | Tie; explicit short casts collapse away. |
| `?OtRunPartyRecoveryEventVolatileIndex_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `0x0005fe50` | `135/139` | Regressed; volatile index spills/reshapes the prologue. |
| `?OtRunPartyRecoveryEventForLoop_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `0x0005fef0` | `113/139` | Tie; `for` loop normalizes to current shape. |
| `?OtRunPartyRecoveryEventIndexNameOffset_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `0x0005ff80` | `114/139` | Regressed; name-offset local perturbs body scheduling. |
| `?OtRunPartyRecoveryEventIndexAfterCount_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `0x00060010` | `116/139` | Regressed; moving clear around count/send changes branches. |
| `?OtRunPartyRecoveryEventGotoSkip_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `0x000600b0` | `120/139` | Regressed; explicit skip label changes prologue/body shape. |
| `?OtRunPartyRecoveryEventIndexAndOne_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `0x00060140` | `113/139` | Tie; register `one` plus register index still caches slot in `EBP`. |

Probe batch 3:

| Symbol | Candidate RVA | Raw diff | Result |
| --- | ---: | ---: | --- |
| `?OtRunPartyRecoveryEventVolatileBaseSubscript_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `0x0005fd30` | `113/139` | Tie; volatile base-subscript still becomes cached slot. |
| `?OtRunPartyRecoveryEventVolatileBaseRecompute_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `0x0005fdc0` | `113/139` | Tie; explicit base recompute is optimized away. |
| `?OtRunPartyRecoveryEventVolatileBaseOneRecompute_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `0x0005fe50` | `113/139` | Tie; register `one` does not change register roles. |
| `?OtRunPartyRecoveryEventVolatileArrayCast_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `0x0005fee0` | `113/139` | Tie; array cast normalizes to the same code. |
| `?OtRunPartyRecoveryEventSplitVolatileBlocks_20260603_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `0x0005ff70` | `112/139` | Not real progress; one-byte gain is call-displacement/layout only. |

Best new source-shape disassembly remains the cached-slot form:

```asm
0f bf c7          movsx eax,di
8d 6c 86 2a       lea   ebp,[esi+eax*4+2a]
39 5d 00          cmp   [ebp],ebx
75 60             jne   skip
...
c7 45 00 00 00 00 00    mov [ebp],0
```

Original remains:

```asm
0f bf ef          movsx ebp,di
39 5c ae 2a       cmp   [esi+ebp*4+2a],ebx
75 62             jne   skip
...
c7 44 ae 2a 00 00 00 00 mov [esi+ebp*4+2a],0
```

Diagnostic `/d2norecy` build:

| Symbol | Candidate RVA | Raw diff | Result |
| --- | ---: | ---: | --- |
| `@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4` | `0x0005eca0` | `98/139` | Better raw count, but still same non-maskable cached-slot loop. |

`/d2norecy` also changes later send-message scheduling and is not a legal
closure as a global build flag. More importantly, it does not fix the core
register/instruction mismatch.

Mask status:

- No mask is proposed.
- Remaining differences are not confined to relocation, IAT, direct-call, or
  global-address operands.
- The hard blocker is still opcode/register/instruction-length drift in the
  loop body: VC4 keeps choosing `EBP` for the selected pending-flag address
  while the original keeps `EBP` as the sign-extended member index and uses
  scaled `[esi+ebp*4+0x2a]` operands for both compare and clear.

Result: not byte-closed and not mask-valid.

## 2026-06-04 worker owned-TU continuation

Scope constraints:

- Continued only `OtRunPartyRecoveryEvent`, `Oregon32.exe` RVA `0x000165f0`,
  size `0x8b`.
- Edited only
  `src/otwin/_recovery/trail/run_party_recovery_event_20260603_wip.cpp`
  and this notes file.
- No manifest, backlog, product source, exact/generated source, or build
  script edits were made.

Build setup:

- Work was run from `O:\`.
- Scratch directory: `a\party_recovery_20260604_worker`.
- Full candidate build command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\party_recovery_20260604_worker\baseline -DefaultOptimization /Od -SemanticOptimization /O1
```

Result: the shared dirty worktree compiled through the source list but failed
at final VC4 link with `LINK : fatal error LNK1141: failure during build of
exports file`. Focused `/FORCE:UNRESOLVED` comparison DLLs were used for
instruction-shape validation only.

Default-disabled verification:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /Fo"a\party_recovery_20260604_worker\default_disabled_compile\run_party_recovery_event_20260603_wip.obj" src\otwin\_recovery\trail\run_party_recovery_event_20260603_wip.cpp
```

Result: compile succeeded; the owned TU still emits an empty object unless a
probe macro is explicitly enabled.

Focused active WIP comparison in this setup:

| Symbol | Artifact | Focused raw diff | Shape |
| --- | --- | ---: | --- |
| `@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4` | `a\party_recovery_20260604_worker\focused_active\focused_active.dll` | `106/139` | Existing cached selected-slot pointer in `EBP`. |

New default-disabled probes added to the owned 20260603 WIP TU:

| Symbol | Artifact | Focused raw diff | Result |
| --- | --- | ---: | --- |
| `?OtRunPartyRecoveryEventSelfAssignIndex_20260604_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `a\party_recovery_20260604_worker\probe_batch1\probe_batch1.dll` | `107/139` | Scaled flag operands retained, but `EBP=1` and `EBX/ECX=index`. |
| `?OtRunPartyRecoveryEventSelfAssignRegisterOne_20260604_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `a\party_recovery_20260604_worker\probe_batch1\probe_batch1.dll` | `107/139` | Same swapped `EBP=1`, `EBX/ECX=index` shape. |
| `?OtRunPartyRecoveryEventSlotFirstRegisterOne_20260604_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `a\party_recovery_20260604_worker\probe_batch1\probe_batch1.dll` | `106/139` | Same swapped-register scaled shape. |
| `?OtRunPartyRecoveryEventRegisterOneRaw_20260604_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `a\party_recovery_20260604_worker\probe_batch1\probe_batch1.dll` | `107/139` | Raw offsets did not improve register roles. |
| `?OtRunPartyRecoveryEventRegisterOneReloadSlot_20260604_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `a\party_recovery_20260604_worker\probe_batch1\probe_batch1.dll` | `105/139` | Best raw count, but reverted to cached selected-slot pointer. |
| `?OtRunPartyRecoveryEventSelfAssignRegisterSlot_20260604_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `a\party_recovery_20260604_worker\probe_batch2\probe_batch2.dll` | `107/139` | No closure movement. |
| `?OtRunPartyRecoveryEventSelfAssignRegisterIndex_20260604_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `a\party_recovery_20260604_worker\probe_batch2\probe_batch2.dll` | `107/139` | No closure movement. |
| `?OtRunPartyRecoveryEventSelfAssignOuterIndex_20260604_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `a\party_recovery_20260604_worker\probe_batch2\probe_batch2.dll` | `106/139` | Same swapped-register scaled shape. |
| `?OtRunPartyRecoveryEventSelfAssignRegisterSlotIndex_20260604_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ` | `a\party_recovery_20260604_worker\probe_batch2\probe_batch2.dll` | `107/139` | No closure movement. |
| `@OtRunPartyRecoveryEventStandaloneSelfAssign_20260604_Wip@4` | `a\party_recovery_20260604_worker\probe_batch3\probe_batch3.dll` | `107/139` | Standalone `__fastcall` surface did not improve roles. |
| `@OtRunPartyRecoveryEventStandaloneSelfAssignOne_20260604_Wip@4` | `a\party_recovery_20260604_worker\probe_batch3\probe_batch3.dll` | `114/139` | Regressed. |
| `@OtRunPartyRecoveryEventStandaloneIntSelfAssign_20260604_Wip@4` | `a\party_recovery_20260604_worker\probe_batch3\probe_batch3.dll` | `106/139` | Same swapped-register scaled shape. |
| `@OtRunPartyRecoveryEventStandaloneIntSelfAssignOne_20260604_Wip@4` | `a\party_recovery_20260604_worker\probe_batch3\probe_batch3.dll` | `114/139` | Regressed. |

Best raw-count symbol in this pass:

```text
?OtRunPartyRecoveryEventRegisterOneReloadSlot_20260604_Wip@TrailEventRunner_004165f0_20260603@@QAEXXZ
artifact: a\party_recovery_20260604_worker\probe_batch1\probe_batch1.dll
map:      a\party_recovery_20260604_worker\probe_batch1\probe_batch1.map
raw residual: 105/139
```

This is not real closure movement. Its loop body is the old cached-slot form:

```asm
movsx eax,di
lea   ebp,[esi+eax*4+2a]
cmp   [ebp],ebx
...
mov   [ebp],0
```

The best diagnostic shape remains the self-assignment family, but it keeps the
register roles swapped:

```asm
mov   ebp,1
movsx ebx,di
cmp   [esi+ebx*4+2a],ebp
...
movsx ecx,bx
mov   [esi+ecx*4+2a],0
cmp   [esi+6],bp
```

Original still requires:

```asm
mov   ebx,1
movsx ebp,di
cmp   [esi+ebp*4+2a],ebx
...
mov   [esi+ebp*4+2a],0
cmp   [esi+6],bx
```

Mask status:

- No mask ranges are proposed.
- The residual is not limited to relocation, IAT, direct-call, or global
  address operands.
- Non-maskable opcode/register encodings, branch displacement, the extra
  post-format index reload in the scaled variants, and function-length drift
  remain.

Result: no byte-identical or mask-valid candidate found. Product promotion
caveat: even the best raw-count artifact is a focused forced-link probe, not a
full-manifest-valid candidate and not suitable for product promotion.

## 2026-06-04 standalone-int continuation

Scope stayed limited to
`src/otwin/_recovery/trail/run_party_recovery_event_fresh_20260603_wip.cpp`.
No manifest, backlog, exact scaffold, generated file, or product source was
edited.

Best verified result from this continuation remains the manifest-adjacent
semantic candidate:

```text
@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4
raw residual: 113/139
```

New verified probes
`@OtRunPartyRecoveryEventStandaloneIntRaw_20260604_Wip@4`,
`@OtRunPartyRecoveryEventStandaloneIntRegister_20260604_Wip@4`, and
`@OtRunPartyRecoveryEventStandaloneIntShortIndex_20260604_Wip@4` also tied at
`113/139`; reload and method variants regressed.

The remaining bytes are still not legal masks. The hard loop mismatch is the
same cached-slot shape:

```asm
movsx eax,di
lea   ebp,[esi+eax*4+2a]
cmp   [ebp],ebx
...
mov   [ebp],0
```

instead of the original scaled-index form:

```asm
movsx ebp,di
cmp   [esi+ebp*4+2a],ebx
...
mov   [esi+ebp*4+2a],0
```

No readable byte-identical or mask-only-valid closure was found.

## 2026-06-04 scaled-index probe continuation

Scope constraints:

- Continued only `OtRunPartyRecoveryEvent`, `Oregon32.exe` RVA `0x000165f0`.
- Edited only
  `src/otwin/_recovery/trail/run_party_recovery_event_fresh_20260603_wip.cpp`
  and this notes file.
- No manifest, backlog, exact scaffold, generated scaffold, product source, or
  other agents' WIP files were edited.

Build setup:

- `O:\` was available and points at the same repo root.
- Scratch directory: `a\party_recovery_20260604_agent`.
- A default full candidate build from `O:\` to
  `a\party_recovery_20260604_agent\baseline` compiled sources but failed at
  the final VC4 link with `LINK : fatal error LNK1141: failure during build of
  exports file`. Focused `/FORCE:UNRESOLVED` comparison DLLs were used for
  instruction-shape validation, matching the prior fallback workflow.
- The edited fresh TU was also compiled with no macros defined and produced the
  expected default-disabled empty object:
  `a\party_recovery_20260604_agent\default_disabled_compile\fresh_default.obj`.

Focused active WIP comparison:

| Symbol | Focused raw diff | Shape |
| --- | ---: | --- |
| `@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4` | `106/139` | Existing cached selected-slot pointer in `EBP`. |

Existing late probes checked in the same focused setup:

| Symbol | Focused raw diff | Result |
| --- | ---: | --- |
| `?OtRunPartyRecoveryEventPendingValueLocal_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `106/139` | Tie; cached-slot shape unchanged. |
| `?OtRunPartyRecoveryEventPendingValueIntRaw_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `113/139` | Regressed. |
| `?OtRunPartyRecoveryEventClearIntAfterFormat_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `109/139` | Regressed. |
| `?OtRunPartyRecoveryEventVolatileClearBase_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `130/139` | Regressed. |
| `@OtRunPartyRecoveryEventNoGlobalIntRaw_20260604_Wip@4` | `131/139` | Regressed. |

New default-disabled probes added to the fresh WIP TU:

| Symbol | Focused raw diff | Result |
| --- | ---: | --- |
| `?OtRunPartyRecoveryEventRegisterEventIndex_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `106/139` | Tie; same cached-slot shape. |
| `?OtRunPartyRecoveryEventClearShortIndex_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `107/139` | Regressed. |
| `?OtRunPartyRecoveryEventSelfAssignIndex_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `106/139` | Best retained probe: scaled compare/clear operands, but `EBX`/`EBP` roles swapped. |
| `?OtRunPartyRecoveryEventEventBaseRegister_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `106/139` | Tie; cached-slot shape unchanged. |
| `?OtRunPartyRecoveryEventSelfAssignRegisterIndex_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `107/139` | Regressed; same register-role class. |
| `?OtRunPartyRecoveryEventSelfAssignRegisterOne_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `114/139` | Regressed. |
| `?OtRunPartyRecoveryEventSelfAssignRegisterBoth_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `106/139` | Same code shape as `SelfAssignIndex`. |
| `?OtRunPartyRecoveryEventSelfAssignIndexThenOne_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `107/139` | Regressed. |
| `?OtRunPartyRecoveryEventSelfAssignLocalOne_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `107/139` | Regressed. |
| `?OtRunPartyRecoveryEventSelfAssignShortOne_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `107/139` | Regressed. |
| `?OtRunPartyRecoveryEventSelfAssignRegisterShortOne_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ` | `107/139` | Regressed. |

Best retained candidate:

```text
?OtRunPartyRecoveryEventSelfAssignIndex_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ
focused raw residual: 106/139
```

This is not a raw-count improvement over the focused active WIP, but it is a
strictly better diagnostic/readable probe for the hard loop: the selected flag
address is no longer cached in `EBP`, and both pending-flag accesses are scaled
memory operands.

Original loop role:

```asm
bb 01 00 00 00       mov   ebx,1
0f bf ef             movsx ebp,di
39 5c ae 2a          cmp   [esi+ebp*4+2a],ebx
...
c7 44 ae 2a 00...    mov   [esi+ebp*4+2a],0
...
66 39 5e 06          cmp   [esi+6],bx
```

Best retained probe:

```asm
bd 01 00 00 00       mov   ebp,1
0f bf df             movsx ebx,di
39 6c 9e 2a          cmp   [esi+ebx*4+2a],ebp
...
0f bf cb             movsx ecx,bx
c7 44 8e 2a 00...    mov   [esi+ecx*4+2a],0
...
66 39 6e 06          cmp   [esi+6],bp
```

The remaining blocker is now a narrower register-role/scheduling issue:
the original keeps `EBX` as the constant-one register and `EBP` as the
sign-extended member index. The best retained source form keeps scaled memory
operands but chooses `EBP` for the constant and `EBX`/`ECX` for the index,
including an extra post-format `movsx ecx,bx` before the clear.

Mask status:

- No mask is proposed.
- The residual is not limited to relocation, IAT, direct-call, or global
  address operands.
- Not all residual bytes are legal masks; opcode/register encodings, the extra
  index reload, branch displacement, and function-length drift remain
  non-maskable.

Verification commands used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\party_recovery_20260604_agent\baseline -DefaultOptimization /Od -SemanticOptimization /O1

C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /Fo"a\party_recovery_20260604_agent\focused_active\party_recovery_event_wip.obj" src\otwin\_recovery\trail\party_recovery_event_wip.cpp
C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /FORCE:UNRESOLVED /MAP:"a\party_recovery_20260604_agent\focused_active\focused_active.map" /PDB:"a\party_recovery_20260604_agent\focused_active\focused_active.pdb" /OUT:"a\party_recovery_20260604_agent\focused_active\focused_active.dll" "a\party_recovery_20260604_agent\focused_active\party_recovery_event_wip.obj"
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x165f0 -Size 0x8b -CandidatePath "a\party_recovery_20260604_agent\focused_active\focused_active.dll" -CandidateMapPath "a\party_recovery_20260604_agent\focused_active\focused_active.map" -CandidateSymbol "@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4" -DumpHex
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x165f0 -Size 0x8b -CandidatePath "a\party_recovery_20260604_agent\focused_active\focused_active.dll" -CandidateMapPath "a\party_recovery_20260604_agent\focused_active\focused_active.map" -CandidateSymbol "@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4"

C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_REGISTER_EVENT_INDEX /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_CLEAR_SHORT_INDEX /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_INDEX /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_EVENT_BASE_REGISTER /Fo"a\party_recovery_20260604_agent\focused_new_probe1\fresh_new_probe1.obj" src\otwin\_recovery\trail\run_party_recovery_event_fresh_20260603_wip.cpp
C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /FORCE:UNRESOLVED /MAP:"a\party_recovery_20260604_agent\focused_new_probe1\focused_new_probe1.map" /PDB:"a\party_recovery_20260604_agent\focused_new_probe1\focused_new_probe1.pdb" /OUT:"a\party_recovery_20260604_agent\focused_new_probe1\focused_new_probe1.dll" "a\party_recovery_20260604_agent\focused_new_probe1\fresh_new_probe1.obj"
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x165f0 -Size 0x8b -CandidatePath "a\party_recovery_20260604_agent\focused_new_probe1\focused_new_probe1.dll" -CandidateMapPath "a\party_recovery_20260604_agent\focused_new_probe1\focused_new_probe1.map" -CandidateSymbol "?OtRunPartyRecoveryEventSelfAssignIndex_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ"

C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_REGISTER_INDEX /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_REGISTER_ONE /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_REGISTER_BOTH /Fo"a\party_recovery_20260604_agent\focused_new_probe2\fresh_new_probe2.obj" src\otwin\_recovery\trail\run_party_recovery_event_fresh_20260603_wip.cpp
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_INDEX_THEN_ONE /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_LOCAL_ONE /Fo"a\party_recovery_20260604_agent\focused_new_probe3\fresh_new_probe3.obj" src\otwin\_recovery\trail\run_party_recovery_event_fresh_20260603_wip.cpp
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_SHORT_ONE /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_REGISTER_SHORT_ONE /Fo"a\party_recovery_20260604_agent\focused_new_probe4\fresh_new_probe4.obj" src\otwin\_recovery\trail\run_party_recovery_event_fresh_20260603_wip.cpp

C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /Fo"a\party_recovery_20260604_agent\default_disabled_compile\fresh_default.obj" src\otwin\_recovery\trail\run_party_recovery_event_fresh_20260603_wip.cpp
```

Result: not byte-closed and not mask-valid.

## 2026-06-05 reccmp WIP report continuation

Scope constraints:

- Continued only `OtRunPartyRecoveryEvent`, `Oregon32.exe` RVA `0x000165f0`,
  size `0x8b`.
- Kept write scope to the party-recovery WIP/notes area. Transient
  `20260605` source probes were removed after they proved redundant or
  regressive, so no new probe code is retained from this pass.
- No manifest, backlog, build script, exact/generated scaffold, or product
  source edits were made.

Report baseline:

```text
symbol:   @OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4
recomp:   0x1005f8c0
match:    0.611764705882353
source:   artifacts\otmatch\vc40\reccmp-wip\otmatch-reccmp-report.json
```

Full candidate diff against
`artifacts\otmatch\vc40\otwin-match-candidates.dll`:

```text
@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4
raw residual: 113/139
```

The product-shaped method
`?OtRunPartyRecoveryEvent_RealCpp@TrailEventRunner_00416c50@@QAEXXZ` measured
the same `113/139` full-candidate residual and same cached-slot loop shape, so
no product-source promotion was useful.

Focused active WIP comparison:

```text
artifact: artifacts\otmatch\party-recovery-20260605\baseline\baseline.dll
symbol:   @OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4
raw residual: 106/139
shape:    cached selected pending-slot address in EBP
```

The lower focused count is link-layout/relocation noise from the isolated
forced-link comparison. It does not change the hard loop mismatch.

Transient `20260605` probes checked and discarded:

| Symbol suffix | Focused raw diff | Result |
| --- | ---: | --- |
| `PreNarrowIndex_20260605_Wip` | `106/139` | Same cached-slot shape. |
| `ClearIndexCopy_20260605_Wip` | `106/139` | Same cached-slot shape. |
| `SelfAssignIntNoop_20260605_Wip` | `105/139` | False raw-count improvement; disassembly remained cached-slot. |
| `DirectVolatileScaled_20260605_Wip` | `106/139` | Same cached-slot shape. |
| `DirectVolatileSelfAssign_20260605_Wip` | `113/139` | Regressed. |
| `TwoIndexSelfAssign_20260605_Wip` | `107/139` | Redundant swapped-register scaled shape. |
| `CompareOneOnly_20260605_Wip` | `107/139` | Redundant swapped-register scaled shape. |
| `MessageOneOnly_20260605_Wip` | `106/139` | Redundant with retained 20260604 self-assign family. |

The best retained diagnostic symbol remains:

```text
?OtRunPartyRecoveryEventSelfAssignIndex_20260604_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ
focused raw residual: 106/139
```

It keeps scaled pending-flag operands but still has the wrong register roles:

```asm
; original
mov   ebx,1
movsx ebp,di
cmp   [esi+ebp*4+2a],ebx
...
mov   [esi+ebp*4+2a],0
cmp   [esi+6],bx

; retained diagnostic family
mov   ebp,1
movsx ebx,di
cmp   [esi+ebx*4+2a],ebp
...
movsx ecx,bx
mov   [esi+ecx*4+2a],0
cmp   [esi+6],bp
```

`/O1 /Og-` was also checked for the active WIP and regressed to `131/139`
with stack-frame code.

Mask status:

- No legal masks are proposed.
- The residual is not confined to relocation, IAT, direct-call, or global
  address operands.
- Non-maskable opcode/register encodings, instruction-shape drift, branch
  displacement drift, an extra post-format index reload in the scaled
  diagnostic family, and function-length drift remain.

Verification commands used in this pass:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x165f0 -Size 0x8b -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map -CandidateSymbol "@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4" -DumpHex
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x165f0 -Size 0x8b -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map -CandidateSymbol "@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4"

C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /Fo"artifacts\otmatch\party-recovery-20260605\baseline\party_recovery_event_wip.obj" src\otwin\_recovery\trail\party_recovery_event_wip.cpp
C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /FORCE:UNRESOLVED /MAP:"artifacts\otmatch\party-recovery-20260605\baseline\baseline.map" /PDB:"artifacts\otmatch\party-recovery-20260605\baseline\baseline.pdb" /OUT:"artifacts\otmatch\party-recovery-20260605\baseline\baseline.dll" "artifacts\otmatch\party-recovery-20260605\baseline\party_recovery_event_wip.obj"
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x165f0 -Size 0x8b -CandidatePath artifacts\otmatch\party-recovery-20260605\baseline\baseline.dll -CandidateMapPath artifacts\otmatch\party-recovery-20260605\baseline\baseline.map -CandidateSymbol "@OtRunPartyRecoveryEvent_000165f0_SemanticCandidate@4"

C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_PRE_NARROW_INDEX /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_CLEAR_INDEX_COPY /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_SELF_ASSIGN_INT_NOOP /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_DIRECT_VOLATILE_SCALED /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_DIRECT_VOLATILE_SELF_ASSIGN /Fo"artifacts\otmatch\party-recovery-20260605\probe-batch1\fresh.obj" src\otwin\_recovery\trail\run_party_recovery_event_fresh_20260603_wip.cpp
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_TWO_INDEX_SELF_ASSIGN /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_COMPARE_ONE_ONLY /DOTWIN_ENABLE_RUN_PARTY_RECOVERY_FRESH_MESSAGE_ONE_ONLY /Fo"artifacts\otmatch\party-recovery-20260605\probe-batch2\fresh.obj" src\otwin\_recovery\trail\run_party_recovery_event_fresh_20260603_wip.cpp
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x165f0 -Size 0x8b -CandidatePath artifacts\otmatch\party-recovery-20260605\probe-batch2\probe-batch2.dll -CandidateMapPath artifacts\otmatch\party-recovery-20260605\probe-batch2\probe-batch2.map -CandidateSymbol "?OtRunPartyRecoveryEventMessageOneOnly_20260605_Wip@TrailEventRunner_004165f0_fresh@@QAEXXZ"

C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /Og- /Fo"artifacts\otmatch\party-recovery-20260605\active-ogminus\party_recovery_event_wip.obj" src\otwin\_recovery\trail\party_recovery_event_wip.cpp
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /Fo"artifacts\otmatch\party-recovery-20260605\default-disabled\fresh-default.obj" src\otwin\_recovery\trail\run_party_recovery_event_fresh_20260603_wip.cpp
```

Result: not byte-closed and not mask-valid.
