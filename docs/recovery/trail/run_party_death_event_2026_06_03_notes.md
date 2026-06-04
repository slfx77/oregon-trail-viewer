# OtRunPartyDeathEvent WIP - 2026-06-03

Target: `OtRunPartyDeathEvent_000168d0`, `Oregon32.exe` RVA
`0x000168d0`, VA `0x004168d0`, size `0x1c3` bytes.

Manifest row: `tools/otmatch/functions.vc40-real-cpp.csv` currently points at
`_OtRunPartyDeathEvent_000168d0_Wip` with no mask. The row notes the
2026-05-21 scaffold-drain residual `449/451`.

## Dossier

Tracked sources checked:

- Manifest row: WIP semantic conversion, no accepted mask.
- Current accepted WIP symbol:
  `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`.
- Exact bytes:
  `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`.
- Ghidra decompile:
  `tools/ghidra/otwin32/output/onehundredsecond_graphics_decompile.c`.
- Product trail context:
  `src/otwin/trail/event_handlers.cpp`.
- Related event recovery context:
  `src/otwin/_recovery/trail/abandoned_wagon_event_20260602_wip.cpp` and
  `docs/recovery/trail/abandoned_wagon_event_2026_06_02_notes.md`.

Ghidra/decompiled behavior:

- The original is a `TrailEventRunner` method using `this` in `ECX`; it keeps
  `this` in `EBX` and reads `message_count` at offset `+6`.
- It scans the five pending grouped party-death flags at
  `this+0x2a..0x3a` in reverse member order, collecting pointers to
  `g_journeyState->party_member_names[member][0]` into a stack buffer.
- When one or more flags are set, it formats one of five drowned-member
  sentences through imported `wsprintfA`.
- It copies the formatted sentence into the primary trail-event text buffer
  and copies the empty string into the follow-up text buffer. The original
  emits inline `strcpy`-style `repne scas` plus `rep movs` sequences.
- It clears all five grouped death flags, primes the active trail-event
  context, adds one delay day, posts
  `SendMessageA(g_trailEventDialogWindow, 0x477, message_count,
  g_trailEventMessageBuffer)` when the living-party count is positive or
  `message_count == 1`, and sets the follow-up no-food event flag at
  `g_noFoodEvent + 0x2a`.

## WIP Artifact

Source: `src/otwin/_recovery/trail/run_party_death_event_20260603_wip.cpp`.

The TU is default-disabled:
`OTWIN_ENABLE_RUN_PARTY_DEATH_EVENT_20260603_WIP` defaults to `0`.

Readable probes currently present:

- `TrailEventRunner_004168d0_20260603::OtRunPartyDeathEventStackAlias_20260603_Wip`.
- `TrailEventRunner_004168d0_20260603::OtRunPartyDeathEventIndexed_20260603_Wip`.

## Validation

Baseline before adding this TU:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40-run-party-death-baseline -DefaultOptimization /Od -SemanticOptimization /O1
```

Result: build succeeded with existing warnings from generated line-number
limits and unrelated recovery WIP files.

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalDllPath "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL" -CandidatePath artifacts\otmatch\vc40-run-party-death-baseline\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\vc40-run-party-death-baseline\otwin-match-candidates.map -CandidateLcmtPath artifacts\otmatch\vc40-run-party-death-baseline\otwin-match-candidates-lcmt.dll -CandidateLcmtMapPath artifacts\otmatch\vc40-run-party-death-baseline\otwin-match-candidates-lcmt.map -CandidateDllcrtPath artifacts\otmatch\vc40-run-party-death-baseline\otwin-match-candidates-dllcrt.dll -CandidateDllcrtMapPath artifacts\otmatch\vc40-run-party-death-baseline\otwin-match-candidates-dllcrt.map -SummaryOnly -AllowMismatches
```

