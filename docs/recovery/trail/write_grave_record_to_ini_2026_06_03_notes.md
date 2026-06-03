# OtWriteGraveRecordToIni 0x004120b0 Probe Notes

- Target: `OtWriteGraveRecordToIni_000120b0`, Oregon32.exe VA `0x004120b0`, RVA `0x000120b0`, size `0x16c`.
- Manifest row remains `_OtWriteGraveRecordToIni_000120b0_Wip`; no manifest/backlog/scaffold/product TU edits were made.
- New WIP source: `src/otwin/_recovery/trail/write_grave_record_to_ini_20260603_wip.cpp`, default-disabled behind `OTWIN_ENABLE_WRITE_GRAVE_RECORD_TO_INI_20260603_WIP`.

## Baseline And Builds

- Initial `git status --short --branch` showed a heavily dirty shared tree, including manifest/backlog edits and many unrelated 2026-06-03 WIP files. I treated those as baseline.
- Refreshed the 2026-06-02 WIP candidate with:
  `-OutputDirectory a\wgri0 -ExtraCompileFlags /DOTWIN_ENABLE_WRITE_GRAVE_RECORD_TO_INI_20260602_WIP=1`.
- Built the new 2026-06-03 multi-variant probe with:
  `-OutputDirectory a\wgri1 -ExtraCompileFlags /DOTWIN_ENABLE_WRITE_GRAVE_RECORD_TO_INI_20260603_WIP=1`.
- Built the same probe with backend flag `/d2norecy` in `a\wgri2`; no byte movement resulted.
- Trimmed the WIP TU to the best candidate and rebuilt:
  `-OutputDirectory a\wgri3 -ExtraCompileFlags /DOTWIN_ENABLE_WRITE_GRAVE_RECORD_TO_INI_20260603_WIP=1`.

## Best Candidate

- Symbol:
  `?OtWriteGraveRecordToIni_20260603_CandidateA@GraveRecord_004120b0_20260603@@QAEXPBD@Z`
- Artifact: `a\wgri3\otwin-match-candidates.dll`
- Candidate RVA: `0x00069c00`
- Raw focused diff: `118 / 364`.
- Raw diff offsets:
  `0x4, 0x5, 0x6, 0x7, 0x1a, 0x1b, 0x1c, 0x1d, 0x23, 0x24, 0x36, 0x37, 0x38, 0x39, 0x47, 0x48, 0x49, 0x4a, 0x5d, 0x5e, 0x5f, 0x60, 0x85, 0x8c, 0x8e, 0x8f, 0x90, 0x9c, 0x9d, 0x9e, 0x9f, 0xa0, 0xa1, 0xa2, 0xa4, 0xa5, 0xa6, 0xa7, 0xac, 0xb8, 0xb9, 0xba, 0xbb, 0xbc, 0xc0, 0xc3, 0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xcb, 0xcc, 0xcd, 0xce, 0xcf, 0xd0, 0xd1, 0xd2, 0xd3, 0xd4, 0xd5, 0xd7, 0xd9, 0xda, 0xdb, 0xdc, 0xdd, 0xdf, 0xe5, 0xea, 0xeb, 0xec, 0xed, 0xee, 0xfe, 0xff, 0x100, 0x101, 0x105, 0x106, 0x107, 0x108, 0x10b, 0x116, 0x117, 0x118, 0x119, 0x12a, 0x12b, 0x12c, 0x12d, 0x131, 0x132, 0x133, 0x134, 0x13a, 0x13d, 0x13e, 0x13f, 0x140, 0x148, 0x149, 0x14a, 0x14b, 0x14e, 0x150, 0x151, 0x152, 0x153, 0x159, 0x15b, 0x15c, 0x15d, 0x15e, 0x161`.

## Attempts

- Reworked the landmark-history zero test through an explicit `landmark_count` local and opposite comparison spelling. VC4 still emitted `test ax,ax`; original is `cmp ax,cx` after `xor cx,cx`.
- Tried preserving the epitaph destination as an explicit pointer and as a `register` pointer. VC4 still chose `esi` for the epitaph destination; original keeps it in `edi`.
- Tried declaration-order and register-pressure variants around `wsprintfA` and `WritePrivateProfileStringA`; all built variants landed on the same `118/364` byte set.
- Tried `/d2norecy` as a focused backend scheduling probe; it did not change the target bytes.

## Non-Maskable Blockers

- `0x23-0x24`: original has `66 3b c1` (`cmp ax,cx`), candidate has `66 85 c0` (`test ax,ax`). This is opcode/register drift, not an address operand.
- `0x85` and `0x8c`: original materializes `this + 0x17` in `edi` and pushes `edi` for `strncpy`; candidate materializes it in `esi` and pushes `esi`. This is register allocation drift.
- `0x9c-0xa2`: original pushes the first `wsprintfA` numeric argument before loading the function pointer into `ebp`; candidate loads `ebp` first, then pushes. This is instruction scheduling drift.
- `0xc0-0xdf` and following INI writes: original keeps `WritePrivateProfileStringA` in `esi`, while the candidate keeps it in `edi` and schedules local-buffer `lea` instructions differently. The address operands mixed into this region would be maskable only after the register/scheduler shape matches.
- Final epitaph write at `0x159`: original pushes `edi`, candidate pushes `esi`; this is the same preserved-epitaph-pointer register drift and cannot be masked.

No legal mask set is proposed for this WIP because the remaining residuals are not limited to address/import/direct-call operands.
