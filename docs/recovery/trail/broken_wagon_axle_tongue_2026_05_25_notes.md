# Broken Wagon Axle/Tongue WIP Notes - 2026-05-25

Scope: `OtRunBrokenWagonAxleEvent` at `0x004172d0` and
`OtRunBrokenWagonTongueEvent` at `0x00417350`.

Current best readable variants from a clean lane build:

- Axle: `?OtRunBrokenWagonAxleEventAlt2_004172d0_RealCpp@TrailEventRunner_004172d0@@QAEXXZ`,
  candidate RVA `0x00044600`, residual `54/113`.
- Tongue: `?OtRunBrokenWagonTongueEventAlt2_00417350_RealCpp@TrailEventRunner_00417350@@QAEXXZ`,
  candidate RVA `0x00044990`, residual `55/113`.

The leading `LoadStringA` sequence matches instruction shape apart from normal
global/IAT relocation bytes. The remaining non-maskable drift starts at the
broken-supply argument setup and continues through the spare-flag tail.

Original axle setup after `LoadStringA`:

```asm
push 4
mov ecx,[g_journeyState]
mov [g_trailEventTextArgument],g_trailEventTempText
mov ax,[ecx+0a0h]
push eax
push esi
call OtResolveBrokenSupplyEventDependency
```

Best C++ variant still emits:

```asm
push 4
mov ecx,[g_journeyState]
mov [g_trailEventTextArgument],g_trailEventTempText
mov dx,[ecx+0a0h]
push edx
push esi
call OtResolveBrokenSupplyEventDependency
```

Original axle tail keeps the reloaded journey pointer in `ecx`, the route-stop
field pointer in `edi`, route flags in `si`, and the masked spare flag in `dx`.
The best C++ variant keeps the journey pointer in `esi`, route flags in `cx`,
and stores through `edi`. Tongue has the same issue, with the original using
`edx` for the journey pointer and `cx` for the masked spare flag.

Additional variants that tried delayed `g_journeyState` loads, reference-backed
route flags, explicit pointer arithmetic, and declaration-order changes did not
improve the residuals. In one probe batch, adding many variants in the same TU
changed VC4 allocation for earlier variants, so future probing should isolate
new shapes or preserve the current WIP symbol layout.

## 2026-06-02 axle retry

Command lane:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-broken-axle `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Stable retained-source scan still has axle Alt8 as best:

- `?OtRunBrokenWagonAxleEventAlt8_004172d0_RealCpp@TrailEventRunner_004172d0@@QAEXXZ`
- Candidate RVA `0x00052040`
- Residual `57/113`
- Raw diff offsets:
  `0x2, 0x3, 0x4, 0x5, 0xc, 0xd, 0xe, 0xf, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x38, 0x39, 0x3a, 0x40, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x4d, 0x53, 0x58, 0x5d, 0x5e, 0x5f, 0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6d, 0x6e, 0x6f, 0x70`.

The manifest WIP symbol
`?OtRunBrokenWagonAxleEventAlt1_004172d0_RealCpp@TrailEventRunner_004172d0@@QAEXXZ`
is worse in this retained-source build: candidate RVA `0x00051cd0`,
residual `101/113`.

Temporary source-only probes were not retained because they did not close the
row. The tried shapes combined Alt8's direct `LoadStringA` IAT call with split
`spare_flag` temporaries, scoped resolver lifetimes, register `source` inside
the resolver argument comma expression, and explicit flag-field pointer
arithmetic. None produced a stable byte-identical or mask-only candidate.

Current non-maskable blockers in Alt8:

- Resolver argument setup still emits `mov dx,[ecx+0a0h]` / `push edx` at
  raw offsets `0x30` and `0x35`; the original emits
  `mov ax,[ecx+0a0h]` / `push eax`.
- The tail reloads `g_journeyState` into `esi` and keeps route flags in `cx`;
  the original reloads journey into `ecx`, computes the flag-field pointer in
  `edi`, keeps route flags in `si`, and stores the final axle count through
  `[ecx+0a0h]`.
- These are opcode/register and addressing-mode differences, not relocation or
  direct-call bytes, so no masks are valid for the residual.

## 2026-06-02 tongue retry

Command lane:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\agent-broken-tongue `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Retained-source final scan:

- Current manifest WIP symbol
  `?OtRunBrokenWagonTongueEventAlt1_00417350_RealCpp@TrailEventRunner_00417350@@QAEXXZ`
  remains at `101/113`, candidate RVA `0x000529b0`.
- Best retained variants are still:
  `?OtRunBrokenWagonTongueEventAlt6_00417350_RealCpp@TrailEventRunner_00417350@@QAEXXZ`,
  candidate RVA `0x00052c30`, residual `59/113`; and
  `?OtRunBrokenWagonTongueEventAlt8_00417350_RealCpp@TrailEventRunner_00417350@@QAEXXZ`,
  candidate RVA `0x00052d20`, residual `59/113`.
- Raw diff offsets for Alt6:
  `0x2, 0x3, 0x4, 0x5, 0xc, 0xd, 0xe, 0xf, 0x18, 0x19, 0x1a, 0x1b, 0x20, 0x21, 0x22, 0x23, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x30, 0x35, 0x38, 0x39, 0x3a, 0x40, 0x41, 0x42, 0x43, 0x44, 0x46, 0x4a, 0x4d, 0x50, 0x53, 0x58, 0x5b, 0x5d, 0x5e, 0x5f, 0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6d, 0x6e, 0x6f, 0x70`.

Temporary source-only probes were removed because none beat or materially
changed the `59/113` floor. Tried shapes included split `tongues` assignment
before the resolver, register and non-register supply temporaries, pointer-backed
tongue-count loads, scoped resolver lifetimes, copied wheel Alt23-style tail
lifetimes, and no-`optimize("a")` variants. Tied probes collapsed to the same
Alt6 code shape.

Current non-maskable blocker in Alt6:

- Resolver setup still emits `mov dx,[ecx+0a2h]` / `push edx` at raw offsets
  `0x30` and `0x35`; the original emits `mov ax,[ecx+0a2h]` / `push eax`.
- The tail reloads `g_journeyState` into `edi`, computes the route-stop pointer
  in `ecx`, keeps route flags in `dx`, and masks in `si`. The original reloads
  journey into `edx`, computes the route-stop pointer in `edi`, keeps route
  flags in `si`, and masks in `cx`.
- The remaining differences include opcode/register choices, addressing modes,
  branch distances, byte-vs-word xor shape, and final store base register. They
  are not valid relocation/direct-call masks, so no mask-only candidate was
  found.
