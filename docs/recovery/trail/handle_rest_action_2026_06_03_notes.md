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
OTWIN_HANDLE_REST_DELAY_SHAPE_20260603=25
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
- 2026-06-03 follow-up fresh full-candidate build to `a/hra1` compiled all objects but failed at the final legacy-link step with `LNK1141: failure during build of exports file`. Focused evidence below uses a one-function mini-DLL in `a/hra1` plus local throwaway global definitions.

## Best Candidate

- Build artifact: `a/hra1/hra_default_s25.dll`
- Map artifact: `a/hra1/hra_default_s25.map`
- Candidate symbol: `?OtHandleRestAction_20260603@TrailDialogState_0042b7e0_20260603@@QAEXPAX@Z`
- Candidate RVA: `0x00001000`
- Raw residual: `89/411`
- Raw diff ranges:

```text
0x19-0x1c, 0x1e-0x21, 0x25-0x28, 0x4a-0x4d,
0x56-0x5d, 0x5f-0x67, 0x69-0x6d, 0x70, 0x77,
0x87-0x8a, 0x8d-0x90, 0x92-0x95, 0x9d-0xa0,
0xa4-0xa7, 0xdd-0xde, 0x116-0x120, 0x15a-0x15d,
0x160-0x163, 0x173-0x175, 0x17a-0x17d, 0x18d-0x190
```

The best source shape is the existing top-level `int delay_days` variant
(`shape 25`) with the journey global still declared volatile in this probe TU:

```cpp
register JourneyState_0042b7e0_20260603* journey = g_journeyState;
delay_days = rest_days;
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
8B 0D <g_journeyState>
8B 44 24 10
83 BB 48 0A 00 00 01
76 01
40
66 01 81 94 00 00 00
55
80 49 5A 10
```

This candidate keeps the rest of the function aligned, but the delay update is
still a real opcode/register mismatch. The original uses `EAX` for
`g_journeyState` and `EDX/DX` for the day count; the best candidate uses `ECX`
for `g_journeyState` and `EAX/AX` for the day count. The branch displacement,
`inc`, add, and flag-or instructions differ because of that allocation. This is
not maskable.

## Other Probes

- Existing 2026-06-02 candidate rebuilt in `artifacts/otmatch/h1`: `326/411`.
- Typed short delay shape (`shape 1` / `shape 3`) rebuilt in `artifacts/otmatch/h2` and `h3`: `322/411`, but it still used `CX` and kept the extra global reload.
- `DX` + delay-field pointer shape (`shape 5`) rebuilt in `artifacts/otmatch/h5v`: `333/411`. It gets `DX` and `inc dx`, but emits `lea ecx,[eax+94h]` and `add [ecx],dx`, making the block longer than the original.
- Object-only sweep artifacts live under `artifacts/otmatch/ho`.
- 2026-06-03 focused mini-DLL sweep in `a/hra1`:
  - `shape 25`: `89/411`, best aligned candidate.
  - `shape 8`: `90/411`, same aligned family but not better.
  - `shape 10`: `297/411`.
  - `shape 2`, `6`, `7`, `12`, `20`, `21`: `300/411`.
  - New allocator-pressure shapes `26` through `38`: no improvement; best among them was `shape 32` / `34` at `305/411`. Shapes `35` through `38` also failed to combine direct `[journey+0x94]` with `DX`.
  - `shape 14` / `16` reproduce `mov dx,[esp+10h]`, `mov eax,[g_journeyState]`, and `inc dx`, but still require `lea ecx,[eax+94h]` plus `add [ecx],dx`.

## 2026-06-04 Follow-Up

Scratch artifacts:

```text
a/handle_rest_20260604_worker/build_one.ps1
a/handle_rest_20260604_worker/diff_one.ps1
a/handle_rest_20260604_worker/final_s25_v1.dll
a/handle_rest_20260604_worker/final_s25_v1.map
a/handle_rest_20260604_worker/final_s25_v1.obj
```

