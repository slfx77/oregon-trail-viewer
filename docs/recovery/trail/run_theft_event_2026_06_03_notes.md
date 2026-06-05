# OtRunTheftEvent WIP - 2026-06-03

Target: `OtRunTheftEvent_00017de0`, `Oregon32.exe` RVA `0x00017de0`,
VA `0x00417de0`, size `0x235` / 565 bytes.

Owned WIP TU: `src/otwin/_recovery/trail/run_theft_event_20260603_wip.cpp`.

## Manifest And Baseline

- Manifest row currently targets `_OtRunTheftEvent_00017de0_Wip`.
- Row note records the prior broad drain attempt as `558/565` residual on
  2026-05-21.
- Exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`,
  `OtRunTheftEvent_00017de0_Exact_RealCpp`.
- Ghidra source used: `tools/ghidra/otwin32/output/ninetythird_graphics_decompile.c`,
  `OtRunTheftEvent @ 00417de0`.
- Baseline VC4 build was attempted before and after this WIP. In both cases it
  compiled this TU when default-disabled, then failed at the existing final
  link step with `LINK : fatal error LNK1141: failure during build of exports
  file`. No full-manifest validation was possible in this workspace state.

## Recovered Behavior

The event allocates a 26-byte, 13-entry signed-short adjustment list with C++
`new`, then clears it through the adjustment-list constructor. The allocation
requires `/GX` to get the same VC4 EH/new cleanup family as the original.

The random theft category is `OtRandomBelow(4)`:

- `0`: steal `1..oxen_count` oxen. A separate `OtRandomBelow(4) == 0` clears
  the ox-sick flag. If all oxen are stolen, clear the ox-sick flag and set the
  low route-stop/shortage flag byte bit `1`.
- `1`: steal `1..clothing` clothing.
- `2`: steal `1..100` bullets.
- `3`: steal `1..100` food, stored in adjustment slot `6`.

After the chosen item loss, it calls the loss adjustment helper and checks
whether any entries survived clamping. If none did, it falls back to cash:
slot `7 = OtRandomBelow(100) + 1`, apply loss again, then if cash is below
`100` cents it backs out one dollar by decrementing slot `7` and adding `100`
cents. If that leaves slot `7 < 1`, the event suppresses the message.

When a loss remains, the event primes the active trail-event context, loads the
singular/plural unit string at `900 + item_slot * 2 + (amount > 1)`, formats
`"%d %s"`, assigns the formatted quantity text to the event-text argument,
formats message `0x338`, and sends `0x477` to the trail event dialog if any
party member is alive or the runner's message count is `1`. It then deletes the
adjustment list.

## Nearby Patterns

- `OtRunFoodSpoilageEvent_00017a10` is the closest byte-closed message-tail
  pattern: two stack text buffers, `LoadStringA`, `wsprintfA`, event-text
  argument assignment, `OtFormatGameMessageText`, living-member gate, and
  `SendMessageA`.
- `run_wagon_fire_event_20260603*_wip.cpp` and
  `abandoned_wagon_event_20260602_wip.cpp` show the same adjustment-list object
  pattern. The useful shape here is a class-local `operator new` wrapper plus
  `/GX`; the helper-factored version moved the switch out of the target body.
- `OtApplyLossEventAdjustmentList_0001a660` remains a broad WIP, but the caller
  shape is clearly `mov ecx, adjustments; call helper`.

## Attempts

WIP candidates are default-disabled behind
`OTWIN_ENABLE_RUN_THEFT_EVENT_20260603_WIP`.

Commands run:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40 -DefaultOptimization /Od -SemanticOptimization /O1

C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /GX /DOTWIN_ENABLE_RUN_THEFT_EVENT_20260603_WIP=1 /Foartifacts\otmatch\run-theft-event-20260603\run_theft_event_20260603_wip.obj src\otwin\_recovery\trail\run_theft_event_20260603_wip.cpp

C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /FORCE:UNRESOLVED /MAP:artifacts\otmatch\run-theft-event-20260603\run_theft_event_20260603_wip.map /PDB:artifacts\otmatch\run-theft-event-20260603\run_theft_event_20260603_wip.pdb /OUT:artifacts\otmatch\run-theft-event-20260603\run_theft_event_20260603_wip.dll artifacts\otmatch\run-theft-event-20260603\run_theft_event_20260603_wip.obj

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00017de0 -Size 0x235 -CandidatePath artifacts\otmatch\run-theft-event-20260603\run_theft_event_20260603_wip.dll -CandidateMapPath artifacts\otmatch\run-theft-event-20260603\run_theft_event_20260603_wip.map -CandidateSymbol "?OtRunTheftEventLocalNew_20260603_Wip@TrailEventRunner_00417de0_20260603@@QAEXXZ" -DumpHex
```

