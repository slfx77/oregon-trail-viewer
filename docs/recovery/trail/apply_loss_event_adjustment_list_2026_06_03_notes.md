# OtApplyLossEventAdjustmentList_0001a660 WIP status, 2026-06-03

## Scope

- Original: `Oregon32.exe` VA `0x0041a660`, RVA `0x0001a660`,
  size `0x00000300`.
- Manifest row remains unchanged:
  `_OtApplyLossEventAdjustmentList_0001a660_Wip`.
- Isolated source file:
  `src/otwin/_recovery/trail/apply_loss_event_adjustment_list_20260603_wip.cpp`.
- Guard:
  `/DOTWIN_ENABLE_APPLY_LOSS_EVENT_ADJUSTMENT_LIST_20260603_WIP=1`.

## Baseline

Default dirty-tree build in short artifact path `a\aleal1` completed. The
manifest-selected shared WIP symbol still measures:

- Candidate symbol: `_OtApplyLossEventAdjustmentList_0001a660_Wip`
- Candidate RVA: `0x0005f5f0`
- Raw residual: `743/768`

That WIP compiles as a `__cdecl` function and takes the adjustment-list pointer
from the stack, while the original uses `ecx` as the adjustment-list object.
It also carries a trail-state field layout that puts food before wagon parts;
the original order at this function is wheels `0x9e`, axles `0xa0`, tongues
`0xa2`, food whole `0xa4`, and food fraction `0xa6`.

## Best candidate in this pass

- Candidate symbol:
  `?OtApplyLossEventAdjustmentList_0041a660_20260603_Wip@LossEventAdjustmentListApplier_0041a660@@QAEXXZ`
- Candidate RVA in the define-enabled build: `0x00052d30`.
- Raw residual: `580/768`.
- Mask-closed: no.

This candidate is a thiscall-style adjustment-list method with corrected
trail-state offsets and inline shortage/food/casualty logic. It matches the
original clamp prefix through offset `0x00a8` except for absolute global
operands:

- Hex ranges: `0x02-0x05`, `0x19-0x1c`, `0x2f-0x32`,
  `0x45-0x48`, `0x5b-0x5e`, `0x71-0x74`, `0x87-0x8a`,
  `0x8d-0x90`.
- Decimal ranges: `2-5`, `25-28`, `47-50`, `69-72`, `91-94`,
  `113-116`, `135-138`, `141-144`.
- Justification: each range is the 4-byte absolute operand of a `mov` from
  the candidate `g_journeyState_0041a660` data symbol, corresponding to the
  original `0x00439d58` journey-state global. These are legal address masks,
  but they are only a prefix and do not close the row.

## Non-maskable blockers

Non-maskable structural drift starts at offset `0x00a9`, the first shortage
flag block.

Original schedule:

```asm
mov eax,[g_journeyState]
mov esi,[g_journeyState]
mov dx,[eax+0x96]
add eax,0x96
sub dx,[ecx]
lea ebp,[esi+0x5a]
mov bx,[ebp]
mov di,bx
and di,1
...
xor bl,1
mov [ebp],bx
...
dec dx
mov [eax],dx
```

Best candidate schedule:

```asm
mov ebp,[g_journeyState]
mov edi,[g_journeyState]
mov bx,[ebp+0x96]
add ebp,0x96
sub bx,[ecx]
lea eax,[edi+0x5a]
mov dx,[eax]
mov si,dx
and si,1
...
xor dl,1
mov [eax],dx
...
dec bx
mov [ebp],bx
```

The same kind of register-role drift repeats through the wheel, axle, and
tongue shortage blocks. The food branch is closer after reversing the source
condition, but still differs in branch span, register allocation, and reload
schedule. The casualty loops also differ: the original uses `si`/`di` and
computes `[ecx+eax*2]` directly; the candidate keeps the loop index in `di`
for the first loop, materializes an extra scaled offset in `edx`, and uses a
different dead-state register. These are opcode, register, layout, and
branch-distance differences, not address/import/direct-call operands, so they
are not maskable.

