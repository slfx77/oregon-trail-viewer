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

Readable candidate currently present:

- `TrailEventRunner_004168d0_20260603::OtRunPartyDeathEventStackAlias_20260603_Wip`.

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

## Product Promotion

2026-06-04 continuation promoted the byte-closed source into
`src/otwin/trail/party_death_event_20260604.cpp` and updated the manifest row
to product symbol
`?OtRunPartyDeathEvent_20260604_RealCpp@TrailEventRunner_004168d0_20260604@@QAEXXZ`.

Product verification artifact:

```text
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\partydeath_promote_probe1 -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000168d0 -Size 0x1c3 -CandidatePath a\partydeath_promote_probe1\otwin-match-candidates.dll -CandidateMapPath a\partydeath_promote_probe1\otwin-match-candidates.map -CandidateSymbol "?OtRunPartyDeathEvent_20260604_RealCpp@TrailEventRunner_004168d0_20260604@@QAEXXZ" -DumpHex
```

Product diff result:

```text
Original RVA:  0x000168d0
Candidate RVA: 0x0005bed0
Size:          451 bytes
Differences:   87 / 451
```

All product differences are legal address operands. The accepted decimal mask
is:

```text
42-45 82-85 96-99 103-106 130-133 137-140 166-169 173-176 207-210 214-217 253-256 260-263 292-295 306-309 331-334 366-369 375-378 381-384 386-389 403-406 415-418 428-431 433-436
```

Full manifest verification against `a\partydeath_promote_probe1` initially
reported `701` matches and `155` mismatches because adding the product TU
shifted the known hardcoded CRT/MFC anchor rows. Re-anchoring updated
`write_char` to `0x00073d50` and `OtMfcSehUnwindFunclet_00422080` to
`0x0006b450`; the known missing EH-thunk rows remained unchanged. The rerun
reported `703` matches and `153` mismatches, with
`OtRunPartyDeathEvent_000168d0` removed from the failure list.

## Accepted WIP Candidate

Accepted WIP candidate:

- Symbol:
  `?OtRunPartyDeathEventStackAlias_20260603_Wip@TrailEventRunner_004168d0_20260603@@QAEXXZ`.
- Standalone linked candidate RVA: `0x00001010`.
- Standalone artifacts:
  `a\partydeath_codex_20260604_standalone\partydeath.dll`,
  `a\partydeath_codex_20260604_standalone\partydeath.map`, and
  `a\partydeath_codex_20260604_standalone\run_party_death_event.obj`.
- Raw residual against the original bytes: `85/451`.
- Mask-closed: yes. All raw byte differences are legal relocation, IAT,
  direct-call, or switch jump-table operands.
- Source-shape closure: replacing the manual five-store clear block with VC4
  intrinsic `memset(party_member_death_pending, 0,
  sizeof(party_member_death_pending))` emits the original clear block:
  `lea ecx,[ebx+2a]; xor eax,eax; mov [ecx],eax; ...`.

Standalone verification:

```text
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_RUN_PARTY_DEATH_EVENT_20260603_WIP=1 /Foa\partydeath_codex_20260604_standalone\run_party_death_event.obj src\otwin\_recovery\trail\run_party_death_event_20260603_wip.cpp
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /Foa\partydeath_codex_20260604_standalone\partydeath_stubs.obj a\partydeath_codex_20260604_standalone\partydeath_stubs.cpp
C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF /DEBUG /MAP:a\partydeath_codex_20260604_standalone\partydeath.map /PDB:a\partydeath_codex_20260604_standalone\partydeath.pdb /OUT:a\partydeath_codex_20260604_standalone\partydeath.dll a\partydeath_codex_20260604_standalone\run_party_death_event.obj a\partydeath_codex_20260604_standalone\partydeath_stubs.obj user32.lib
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x000168d0 -Size 0x1c3 -CandidatePath a\partydeath_codex_20260604_standalone\partydeath.dll -CandidateMapPath a\partydeath_codex_20260604_standalone\partydeath.map -CandidateSymbol "?OtRunPartyDeathEventStackAlias_20260603_Wip@TrailEventRunner_004168d0_20260603@@QAEXXZ"
```

Result:

```text
Original RVA:  0x000168d0
Candidate RVA: 0x00001010
Size:          451 bytes
Differences:   85 / 451
All diff offsets: 0x2a, 0x2b, 0x2c, 0x2d, 0x52, 0x53, 0x54, 0x55, 0x60, 0x61, 0x62, 0x63, 0x67, 0x68, 0x69, 0x6a, 0x82, 0x83, 0x84, 0x85, 0x89, 0x8a, 0x8b, 0x8c, 0xa6, 0xa7, 0xa8, 0xa9, 0xad, 0xae, 0xaf, 0xb0, 0xcf, 0xd0, 0xd1, 0xd2, 0xd6, 0xd7, 0xd8, 0xd9, 0xfd, 0xfe, 0xff, 0x100, 0x104, 0x105, 0x106, 0x107, 0x124, 0x125, 0x126, 0x127, 0x132, 0x133, 0x134, 0x135, 0x14b, 0x14c, 0x14d, 0x14e, 0x16f, 0x177, 0x178, 0x17d, 0x17e, 0x17f, 0x180, 0x182, 0x183, 0x193, 0x194, 0x195, 0x196, 0x19f, 0x1a0, 0x1a1, 0x1a2, 0x1ac, 0x1ad, 0x1ae, 0x1af, 0x1b1, 0x1b2, 0x1b3, 0x1b4
```

The full candidate build with this TU default-disabled compiled all source
files but still failed at final link with the pre-existing `LINK : fatal error
LNK1141: failure during build of exports file`, so full manifest verification
was not available in this pass.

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

Legal mask ranges, in candidate byte offsets, are relocation/IAT, jump-table,
or direct-call operands only:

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

Clear-block closure window:

```text
orig 0x158: 8d 4b 2a 33 c0 89 01 89 41 04 89 41 08 89 41 0c 89 41 10
cand 0x158: 8d 4b 2a 33 c0 89 01 89 41 04 89 41 08 89 41 0c 89 41 10
```