Forced-link artifacts live under:
`artifacts/otmatch/run-theft-event-20260603`.

Measured symbols:

- `?OtRunTheftEvent_20260603_Wip@TrailEventRunner_00417de0_20260603@@QAEXXZ`:
  helper-factored readable candidate, `518/565` raw residual. Poor shape
  because the switch is emitted in a separate helper.
- `?OtRunTheftEventLocalNew_20260603_Wip@TrailEventRunner_00417de0_20260603@@QAEXXZ`:
  first inline attempt, `480/565`.
- `?OtRunTheftEventLocalNew_20260603_Wip@TrailEventRunner_00417de0_20260603@@QAEXXZ`:
  after forcing the switch selector through 16-bit promotion and reworking the
  clothing amount temporary, `375/565`.

The `375/565` figure is from a forced single-object DLL with unresolved
externals. Treat absolute address, IAT, call-target, jump-table-address, and EH
handler bytes in that artifact as artificial. The residual is still useful for
instruction schedule and register-shape inspection, not as an acceptance diff.

2026-06-04 focused probe:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /GX /FAs /DOTWIN_ENABLE_RUN_THEFT_EVENT_20260603_WIP=1 /Foa\theft7\run_theft_event_20260603_wip.obj /Faa\theft7\run_theft_event_20260603_wip.asm src\otwin\_recovery\trail\run_theft_event_20260603_wip.cpp

C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /FORCE:UNRESOLVED /MAP:a\theft7\run_theft_event_20260603_wip.map /PDB:a\theft7\run_theft_event_20260603_wip.pdb /OUT:a\theft7\run_theft_event_20260603_wip.dll a\theft7\run_theft_event_20260603_wip.obj

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00017de0 -Size 0x235 -CandidatePath a\theft7\run_theft_event_20260603_wip.dll -CandidateMapPath a\theft7\run_theft_event_20260603_wip.map -CandidateSymbol "?OtRunTheftEventLateSlot_20260604_Wip@TrailEventRunner_00417de0_20260603@@QAEXXZ" -DumpHex
```

- Added `OtRunTheftEventLateSlot_20260604_Wip`, still default-disabled behind
  `OTWIN_ENABLE_RUN_THEFT_EVENT_20260603_WIP`.
- Best measured symbol:
  `?OtRunTheftEventLateSlot_20260604_Wip@TrailEventRunner_00417de0_20260603@@QAEXXZ`.
- Focused artifact: `a/theft7`.
- Raw residual: `152/565`.
- Useful source-shaping lever: in the clothing arm, compute/store the stolen
  amount first and assign `item_slot = 1` afterward. VC4 still schedules
  `mov di, 1` before the call, but now emits the original-length `inc ax`
  instead of `add ax, di`, restoring downstream alignment.
- Dead-end probes: direct `PTR_LoadStringA_004177e0(...)` worsened the call
  form to `call dword ptr [ptr]`; an assignment-expression function-pointer
  call did not improve the measured late-slot residual; a scoped journey-state
  pointer did not move the case-0 `xor edi, edi`.

2026-06-04 Codex focused probe:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /GX /FAs /DOTWIN_ENABLE_RUN_THEFT_EVENT_20260603_WIP=1 /Foa\theft_codex_20260604_final\run_theft_event_20260603_wip.obj /Faa\theft_codex_20260604_final\run_theft_event_20260603_wip.asm src\otwin\_recovery\trail\run_theft_event_20260603_wip.cpp

C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /FORCE:UNRESOLVED /MAP:a\theft_codex_20260604_final\run_theft_event_20260603_wip.map /PDB:a\theft_codex_20260604_final\run_theft_event_20260603_wip.pdb /OUT:a\theft_codex_20260604_final\run_theft_event_20260603_wip.dll a\theft_codex_20260604_final\run_theft_event_20260603_wip.obj

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00017de0 -Size 0x235 -CandidatePath a\theft_codex_20260604_final\run_theft_event_20260603_wip.dll -CandidateMapPath a\theft_codex_20260604_final\run_theft_event_20260603_wip.map -CandidateSymbol "?OtRunTheftEventLateSlot_20260604_Wip@TrailEventRunner_00417de0_20260603@@QAEXXZ" -DumpHex
```

