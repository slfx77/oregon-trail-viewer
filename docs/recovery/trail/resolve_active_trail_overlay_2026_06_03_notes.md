# OtResolveActiveTrailOverlay recovery notes, 2026-06-03

Target: `OtResolveActiveTrailOverlay`, original RVA `0x0002a8a0`, size `0xac`.
Existing manifest row still points at:
`?OtResolveActiveTrailOverlayAlt3_RealCpp@TrailActiveOverlayState_0042a8a0@@QAEHPAX@Z`.

New disabled probe TU:
`src/otwin/_recovery/trail/resolve_active_trail_overlay_20260603_wip.cpp`.
The default macro is `OTWIN_ENABLE_RESOLVE_ACTIVE_TRAIL_OVERLAY_20260603_WIP=0`.

## Build notes

Normal enabled all-source build attempt:
`O:\a\resolve-active-overlay-20260603-probe1`.
The TU compiled, but the full dirty WIP link failed at `LINK : fatal error
LNK1141: failure during build of exports file`. No product, manifest, exact
scaffold, or backlog edits were made.

Mini comparison builds used VC4 directly with `/O1`, matching the prior
2026-06-02 mini workflow. `O:\src\otwin\entropy_otwin.h` is absent in this
workspace, so no forced include was used.

Successful best artifact:
`O:\a\resolve-active-overlay-20260603-mini4\otwin-match-candidates.dll`
with map:
`O:\a\resolve-active-overlay-20260603-mini4\otwin-match-candidates.map`.

Best symbol:
`?OtResolveActiveTrailOverlayAlt21_20260603_RealCpp@TrailActiveOverlayState_0042a8a0_20260603@@QAEHPAX@Z`

Candidate RVA in the mini DLL: `0x00001770`.

## Measurements

Baseline from live `a\illness-promote2`:

- `Alt3_RealCpp`: `101/172` raw residual.

New probes:

- `Alt11_20260603`: `111/172`. Exact entry and tail, but handoff block sinks
  after normal route.
- `Alt12_20260603`: `111/172`. Cached route pointer does not change the sink.
- `Alt13_20260603`: `114/172`. Alternate-first branch orientation regresses.
- `Alt14_20260603`: `115/172`. Direct `owner_window`/member form regresses.
- `Alt15_20260603`: `110/172`. `do/break` form still sinks handoff.
- `Alt16_20260603`: `139/172`. `switch` form is broad drift.
- `Alt17_20260603`: `126/172`. Explicit label-order form still wrong.
- `Alt18_20260603`: `163/172`. Scoped `#pragma optimize("g", off)` regresses.
- `Alt19_20260603`: `58/172`. Successor-local shape with exact entry/tail,
  but non-maskable ladder drift remains.
- `Alt20_20260603`: `58/172`. Register `window` variant matches Alt19.
- `Alt21_20260603`: `46/172`. Mask-only-valid closure candidate.
- `Alt22_20260603`: `49/172`. Exact except primary/alternate branch order is
  swapped at offsets `0x2b`, `0x30`, and `0x39`.

C2 flag probes on `Alt11`:

- `/d2norecy`: `111/172`
- `/d2norisc`: `111/172`
- `/d2nosched`: `114/172`

## Alt21 raw diff

Command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x0002a8a0 -Size 0xac `
  -CandidatePath "O:\a\resolve-active-overlay-20260603-mini4\otwin-match-candidates.dll" `
  -CandidateMapPath "O:\a\resolve-active-overlay-20260603-mini4\otwin-match-candidates.map" `
  -CandidateSymbol "?OtResolveActiveTrailOverlayAlt21_20260603_RealCpp@TrailActiveOverlayState_0042a8a0_20260603@@QAEHPAX@Z" `
  -DumpHex
