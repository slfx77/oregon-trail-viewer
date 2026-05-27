# OtAddTrailDelayDays Extra WIP Notes - 2026-05-25

Target: `OtAddTrailDelayDays`, original RVA `0x00016380`, size `0x3d`.

Assigned WIP file:

- `src/otwin/_recovery/trail/add_trail_delay_days_extra_wip.cpp`

## Result

No mask-only closure was found in this isolated pass.

The file remains buildable and contains no ASM, `_emit`, or raw byte payloads.

## Best Residual Families

The best candidates remain at `22 / 61` raw byte differences. They reproduce
the full control flow and tail call shape, but differ in non-maskable register
allocation bytes.

### Requested Delay In `cx`, Pointer In `edx`

Representative:

- `_OtAddTrailDelayDaysExtra1_00416380_Probe@4`

Compiler story:

- `mov cx,[esp+4]` matches the original requested-delay load.
- Delay load/store uses `edx` instead of original `esi`.
- The flag reload uses `esi` instead of original `edx`.

Hard drift:

```text
original:  mov esi,[g_journeyState]
candidate: mov edx,[g_journeyState]

original:  mov ax,[esi+94h]
candidate: mov ax,[edx+94h]

original:  add esi,94h
candidate: add edx,94h

original:  mov edx,[g_journeyState]
candidate: mov esi,[g_journeyState]

original:  mov [esi],ax
candidate: mov [edx],ax

original:  or byte ptr [edx+5Ah],20h
candidate: or byte ptr [esi+5Ah],20h
```

### Pointer In `esi`, Requested Delay In `dx`

Representative:

- `_OtAddTrailDelayDaysExtra2_00416380_Probe@4`

Compiler story:

- First `g_journeyState` load and delay load/store use `esi`, matching the
  original.
- Requested delay is kept in `dx` instead of original `cx`.
- The flag reload uses `ecx` instead of original `edx`.

Hard drift:

```text
original:  mov cx,[esp+4]
candidate: mov dx,[esp+4]

original:  cmp cx,ax
candidate: cmp dx,ax

original:  add ax,cx
candidate: add ax,dx

original:  mov edx,[g_journeyState]
candidate: mov ecx,[g_journeyState]

original:  or byte ptr [edx+5Ah],20h
candidate: or byte ptr [ecx+5Ah],20h

original:  push ecx
candidate: push edx
```

## Source-Shaping Attempts

Tried variants combining the known near-miss patterns:

- Requested-delay declaration before and after journey/delay-field setup.
- `JourneyState*`, `char*`, and `short*` delay-field ownership.
- Direct `journey->delay_days` vs explicit `reinterpret_cast` pointer math.
- Separate `updated_delay` vs mutating `current_delay`.
- Branch-local `flags_source` as local, `register` local, predeclared local,
  and direct global expression.
- Default `/O1` pragma scope, explicit `s off / t on / a off`, `a on`, and
  `g on` probes.
- Inline combine helpers to perturb the addition schedule.

The stable boundary is clear: VC4 can emit either the original parameter
register story or the original delay-pointer register story, but these
source shapes did not make it emit both in the same no-ASM function.
