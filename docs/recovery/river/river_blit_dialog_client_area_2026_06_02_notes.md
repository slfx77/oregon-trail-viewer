# OtRiver_BlitDialogClientArea 2026-06-02 Notes

Target:

- Function: `OtRiver_BlitDialogClientArea`
- Original VA/RVA/size: `0x0040fe00` / `0x0000fe00` / `0x000000a8`
- Current manifest candidate: `?OtRiver_BlitDialogClientAreaWip2@RiverDialogClientAreaBlitter_0040fe00_Wip@@QAEXI@Z`
- Manifest was not edited.
- Build output used for this pass: `artifacts/otmatch/agent-river-blit`

Result:

- Not closed.
- Current manifest row (`Wip2`) remains raw `58/168`.
- Best current residual: raw `48/168`.
- Best current tied symbols:
  - `?OtRiver_BlitDialogClientAreaTailWip12@RiverDialogClientAreaBlitter_0040fe00_TailWip@@QAEXI@Z`
  - `?OtRiver_BlitDialogClientAreaWip12@RiverDialogClientAreaBlitter_0040fe00_Wip@@QAEXI@Z`
  - `?OtRiver_BlitDialogClientAreaWip28@RiverDialogClientAreaBlitter_0040fe00_Wip@@QAEXI@Z`

Best raw diff offsets:

`0x2, 0x3, 0x4, 0x5, 0xe, 0xf, 0x10, 0x11, 0x1a, 0x23, 0x24, 0x25, 0x26, 0x30, 0x31, 0x32, 0x33, 0x71, 0x72, 0x73, 0x74, 0x89, 0x8a, 0x8b, 0x8c, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9e, 0x9f, 0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7`

Mask legality for the best shape:

- Legal operand-only ranges already aligned: `0x02-0x05`, `0x0e-0x11`, `0x23-0x26`, `0x30-0x33`, `0x71-0x74`, `0x89-0x8c`, and the caret helper direct-call operand `0x90-0x93` (only `0x91-0x93` differ in this build).
- Not legal to mask: `0x1a` and `0x94-0xa7`.

Blocker:

The candidate is byte-identical through the caret-helper setup except for legal relocation/IAT/direct-call operands. The remaining hard mismatch is the final `GlobalUnlock` handle reload and the branch target that depends on its length.

Original tail:

```asm
8B CB              mov ecx, ebx
E8 1C 00 00 00    call OtMoveEditCaretToEnd
8B 0D ...         mov ecx, [g_trailJournalTextBufferHandle]
51                push ecx
FF 15 ...         call [GlobalUnlock]
5D 5F 5E 5B       pop ebp/edi/esi/ebx
C2 04 00          ret 4
```

Best candidate tail:

```asm
8B CB              mov ecx, ebx
E8 ...            call OtMoveEditCaretToEnd
A1 ...            mov eax, [g_trailJournalTextBufferHandle]
50                push eax
FF 15 ...         call [GlobalUnlock]
5D 5F 5E 5B       pop ebp/edi/esi/ebx
C2 04 00          ret 4
```

Because `A1 moffs32` is one byte shorter than `8B 0D moffs32`, the candidate's `je` target is `0xa0` instead of original `0xa1`. The final block is therefore instruction-shape drift, not just relocation drift.

Notes-only probes tried in this pass:

- Inline pseudo-HGLOBAL receiver (`((Handle*)global)->Unlock()` calling `GlobalUnlock(this)`): still optimized to `A1 ...; push eax`, raw `49/168`.
- Global `PTR_GlobalUnlock` call at the tail: still `A1 ...; push eax`, raw `49/168`.
- Int-returning tail (`return GlobalUnlock(global)` and pointer variants): still `A1 ...; push eax`, raw `49/168`.
- `__fastcall` free-function shape with `state` in `ecx` and `deleted_count` as the only stack argument: did preserve the `ret 4` surface, but regressed the copy/clear block (`lea esi,[ebp+eax+0]` shape) and remained `A1 ...; push eax` at the final unlock. Best fastcall probe was raw `107/168`.

All non-closing probes from this pass were removed from the WIP source; this note is the retained record.
