# OtDrawTrailSceneCaption_0002af80 Recovery Notes

Target: `OtDrawTrailSceneCaption_0002af80`

- Original: `Oregon32.exe` RVA `0x0002af80`, VA `0x0042af80`, size `0x12a`.
- Final candidate source: `src/otwin/trail/draw_trail_scene_caption.cpp`.
- Final candidate symbol:
  `?OtDrawTrailSceneCaption_0042af80_RealCpp@TrailSceneCaptionState_0042af80@@QAEXPAX@Z`
- Final build used:
  `tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\vc40_caption_final -DefaultOptimization /Od -SemanticOptimization /O1`
- Final diff command used:
  `tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x0002af80 -Size 0x12a -CandidatePath artifacts\otmatch\vc40_caption_final\otwin-match-candidates.dll -CandidateMapPath artifacts\otmatch\vc40_caption_final\otwin-match-candidates.map -CandidateSymbol ?OtDrawTrailSceneCaption_0042af80_RealCpp@TrailSceneCaptionState_0042af80@@QAEXPAX@Z -DumpHex`

## Result

Not closed.

The readable subsystem candidate now matches the original prologue, `this` and
device-context register placement, backdrop selection call setup, caption-rect
math, fill-rect setup, zeroed 40-byte caption buffer, inline `strlen`, centered
`TextOutA` coordinate math, and restore-call order.

Raw final diff is `189/298` bytes. This raw count is inflated by address-bearing
operands and by a one-byte tail alignment shift. The remaining non-maskable
blockers are instruction-shape/scheduling choices, not unknown semantics.

## Non-Maskable Blockers

1. `SetBkMode` import call shape at function offset `0x6d`.

Original:

```asm
0x006b: 6A 01              push 1
0x006d: 8B 2D <iat>        mov ebp,dword ptr [SetBkMode]
0x0073: 56                 push esi
0x0074: FF D5              call ebp
```

Candidate:

```asm
0x006b: 6A 01              push 1
0x006d: 56                 push esi
0x006e: FF 15 <iat>        call dword ptr [PTR_SetBkMode_0042af80]
```

This is not maskable: the original has a 6-byte load plus 2-byte register call,
while VC4 folds the one-use local function pointer into a memory-indirect call.
That makes the candidate two bytes shorter at this point.

2. Caption-font global load for `SelectObject`.

Original uses `A1 <g_captionFont>; push eax`. Candidate uses
`8B 0D <g_captionFont>; push ecx`. The address operand itself would be legal to
mask, but the opcode/register and one-byte instruction-length difference are
not legal mask material. This partially cancels the earlier two-byte shift,
leaving the function tail one byte shorter.

3. `LoadStringA` argument scheduling.

Original pushes the computed resource id before loading the module global:

```asm
push eax
mov ecx,dword ptr [g_resourceModule]
push ecx
call dword ptr [LoadStringA]
```

Candidate loads the module global first, then pushes both arguments:

```asm
mov ecx,dword ptr [g_resourceModule_0042af80]
push eax
push ecx
call dword ptr [PTR_LoadStringA_0042af80]
```

The module and IAT operands are legal address masks, but the scheduling order is
not.

## Legal Mask Classes If The Shape Closes

The following byte classes are legal to mask once instruction shape is otherwise
identical:

- Absolute global data operands, including journey state, caption brush,
  caption font, and resource module.
- IAT/function-pointer operands for GDI/User calls such as `FillRect`,
  `SetBkMode`, `SetTextColor`, `SelectObject`, `SetTextAlign`, `LoadStringA`,
  and `TextOutA`.
- Direct relative-call operand for the positioned-bitmap backdrop blit
  dependency.

No closing mask set is proposed yet because the three blockers above include
real opcode/order/length differences.

## Variants Tried

- Existing WIP alts in `src/otwin/_recovery/trail/trail_travel_overlay_80pct_wip.cpp`:
  `Alt1` diffed at `208/298`, `Alt2` at `216/298`, and `Alt3` at `197/298`
  against the current dirty baseline.
- Reshaped the subsystem candidate to the `Alt3` register form with
  `register void* device_context = dc` and
  `register TrailSceneCaptionState_0042af80* state = this`; this improved the
  subsystem candidate to `189/298` raw.
- Tried an opaque `register void*` cast for the `SetBkMode` pointer. No object
  movement.
- Tried `volatile` on the `SetBkMode` pointer object. No object movement.
- Tried `-SemanticOptimization /O2`. No target movement.
- Tried `-SemanticOptimization /Ot`. Regressed target shape badly.
- Tried global `/d2norecy` as a backend probe. Regressed target shape.

## Current Blocker

The current readable semantics are understood. Closure needs a VC4 source shape
that makes a single-use imported `SetBkMode` pointer load into `ebp` before the
call, while also selecting `eax` for the caption-font global load and preserving
the original `LoadStringA` argument schedule.
