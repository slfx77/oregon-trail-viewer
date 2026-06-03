# OtRiver_BlitDialogClientArea 2026-06-03 Notes

Target:

- Function: `OtRiver_BlitDialogClientArea`
- Original VA/RVA/size: `0x0040fe00` / `0x0000fe00` / `0x000000a8`
- New default-disabled probe TU:
  `src/otwin/_recovery/river/river_blit_dialog_client_area_20260603_wip.cpp`
- Worker pass did not edit the manifest or product sources.

Result:

- Found a promotable no-ASM semantic shape.
- Closing probe symbol:
  `?Wip1@RBDCA_20260603_Wip@@QAEXI@Z`
- Candidate RVA in enabled artifact: `0x00046a70`
- Enabled artifact:
  `rb3/otwin-match-candidates.dll`
- Enabled map:
  `rb3/otwin-match-candidates.map`
- Temporary mask-validation manifest:
  `rb3/functions.river-blit-mask-probe.csv`

Build/compare commands:

- Default-disabled sanity build used short output dir `rd3` because the current
  shared tree's long artifact paths exceed VC4 link command-line limits:
  `build-match-candidates.ps1 ... -OutputDirectory rd3`.
- Enabled probe build:
  `build-match-candidates.ps1 ... -OutputDirectory rb3 -ExtraCompileFlags /DOT_RIVER_BLIT_DIALOG_CLIENT_AREA_20260603_ENABLE=1`.
- Raw symbol diff:
  `diff-symbol-disasm.ps1 ... -CandidatePath rb3/otwin-match-candidates.dll -CandidateSymbol "?Wip1@RBDCA_20260603_Wip@@QAEXI@Z"`.
- Temporary masked manifest summary did not report
  `OtRiver_BlitDialogClientArea`. Overall count was `172/856` failures in the
  enabled artifact, but that count is not comparable to the default `171/856`
  because enabling the extra probe changes unrelated layout-sensitive rows
  (`write_char`, EH slices, and other active WIP rows).

Raw diff:

- Raw residual: `35/168`.
- Raw diff offsets:
  `0x2, 0x3, 0x4, 0x5, 0xe, 0xf, 0x10, 0x11, 0x23, 0x24, 0x25, 0x26, 0x30, 0x31, 0x32, 0x33, 0x71, 0x72, 0x73, 0x74, 0x89, 0x8a, 0x8b, 0x8c, 0x91, 0x92, 0x93, 0x96, 0x97, 0x98, 0x99, 0x9d, 0x9e, 0x9f, 0xa0`.

Proposed legal mask ranges:

- CSV mask: `2-5 14-17 35-38 48-51 113-116 137-140 144-147 150-153 157-160`.
- Hex ranges:
  `0x02-0x05`, `0x0e-0x11`, `0x23-0x26`, `0x30-0x33`,
  `0x71-0x74`, `0x89-0x8c`, `0x90-0x93`, `0x96-0x99`,
  `0x9d-0xa0`.
- Justification:
  - `0x02-0x05` and `0x96-0x99`: relocated global handle
    `g_trailJournalTextBufferHandle_0040fe00_wip`.
  - `0x0e-0x11`: `GlobalLock` IAT operand.
  - `0x23-0x26`: `GetWindowTextLengthA` IAT operand.
  - `0x30-0x33`: `GetWindowTextA` IAT operand.
  - `0x71-0x74`: `SetWindowTextA` IAT operand loaded into `ebp`.
  - `0x89-0x8c`: `SendMessageA` IAT operand.
  - `0x90-0x93`: direct rel32 call to
    `OtMoveEditCaretToEndAlt19_0040feb0_37pct`; only bytes `0x91-0x93`
    differed in this layout, but the full operand should be masked.
  - `0x9d-0xa0`: `GlobalUnlock` IAT operand.

Source body to promote:

- Promote the `RBDCA_20260603_Wip::Wip1` source shape.
- Keep the direct imported calls to `GlobalLock`, `GetWindowTextLengthA`,
  `GetWindowTextA`, `SetWindowTextA`, `SendMessageA`, and `GlobalUnlock`.
- Preserve the `shifted_text` and `retained_count` locals, and use the direct
  `SendMessageA(window, 0x00c5, 0x7cff, 0)` call. The previous function-pointer
  `SendMessageA` shapes fixed the middle block but regressed the final
  `GlobalUnlock` reload to the shorter `A1 ...; push eax` form.
- Preserve the existing caret helper call through
  `EditCaretState_0040feb0_37pct::OtMoveEditCaretToEndAlt19_0040feb0_37pct`.

Instruction-shape check:

- The closing disassembly matches the original prologue, lock/test branch,
  window text length/read calls, `rep movs` compaction, `rep stos` clearing,
  `SetWindowTextA` cached in `ebp`, direct `SendMessageA`, caret helper call,
  and final `mov ecx,[global]; push ecx; call [GlobalUnlock]` tail.
- No opcode, register, branch-target, stack-layout, or instruction-length
  mismatches remain outside the proposed relocation/IAT/direct-call masks.

## Main-agent promotion

Promoted the closing shape into
`src/otwin/river/river_dialog_device_context.cpp` as:

`?OtRiver_BlitDialogClientArea_0040fe00_RealCpp@RiverDialogDeviceContext_0040fb70@@QAEXI@Z`

The product-source diff in `artifacts/otmatch/p170b` measures `36/168`, with
the same legal address-only mask:
`2-5 14-17 35-38 48-51 113-116 137-140 144-147 150-153 157-160`.
The extra byte versus the worker probe is the first byte of the same direct
caret-helper `rel32` operand, so the full operand is masked.

After re-anchoring the layout-sensitive `write_char` and
`OtMfcSehUnwindFunclet_00422080` rows, the full manifest verification reports
`686/856` matches and `170/856` remaining WIP failures.
