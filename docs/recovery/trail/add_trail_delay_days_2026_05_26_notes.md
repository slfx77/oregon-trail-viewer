# OtAddTrailDelayDays WIP Pass - 2026-05-26

Target: `OtAddTrailDelayDays`, original RVA `0x00016380`, size `0x3d`.

Build used:

```text
artifacts/otmatch/vc40-adddelay-codex
```

No no-ASM byte closure was found. The best residual remains raw `22/61`.

New retained probe:

- `_OtAddTrailDelayDaysExtra75_00416380_Probe@4`

This shape gets the delay pointer and flag pointer roles closer to original:

```text
original:  mov esi,[g_journeyState]
candidate: mov esi,[g_journeyState]

original:  mov edx,[g_journeyState]
candidate: mov edx,[g_journeyState]

original:  or byte ptr [edx+5Ah],20h
candidate: or byte ptr [edx+5Ah],20h
```

Remaining hard drift is 16-bit argument/current-delay register flow:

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

Legal masks still cover only relocation/call operands at
`0x08-0x0b`, `0x23-0x26`, and `0x30-0x38`. The hard residual bytes for
`Extra75` are `0x02`, `0x0e`, `0x1b`, `0x20`, `0x29`, and `0x2e`.