```

Raw result: `46/172`.

Raw diff offsets:
`0x2, 0x3, 0x4, 0x5, 0x16, 0x17, 0x27, 0x28, 0x29, 0x2a, 0x49, 0x4a, 0x4b, 0x4c, 0x50, 0x51, 0x52, 0x53, 0x60, 0x61, 0x62, 0x63, 0x6c, 0x6d, 0x6e, 0x6f, 0x72, 0x73, 0x74, 0x75, 0x81, 0x82, 0x83, 0x84, 0x86, 0x87, 0x88, 0x89, 0x94, 0x95, 0x96, 0x97, 0xa1, 0xa2, 0xa3, 0xa4`.

The disassembly confirms the opcode/register/branch schedule matches the
original. The direct-compare handoff ladder is exact:

```asm
test ax,ax
mov ecx,[g_activeRouteDescriptor]
jne check_alternate
cmp word ptr [ecx+12h],12h
jne normal_route
jmp post_handoff
check_alternate:
cmp word ptr [ecx+16h],12h
jne normal_route
post_handoff:
```

The tail is exact too:

```asm
mov eax,[g_activeRouteDescriptor]
xor ecx,ecx
mov cx,word ptr [eax+122h]
mov eax,[g_resourceModule]
push ecx
push eax
mov ecx,[esi+0a10h]
call update_route_strip
```

## Legal mask ranges for Alt21

These ranges cover only relocation, IAT/global, or direct-call operands:

| Offset range | Operand kind | Instruction |
|---|---|---|
| `0x02-0x05` | global absolute address | `mov eax,[g_activeRouteDescriptor]` |
| `0x16-0x19` | direct-call rel32 | `call OtRunTrailDivideChoiceDialogDependency_0042a8a0` |
| `0x27-0x2a` | global absolute address | `mov ecx,[g_activeRouteDescriptor]` |
| `0x49-0x4c` | IAT/global absolute address | `call dword ptr [PTR_GetParent_0042a8a0]` |
| `0x50-0x53` | IAT/global absolute address | `call dword ptr [PTR_PostMessageA_0042a8a0]` |
| `0x60-0x63` | global absolute address | `mov ecx,[g_journeyState]` |
| `0x6c-0x6f` | direct-call rel32 | `call OtAdvanceToNextRouteSegmentDependency_0042a8a0` |
| `0x72-0x75` | global absolute address | `mov dword ptr [g_trailProgressStopPending],0` |
| `0x81-0x84` | direct-call rel32 | `call TrailBranchVariant::OtSelectTrailBranchVariantDependency_20260603` |
| `0x86-0x89` | global absolute address | `mov eax,[g_activeRouteDescriptor]` |
| `0x94-0x97` | global absolute address | `mov eax,[g_resourceModule]` |
| `0xa1-0xa4` | direct-call rel32 | `call TrailRouteSceneStrip::OtUpdateTrailRouteSceneStripStateDependency_20260603` |

After applying exactly those ranges, there is no opcode, register, branch,
stack-layout, or schedule drift left in `Alt21`.

## Source-shape note

The closing shape is `Alt21`: exact entry branch plus explicit
`goto post_handoff`/`goto normal_route` direct comparisons. The crucial change
from the failed `Alt11`/`Alt15` forms is spelling the sentinel checks as
positive `== 0x12` branches to `post_handoff`, followed by an explicit
`goto normal_route`. VC4 then emits the original `jne normal; jmp post`
primary path instead of sinking the shared handoff block after normal-route.

## Product promotion

Promoted on 2026-06-03 into:
`src/otwin/trail/resolve_active_trail_overlay.cpp`.

Manifest symbol:
`?OtResolveActiveTrailOverlay_RealCpp@TrailActiveOverlayState_0042a8a0@@QAEHPAX@Z`

Product build:
`a\overlay-promote1`.

Product TU raw diff:
`45/172`; all residual bytes are covered by the same legal relocation/IAT/direct-call
operand mask ranges:
`2-5 22-25 39-42 73-76 80-83 96-99 108-111 114-117 129-132 134-137 148-151 161-164`.

Full manifest verification after re-anchoring the layout-sensitive rows:
`698/856`, with `158` remaining failures, all WIP semantic conversions.
The final post-worker default build was `a\current158b`. `write_char` was
re-anchored to `0x00073c00`; `OtMfcSehUnwindFunclet_00422080` was re-anchored
to `0x0006b300`.
