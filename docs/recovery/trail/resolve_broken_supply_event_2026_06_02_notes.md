# OtResolveBrokenSupplyEvent_00017190 Dossier

Target: `OtResolveBrokenSupplyEvent_00017190`

- PE/RVA/size: `Oregon32.exe`, VA `0x00417190`, RVA `0x00017190`, size `0x133` (`307` bytes, `87` instructions).
- Manifest row: `tools/otmatch/functions.vc40-real-cpp.csv`, current symbol `_OtResolveBrokenSupplyEvent_00017190_Wip`, no masks, note says prior WIP measured `293/307`.
- Exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`, comment `OtResolveBrokenSupplyEvent @ 0x17190`.
- Existing readable WIP: `src/otwin/_recovery/trail/trail_state_scaffold_semantics_wip.cpp`.
- Ghidra sources: `tools/ghidra/otwin32/output/eightysixth_graphics_decompile.c` and earlier `eightyfifth_graphics_decompile.c`.

## Semantics

Runs the generic broken wagon-part repair flow. It primes the active trail event,
formats question text `0x306`, clears the selected event choice to `-1`, shows
the prompt when there are living party members or the event dialog has one
message, optionally spends one delay day on repair choice `6` or `1`, rolls
`OtRandomBelow(100)`, reports either repair success `0x303`, spare consumed
`0x304`, or no-spare stop flag `0x305`, then shows the result text and returns
the updated supply count.

Important offsets and call shapes:

- `dialog + 0x06`: event message count.
- `g_journeyState + 0x5a`: route stop flags ORed with `shortage_flag`.
- `g_journeyState + 0xac`: river crossing type, not `0xaa`.
- Original treats `OtPrimeActiveTrailEventContext` and `OtAddTrailDelayDays` as
  event/dialog `thiscall` methods with `ECX = dialog`.
- Original calls `OtFormatGameMessageText` as a `thiscall` method on the global
  runtime object at `DAT_0043b6a0`.
- Original calls `OtCountLivingPartyMembers` as a `thiscall` method on
  `g_journeyState`.
- `SendMessageA` uses IAT `DAT_0043d5a4`, window `DAT_0043b64c`, message
  `0x477`, and buffer `DAT_0043b650`.

## WIP Artifact

Added disabled source-only WIP:

`src/otwin/_recovery/trail/resolve_broken_supply_event_20260602_wip.cpp`

The file is gated by
`OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260602_WIP`, default `0`. Ordinary
candidate builds compile an empty object for this TU and do not expose the WIP
symbol.

Best symbol:

`_OtResolveBrokenSupplyEvent_00017190_20260602_Wip`

## Validation

Baseline focused build before this file was added:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Baseline focused diff for the manifest WIP symbol:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00017190 -Size 0x133 `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateSymbol _OtResolveBrokenSupplyEvent_00017190_Wip
```

Result: `_OtResolveBrokenSupplyEvent_00017190_Wip` remained `293/307` raw
differences.

Enabled WIP build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260602_WIP=1
```

Focused disasm diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00017190 -Size 0x133 `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map `
  -CandidateSymbol _OtResolveBrokenSupplyEvent_00017190_20260602_Wip
```

Best result: `98/307` raw differences for
`_OtResolveBrokenSupplyEvent_00017190_20260602_Wip`.

Final default-disabled check:

- Normal build without
  `OTWIN_ENABLE_RESOLVE_BROKEN_SUPPLY_EVENT_20260602_WIP` succeeded.
- `otwin-match-candidates.map` contains no
  `_OtResolveBrokenSupplyEvent_00017190_20260602_Wip` symbol.
- The accepted manifest symbol `_OtResolveBrokenSupplyEvent_00017190_Wip`
  still measures `293/307` raw differences after adding the disabled TU.

Probe history:

- Existing manifest WIP: `293/307`.
- First isolated thiscall/offset probe: `283/307`.
- Label-shaped dialog-send probe: `103/307`.
- Removing the probability `register` hint: unchanged at `103/307`.
- Global `/Ow` probe: worsened to `169/307`.
- Integer dialog-address source variant: best at `98/307`.

## Legal Mask Candidates

No masks were applied. If the hard register blockers below are solved, these
offset ranges are relocation/data/call operands and are legal mask candidates:

`0x10-0x13`, `0x1a-0x1d`, `0x1f-0x22`, `0x26-0x29`,
`0x2e-0x31`, `0x33-0x36`, `0x49-0x4c`, `0x51-0x54`,
`0x61-0x64`, `0x6b-0x6e`, `0x75-0x78`, `0x83-0x86`,
`0x88-0x8b`, `0xaa-0xad`, `0xe5-0xe8`, `0xef-0xf2`,
`0xf4-0xf7`, `0xfa-0xfd`, `0xff-0x102`, `0x10f-0x112`,
`0x11a-0x11d`, `0x127-0x12a`.

## Hard Blockers

The best C++ shape is structurally close from the first prompt onward, but VC4
still assigns the dialog pointer to `EBP` and the repair probability to `BX`.
The original assigns `EBX` to the dialog pointer until the random-roll tail,
then reuses `BX` for the returned supply count, while `BP` holds the repair
probability.

Hard byte groups:

- Prologue/register setup: original `0x02-0x0e` loads `EBX` from `[esp+0x0c]`
  before saving `EDI`/`EBP` and calls through `ECX=EBX`; candidate saves all
  registers first, loads `EBP` from `[esp+0x14]`, and calls through `ECX=EBP`.
- Message-count LEAs: original offsets `0x3c-0x3e` and `0x45-0x47` use
  `lea esi,[ebx+6]`; candidate uses `lea esi,[ebp+6]`.
- Repair probability register: original offsets around `0x65`, `0x99`,
  `0xa3`, and `0xae` use `BP`; candidate uses `BX`.
- Delay-day call setup: original `0x7c-0x81` is
  `push 1; mov ecx,ebx; xor edi,edi`; candidate is
  `xor edi,edi; push 1; mov ecx,ebp`.

The remaining non-maskable drift is register allocation and one argument setup
schedule, not unresolved behavior.
