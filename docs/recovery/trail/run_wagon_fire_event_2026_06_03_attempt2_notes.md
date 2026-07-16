# OtRunWagonFireEvent_00018040 Attempt 2 Notes

## Target

- Function: `OtRunWagonFireEvent_00018040`
- Original: `Oregon32.exe` VA `0x00418040`, RVA `0x00018040`
- Size: `0x1d7` bytes
- Current manifest symbol:
  `?OtRunWagonFireEvent_20260604_RealCpp@TrailEventRunner_00418040_20260604@@QAEXXZ`
- Attempt 2 source:
  `src/otwin/_recovery/trail/run_wagon_fire_event_20260603_attempt2_wip.cpp`

The attempt2 TU is default-disabled through
`OTWIN_ENABLE_RUN_WAGON_FIRE_EVENT_20260603_ATTEMPT2_WIP`.

## Final Product Match, 2026-07-16

The Product source now calls a genuine direct
`__declspec(dllimport) SendMessageA` declaration instead of the synthetic
`PTR_SendMessageA_0040feb0` dependency. This preserves the original VC4
instruction stream while allowing the hardened verifier to prove that the
masked call operand resolves to `USER32.dll!SendMessageA`.

Two fresh isolated `/Gd /Zl /GX /O1` compiles produced byte-identical objects
(SHA-256
`DA9E235EDAF052CEF2806D4DCF14D423BBA32FD4CB5E90B0310BB233612B78FA`).
The integrated candidate in `a/checkpoint50_wagon_fire_integrated_v1` matches
all 327 unmasked bytes of the 471-byte function. Its 144 masked bytes are
fully validated EH, global/IAT, or direct-call/address operands, with no
import-identity error and no hard residual.

The canonical no-ASM Product graph also links strictly with 208 objects in
`a/checkpoint50_wagon_fire_product_v1`. The manifest row is therefore promoted
to `match`. The historical investigation below is retained as probe history;
its earlier WIP endpoint is superseded by this result.

## Product Promotion, 2026-06-04

The attempt2 shape was promoted to
`src/otwin/trail/wagon_fire_event_20260604.cpp` with a per-file `/GX` compile
hook in `tools/otmatch/build-match-candidates.ps1`.

Promoted symbol:

```text
?OtRunWagonFireEvent_20260604_RealCpp@TrailEventRunner_00418040_20260604@@QAEXXZ
```

Validation artifact:

```text
a/wfire_promote1/otwin-match-candidates.dll
a/wfire_promote1/otwin-match-candidates.map
```

Fresh full-manifest verification after redirecting the row and re-anchoring
`write_char`/`OtMfcSehUnwindFunclet_00422080` used the current tree build in
`a/current156`:

```text
match: 700
mismatch: 156
```

The final raw residual for the promoted symbol is `128/471`, and every
remaining byte is covered by legal relocation/call/global/import/EH masks:

```text
12-15 35-38 66-69 82-85 94-97 108-111 122-125 134-137
140-143 164-167 178-181 190-193 204-207 218-221 230-233
244-247 258-261 270-273 284-287 298-301 310-313 324-327
338-341 345-348 352-355 361-364 368-371 374-377 384-387
389-392 395-398 400-403 417-420 429-432 442-445 448-451
```

Layout-sensitive row re-anchors for this link:

- `write_char`: `0x00073fe0`
- `OtMfcSehUnwindFunclet_00422080`: `0x0006b6e0`

## Retained Source Shape

Focused symbol:

```text
?OtRunWagonFireEvent_20260603_Attempt2_Wip@TrailEventRunner_00418040_20260603_Attempt2@@QAEXXZ
```

The retained candidate is readable VC4 C++ with a compiler-managed
`new EventAdjustmentList_00418040_20260603_Attempt2` expression. `/GX` is still
required for VC4 to emit the original broad EH/new cleanup frame.

Behavior modeled:

- Allocate and clear a 13-entry event adjustment list.
- Roll gated wagon-fire losses in original order: wheels, combined food,
  axles, tongues, bullets, clothing.
- Prime active event context, apply clamped losses, format destroyed items,
  format message `0x33c`, and post `SendMessageA(..., 0x477, message_count,
  g_trailEventMessageBuffer)` when the party/dialog state allows it.

## Validation

Default-disabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\rwfe2d `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Enabled final build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -Command "& tools\otmatch\build-match-candidates.ps1 `
    -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
    -OutputDirectory a\rwfe2final `
    -DefaultOptimization /Od -SemanticOptimization /O1 `
    -ExtraCompileFlags @('/GX','/DOTWIN_ENABLE_RUN_WAGON_FIRE_EVENT_20260603_ATTEMPT2_WIP=1')"
