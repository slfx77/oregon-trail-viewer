# OtAddTrailDelayDays 2026-06-02b WIP Notes

Target: `OtAddTrailDelayDays`, original RVA `0x00016380`, size `0x3d`.

Artifact directory used for the enabled probe build:

```text
artifacts/otmatch/agent-add-delay
```

No byte-identical or mask-only-valid semantic candidate was found. The
manifest candidate remains the best retained shape:

```text
_OtAddTrailDelayDaysExtra75_00416380_Probe@4
Candidate RVA: 0x00050e80
Raw residual: 22/61
Raw diff offsets:
0x02, 0x08, 0x09, 0x0a, 0x0b, 0x0e, 0x1b, 0x20,
0x23, 0x24, 0x25, 0x26, 0x29, 0x2e, 0x30, 0x31,
0x32, 0x33, 0x35, 0x36, 0x37, 0x38
```

Address/call operand diff bytes are:

```text
8-11      g_journeyState absolute address operand
35-38     g_journeyState absolute address operand
48-51     g_trailEventRuntimeState immediate operand
53-56     helper-call rel32 operand
```

The existing manifest's coarse `48-56` range also spans decimal byte 52
(`0x34`), the unchanged `call` opcode. If this row is re-proposed strictly,
split that range to avoid masking an opcode byte.

The unmasked hard bytes remain:

```text
0x02, 0x0e, 0x1b, 0x20, 0x29, 0x2e
```

Those are non-maskable AX/CX register-allocation drift:

```text
original:  mov cx,[esp+4]
candidate: mov ax,[esp+4]

original:  mov ax,[esi+94h]
candidate: mov cx,[esi+94h]

original:  cmp cx,ax
candidate: cmp ax,cx

original:  add ax,cx
candidate: add cx,ax

original:  mov [esi],ax
candidate: mov [esi],cx

original:  push ecx
candidate: push eax
```

## 20260602b Probe Results

Added isolated source probes in:

```text
src/otwin/_recovery/trail/add_trail_delay_days_20260602b_wip.cpp
```

The probes are disabled by default with `#if 0` because none improved on
`Extra75`.

Temporary enabled-build results:

```text
B1   58/61
B2   27/61
B3   38/61
B4   22/61
B5   52/61
B6   40/61
B7   26/61
B8   40/61
B9   27/61
B10  52/61
B11  40/61
B12  27/61
B13  23/61
B14  26/61
B15  52/61
B16  26/61
B17  52/61
B18  40/61
B19  22/61
B20  26/61
B21  24/61
B22  27/61
B23  53/61
B24  53/61
```

The only B-series `22/61` near miss was
`_OtAddTrailDelayDaysB4_00416380_Probe@4` at temporary candidate RVA
`0x0004ef50`. Its hard drift is the same allocator family but with the
compare expressed as `cmp cx,ax; jge` instead of the original
`cmp cx,ax; jle`, so it is not mask-legal and is not better than `Extra75`.

The targeted experiments combined the known near-miss families:

- `Extra1`-style requested-delay-in-`CX` forms with predeclared flag reloads.
- `Extra75`-style adjusted delay pointer forms with branch-local flag reloads.
- `short&` delay-slot binding.
- `char*` delay-field arithmetic with and without a separate updated-delay
  temporary.
- Removing the `register` hint from the journey pointer while keeping the
  requested-delay hint.

Result: VC4 still does not emit `mov cx,[esp+4]`, `mov esi,[g_journeyState]`,
`mov ax,[esi+94h]`, and the later `mov edx,[g_journeyState]` flag reload in
one source-only 61-byte body. Treat the six unmasked bytes as the current
non-maskable blocker.

Follow-up local pass:

- `B19` combined the `Extra1` short-register ownership with the `Extra75`
  adjusted-delay pointer form. It keeps `CX=requested_delay` and
  `AX=current_delay`, but uses `EDX` for the adjusted delay pointer and `ESI`
  for the flag reload, the inverse of the original `ESI`/`EDX` ownership.
- `B20` through `B24` tried register-pressure variants for the second
  journey-state reload. None improved on the `22/61` plateau; `B22` was
  `27/61`, and `B23`/`B24` regressed to `53/61`.
- The new probes are guarded behind
  `OTWIN_ENABLE_ADD_TRAIL_DELAY_DAYS_20260602B_WIP=0` and therefore remain
  absent from the normal candidate DLL.
