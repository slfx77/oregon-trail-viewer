# OtRunOxDeathEvent 0x004164f0 notes

Target row:

- Original: `OtRunOxDeathEvent_000164f0`, RVA `0x000164f0`, size `0xca`.
- Candidate: `?OtRunOxDeathEvent_000164f0_SemanticCandidate@TrailEventRunner_004164f0@@QAEXXZ`.
- WIP TU: `src/otwin/_recovery/trail/ox_death_event_80pct_wip.cpp`.

2026-06-02 probe results with `artifacts/otmatch/agent-ox-death`:

- Baseline at start of pass: `167/202`.
- `char*` ox-base probe: `166/202`; got `dx` for the decremented ox count but kept the base in `ecx`.
- Pointer-first `short* oxen_count` probe: `159/202`; got `ebp` for the count pointer and the `[ebp+0]` store, but used `cx` for the decremented count.
- Best retained source shape: `79/202`, candidate RVA `0x000595f0`.

Best retained shape:

- Declares `oxen_count` as a `short*` at `g_journeyState + 0x96`.
- Declares `stop_flags` before loading `oxen_remaining`.
- Reads `route_stop_flags` and `no_oxen_flag` before the ox-count load.
- Keeps the original redundant inner `if (no_oxen_flag != 0)`; removing it made VC4 drop the `ebp` prologue/register role.

Final diff offsets:

`0x7 0x8 0x11 0x12 0x13 0x14 0x16 0x17 0x18 0x19 0x1b 0x1c 0x1d 0x1e 0x2a 0x2b 0x2c 0x2d 0x2e 0x2f 0x30 0x31 0x32 0x34 0x35 0x36 0x3b 0x3c 0x3d 0x3e 0x3f 0x40 0x41 0x42 0x43 0x44 0x45 0x46 0x47 0x48 0x4a 0x4c 0x4d 0x4e 0x4f 0x50 0x51 0x56 0x5b 0x5f 0x63 0x66 0x70 0x78 0x7b 0x7e 0x7f 0x80 0x81 0x92 0x93 0x94 0x95 0x97 0x98 0x99 0x9a 0xa8 0xa9 0xaa 0xab 0xb4 0xb5 0xb6 0xb7 0xc1 0xc2 0xc3 0xc4`

Not mask-only. The remaining hard blocker is the central state-update allocator/schedule:

- Original: `edi` owns the second `g_journeyState` reload, `ebx` is `&route_stop_flags`, `cx` is the route flags, `ax` is the masked no-oxen flag, and `dx` is the ox-count accumulator.
- Candidate: `eax` owns the second journey reload, `ecx` is `&route_stop_flags`, `dx` is route flags, `di` is the masked flag, and `bx` is the ox-count accumulator.
- The rest of the function is mostly aligned; tail length now matches the original `ret` at offset `0xc9`.

Additional 2026-06-02 worker pass:

- Clean standard build restored after a transient unrelated WIP link failure:
  `artifacts/otmatch/agent-ox-death`, candidate RVA `0x0005a7c0`,
  still `79/202` with the same raw diff offsets above.
- Assignment-in-condition probe made the first branch consume `and` flags
  directly, but shortened the body and regressed to `156/202` in the isolated
  artifact: VC4 emitted `and di,1; je` instead of the original
  `mov eax,edi; mov ax,cx; and ax,1; je`.
- `register this` plus state/stop/count declaration reordering regressed to
  `159/202`; VC4 selected `ebx` for the state base, `ebp` for the stop-flags
  pointer, `eax` for the ox-count pointer, and `di` for the count.
- Ghidra-literal offset locals with an `int state_base` collapsed back to the
  same shortened `bx`/`di` schedule; no improvement over the assignment probe.
- Separate volatile global reads for the ox-count pointer, stop-flags pointer,
  and sick-ox state regressed to `172/202`: the ox-count load moved after the
  route-flag work and the object grew to `0xd2` bytes.
- `register short` hints on `oxen_remaining` and `no_oxen_flag` did not change
  the object disassembly; the retained source shape was restored.

Current non-maskable drift:

- Original central block:
  `mov ebp,[g_journeyState]; mov edi,[g_journeyState]; mov dx,[ebp+96h]; add ebp,96h; dec dx; lea ebx,[edi+5ah]; mov cx,[ebx]; mov eax,edi; mov ax,cx; and ax,1; je ...`
- Candidate central block:
  `mov ebp,[g_journeyState]; mov bx,[ebp+96h]; add ebp,96h; dec bx; mov eax,[g_journeyState]; lea ecx,[eax+5ah]; mov dx,[ecx]; mov di,dx; and di,1; test di,di; je ...`
- This is opcode/register/branch-schedule drift, not relocation, IAT,
  direct-call, or global-address operand drift. It is therefore not maskable.
