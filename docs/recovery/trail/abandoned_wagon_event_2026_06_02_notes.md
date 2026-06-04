# OtRunAbandonedWagonEvent WIP - 2026-06-02

Target: `OtRunAbandonedWagonEvent_00016e40`, `Oregon32.exe` RVA
`0x00016e40`, VA `0x00416e40`, size `0x176` bytes.

Manifest row: `tools/otmatch/functions.vc40-real-cpp.csv` currently points at
`_OtRunAbandonedWagonEvent_00016e40_Wip` with no mask. The row notes the
2026-05-21 scaffold-drain residual `348/374`.

## Dossier

Tracked sources checked:

- Manifest row: WIP semantic conversion, no accepted mask.
- Current accepted WIP symbol:
  `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`.
- Exact bytes:
  `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`.
- Ghidra decompile:
  `tools/ghidra/otwin32/output/ninetieth_graphics_decompile.c`.
- Existing byte artifact:
  `artifacts/otmatch/vc40/trail-event-diffs/OtRunAbandonedWagonEvent_00016e40.txt`.

Ghidra/decompiled behavior:

- The original is a `TrailEventRunner` method using `this` in `ECX`; it keeps
  `this` in `EBX` and reads `message_count` at offset `+6`.
- It allocates a 13-entry signed-short event-adjustment list with `operator
  new(0x1a)`, clears it through `OtClearEventAdjustmentList`, and deletes it
  at the end. VC4 emits SEH/new cleanup state for this allocation.
- Random salvage rolls are, in original order:
  - `entries[3]` wagon wheels: `OtRandomBelow(3) + 1`.
  - `entries[4]` wagon axles: `OtRandomBelow(3) + 1`.
  - `entries[5]` wagon tongues: `OtRandomBelow(3) + 1`.
  - `entries[2]` bullets: `OtRandomBelow(21) + 20`.
  - `entries[1]` clothing: `OtRandomBelow(3) + 1`.
- It primes active event context, applies the adjustment list, checks whether
  any entries survived clamping, formats the list with
  `g_abandonedWagonFoundItemsText_00416e40` when non-empty, and formats message
  `0x2f2` or `0x2f3`.
- It posts `SendMessageA(g_trailEventDialogWindow, 0x477, message_count,
  g_trailEventMessageBuffer)` when the living-party count is positive or
  `message_count == 1`.

## WIP Artifact

Source: `src/otwin/_recovery/trail/abandoned_wagon_event_20260602_wip.cpp`.

The TU is default-disabled:
`OTWIN_ENABLE_ABANDONED_WAGON_EVENT_20260602_WIP` defaults to `0`.

Readable probes are present:

- `TrailEventRunner_00416e40_20260602::OtRunAbandonedWagonEventGlobalNew_20260602_Wip`.
- `TrailEventRunner_00416e40_20260602::OtRunAbandonedWagonEventLocalNew_20260602_Wip`.
- `TrailEventRunner_00416e40_20260602::OtRunAbandonedWagonEventRegisterList_20260602_Wip`.
- `TrailEventRunner_00416e40_20260602::OtRunAbandonedWagonEventBranchMerged_20260602_Wip`.

The branch-merged variant is the best candidate. It preserves the readable
event flow while avoiding a `message_id` local; VC4 then emits the original
`push 0x2f2` / `jmp shared formatter` / `push 0x2f3` branch shape.

## Validation

Baseline focused build before adding this TU:

```text
tools/otmatch/build-match-candidates.ps1 ... -OutputDirectory artifacts/otmatch/vc40-abandoned-wagon-baseline
tools/otmatch/diff-symbol-bytes.ps1 ... -CandidateSymbol _OtRunAbandonedWagonEvent_00016e40_Wip
```

Result: `_OtRunAbandonedWagonEvent_00016e40_Wip` remained at `348/374`.

Default-disabled build after initially adding the isolated TU:

```text
tools/otmatch/build-match-candidates.ps1 ... -OutputDirectory artifacts/otmatch/vc40-abandoned-wagon-default-disabled
tools/otmatch/diff-symbol-bytes.ps1 ... -CandidateSymbol _OtRunAbandonedWagonEvent_00016e40_Wip
```

Result: `_OtRunAbandonedWagonEvent_00016e40_Wip` remained at `348/374`.

Enabled WIP build without `/GX`:

```text
tools/otmatch/build-match-candidates.ps1 ... -OutputDirectory artifacts/otmatch/vc40-abandoned-wagon-wip -ExtraCompileFlags /DOTWIN_ENABLE_ABANDONED_WAGON_EVENT_20260602_WIP=1
```

Results:

- `OtRunAbandonedWagonEventGlobalNew_20260602_Wip`: `360/374`.
- `OtRunAbandonedWagonEventLocalNew_20260602_Wip`: `362/374`.

Enabled WIP build with `/GX`:

