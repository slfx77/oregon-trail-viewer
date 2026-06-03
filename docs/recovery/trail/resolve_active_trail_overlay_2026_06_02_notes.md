# OtResolveActiveTrailOverlay recovery notes, 2026-06-02

Target: `OtResolveActiveTrailOverlay`, original RVA `0x0002a8a0`, size `0xac`.
Manifest candidate at the time of this pass:
`?OtResolveActiveTrailOverlayAlt3_RealCpp@TrailActiveOverlayState_0042a8a0@@QAEHPAX@Z`.

Build output used:
`artifacts/otmatch/agent-resolve-active-overlay`.

## Current retained candidates

- `OtResolveActiveTrailOverlay_RealCpp`: `160/172` raw byte residual.
- `OtResolveActiveTrailOverlayAlt2_RealCpp`: `144/172` raw byte residual.
- `OtResolveActiveTrailOverlayAlt3_RealCpp`: `101/172` raw byte residual, still the best retained candidate.

## Disassembly constraints

The original starts with the route alternate check as:

```asm
mov eax,[g_activeRouteDescriptor]
push edi
mov esi,ecx
cmp word ptr [eax+16h],0
jle no_alternate
mov edi,[esp+0Ch]
push edi
call OtRunTrailDivideChoiceDialog
jmp after_choice
no_alternate:
xor eax,eax
mov edi,[esp+0Ch]
```

Alt3 keeps the prologue register allocation but inverts this into `jg`/fallthrough,
which accounts for the early structural drift.

The original river handoff branch ladder is:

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

Alt3 materializes a `successor` local and emits `mov cx,[...]; cmp cx,12h`
instead of preserving the two compare branches.

The original route-strip update zero-extends the route strip state:

```asm
mov eax,[g_activeRouteDescriptor]
xor ecx,ecx
mov cx,word ptr [eax+122h]
mov eax,[g_resourceModule]
push ecx
push eax
```

The retained candidates still load the resource module before the strip state
and push the strip state from `eax` without the `xor ecx` zero-extension shape.

## Tried and not retained

Temporary variants using `alternate_successor > 0` fixed the entry branch shape.
Adding an `unsigned int` route-strip helper overload also reproduced the
zero-extension and push order at the tail. Those variants were not retained
because VC4 sank the `PostMessageA` handoff block after the normal-route block,
leaving `112/172` to `115/172` raw residuals.

A combined boolean handoff test kept the handoff block before the normal path,
but duplicated the `choice` test and delayed the active-route reload, worsening
the raw residual to `130/172`.

Hard blocker: no source shape found in this pass combines all three requirements:
the original `jle` entry branch, the original two-compare river handoff ladder,
and the zero-extended route-strip update tail.

## 2026-06-02 worker pass, isolated probes

Added disabled probe TU:
`src/otwin/_recovery/trail/resolve_active_trail_overlay_20260602_wip.cpp`.
The default macro is `OTWIN_ENABLE_RESOLVE_ACTIVE_TRAIL_OVERLAY_20260602_WIP=0`.

The normal all-source build initially reproduced the retained Alt3 baseline in:
`artifacts/otmatch/agent-active-overlay`

- `?OtResolveActiveTrailOverlayAlt3_RealCpp@TrailActiveOverlayState_0042a8a0@@QAEHPAX@Z`
- Candidate RVA `0x0005dcc0`
- Raw residual `101/172`
- Raw diff offsets:
  `0x2, 0x3, 0x4, 0x5, 0xe, 0xf, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x27, 0x28, 0x29, 0x2a, 0x2c, 0x2e, 0x2f, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x49, 0x4a, 0x4b, 0x4c, 0x50, 0x51, 0x52, 0x53, 0x60, 0x61, 0x62, 0x63, 0x69, 0x6c, 0x6d, 0x6e, 0x6f, 0x72, 0x73, 0x74, 0x75, 0x81, 0x82, 0x83, 0x84, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9f, 0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab`

After an unrelated river WIP TU appeared with unresolved externals, further
tests used an overlay-only VC4 mini DLL:
`artifacts/otmatch/agent-active-overlay-mini`.
This mini build compiled `src/otwin/trail/resolve_active_trail_overlay.cpp`
and the disabled probe TU with explicit
`OTWIN_ENABLE_RESOLVE_ACTIVE_TRAIL_OVERLAY_20260602_WIP=1` plus
`OTWIN_RESOLVE_ACTIVE_TRAIL_OVERLAY_20260602_MINI_SUPPORT`. The support
definitions are macro-gated and are not active in normal builds.

Retained probe observations:

- `Alt5_20260602`: `117/172`. Entry branch and route field order match
  through the two compares, but VC4 lowers the sentinel checks as `je handoff`
  and places the normal-route block before the shared `PostMessageA` handoff.
  This is non-maskable branch/layout drift. Its route-strip tail also uses
  `xor eax; mov ax,[route+122h]` and pushes `eax/ecx`, not the original
  `xor ecx; mov cx,[route+122h]`, `push ecx`, `push eax`.
- `Alt7_20260602`: `115/172`. Exact entry branch and exact zero-extended
  route-strip tail are both present, but the sentinel ladder is non-maskable:
  candidate offset `0x2b` is `je primary` where the original is
  `jne check_alternate`; the candidate compares alternate first, then primary,
  and places normal-route code at candidate `0x3d` with the shared handoff
  delayed to `0x8b`. Original has handoff at offset `0x3d` and normal-route at
  `0x5e`.
- `Alt10_20260602`: `110/172`. Combines exact entry with the Alt3-style
  `successor` local and early handoff, but remains non-maskable: candidate
  offsets `0x2d-0x39` materialize `mov cx,[ecx+12h]`/`mov cx,[ecx+16h]` and a
  single `cmp cx,12h` instead of the original two `cmp word ptr [ecx+12h/16h]`
  branches. It also regresses the tail into a shared epilogue and call schedule
  drift (`push [g_resourceModule]` after loading `route_scene_strip`).

No closed candidate from this pass. The best still-retained source candidate is
the manifest Alt3 at `101/172`; the closest new probes prove that the current
source-only shapes can pair any two of the three constraints, but not all three:
entry `jle`, original shared-handoff ladder, and original route-strip
zero-extension/call schedule.