- Retained `OtRunTheftEventLateSlot_20260604_Wip` as the best measured symbol,
  still default-disabled behind `OTWIN_ENABLE_RUN_THEFT_EVENT_20260603_WIP`.
- Focused artifact: `a/theft_codex_20260604_final`.
- Raw residual: `129/565`.
- Useful source-shaping lever: declaring and calling the real imported
  `LoadStringA` instead of the local `PTR_LoadStringA_004177e0` function
  pointer keeps the original tail schedule:
  `push 0x27`, `lea unit_text`, `push`, load the import slot into `ecx`,
  compute the selected adjustment address/string id, then `call ecx`.
- Dead-end probes in `a/theft_codex_20260604_probe1` through `probe6`: moving
  the function-pointer assignment into the string-id expression compiled back
  to the old schedule; a scoped journey-state pointer, a volatile scoped
  journey pointer, and a volatile `g_journeyState` declaration did not legally
  fix case `0`. The volatile global declaration worsened the residual to
  `407/565` by changing later reload and store schedules, so it was reverted.

## Residual And Blockers

Not byte-closed. No manifest, backlog, product source, or exact scaffold edits
were made.

The best `LateSlot` variant now matches the original EH prologue, stack
allocation, saved `this`, constructor cleanup state, 16-bit switch selector,
function size, clothing-arm instruction length, fallback cash path,
`LoadStringA` setup schedule, and `SendMessageA` tail schedule. Remaining
mismatches are not legally maskable yet:

- Case `0` still schedules `xor edi, edi` before loading `g_journeyState`; the
  original loads `g_journeyState` first and then clears `edi`.
- The forced single-object DLL still has artificial absolute-address, IAT,
  direct-call, jump-table-address, EH-handler, and SEH slot bytes. Those are
  potentially maskable only after the real candidate link is available; the
  current `129/565` raw residual is not a mask-only-valid result.
- Full candidate DLL relink was not re-run for this probe; the previous
  workspace-wide `LNK1141` means no authoritative full-manifest result or
  accepted mask audit has been produced from this state.

Potential next levers:

- Find a source expression that loads `g_journeyState` before zeroing `edi` in
  case `0` without changing the rest of the switch schedule.
- After the case `0` schedule is fixed, relink in the real candidate image and
  audit whether the remaining raw diff ranges are only legal relocation, IAT,
  direct-call, jump-table, EH-handler, and SEH slot operands.
- If this promotes later, add per-file `/GX` for the enabled TU; without `/GX`
  the new/EH frame will not match the original family.

## 2026-06-04 Worker Continuation

Started from checkpoint `fa844a4` and reproduced the existing best focused
candidate before trying new probes:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /GX /FAs /DOTWIN_ENABLE_RUN_THEFT_EVENT_20260603_WIP=1 /Foa\theft_20260604_worker\base\run_theft_event_20260603_wip.obj /Faa\theft_20260604_worker\base\run_theft_event_20260603_wip.asm src\otwin\_recovery\trail\run_theft_event_20260603_wip.cpp

C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /FORCE:UNRESOLVED /MAP:a\theft_20260604_worker\base\run_theft_event_20260603_wip.map /PDB:a\theft_20260604_worker\base\run_theft_event_20260603_wip.pdb /OUT:a\theft_20260604_worker\base\run_theft_event_20260603_wip.dll a\theft_20260604_worker\base\run_theft_event_20260603_wip.obj

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00017de0 -Size 0x235 -CandidatePath a\theft_20260604_worker\base\run_theft_event_20260603_wip.dll -CandidateMapPath a\theft_20260604_worker\base\run_theft_event_20260603_wip.map -CandidateSymbol "?OtRunTheftEventLateSlot_20260604_Wip@TrailEventRunner_00417de0_20260603@@QAEXXZ" -DumpHex
```

Reproduced raw residual: `129/565`.

Tried a real candidate-image build with the WIP macro enabled:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\theft_20260604_worker\full_enable -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/DOTWIN_ENABLE_RUN_THEFT_EVENT_20260603_WIP=1','/GX')
```

