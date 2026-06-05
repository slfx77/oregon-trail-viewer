# OtWriteGraveRecordToIni 0x004120b0 2026-06-04 Notes

- Target: `OtWriteGraveRecordToIni_000120b0`, Oregon32.exe VA `0x004120b0`, RVA `0x000120b0`, size `0x16c`.
- Manifest row still points at `_OtWriteGraveRecordToIni_000120b0_Wip`; no manifest, backlog, scaffold, product source, or build-script edits were made.
- Owned WIP TU remains default-disabled behind `OTWIN_ENABLE_WRITE_GRAVE_RECORD_TO_INI_20260603_WIP`.
- Updated WIP candidate symbol:
  `?OtWriteGraveRecordToIni_20260603_CandidateA@GraveRecord_004120b0_20260603@@QAEXPBD@Z`.

## Baseline

- Initial `git status --short --branch` showed a heavily dirty shared tree, including manifest/build-script edits and unrelated recovery WIPs. I treated those as another worker's baseline.
- Default build from `O:\` to `a\write_grave_20260604_worker\base` failed at the shared final link with:
  `LINK : fatal error LNK1141: failure during build of exports file`.
- Because the checkout cannot currently produce a full candidate DLL, focused one-object DLL probes below are code-shape probes only. Their unresolved external address bytes are artificial and are not acceptance artifacts.

## Focused Build

- Compile command shape:
  `C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /DOTWIN_ENABLE_WRITE_GRAVE_RECORD_TO_INI_20260603_WIP=1`.
- Link command shape:
  `C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /FORCE:UNRESOLVED /INCLUDE:<candidate-symbol>`.
- Final focused artifact after carrying the improvement into the owned WIP TU:
  - DLL: `a\write_grave_20260604_worker\p3\candidate.dll`
  - MAP: `a\write_grave_20260604_worker\p3\candidate.map`
  - OBJ: `a\write_grave_20260604_worker\p3\write_grave.obj`
  - Diff: `a\write_grave_20260604_worker\p3\candidateA_after_diff.txt`
  - Disasm: `a\write_grave_20260604_worker\p3\candidateA_after_disasm.txt`

## Result

- CandidateA before this pass reproduced the prior focused residual: `117 / 364`.
- The retained source change is one allocator hint: make `epitaph_destination` the second `register` local after `write_ini`.
- CandidateA after the change measures `109 / 364` in the focused artifact.
- The useful byte movement is the `esi`/`edi` role swap:
  - `this + 0x17` now stays in `edi`.
  - `strncpy` now pushes `edi`.
  - `WritePrivateProfileStringA` now stays in `esi`.
  - Final epitaph write now pushes `edi` and calls `esi`.

## Rejected Probes

Scratch-only variants in `a\write_grave_20260604_worker\probe.cpp`:

| Variant | Focused diff | Note |
| --- | ---: | --- |
| `20260604_RegWriterThenEpitaph` | `109 / 364` | Retained as CandidateA declaration-order change. |
| `20260604_RegEpitaphThenWriter` | `117 / 364` | Same register roles as old CandidateA. |
| `20260604_RegEpitaphOnly` | `116 / 364` | One-byte movement, still wrong writer/epitaph roles. |
| `20260604_RegWriterEpitaphFormat` | `109 / 364` | Same as retained shape; no extra benefit. |
| `20260604_RegWriterEqBranch` | `337 / 364` | Regressed branch/body scheduling. |
| `20260604_RegWriterSelfZero` | `109 / 364` | Did not change `test ax,ax` to `cmp ax,cx`. |
| `20260604_RegWriterCallAssign` | `109 / 364` | Did not move the first `wsprintfA` pointer load after the numeric push. |
| `20260604_RegWriterBufferPtrs` | `109 / 364` | Did not improve local-buffer `lea` scheduling. |

## Remaining Blockers

No byte-identical or mask-only-valid candidate was found.

- `0x23-0x24`: original emits `cmp ax,cx` after `xor cx,cx`; CandidateA still emits `test ax,ax`. This is opcode/register drift and cannot be masked.
- `0x9c-0xa2`: original pushes the first `wsprintfA` numeric argument before loading the function pointer into `ebp`; CandidateA loads `ebp` first, then pushes. This is instruction scheduling drift and cannot be masked.
- Around `0xac`, `0xb8`, `0xc0-0xdd`, and later format/write sequences, CandidateA still uses different stack-buffer `lea` registers and argument setup order. Address operands in the same regions would be maskable only after the instruction/register shape matches.
- Focused direct-call/IAT/global/string address bytes are not meaningful in the forced-link artifact. No legal mask range is proposed because the remaining residual is not limited to relocation/IAT/direct-call/address operands.

