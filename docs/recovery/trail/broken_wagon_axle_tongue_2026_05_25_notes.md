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
