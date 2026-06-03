# OtRiver_BlitDialogClientArea 2026-05-25 Notes

Target:

- Function: `OtRiver_BlitDialogClientArea`
- Original VA/RVA/size: `0x0040fe00` / `0x0000fe00` / `0x000000a8`
- WIP file: `src/otwin/_recovery/river/river_blit_dialog_client_area_wip.cpp`
- Manifest was not edited.

2026-06-02 continuation:

- Build output: `artifacts/otmatch/agent-river-blit`
- No byte-identical or mask-only-valid candidate found.
- Best current raw residual: `48/168`
- Best current symbols:
  - `?OtRiver_BlitDialogClientAreaTailWip15@RiverDialogClientAreaBlitter_0040fe00_TailWip@@QAEXI@Z`
  - Tied with `?OtRiver_BlitDialogClientAreaWip15@RiverDialogClientAreaBlitter_0040fe00_Wip@@QAEXI@Z`
  - Tied with `?OtRiver_BlitDialogClientAreaWip31@RiverDialogClientAreaBlitter_0040fe00_Wip@@QAEXI@Z`
- Raw diff offsets:
  `0x2, 0x3, 0x4, 0x5, 0xe, 0xf, 0x10, 0x11, 0x1a, 0x23, 0x24, 0x25, 0x26, 0x30, 0x31, 0x32, 0x33, 0x71, 0x72, 0x73, 0x74, 0x89, 0x8a, 0x8b, 0x8c, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9e, 0x9f, 0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7`
- Blocker: the candidate still emits `A1 ...; push eax` for the final
  `GlobalUnlock` handle reload, while the original emits
  `8B 0D ...; push ecx`. That one-byte shorter candidate tail also keeps the
  `je` target at `0xA0` instead of the original `0xA1`, so offsets `0x1a` and
  `0x94-0xa7` are real instruction-shape drift and cannot be masked.

2026-05-25 best structural candidate:

- Symbol: `?OtRiver_BlitDialogClientAreaWip6@RiverDialogClientAreaBlitter_0040fe00_Wip@@QAEXI@Z`
- Raw residual: `49/168`
- Diff offsets: `0x2, 0x3, 0x4, 0x5, 0xe, 0xf, 0x10, 0x11, 0x1a, 0x23, 0x24, 0x25, 0x26, 0x30, 0x31, 0x32, 0x33, 0x71, 0x72, 0x73, 0x74, 0x89, 0x8a, 0x8b, 0x8c, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9e, 0x9f, 0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7`

Wip6 matches the desired `SetWindowTextA` and `SendMessageA` tail schedule through the caret helper:

```asm
6D 8B 03              mov eax,[ebx]
6F 8B 2D ...          mov ebp,[SetWindowTextA]
75 50                 push eax
76 FF D5              call ebp
78 6A 00              push 0
7A 8B 0B              mov ecx,[ebx]
7C 68 FF 7C 00 00     push 7CFFh
81 68 C5 00 00 00     push 0C5h
86 51                 push ecx
87 FF 15 ...          call [SendMessageA]
8D 8B CB              mov ecx,ebx
8F E8 ...             call OtMoveEditCaretToEnd
```

The blocker is still the final handle reload. Original reloads the global into `ecx` and lands the `je` at `0xA1`:

```asm
94 8B 0D ...          mov ecx,[g_trailJournalTextBufferHandle]
9A 51                 push ecx
9B FF 15 ...          call [GlobalUnlock]
A1 5D                 pop ebp
```

Wip6 reloads through the absolute-`eax` form, making the instruction one byte shorter and shifting the epilogue/`je` target:

```asm
94 A1 ...             mov eax,[g_trailJournalTextBufferHandle]
99 50                 push eax
9A FF 15 ...          call [GlobalUnlock]
A0 5D                 pop ebp
```

Variants tried on 2026-05-25:

| Variant | Change | Raw residual | Result |
| --- | --- | ---: | --- |
| Wip7 | `register void* unlock_handle` after caret helper | `49/168` | Still emits `A1`/`push eax`. |
| Wip8 | plain `void* unlock_handle` after caret helper | `48/168` | Still emits `A1`/`push eax`; one offset drops because of local debug/codegen noise, not closure. |
| Wip9 | split register handle declaration/assignment | `49/168` | Still emits `A1`/`push eax`. |
| Wip10 | preload `void* unlock_handle` before caret helper | `41/168` | False lead: hoists `mov esi,[global]` before `OtMoveEditCaretToEnd`, not the original post-helper `ecx` reload. |
| Wip11 | local `GlobalUnlockFn` | `49/168` | Still emits Wip6 tail shape. |
| Wip12 | register `GlobalUnlockFn` | `49/168` | Still emits Wip6 tail shape. |
| Wip13 | local handle plus local `GlobalUnlockFn` | `49/168` | Still emits Wip6 tail shape. |
| Wip14 | volatile pointer read of handle | `107/168` | Regresses intrinsic copy/clear block; reject. |
| Wip15 | `unsigned long` handle temporary | `49/168` | Still emits `A1`/`push eax`. |
| Wip16 | register `unsigned long` handle temporary | `107/168` | Regresses intrinsic copy/clear block; reject. |
| Wip17 | `int` handle temporary | `49/168` | Still emits `A1`/`push eax`. |
| Wip18 | register `int` handle temporary | `49/168` | Still emits `A1`/`push eax`. |

Conclusion:

No byte-closed no-ASM candidate was found. Wip6 is still the best semantically acceptable schedule; Wip10 has the lowest raw residual but is structurally wrong because it moves the final global handle load before the caret helper and uses `esi`.
