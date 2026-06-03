# OtUpdateRiverCrossingOverlay 2026-06-02 Probe Notes

Target:
- Function: `OtUpdateRiverCrossingOverlay`
- Original RVA: `0x00027e80`
- Size: `0x72` / `114`
- Current manifest candidate:
  `?OtUpdateRiverCrossingOverlayAlt3_00427e80_RealCpp@RiverCrossingOverlayState_00427e80@@QAEXPAX0@Z`

Baseline measured before adding probes:
- Build command:
  `powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory artifacts\otmatch\agent-river-overlay -DefaultOptimization /Od -SemanticOptimization /O1`
- Candidate artifact:
  `artifacts/otmatch/agent-river-overlay/otwin-match-candidates.dll`
- Candidate map:
  `artifacts/otmatch/agent-river-overlay/otwin-match-candidates.map`
- Candidate RVA for manifest symbol: `0x00048e10`
- Raw diff: `93/114`
- Raw diff offsets:
  `0x4, 0x5, 0x6, 0x7, 0x9, 0xa, 0xc, 0xd, 0xe, 0xf, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3b, 0x3c, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x5a, 0x5b, 0x5c, 0x5d, 0x5f, 0x60, 0x65, 0x66, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f, 0x70, 0x71`
- Final check after disabling the probe TU and relinking around the unrelated
  broken trail WIP stayed unchanged: candidate RVA `0x00048e10`,
  raw diff `93/114`, same raw diff offsets.

Original critical shape:
```asm
83 EC 04              sub esp,4
A1 58 9D 43 00        mov eax,[00439D58]
66 83 78 56 00        cmp word ptr [eax+56h],0
53                    push ebx
56                    push esi
57                    push edi
8B F1                 mov esi,ecx
8B 86 94 00 00 00     mov eax,[esi+94h]
66 83 40 28 02        add word ptr [eax+28h],2
...
8B 8E 90 00 00 00     mov ecx,[esi+90h]
66 83 41 28 02        add word ptr [ecx+28h],2
8B 8E 90 00 00 00     mov ecx,[esi+90h]
66 FF 41 2A           inc word ptr [ecx+2Ah]
8B CE                 mov ecx,esi
E8 ...                call backdrop
```

Current manifest symbol critical drift:
```asm
83 EC 04              sub esp,4
A1 <global>           mov eax,[g_journeyState_00427e80]
66 8B 40 56           mov ax,word ptr [eax+56h]
53                    push ebx
66 89 44 24 06        mov word ptr [esp+6],ax
56                    push esi
57                    push edi
8B F1                 mov esi,ecx
8B 8E 94 00 00 00     mov ecx,[esi+94h]
F6 44 24 0E 00        test byte ptr [esp+0Eh],0
...
8B 86 90 00 00 00     mov eax,[esi+90h]
8B CE                 mov ecx,esi
66 83 40 28 02        add word ptr [eax+28h],2
```

Non-maskable blockers:
- Gate expression: original is a dead `cmp word ptr [eax+56h],0`.
  The best current manifest symbol emits a word load, stack spill, and
  dead `test byte ptr [esp+0Eh],0`. Direct volatile/explicit word-pointer
  probes emit `test byte ptr [eax+56h],0`. These are opcode and instruction
  schedule differences, not legal relocation masks.
- Stack slot: a volatile scratch can force `sub esp,4`, but it also emits an
  extra dead stack read/store (`test byte ptr [esp+0],0` or `mov [esp],0`).
  That extra opcode is not maskable.
- Layer pointer schedule: original uses `eax` for layer 1, then `ecx` for
  layer 0, and only sets `ecx=this` immediately before the backdrop call.
  The near semantic variants either use `ecx` for layer 1 or move
  `ecx=this` too early before the layer-0 add. Register/scheduler drift is
  not maskable.

Probe file:
- `src/otwin/_recovery/river/update_river_crossing_overlay_20260602_wip.cpp`
- The probe TU is default-disabled with
  `OTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260602_PROBES 0`.

Probe results:
- `Alt14`-`Alt18`: force stack slot with volatile scratch plus alternate
  volatile gate spellings (`!`, `!= 0`, `<= 0`, `< 1`). All produced
  `sub esp,4; mov eax,[g]; test byte ptr [eax+56h],0; test byte ptr [esp],0`
  before saved-register pushes.
- `Alt19`-`Alt21`: no stack slot with alternate volatile gate spellings.
  All collapsed to the existing no-stack `test byte ptr [eax+56h],0` shape.
- `Alt22`-`Alt28`: explicit `volatile short*`/`volatile unsigned short*`
  casts and offset arithmetic. All still emitted `test byte ptr [eax+56h],0`.
- `Alt29`: no-optimization sanity check. It emitted an EBP frame,
  `movsx eax,word ptr [eax+56h]`, `test eax,eax`, and a real branch, which is
  much farther from the optimized original.
- `Alt30`-`Alt33`: non-volatile empty-if/expression probes. Optimized
  no-stack forms delete the journey-state gate entirely; stack forms keep only
  the forced stack-slot read and still lose the original gate load/compare.
- Compile-only `/d2` flag check (`norecy`, `norisc`, `noimmreg`, `noforder`,
  `nosched`, `nofpeep`, `nostack`, `nocombine`) did not produce the target
  `66 83 78 56 00` sequence. Each retained the `F6 40 56 00` byte-test shape
  in the optimized probe object.

Current status:
- No byte-identical or mask-only-valid semantic C++ candidate found.
- Legal masks would be limited to the global load operand and the direct
  call rel32 operands after the instruction stream matches. The residual
  still contains opcode, stack-layout, instruction-order, and register
  allocation differences, so no mask proposal is defensible.

Build caveat during this pass:
- After the initial successful baseline build/diff, a separate unrelated WIP
  source appeared and broke full candidate linking:
  `src_otwin__recovery_trail_add_trail_delay_days_20260602b_wip.obj`
  references unresolved
  `TrailCalendarState_00416380_20260602b::OtAdvanceTrailCalendarDependency_RealCpp`.
- I did not edit that unrelated file. Probe validation after that point used
  compile-only object disassembly for this isolated river TU.