## Verification commands used

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\aleal1 -DefaultOptimization /Od -SemanticOptimization /O1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0001a660 -Size 0x300 -CandidatePath a\aleal1\otwin-match-candidates.dll -CandidateMapPath a\aleal1\otwin-match-candidates.map -CandidateSymbol _OtApplyLossEventAdjustmentList_0001a660_Wip -DumpHex
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0001a660 -Size 0x300 -CandidatePath a\aleal1\otwin-match-candidates.dll -CandidateMapPath a\aleal1\otwin-match-candidates.map -CandidateSymbol _OtApplyLossEventAdjustmentList_0001a660_Wip
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\aleal1 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_APPLY_LOSS_EVENT_ADJUSTMENT_LIST_20260603_WIP=1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0001a660 -Size 0x300 -CandidatePath a\aleal1\otwin-match-candidates.dll -CandidateMapPath a\aleal1\otwin-match-candidates.map -CandidateSymbol "?OtApplyLossEventAdjustmentList_0041a660_20260603_Wip@LossEventAdjustmentListApplier_0041a660@@QAEXXZ" -DumpHex
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0001a660 -Size 0x300 -CandidatePath a\aleal1\otwin-match-candidates.dll -CandidateMapPath a\aleal1\otwin-match-candidates.map -CandidateSymbol "?OtApplyLossEventAdjustmentList_0041a660_20260603_Wip@LossEventAdjustmentListApplier_0041a660@@QAEXXZ"
```

## 2026-06-04 agent2 continuation

Scratch directory: `a\apply_loss_20260604_agent2`.

The candidate remains default-disabled behind
`OTWIN_ENABLE_APPLY_LOSS_EVENT_ADJUSTMENT_LIST_20260603_WIP`. This pass only
edited the isolated WIP TU and these notes. The manifest, backlog, generated
scaffold, and product files were left untouched.

### Retained source-shape change

The retained probe block-scopes the two party-member loops, keeps the dead-state
constant and loop index as `register` locals, and introduces an explicit
`member_slot = (short)(member_index - 8)` temporary for the state-array offset.
This improves the tail from the previous thiscall WIP residual without changing
the semantic surface.

### Best candidate after this pass

- Candidate symbol:
  `?OtApplyLossEventAdjustmentList_0041a660_20260603_Wip@LossEventAdjustmentListApplier_0041a660@@QAEXXZ`
- Candidate RVA in `a\apply_loss_20260604_agent2`: `0x00053500`.
- Object text length: `0x2f9`.
- Raw residual: `570/768`.
- Mask-closed: no.

Focused byte-diff header:

```text
Original RVA:  0x0001a660
Candidate RVA: 0x00053500
Size:          768 bytes
Differences:   570 / 768
```

The legal maskable prefix remains the absolute `g_journeyState_0041a660`
operand ranges already identified:

- Hex ranges: `0x02-0x05`, `0x19-0x1c`, `0x2f-0x32`,
  `0x45-0x48`, `0x5b-0x5e`, `0x71-0x74`, `0x87-0x8a`,
  `0x8d-0x90`.
- Decimal ranges: `2-5`, `25-28`, `47-50`, `69-72`, `91-94`,
  `113-116`, `135-138`, `141-144`.

All remaining residual bytes are not legal masks. The first non-maskable diff
still begins at `0x00a9`, where the first shortage block chooses different
register roles from the original.

### Residual blockers

The first shortage block still has structural register drift. Original roles are
`eax=count`, `esi=journey`, `dx=value`, `ebp=&flags`, `bx=flags`, and `di=mask`.
The retained candidate still chooses `ebp=count`, `edi=journey`, `bx=value`,
`eax=&flags`, `dx=flags`, and `si=mask`. The wheel, axle, and tongue shortage
blocks repeat the same issue.

The food branch is still non-target in branch direction/span and arithmetic
register selection. In particular, the candidate uses `cmp ax,si` and a short
`jg` shape where the original uses `cmp di,ax` and `jl`, then the cap test
materializes the sum through different registers.

The retained party-member tail is closer than the previous WIP, but still not
exact. The first loop now restores the dead-state/index constants and explicit
slot arithmetic but computes the slot before the zero-entry test. Moving the
slot calculation inside that branch produced a locally more familiar first-loop
shape but worsened the full residual to `581/768`. The second loop still uses
`si` as the index and `di` as the dead-state value, while the original uses
`di` as the index and `esi`/`si` as the dead-state value.

### Discarded probes

- Reordering the first shortage block around `register char* journey` worsened
  to `607/768`.
- Moving `member_slot = (short)(member_index - 8)` inside the first tail-loop
  nonzero-entry branch worsened to `581/768`.
- Reordering the top locals to encourage `count` into `eax` worsened to
  `582/768`; it improved one role but disturbed the surrounding shortage
  schedule.

### Verification commands used

Run from `O:\`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\apply_loss_20260604_agent2 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags /DOTWIN_ENABLE_APPLY_LOSS_EVENT_ADJUSTMENT_LIST_20260603_WIP=1
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0001a660 -Size 0x300 -CandidatePath a\apply_loss_20260604_agent2\otwin-match-candidates.dll -CandidateMapPath a\apply_loss_20260604_agent2\otwin-match-candidates.map -CandidateSymbol "?OtApplyLossEventAdjustmentList_0041a660_20260603_Wip@LossEventAdjustmentListApplier_0041a660@@QAEXXZ" -DumpHex
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0001a660 -Size 0x300 -CandidatePath a\apply_loss_20260604_agent2\otwin-match-candidates.dll -CandidateMapPath a\apply_loss_20260604_agent2\otwin-match-candidates.map -CandidateSymbol "?OtApplyLossEventAdjustmentList_0041a660_20260603_Wip@LossEventAdjustmentListApplier_0041a660@@QAEXXZ"
```
