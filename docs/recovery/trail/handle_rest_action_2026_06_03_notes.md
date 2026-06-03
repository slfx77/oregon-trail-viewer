# OtHandleRestAction_0002b7e0 2026-06-03 WIP Notes

## Scope

- Function: `OtHandleRestAction_0002b7e0`
- Original: `Oregon32.exe` VA `0x0042b7e0`, RVA `0x0002b7e0`
- Size: `0x19b` bytes
- New isolated WIP source: `src/otwin/_recovery/trail/handle_rest_action_20260603_wip.cpp`
- Source is default-disabled behind:

```text
OTWIN_ENABLE_HANDLE_REST_ACTION_20260603_WIP=0
```

When enabled, the default probe uses:

```text
OTWIN_HANDLE_REST_VOLATILE_JOURNEY_GLOBAL_20260603=1
OTWIN_HANDLE_REST_DELAY_SHAPE_20260603=7
```

Focused candidate symbol:

```text
?OtHandleRestAction_20260603@TrailDialogState_0042b7e0_20260603@@QAEXPAX@Z
```

No manifest, backlog, generated exact, or product-promotion files were edited.

## Baseline

- Initial default build: `artifacts/otmatch/h0`
- Initial manifest summary: `170/856` failures, matching the user-provided dirty baseline.
- Later default no-macro build after unrelated workspace WIP appeared: `artifacts/otmatch/hD`
- Later manifest summary: `179/856` failures. The additional failures are outside this function and were not edited in this pass.

## Best Candidate

- Build artifact: `artifacts/otmatch/h7v2`
- Candidate RVA: `0x0005a670`
- Raw residual: `300/411`
- Raw diff ranges:

```text
0x19-0x1c, 0x1e-0x21, 0x25-0x28, 0x33,
0x4a-0x4d, 0x56-0x59, 0x5b-0x5e, 0x60,
0x6b-0x71, 0x74-0x7d, 0x7f-0x80, 0x83-0xa8,
0xac-0xb5, 0xb7-0xde, 0xe0-0xe8, 0xec-0xf9,
0xfd-0x121, 0x125-0x132, 0x136-0x151, 0x153-0x155,
0x157-0x162, 0x164-0x16a, 0x16d-0x174, 0x176-0x185,
0x187-0x189, 0x18b-0x19a
```

The best source shape fixes the prior extra `g_journeyState` reload by declaring
the global pointer as volatile in this probe TU and using a direct typed journey
member update:

```cpp
register JourneyState_0042b7e0_20260603* journey = g_journeyState;
register int delay_days = rest_days;
if (state->progress_numerator > 1) {
    ++delay_days;
}
journey->delay_days = (short)(journey->delay_days + delay_days);
*(unsigned char*)&journey->route_stop_flags =
    (unsigned char)(*(unsigned char*)&journey->route_stop_flags | 0x10);
```

Critical block:

```text
original:
A1 <g_journeyState>
8B 54 24 10
83 BB 48 0A 00 00 01
76 02
66 42
66 01 90 94 00 00 00
55
80 48 5A 10

best candidate:
A1 <g_journeyState>
8B 4C 24 10
83 BB 48 0A 00 00 01
76 01
41
66 01 88 94 00 00 00
55
80 48 5A 10
```

This is a real opcode/register/length mismatch: VC4 keeps the day count in
`ECX/CX`; the original uses `EDX/DX`. Because `inc ecx` is one byte shorter
than `inc dx`, the remainder of the function is shifted. This is not maskable.

## Other Probes

- Existing 2026-06-02 candidate rebuilt in `artifacts/otmatch/h1`: `326/411`.
- Typed short delay shape (`shape 1` / `shape 3`) rebuilt in `artifacts/otmatch/h2` and `h3`: `322/411`, but it still used `CX` and kept the extra global reload.
- `DX` + delay-field pointer shape (`shape 5`) rebuilt in `artifacts/otmatch/h5v`: `333/411`. It gets `DX` and `inc dx`, but emits `lea ecx,[eax+94h]` and `add [ecx],dx`, making the block longer than the original.
- Object-only sweep artifacts live under `artifacts/otmatch/ho`.

## Mask Assessment

No masks are proposed.

The aligned prefix still contains legal address operands in principle:

```text
0x19-0x1c  g_resourceModule absolute address
0x1e-0x21  rest dialog proc immediate/direct address
0x25-0x28  modal-dialog helper rel32
0x4a-0x4d  g_journeyState absolute address
0x56-0x59  trail-progress helper rel32
```

Those cannot be accepted while the non-address `ECX/CX` versus `EDX/DX` delay
block remains and shifts the rest of the function. No promotion was attempted.