Result: `683` match, `173` mismatch. This target remains one of the deliberate
WIP semantic conversion mismatches.

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000168d0 -Size 0x1c3 -CandidatePath artifacts\otmatch\vc40-run-party-death-baseline\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\vc40-run-party-death-baseline\otwin-match-candidates.map -CandidateSymbol _OtRunPartyDeathEvent_000168d0_Wip -DumpHex
```

Result: `_OtRunPartyDeathEvent_000168d0_Wip` is still `449/451`, candidate
RVA `0x0004e060`.

## Current Status

Continuation pass kept the source default-disabled and did not change the
manifest row.

Best candidate:

- Symbol:
  `?OtRunPartyDeathEventStackAlias_20260603_Wip@TrailEventRunner_004168d0_20260603@@QAEXXZ`.
- Linked candidate RVA: unavailable. `a\rpde1\base` compiled through the
  default-disabled TU but failed the full link with `LINK : fatal error
  LNK1141`; `a\rpde1\enabled0` compiled the enabled TU but failed before link
  with the command-line filename/extension length error. Single-TU VC4 object
  comparison was used for the WIP symbols.
- Object artifact:
  `a\rpde1\finaltu\run_party_death_event.obj`.
- Object-level raw residual against the original bytes: `77/451`. The legal
  relocation/IAT/direct-call/table operands account for all but `7` hard bytes.
- Mask-closed: no.

Additional clear-block probes:

| Probe artifact | Source shape | Best residual |
| --- | --- | --- |
| `a\rpde1\directclear` | Direct `party_member_death_pending[i] = 0` stores | `415/451` |
| `a\rpde1\regclear` | `register` zero and pointer locals | `77/451` |
| `a\rpde1\orderclear` | Pointer local declared before zero local | `77/451` |
| `a\rpde1\rawbase` | Raw `char*` base plus casted stores | `77/451` |
| `a\rpde1\ptrconst` | Pointer local plus literal zero stores | `77/451` |
| `a\rpde1\preclearptr` | Clear pointer predeclared before `strcpy` blocks | `419/451` |
| `a\rpde1\voidptr` | Opaque `void*` base plus casted stores | `77/451` |

The direct-store probe gets the desired `xor eax` family for the clear value,
but it also changes earlier allocation/prologue shape and loses the aligned
prefix. The other non-regressing probes all keep the same hard seven-byte
clear-block drift as the original `StackAlias` source.

Legal would-be mask ranges, in candidate byte offsets, are relocation/IAT,
jump-table, or direct-call operands only:

- `0x2a-0x2d`: `g_journeyState` absolute address.
- `0x52-0x55`: VC4 switch jump-table address.
- `0x60-0x63`, `0x82-0x85`, `0xa6-0xa9`, `0xcf-0xd2`,
  `0xfd-0x100`: drowned-text format string addresses.
- `0x67-0x6a`, `0x89-0x8c`, `0xad-0xb0`, `0xd6-0xd9`,
  `0x104-0x107`: `wsprintfA` IAT operands.
- `0x124-0x127`, `0x132-0x135`, `0x14b-0x14e`: primary text,
  empty-string, and follow-up text addresses.
- `0x16e-0x171`, `0x177-0x17a`, `0x182-0x185`: direct calls to
  event-prime, add-delay, and living-party-count helpers.
- `0x17d-0x180`, `0x193-0x196`, `0x19f-0x1a2`, `0x1b1-0x1b4`:
  `g_journeyState`, message-buffer, dialog-window, and no-food-event globals.
- `0x1ac-0x1af`: `SendMessageA` IAT operand.

Hard blocker:

- Clear-block register allocation at `0x159`, `0x15c`, `0x15e`, `0x160`,
  `0x163`, `0x166`, `0x169`.
- Original:
  `lea ecx,[ebx+2a]; xor eax,eax; mov [ecx],eax; mov [ecx+4],eax; ...`
- Candidate:
  `lea eax,[ebx+2a]; xor ecx,ecx; mov [eax],ecx; mov [eax+4],ecx; ...`
- This is opcode/register-encoding drift, not relocation/IAT/direct-call
  drift, so it is not maskable.

Exact hard-byte window:

```text
orig 0x158: 8d 4b 2a 33 c0 89 01 89 41 04 89 41 08 89 41 0c 89 41 10
cand 0x158: 8d 43 2a 33 c9 89 08 89 48 04 89 48 08 89 48 0c 89 48 10
```
