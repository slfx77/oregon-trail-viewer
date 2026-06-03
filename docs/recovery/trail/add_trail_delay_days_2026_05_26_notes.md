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

## 2026-05-27 — declaration-order tactics fail to flip AX/CX

Manifest advanced to point at `Extra75` with the documented masks (was
pointed at the older `Alt5` with no masks; reduces post-mask residual from
~20 bytes to 6 bytes for tracking purposes).

Tried four additional shapes targeting the AX/CX register-allocation drift:

- `Extra85`: removed `requested_delay` local entirely, used `days` directly.
  Result: 39/61. VC4 set up an EBP frame because the arg wasn't accessed
  early enough; the function got a `push ebp; mov ebp, esp` prologue.
- `Extra86`: declared `current_delay` before `requested_delay` while keeping
  `requested_delay` register-hinted. Result: 58/61. Same EBP-frame regression.
- `Extra87`: register-hinted both shorts with `current_delay` declared first.
  Result: 58/61. Same EBP-frame regression.
- `Extra88`: split declaration/assignment of `requested_delay` so the arg
  is accessed after the field load but still in the function prologue.
  Result: 40/61. Still EBP-framed.
- `Extra89`: cached `&g_journeyState->delay_days` as a register pointer to
  share the slot address across read and write. Result: 58/61. EBP-framed.

Spike on Lever 13 (`/d2norecy` per-file): regressed Extra75 from 22/61 to
60/61. The flag substantially changes VC4's allocation in this function and
makes the residual much worse. Not a winner here.

Conclusion: VC4's "use EBP-relative for the argument" decision is triggered
whenever the function prologue accesses the global pointer before the
stdcall argument. Without naked asm to force the argument load first, the
declaration-order tactics that should swap AX/CX cannot run without
forcing the EBP-frame regression. The Extra75 shape (`requested_delay`
declared first with `register` hint, `journey` second, `current_delay`
last) keeps the function frameless but at the cost of the AX/CX register
choice. Treating the 6 hard bytes as a genuine register-allocation
blocker; preserving Extra75 as the best-known shape.

Removed Extra85-89 from `add_trail_delay_days_extra_wip.cpp` after testing
because they caused unnecessary candidate-DLL layout shift without
improving the residual.

## 2026-06-02 — CX-preserving probes still fail to combine register roles

Build/diff directory:

```text
artifacts/otmatch/agent-add-delay
```

No byte closure found. The retained best remains
`_OtAddTrailDelayDaysExtra75_00416380_Probe@4`, raw `22/61`.

Raw diff offsets:

```text
0x02, 0x08, 0x09, 0x0a, 0x0b, 0x0e, 0x1b, 0x20,
0x23, 0x24, 0x25, 0x26, 0x29, 0x2e, 0x30, 0x31,
0x32, 0x33, 0x35, 0x36, 0x37, 0x38
```

Legal masks remain `0x08-0x0b`, `0x23-0x26`, and `0x30-0x38`, leaving
hard bytes `0x02`, `0x0e`, `0x1b`, `0x20`, `0x29`, and `0x2e`.

Temporary `Close12`-`Close28` source shapes targeted the missing
`requested_delay`-in-`CX` role while preserving the current masks; they were
not retained. The useful failure mode is consistent:

- Shapes that preserve the compact `ESI` delay pointer and `EDX` flag reload
  collapse back to the `Extra75` allocator choice: request in `AX`, current
  delay in `CX`.
- Shapes that keep request in `CX` lose the original pointer/current-delay
  roles, typically using `EAX`/`DX` for the delay slot and current delay or
  introducing stack/length drift.

Blocker: with source-only VC4 shapes tried so far, the allocator will not
combine frameless `mov cx,[esp+4]`, `mov esi,[g_journeyState]`,
`mov ax,[esi+94h]`, and the later `mov edx,[g_journeyState]` flag reload in
one 61-byte body. Treat the six unmasked AX/CX bytes as the current blocker
and keep `Extra75` as the best-known candidate.
