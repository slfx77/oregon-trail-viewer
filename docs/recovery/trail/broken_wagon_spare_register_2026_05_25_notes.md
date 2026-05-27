# Broken Wagon Spare Register Probe - 2026-05-25

Scope: isolated no-ASM/no-_emit probes for `OtRunBrokenWagonAxleEvent`
(`0x004172d0`) and `OtRunBrokenWagonTongueEvent` (`0x00417350`).

File:

- `src/otwin/_recovery/trail/broken_wagon_spare_register_wip.cpp`

Goal was to find a readable byte-closed C++ shape that loads the broken supply
count through `AX`/`EAX` before `OtResolveBrokenSupplyEventDependency`, then
keeps returned `AX` live through the route-stop flag adjustment.

Results from:

```powershell
./tools/otmatch/build-match-candidates.ps1 `
  -OutputDirectory artifacts/otmatch/vc40-bwagon-spare-register `
  -Toolchain LegacyMsvc
```

Best default `/O1` probes after adding all variants:

- Axle: `?OtRunBrokenWagonAxleEventAxProbe2_004172d0@TrailEventRunner_BrokenWagonSpare@@QAEXXZ`,
  candidate RVA `0x0004c210`, residual `58/113`.
- Tongue: `?OtRunBrokenWagonTongueEventAxProbe2_00417350@TrailEventRunner_BrokenWagonSpare@@QAEXXZ`,
  candidate RVA `0x0004c440`, residual `59/113`.

Results from:

```powershell
./tools/otmatch/build-match-candidates.ps1 `
  -OutputDirectory artifacts/otmatch/vc40-bwagon-spare-register-o2 `
  -Toolchain LegacyMsvc `
  -SemanticOptimization /O2
```

Best `/O2` probe:

- Axle: `?OtRunBrokenWagonAxleEventAxProbe2_004172d0@TrailEventRunner_BrokenWagonSpare@@QAEXXZ`,
  candidate RVA `0x0004d180`, residual `58/113`.

No probe closed. No masks are valid for these residuals; the differences include
instruction/register shape, not only relocation bytes.

Disassembly note for the best `/O1` axle probe: returned `AX` remains live after
the resolver, but VC4 still emits `mov dx,[ecx+0a0h]; push edx` for the supply
argument instead of the target `mov ax,[ecx+0a0h]; push eax`. The tail also
continues to allocate the reloaded journey pointer and route-stop flag pointer
differently from the original `ECX`/`EDI`/`SI` shape.