The full enabled build still failed at the existing final link step with
`LINK : fatal error LNK1141: failure during build of exports file`, so this
pass could not audit the candidate in a real linked image or produce an
authoritative mask-valid result.

Scratch helper used for the focused probe matrix:
`a\theft_20260604_worker\Measure-TheftProbe.ps1`.

All source-shape probes below compiled and linked as focused single-object
DLLs, then diffed against
`?OtRunTheftEventLateSlot_20260604_Wip@TrailEventRunner_00417de0_20260603@@QAEXXZ`.
None improved the `129/565` baseline:

| Probe | Source lever | Raw residual |
|---|---|---:|
| `p1_local_pointer` | local `journey = g_journeyState` before `item_slot = 0` | `129/565` |
| `p2_oxen_short_temp` | short `oxen_count` temporary before `item_slot = 0` | `129/565` |
| `p3_oxen_int_temp` | int `oxen_count` temporary before `item_slot = 0` | `129/565` |
| `p4_zero_after_store` | move `item_slot = 0` after the slot-0 amount store | `129/565` |
| `p5_pointer_amount_temp` | local journey pointer plus explicit amount temporary | `129/565` |
| `p6_pointer_mask_zero` | zero slot through a pointer-mask expression | `129/565` |
| `p7_pointer_cond_zero` | zero slot through a pointer-dependent ternary | `129/565` |
| `p8_pointer_sub_zero` | zero slot through pointer subtraction | `129/565` |
| `p9_byte_offset_oxen` | byte-offset access for the first oxen read | `129/565` |
| `p10_switch_selector_local` | explicit short switch-selector local | `129/565` |
| `p11_register_item_slot` | `register short item_slot` | `129/565` |
| `p12_initialized_item_slot` | initialize `item_slot` at declaration | `129/565` |

Backend diagnostic probes on the unchanged source also failed to find a legal
direction:

| Flags | Raw residual |
|---|---:|
| `/d2norecy` | `225/565` |
| `/d2norisc` | `225/565` |
| `/d2nosched` | `255/565` |
| `/d2sched1` | `261/565` |
| `/d2nojsched` | `129/565` |
| `/d2noforder` | `129/565` |

Best measured symbol remains
`?OtRunTheftEventLateSlot_20260604_Wip@TrailEventRunner_00417de0_20260603@@QAEXXZ`
from `a\theft_20260604_worker\base`, raw residual `129/565`.

The focused disassembly still has the same non-maskable hard blocker in
case `0`:

```asm
; original at 0x00417e4b
mov eax, [00439d58h]
xor edi, edi
movsx ecx, word ptr [eax+96h]

; current focused candidate
xor edi, edi
mov eax, DWORD PTR _g_journeyState
movsx ecx, WORD PTR [eax+150]
```

This opcode-order swap cannot be covered by legal relocation/IAT/call-target
masks. The other raw focused differences are still dominated by artificial
single-object DLL address, IAT, direct-call, jump-table, EH-handler, and SEH
slot bytes, but without a successful real candidate link they cannot be
audited as a mask-only residual.

## 2026-06-04 Continuation Probe

New scratch root for this pass:
`a\theft_event_20260604_worker`.

Reproduced the current focused baseline from `O:\`:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /GX /FAs /DOTWIN_ENABLE_RUN_THEFT_EVENT_20260603_WIP=1 /Foa\theft_event_20260604_worker\base\run_theft_event_20260603_wip.obj /Faa\theft_event_20260604_worker\base\run_theft_event_20260603_wip.asm src\otwin\_recovery\trail\run_theft_event_20260603_wip.cpp

C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /FORCE:UNRESOLVED /MAP:a\theft_event_20260604_worker\base\run_theft_event_20260603_wip.map /PDB:a\theft_event_20260604_worker\base\run_theft_event_20260603_wip.pdb /OUT:a\theft_event_20260604_worker\base\run_theft_event_20260603_wip.dll a\theft_event_20260604_worker\base\run_theft_event_20260603_wip.obj

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00017de0 -Size 0x235 -CandidatePath a\theft_event_20260604_worker\base\run_theft_event_20260603_wip.dll -CandidateMapPath a\theft_event_20260604_worker\base\run_theft_event_20260603_wip.map -CandidateSymbol "?OtRunTheftEventLateSlot_20260604_Wip@TrailEventRunner_00417de0_20260603@@QAEXXZ" -DumpHex
```

