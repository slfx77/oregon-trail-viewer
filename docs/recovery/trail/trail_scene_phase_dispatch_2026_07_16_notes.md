# OtDispatchTrailScenePhaseCallbacks clean VC4 audit - 2026-07-16

Target: `Oregon32.exe` RVA `0x00019200`, size `0x77` (119 bytes,
43 instructions).

The best policy-clean `/O1` source remains
`src/otwin/trail/trail_scene_phase_dispatch.cpp`. Declaring the signed callback
index and dispatch-result latch first, then initializing them in source order,
recovers the original EBX/ESI/EDI allocation without `register` or `volatile`:
EBX holds zero, ESI holds the callback index, and EDI holds the result. Two
isolated VC4 builds produced the same 119-byte `.text` body and disassembly.

A fresh integrated build in `a/wave50_scene_dispatch/integrated1` confirms a
119-byte candidate and 28 raw differing bytes. Sixteen are the already-known
owner-window, callback-table, gate-call, and runtime-state address operands at
`0x11-0x14`, `0x1b-0x1e`, `0x39-0x3c`, and `0x42-0x45`. The only structural
residual is `0x4f-0x5a`:

```asm
; original
mov ecx,[ebp+0]
mov word ptr [dispatch_flag],bx
mov edi,1
mov eax,[ecx]
call dword ptr [eax+4]

; clean VC4 candidate
mov ecx,[ebp+0]
mov edi,1
mov word ptr [dispatch_flag],bx
mov eax,[ecx]
call dword ptr [eax+4]
```

The dispatch-flag address is a legitimate operand only when its store occupies
the original instruction position. It cannot make this reordered block a
match, so mask `82-85` was removed. The honest linked residual is 12 hard
differences across 103 compared bytes, and the row remains WIP.

Clean probes covered direct and explicit-vtable virtual calls, combined and
split gate control flow, declaration and statement order, separate and
aggregate global-state models, `/O1` versus `/O2`, `/G3` through `/G5`, and the
documented aliasing options. They produced either the plateau above, a
store/result/callback-load order, or extra real instructions. Further closure
would currently require a prohibited scheduling hint, artificial dependency,
redundant branch/work, or dishonest mask.
