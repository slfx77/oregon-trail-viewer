# OtRunTheftEvent Reccmp WIP - 2026-06-05

Target: `OtRunTheftEvent_00017de0`, `Oregon32.exe` RVA `0x00017de0`,
VA `0x00417de0`, size `0x235` / 565 bytes.

Assigned WIP TU:
`src/otwin/_recovery/trail/run_theft_event_20260605_reccmp_wip.cpp`.

## Baseline

- Current manifest candidate remains `_OtRunTheftEvent_00017de0_Wip`.
- Current reccmp report:
  `artifacts/otmatch/vc40/reccmp-wip-current-20260605-menu-command-range/otmatch-reccmp-report.json`.
- Manifest WIP reccmp similarity in that report:
  `0.14736842105263157` / about `14.74%`.
- Prior semantic notes:
  `docs/recovery/trail/run_theft_event_2026_06_03_notes.md`.
- Prior best focused semantic symbol:
  `?OtRunTheftEventLateSlot_20260604_Wip@TrailEventRunner_00417de0_20260603@@QAEXXZ`,
  real linked `/GX` residual `132/565`.

## 2026-06-05 Candidate

Added default-disabled semantic candidates behind
`OTWIN_ENABLE_RUN_THEFT_EVENT_20260605_RECCMP_WIP`.

Best symbol:
`?OtRunTheftEventSlotPointer_20260605_ReccmpWip@TrailEventRunner_00417de0_20260605@@QAEXXZ`.

Important source lever: in case `0`, write the stolen-oxen amount through a
`short* stolen_oxen = adjustments->entries`, then assign the logical
`item_slot = 0` after the store. That makes VC4 emit the original case-0 order:

```asm
mov eax, DWORD PTR _g_journeyState
xor edi, edi
movsx ecx, WORD PTR [eax+150]
```

This fixes the previous non-maskable blocker:

```asm
xor edi, edi
mov eax, DWORD PTR _g_journeyState
movsx ecx, WORD PTR [eax+150]
```

## Commands And Artifacts

Focused probe:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /GX /FAs /DOTWIN_ENABLE_RUN_THEFT_EVENT_20260605_RECCMP_WIP=1 /Foa\run_theft_event_20260605_reccmp\focused\run_theft_event_20260605_reccmp_wip.obj /Faa\run_theft_event_20260605_reccmp\focused\run_theft_event_20260605_reccmp_wip.asm src\otwin\_recovery\trail\run_theft_event_20260605_reccmp_wip.cpp
C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /FORCE:UNRESOLVED /MAP:a\run_theft_event_20260605_reccmp\focused\run_theft_event_20260605_reccmp_wip.map /PDB:a\run_theft_event_20260605_reccmp\focused\run_theft_event_20260605_reccmp_wip.pdb /OUT:a\run_theft_event_20260605_reccmp\focused\run_theft_event_20260605_reccmp_wip.dll a\run_theft_event_20260605_reccmp\focused\run_theft_event_20260605_reccmp_wip.obj
```

Focused results:

- `OtRunTheftEventLateSlot_20260605_ReccmpWip`: `129/565`.
- `OtRunTheftEventJourneyFirst_20260605_ReccmpWip`: `521/565`.
- `OtRunTheftEventSlotPointer_20260605_ReccmpWip`: `120/565`.

Real linked `/GX` candidate build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { & 'tools\otmatch\build-match-candidates.ps1' -Toolchain LegacyMsvc -VcToolsRoot 'C:\msdev' -OutputDirectory 'a\run_theft_event_20260605_reccmp\full_enabled_gx' -DefaultOptimization '/Od' -SemanticOptimization '/O1' -ExtraCompileFlags @('/DOTWIN_ENABLE_RUN_THEFT_EVENT_20260605_RECCMP_WIP=1','/GX') }"
```

Diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00017de0 -Size 0x235 -CandidatePath a\run_theft_event_20260605_reccmp\full_enabled_gx\otwin-match-candidates.dll -CandidateMapPath a\run_theft_event_20260605_reccmp\full_enabled_gx\otwin-match-candidates.map -CandidateSymbol "?OtRunTheftEventSlotPointer_20260605_ReccmpWip@TrailEventRunner_00417de0_20260605@@QAEXXZ" -DumpHex
```

Real linked `/GX` artifact:
`a/run_theft_event_20260605_reccmp/full_enabled_gx`.

Saved audits:

- `a/run_theft_event_20260605_reccmp/full_gx_slotpointer_diff.txt`.
- `a/run_theft_event_20260605_reccmp/full_gx_slotpointer_disasm.txt`.
- Scratch one-row reccmp:
  `a/run_theft_event_20260605_reccmp/reccmp_slotpointer`.

Scratch reccmp result:
`?OtRunTheftEventSlotPointer_20260605_ReccmpWip@TrailEventRunner_00417de0_20260605@@QAEXXZ`
is `80.57%` similar to the original.

## Raw Diff And Mask Audit

Real linked `/GX` raw residual:
`129/565`.

All raw diff ranges are legal operand masks. No opcode, register, stack,
branch-condition, or instruction-schedule differences remain in the audited
symbol.

| Range | Rationale |
|---|---|
| `0x00c-0x00f` | EH handler address operand |
| `0x02b-0x02e` | Direct call displacement: allocation helper |
| `0x042-0x044` | Direct call displacement: adjustment-list constructor dependency |
| `0x051-0x053` | Direct call displacement: `OtRandomBelow` |
| `0x067-0x06a` | Jump-table address operand |
| `0x06c-0x06f` | Global address operand: `g_journeyState` |
| `0x07b-0x07d` | Direct call displacement: `OtRandomBelow` |
| `0x08a-0x08c` | Direct call displacement: `OtRandomBelow` |
| `0x096-0x099` | Global address operand: `g_journeyState` |
| `0x0a6-0x0a9` | Global address operand: `g_journeyState` |
| `0x0bd-0x0c0` | Global address operand: `g_journeyState` |
| `0x0c8-0x0cb` | Global address operand: `g_journeyState` |
| `0x0d9-0x0db` | Direct call displacement: `OtRandomBelow` |
| `0x0ef-0x0f1` | Direct call displacement: `OtRandomBelow` |
| `0x105-0x107` | Direct call displacement: `OtRandomBelow` |
| `0x11b-0x11e` | Direct call displacement: loss-apply helper |
| `0x122-0x125` | Direct call displacement: has-entries helper |
| `0x131-0x133` | Direct call displacement: `OtRandomBelow` |
| `0x141-0x144` | Direct call displacement: loss-apply helper |
| `0x146-0x149` | Global address operand: `g_journeyState` |
| `0x158-0x15b` | Global address operand: `g_journeyState` |
| `0x17b-0x17c` | Direct call displacement: prime active trail-event context |
| `0x187-0x18a` | IAT/global function-pointer operand: `LoadStringA` import slot |
| `0x1a7-0x1aa` | Global address operand: app instance |
| `0x1bb-0x1be` | Global address operand: `"%d %s"` format string |
| `0x1c2-0x1c5` | IAT operand: `wsprintfA` |
| `0x1ce-0x1d1` | Global address operand: trail event text argument |
| `0x1d8-0x1db` | Global address operand: trail event runtime state |
| `0x1dd-0x1e0` | Direct call displacement: format game message text |
| `0x1e3-0x1e6` | Global address operand: `g_journeyState` |
| `0x1e8-0x1eb` | Direct call displacement: count living party members |
| `0x1fc-0x1ff` | Global address operand: trail event message buffer |
| `0x207-0x20a` | Global address operand: trail event dialog window |
| `0x218-0x21b` | IAT operand: `SendMessageA` |
| `0x21e-0x220` | Direct call displacement: delete helper |

## Promotion Notes

This pass found a promotable legal-mask-only semantic candidate. Main-agent
promotion still needs the manifest row update, mask insertion, and any required
per-file `/GX` build handling. No manifest, backlog, product TU, or exact
scaffold edits were made in this worker pass.