Baseline result: `129/565` raw residual for
`?OtRunTheftEventLateSlot_20260604_Wip@TrailEventRunner_00417de0_20260603@@QAEXXZ`.

Scratch helper added:
`a\theft_event_20260604_worker\Measure-TheftProbe.ps1`.

Additional focused variants compiled and linked as single-object forced DLLs.
None moved the `129/565` residual or the case-0 opcode-order blocker:

| Probe | Source lever | Raw residual |
|---|---|---:|
| `p13_indexed_lhs_zero` | scoped journey pointer plus `adjustments->entries[item_slot = 0]` | `129/565` |
| `p14_register_journey` | scoped `register` journey pointer before `item_slot = 0` | `129/565` |
| `p15_oxen_field_pointer` | address-taken `oxen_count` field pointer | `129/565` |
| `p16_journey_reference` | C++ reference alias for `*g_journeyState` | `129/565` |
| `p17_oxen_int_temp` | explicit `int oxen_count` temporary before `item_slot = 0` | `129/565` |
| `p18_case0_amount_temp` | Ghidra-like case-0 amount temporary before the store | `129/565` |
| `p19_volatile_pointer_load` | narrow volatile-read cast for the first `g_journeyState` pointer load | `129/565` |

Representative unchanged case-0 focused ASM:

```asm
; original at 0x00417e4b
mov eax, [00439d58h]
xor edi, edi
movsx ecx, word ptr [eax+96h]

; current focused candidate and probes above
xor edi, edi
mov eax, DWORD PTR _g_journeyState
movsx ecx, WORD PTR [eax+150]
```

No source change was retained from this pass. The best measured symbol remains
`?OtRunTheftEventLateSlot_20260604_Wip@TrailEventRunner_00417de0_20260603@@QAEXXZ`
from `a\theft_event_20260604_worker\base`, raw residual `129/565`. This is not
byte-identical and not mask-valid: the case-0 instruction-order difference is
an instruction-shape mismatch, not a relocation/IAT/direct-call/address operand.

Full workspace build notes from this pass:

- `a\theft_event_20260604_worker\full_disabled` failed before link launch with
  `The filename or extension is too long`; the long output leaf made the
  expanded object list exceed the process-create limit.
- Retrying with the short output leaf `a\theft_event_20260604_worker\f`
  completed the default-disabled candidate build.
- Full manifest match against `a\theft_event_20260604_worker\f` reported
  `151/856` failures in the already-dirty workspace, including
  `OtRunTheftEvent_00017de0`.
- Direct full-image diff of the manifest-owned
  `_OtRunTheftEvent_00017de0_Wip` from
  `a\theft_event_20260604_worker\f\otwin-match-candidates.dll` was `557/565`.

The enabled semantic WIP was also audited in a real linked candidate image with
the required `/GX` flag:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& { & 'tools\otmatch\build-match-candidates.ps1' -Toolchain LegacyMsvc -VcToolsRoot 'C:\msdev' -OutputDirectory 'a\theft_event_20260604_worker\e2' -DefaultOptimization '/Od' -SemanticOptimization '/O1' -ExtraCompileFlags @('/DOTWIN_ENABLE_RUN_THEFT_EVENT_20260603_WIP=1','/GX') }"

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00017de0 -Size 0x235 -CandidatePath a\theft_event_20260604_worker\e2\otwin-match-candidates.dll -CandidateMapPath a\theft_event_20260604_worker\e2\otwin-match-candidates.map -CandidateSymbol "?OtRunTheftEventLateSlot_20260604_Wip@TrailEventRunner_00417de0_20260603@@QAEXXZ" -DumpHex
```

Real linked `/GX` artifact:
`a\theft_event_20260604_worker\e2\otwin-match-candidates.dll`
with map `a\theft_event_20260604_worker\e2\otwin-match-candidates.map`.

Real linked `/GX` residual for
`?OtRunTheftEventLateSlot_20260604_Wip@TrailEventRunner_00417de0_20260603@@QAEXXZ`:
`132/565`. This remains non-mask-valid. The extra raw diffs versus the
single-object forced DLL are still dominated by legal operand classes, but the
case-0 opcode-order swap at the first `g_journeyState` load remains an
instruction-shape mismatch.