```text
tools/otmatch/build-match-candidates.ps1 ... -OutputDirectory artifacts/otmatch/vc40-abandoned-wagon-wip-gx -ExtraCompileFlags @('/DOTWIN_ENABLE_ABANDONED_WAGON_EVENT_20260602_WIP=1','/GX')
```

Artifact: `artifacts/otmatch/vc40-abandoned-wagon-wip-gx/otwin-match-candidates.dll`.

Results:

- `?OtRunAbandonedWagonEventBranchMerged_20260602_Wip@TrailEventRunner_00416e40_20260602@@QAEXXZ`: `106/374`, candidate RVA `0x0004f9b0`.
- `?OtRunAbandonedWagonEventGlobalNew_20260602_Wip@TrailEventRunner_00416e40_20260602@@QAEXXZ`: `178/374`, candidate RVA `0x0004f500`.
- `?OtRunAbandonedWagonEventRegisterList_20260602_Wip@TrailEventRunner_00416e40_20260602@@QAEXXZ`: tied earlier at `178/374`.
- `?OtRunAbandonedWagonEventLocalNew_20260602_Wip@TrailEventRunner_00416e40_20260602@@QAEXXZ`: `180/374`.
- Manifest-owned `_OtRunAbandonedWagonEvent_00016e40_Wip`: still `348/374` in the enabled artifact, candidate RVA `0x0004dac0`.

Final no-extra-flags default-disabled full-link retries in
`artifacts/otmatch/vc40-abandoned-wagon-default-disabled-final`,
`artifacts/otmatch/vc40-abandoned-wagon-default-disabled-final2`, and
`artifacts/otmatch/vc40-abandoned-wagon-default-disabled-gx-final` compiled
through this disabled TU but failed at export generation with
`LINK : fatal error LNK1141`. The linked enabled `/GX` artifact above is the
final candidate artifact for byte analysis.

Warnings seen during successful builds were pre-existing/unrelated:

- `coverage_bulk_scaffold.cpp(65536)`: `C4049` line-number emission limit.
- `trail_daily_status_message_wip.cpp(189)`: `C4700 fallback_message_id`.

## Mask And Blockers

Legal mask ranges for the best branch-merged candidate, using candidate byte
offsets from the start of the function:

- `0x0c-0x0f`: EH handler pointer.
- `0x23-0x26`, `0x42-0x45`: `operator new` and constructor call rel32s.
- `0x52-0x55`, `0x60-0x63`, `0x70-0x73`, `0x7e-0x81`,
  `0x8e-0x91`, `0x9c-0x9f`, `0xac-0xaf`, `0xba-0xbd`,
  `0xcc-0xcf`, `0xda-0xdd`: `OtRandomBelow` call rel32s.
- `0xea-0xed`, `0xf1-0xf4`, `0xf8-0xfb`, `0x108-0x10b`,
  `0x124-0x127`, `0x12f-0x132`, `0x15f-0x162`: dependency/delete
  call rel32s.
- `0x101-0x104`, `0x10e-0x111`, `0x11f-0x122`, `0x12a-0x12d`,
  `0x140-0x143`, `0x14c-0x14f`, `0x159-0x15c`: global data,
  literal text, message buffer/window, journey-state, and IAT addresses.

After those masks, the hard non-maskable residual is 14 bytes:

`0x2e`, `0x2f`, `0x3c`, `0x40`, `0x47`, `0x6b`, `0x89`, `0xa7`,
`0xc7`, `0xe5`, `0xef`, `0xf6`, `0x106`, `0x15d`.

These all come from one allocator/register-allocation blocker. The original
keeps the raw allocation in `EDI`, clears `ESI`, and stores the constructed
list pointer in `ESI`:

```asm
8B F8              mov edi,eax
BE 00 00 00 00     mov esi,0
85 FF              test edi,edi
8B CF              mov ecx,edi
8B F0              mov esi,eax
...
66 89 46 xx        mov [esi+xx],ax
8B CE              mov ecx,esi
56                 push esi
```

The best C++ probe emits the same instruction schedule and branch structure
but swaps those live list registers:

```asm
8B F0              mov esi,eax
BF 00 00 00 00     mov edi,0
85 F6              test esi,esi
8B CE              mov ecx,esi
8B F8              mov edi,eax
...
66 89 47 xx        mov [edi+xx],ax
8B CF              mov ecx,edi
57                 push edi
```

No promotion or manifest update was made.

## Continuation, 2026-06-04

Owned source updated:
`src/otwin/_recovery/trail/abandoned_wagon_event_20260602_wip.cpp`.
The TU remains default-disabled through
`OTWIN_ENABLE_ABANDONED_WAGON_EVENT_20260602_WIP`.

Added probes:

- `?OtRunAbandonedWagonEventBranchMergedNoEventAlias_20260604_Wip@TrailEventRunner_00416e40_20260602@@QAEXXZ`
- `?OtRunAbandonedWagonEventBranchMergedNoEventAliasZeroed_20260604_Wip@TrailEventRunner_00416e40_20260602@@QAEXXZ`