Focused baseline command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File a\handle_rest_20260604_worker\build_one.ps1 `
  -Shape 25 -VolatileJourney 1 -DelayPragmas 0 `
  -Name final_s25_v1

powershell -NoProfile -ExecutionPolicy Bypass `
  -File a\handle_rest_20260604_worker\diff_one.ps1 `
  -Name final_s25_v1
```

The harness reproduces the prior best exactly:

```text
Candidate symbol:
?OtHandleRestAction_20260603@TrailDialogState_0042b7e0_20260603@@QAEXPAX@Z

Candidate RVA: 0x00001000
Raw residual: 89/411
```

Additional source-shape probes were added as default-disabled
`OTWIN_HANDLE_REST_DELAY_SHAPE_20260603` cases `39` through `53`. Normal builds
still use the existing default `shape 25`.

Sweep results:

```text
shape 39: 335/411
shape 40: 305/411
shape 41: 322/411
shape 42: 305/411
shape 43: 335/411
shape 44:  90/411
shape 45: 300/411
shape 46:  90/411
shape 47: 300/411
shape 48:  89/411
shape 49: 322/411
shape 50: 334/411
shape 51:  89/411
shape 52: 305/411
shape 53: 305/411
```

`OTWIN_HANDLE_REST_DELAY_PRAGMAS_20260603=1` was also checked for shapes
`13`, `20`, `25`, `48`, and `51`; it did not improve any residual.

Two useful but non-closing families are now identified:

```text
shape 20 / 21:
A1 <g_journeyState>
8B 4C 24 10
83 BB 48 0A 00 00 01
76 01
41
66 01 88 94 00 00 00
55
80 48 5A 10
```

This has the original global reload order, `EAX` journey pointer, and direct
`[eax+94h]` add, but uses `ECX/CX` for the day count. The one-byte `inc ecx`
also shortens the block versus original `66 42`.

```text
shape 14 / 16:
66 8B 54 24 10
A1 <g_journeyState>
83 BB 48 0A 00 00 01
8D 88 94 00 00 00
76 02
66 42
66 01 11
55
80 48 5A 10
```

This gets `DX` and `EAX`, but materializes `&journey->delay_days` in `ECX`,
making the block too long and shifting the remainder.

The new tied shapes are not mask-valid:

- `shape 48` ties `89/411` but is the same hard allocation family as `shape 25`
  (`ECX` journey, `EAX/AX` day count).
- `shape 51` ties `89/411` but changes the hard block to a `movsx ecx, word`
  family and still uses `ECX/CX` for the add.

No 2026-06-04 candidate reduces the true hard-byte residual below `89/411`, and
no new masks are proposed.

## Mask Assessment

No masks are proposed.

If the delay block were closed, the following remaining ranges are legal
address/call/data operands in principle:

```text
0x19-0x1c   g_resourceModule absolute address
0x1e-0x21   rest dialog proc immediate address
0x25-0x28   modal-dialog helper rel32
0x4a-0x4d   g_journeyState absolute address for trail-progress thiscall
0x56-0x59   trail-progress helper rel32
0x87-0x8a   trail-mode updater rel32
0x8d-0x90   g_journeyState absolute address for living-party count
0x92-0x95   living-party count rel32
0x9d-0xa0   party-rest prefix literal address
0xa4-0xa7   solo-rest prefix literal address
0xdd-0xe0   _itoa rel32
0x116-0x119 days suffix literal address
0x11d-0x120 one-day literal address
0x15a-0x15d diary append rel32
0x160-0x163 delayed-UI global absolute address
0x172-0x175 post-rest gate global absolute address
0x17a-0x17d g_journeyState absolute address for final flag test
0x18d-0x190 post-rest action rel32
```

Those cannot be accepted while the non-address delay block at approximately
`0x5a-0x77` remains. No promotion was attempted.