```

Final diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00018040 -Size 0x1d7 `
  -CandidatePath a\rwfe2final\otwin-match-candidates.dll `
  -CandidateMapPath a\rwfe2final\otwin-match-candidates.map `
  -CandidateSymbol "?OtRunWagonFireEvent_20260603_Attempt2_Wip@TrailEventRunner_00418040_20260603_Attempt2@@QAEXXZ" `
  -DumpHex
```

Result:

- Candidate artifact: `a/rwfe2final/otwin-match-candidates.dll`
- Candidate map: `a/rwfe2final/otwin-match-candidates.map`
- Candidate RVA: `0x0005f030`
- Raw residual: `142/471`

Raw diff offsets:

```text
0xc, 0xd, 0xe, 0xf, 0x23, 0x24, 0x25, 0x2e, 0x2f,
0x3c, 0x40, 0x42, 0x43, 0x44, 0x45, 0x47, 0x52,
0x53, 0x54, 0x5e, 0x5f, 0x60, 0x61, 0x6c, 0x6d,
0x6e, 0x72, 0x7a, 0x7b, 0x7c, 0x86, 0x87, 0x88,
0x89, 0x8c, 0x8d, 0x8e, 0x8f, 0xa4, 0xa5, 0xa6,
0xaa, 0xb2, 0xb3, 0xb4, 0xbe, 0xbf, 0xc0, 0xc1,
0xcc, 0xcd, 0xce, 0xd2, 0xda, 0xdb, 0xdc, 0xe6,
0xe7, 0xe8, 0xe9, 0xf4, 0xf5, 0xf6, 0xfa, 0x102,
0x103, 0x104, 0x10e, 0x10f, 0x110, 0x111, 0x11c,
0x11d, 0x11e, 0x122, 0x12a, 0x12b, 0x12c, 0x136,
0x137, 0x138, 0x139, 0x144, 0x145, 0x146, 0x14a,
0x152, 0x153, 0x157, 0x159, 0x15a, 0x15b, 0x15c,
0x15e, 0x160, 0x161, 0x162, 0x163, 0x169, 0x16a,
0x16b, 0x16c, 0x16e, 0x170, 0x171, 0x172, 0x173,
0x176, 0x177, 0x178, 0x179, 0x180, 0x181, 0x182,
0x183, 0x185, 0x186, 0x187, 0x188, 0x18b, 0x18c,
0x18d, 0x18e, 0x191, 0x192, 0x193, 0x1a1, 0x1a2,
0x1a3, 0x1a4, 0x1ad, 0x1ae, 0x1af, 0x1b0, 0x1ba,
0x1bb, 0x1bc, 0x1bd, 0x1be, 0x1c0, 0x1c1, 0x1c2
```

Focused object-only `/FORCE:UNRESOLVED` probes also reproduced the previous
`136/471` residual at candidate RVA `0x00001020`; the full linked artifact is
the better retained validation because normal direct-call/data operands are
resolved in the candidate DLL.

## Source Tweaks Tried

These source-only variants all collapsed to the same focused byte shape and
did not move the allocator register roles:

- Split declaration/assignment:
  `EventAdjustmentList* adjustments; adjustments = new EventAdjustmentList;`
- Explicit null initialization before assignment:
  `EventAdjustmentList* adjustments = 0; adjustments = new EventAdjustmentList;`
- `register` on the durable adjustment-list pointer.
- Separate `constructed_adjustments` and `adjustments` pointer names.

Nearby `abandoned_wagon_event_20260602_wip.cpp` documents the same VC4
compiler-managed `new` allocator/register blocker, so this appears to be a
repeatable source-shape limitation rather than a local naming issue.

## Mask Analysis

The following offset ranges are legal mask candidates because the instruction
shape is aligned and only address/import/direct-call operands differ:

- `0x0c-0x0f`: compiler EH handler pointer.
- `0x23-0x26`, `0x42-0x45`: direct call operands for allocation and
  constructor.
- `0x52-0x55`, `0x6c-0x6f`, `0x7a-0x7d`, `0xa4-0xa7`,
  `0xb2-0xb5`, `0xcc-0xcf`, `0xda-0xdd`, `0xf4-0xf7`,
  `0x102-0x105`, `0x11c-0x11f`, `0x12a-0x12d`,
  `0x144-0x147`: direct call operands for `OtRandomBelow`.
- `0x5e-0x61`, `0x86-0x89`, `0x8c-0x8f`, `0xbe-0xc1`,
  `0xe6-0xe9`, `0x10e-0x111`, `0x136-0x139`, `0x18b-0x18e`:
  `g_journeyState` data operands.
- `0x152-0x155`, `0x159-0x15c`, `0x160-0x163`,
  `0x170-0x173`, `0x185-0x188`, `0x190-0x193`,
  `0x1c0-0x1c3`: direct call operands for trail-event helper calls and
  `operator delete`.