The no-event-alias probe mirrors the wagon-fire source shape that previously
fixed the same `ESI`/`EDI` allocation inversion: it removes the explicit
`TrailEventRunner* event = this` alias and uses the member object's implicit
`this` for `OtPrimeActiveTrailEventContextDependency_00416e40()` and
`message_count`.

The zeroed probe additionally splits the adjustment-list declaration:
`register EventAdjustmentListGlobalNew_00416e40* adjustments = 0; adjustments =
new EventAdjustmentListGlobalNew_00416e40;`. This was intended to make the
source-level durable list variable exist before the compiler-managed raw
allocation temporary.

Focused `/GX` validation artifacts:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /GX `
  /DOTWIN_ENABLE_ABANDONED_WAGON_EVENT_20260602_WIP=1 `
  /Foa\abandoned_wagon_20260604_noevent_focused\abandoned_wagon_event_20260602_wip.obj `
  src\otwin\_recovery\trail\abandoned_wagon_event_20260602_wip.cpp

C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF `
  /DEBUG /FORCE:UNRESOLVED `
  /MAP:a\abandoned_wagon_20260604_noevent_focused\abandoned-wagon-focused.map `
  /OUT:a\abandoned_wagon_20260604_noevent_focused\abandoned-wagon-focused.dll `
  a\abandoned_wagon_20260604_noevent_focused\abandoned_wagon_event_20260602_wip.obj
```

The same focused compile/link command was repeated with output directories
`a\abandoned_wagon_20260604_zeroed_focused` and
`a\abandoned_wagon_20260604_zeroed_register_focused` after adding the zeroed
probe and then adding the `register` hint.

Diff commands:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00016e40 -Size 0x176 `
  -CandidatePath a\abandoned_wagon_20260604_zeroed_register_focused\abandoned-wagon-focused.dll `
  -CandidateMapPath a\abandoned_wagon_20260604_zeroed_register_focused\abandoned-wagon-focused.map `
  -CandidateSymbol "?OtRunAbandonedWagonEventBranchMergedNoEventAliasZeroed_20260604_Wip@TrailEventRunner_00416e40_20260602@@QAEXXZ" `
  -DumpHex
```

Results:

- Existing branch-merged probe rebuilt from the focused object:
  `102/374`, candidate RVA `0x00001500`.
- No-event-alias probe:
  `103/374`, candidate RVA `0x000019b0`.
- No-event-alias zeroed probe:
  `100/374`, candidate RVA `0x00001b40`.
- No-event-alias zeroed plus `register`:
  `100/374`, candidate RVA `0x00001b40`.

The lower raw residual for the zeroed probe is from focused-link address byte
coincidence, not a source-shape closure. The non-maskable residual is still
the same register-allocation blocker:

```text
0x2e, 0x2f, 0x3c, 0x40, 0x47, 0x6b, 0x89, 0xa7,
0xc7, 0xe5, 0xef, 0xf6, 0x106, 0x15d
```

Representative original:

```asm
8b f8              mov edi,eax
be 00 00 00 00     mov esi,0
85 ff              test edi,edi
8b cf              mov ecx,edi
8b f0              mov esi,eax
66 89 46 xx        mov [esi+xx],ax
8b ce              mov ecx,esi
56                 push esi
```

Representative 2026-06-04 zeroed candidate:

```asm
8b f0              mov esi,eax
bf 00 00 00 00     mov edi,0
85 f6              test esi,esi
8b ce              mov ecx,esi
8b f8              mov edi,eax
66 89 47 xx        mov [edi+xx],ax
8b cf              mov ecx,edi
57                 push edi
```

Focused-link address/mask interpretation is otherwise unchanged from the
2026-06-02 branch-merged analysis:

- `0x005`, `0x017`, `0x16e`: focused-link `__except_list` artifact bytes.
- `0x0c-0x0f`: EH handler pointer.
- Direct call operands for `operator new`, the adjustment-list constructor,
  `OtRandomBelow`, event helpers, and delete.
- Global/static/IAT operands for the found-items text, formatted-count global,
  runtime text state, journey state, dialog globals, message buffer, and
  `SendMessageA`.

The row is still not byte-identical and not mask-only-valid because the hard
bytes above encode real opcode/ModRM/register choices. No manifest, backlog,
product, or generated files were edited.

Verification notes:

- Default-disabled single-file compile passed:
  `a\abandoned_wagon_20260604_disabled_compile\abandoned_wagon_event_20260602_wip.disabled.obj`.
- A default-disabled full build to `a\abandoned_wagon_20260604_baseline`
  compiled the tree but failed before link with PowerShell/native invocation
  error `The filename or extension is too long` while calling `link.exe` from
  the full `C:\Users\mmc99\source\repos\OTWINRe` path.