- `0x169-0x16c`, `0x176-0x179`, `0x180-0x183`,
  `0x1a1-0x1a4`, `0x1ad-0x1b0`: static text/global data operands.
- `0x1ba-0x1bd`: `SendMessageA` IAT operand.

The row is not mask-valid because non-maskable register-allocation bytes remain.

## Non-Maskable Blocker

Hard residual bytes:

```text
0x2e, 0x2f, 0x3c, 0x40, 0x47, 0x72, 0xaa, 0xd2,
0xfa, 0x122, 0x14a, 0x157, 0x15e, 0x16e, 0x1be
```

Those bytes are all the same allocator role inversion:

- Original after `operator new`: raw allocation temp in `EDI`, constructed and
  durable adjustment-list pointer in `ESI`.
- Attempt2 `/GX` candidate: raw allocation temp in `ESI`, constructed and
  durable adjustment-list pointer in `EDI`.

Representative original:

```asm
8b f8              mov edi,eax
be 00 00 00 00     mov esi,0
85 ff              test edi,edi
8b cf              mov ecx,edi
8b f0              mov esi,eax
66 89 46 xx        mov [esi+xx],ax
8b ce              mov ecx,esi
56                 push esi
```

Representative candidate:

```asm
8b f0              mov esi,eax
bf 00 00 00 00     mov edi,0
85 f6              test esi,esi
8b ce              mov ecx,esi
8b f8              mov edi,eax
66 89 47 xx        mov [edi+xx],ax
8b cf              mov ecx,edi
57                 push edi
```

Because these bytes encode real register selection in opcodes/modrm bytes and
not address/import/direct-call operands, this attempt is not promotable.

No manifest, backlog, generated exact files, or shared product TUs were edited.

## Continuation Probes, 2026-06-03

Builds were run from `O:\` with outputs under `a\...`:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -Command "& tools\otmatch\build-match-candidates.ps1 -Toolchain LegacyMsvc -VcToolsRoot C:\msdev -OutputDirectory a\rwfe2_probe0 -DefaultOptimization /Od -SemanticOptimization /O1 -ExtraCompileFlags @('/GX','/DOTWIN_ENABLE_RUN_WAGON_FIRE_EVENT_20260603_ATTEMPT2_WIP=1')"

powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00018040 -Size 0x1d7 -CandidatePath a\rwfe2_probe0\otwin-match-candidates.dll -CandidateMapPath a\rwfe2_probe0\otwin-match-candidates.map -CandidateSymbol "?OtRunWagonFireEvent_20260603_Attempt2_Wip@TrailEventRunner_00418040_20260603_Attempt2@@QAEXXZ" -DumpHex
```

The retained attempt2 source shape rebuilt successfully:

- Artifact: `a\rwfe2_probe0\otwin-match-candidates.dll`
- Candidate RVA: `0x0005fd40`
- Raw residual: `141/471`
- The remaining non-address residual is still the same allocator/register role
  inversion: original raw allocation temp in `EDI` and durable list in `ESI`;
  candidate raw allocation temp in `ESI` and durable list in `EDI`.

Measured source-shape probes:

- `a\rwfe2_probe1_adjust_first`: moved the adjustment-list declaration before
  the explicit `event = this` alias. Result stayed `141/471`; allocator and
  list stores stayed `esi` raw / `edi` durable.
- `a\rwfe2_probe2_register_both`: marked both `event` and `adjustments`
  `register`. Result `142/471`; allocator and list stores stayed `esi` raw /
  `edi` durable, with only linked address layout drift added.
- `a\rwfe2_probe3_local_new`: added a class-local `operator new` wrapper
  around `OtAllocateNewBlock_RealCpp`. Result `143/471`; allocator and list
  stores stayed `esi` raw / `edi` durable, and the wrapper added allocation
  call-target drift.
- `a\rwfe2_probe4_size_opt`: changed the scoped pragmas to size-oriented
  optimization (`s on`, `t off`). Result `450/471`. This did put the durable
  adjustment list in `ESI`, but VC4 emitted the compact EH-prolog helper form
  (`mov eax, handler; call ...`) instead of the original inline SEH prologue,
  shifting the whole body.
- `a\rwfe2_probe5_no_t`: kept size optimization off but disabled the time
  optimizer (`s off`, `t off`). Result also `450/471`, with the same useful
  `ESI` durable list assignment and the same non-original EH-prolog helper
  shape.

The optimizer probes narrow the blocker: `t on` is needed for the original
inline SEH/new cleanup frame, but with `t on` VC4 consistently assigns the
compiler-managed `new` raw temp to `ESI` and the durable object pointer to
`EDI`. Disabling `t` flips the object pointer to the original `ESI`, but also
changes the EH/prologue family and tail enough that the result is not
mask-valid.

Final status for this worker pass: not byte-closed and not mask-valid. The
retained attempt2 source was restored to the prior global-new, `s off`/`t on`
shape; only this notes file records the additional probes.

## Continuation, 2026-06-04

The retained attempt2 source now removes the explicit local
`TrailEventRunner* event = this` alias and uses the member object directly for
the prime-context call and `message_count` reads. That source-only change keeps
`this` in `EBX` but lets VC4 assign the compiler-managed `new` registers in the
original order:

- Original and new candidate: raw allocation temp in `EDI`, durable constructed
  adjustment list in `ESI`.
- Store/call sites now use `66 89 46 xx`, `8b ce`, and final `push esi`, matching
  the original instruction shape.

Focused validation artifact:

```text
a\wfire1_noevent\wagonfire-focused.dll
a\wfire1_noevent\wagonfire-focused.map
```

Focused symbol:

```text
?OtRunWagonFireEvent_20260603_Attempt2_Wip@TrailEventRunner_00418040_20260603_Attempt2@@QAEXXZ
```

Focused diff command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-bytes.ps1 -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" -OriginalRva 0x00018040 -Size 0x1d7 -CandidatePath a\wfire1_noevent\wagonfire-focused.dll -CandidateMapPath a\wfire1_noevent\wagonfire-focused.map -CandidateSymbol "?OtRunWagonFireEvent_20260603_Attempt2_Wip@TrailEventRunner_00418040_20260603_Attempt2@@QAEXXZ" -DumpHex
```

Result:

- Candidate RVA: `0x00001020`
- Raw focused residual: `121/471`
- Hard residual bytes: none found in focused disassembly.
- Prior hard bytes cleared:
  `0x2e, 0x2f, 0x3c, 0x40, 0x47, 0x72, 0xaa, 0xd2, 0xfa, 0x122, 0x14a, 0x157, 0x15e, 0x16e, 0x1be`.

The remaining focused-link differences are legal address/import/direct-call or
SEH-link artifact operands:

- `0x005`, `0x017`, `0x1cf`: focused-link `__except_list` artifact bytes.
- `0x0c-0x0f`: compiler EH handler pointer.
- `0x23-0x26`, `0x42-0x45`: `operator new` and constructor direct-call
  operands.
- `0x52-0x53`, `0x6c-0x6d`, `0x7a-0x7b`, `0xa4-0xa5`, `0xb2-0xb3`,
  `0xcc-0xcd`, `0xda-0xdb`, `0xf4-0xf5`, `0x102-0x103`, `0x11c-0x11d`,
  `0x12a-0x12b`, `0x144-0x145`: `OtRandomBelow` direct-call operands whose
  remaining bytes happen to match in the focused link.
- `0x5e-0x61`, `0x86-0x89`, `0x8c-0x8f`, `0xbe-0xc1`, `0xe6-0xe9`,
  `0x10e-0x111`, `0x136-0x139`, `0x18b-0x18e`: `g_journeyState` data operands.
- `0x152-0x153`, `0x159-0x15c`, `0x160-0x163`, `0x170-0x173`,
  `0x185-0x188`, `0x190-0x193`, `0x1c0-0x1c3`: direct-call operands for
  trail-event helper calls and `operator delete`.
- `0x169-0x16c`, `0x176-0x179`, `0x180-0x183`, `0x1a1-0x1a4`,
  `0x1ad-0x1b0`: static text/global data operands.
- `0x1ba-0x1bd`: `SendMessageA` IAT operand.

Additional probes:

- `a\wfire1_constptr`: making the adjustment-list pointer itself `const`
  stayed byte-identical to the old baseline at `136/471`.
- C2 flag spike on the old baseline source:
  `/d2noimmreg` and `/d2noforder` stayed `136/471`; `/d2norecy` and
  `/d2norisc` regressed to `165/471`; `/d2nosched` regressed to `208/471`;
  `/d2sched1`, `/d2sched2`, and `/d2sched10` regressed to `213/471`.

Build integration status:

- Single-file default-disabled compile passed:
  `a\wfire1_disabledcheck\run_wagon_fire_event_20260603_attempt2_wip.disabled.obj`.
- A full enabled build with global `/GX` still fails at
  `LINK : fatal error LNK1141: failure during build of exports file`.
- Rebuilding the repo objects without global `/GX`, recompiling only the
  attempt2 object with `/GX`, and relinking through a response file also hits
  `LNK1141`.
- A full default-disabled build to `a\wfired` also hits `LNK1141`, so the link
  failure is not specific to the no-`event` source variant.

Current endpoint: focused-link mask-only-valid source shape, but not promoted
because no manifest-quality full candidate DLL was produced in this pass.
