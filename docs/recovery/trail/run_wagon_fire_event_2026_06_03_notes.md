# OtRunWagonFireEvent_00018040 WIP Notes

## Target

- Function: `OtRunWagonFireEvent_00018040`
- Original: `Oregon32.exe` VA `0x00418040`, RVA `0x00018040`
- Size: `0x1d7` bytes
- Current manifest symbol: `_OtRunWagonFireEvent_00018040_Wip`
- Current manifest note: WIP semantic conversion, measured `467/471`
  residual on 2026-05-21.

## Dossier

- Manifest row: `tools/otmatch/functions.vc40-real-cpp.csv`
- Primary Ghidra decompile:
  `tools/ghidra/otwin32/output/ninetythird_graphics_decompile.c`
- Current broad WIP:
  `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`
- Isolated WIP source:
  `src/otwin/_recovery/trail/run_wagon_fire_event_20260603_wip.cpp`

Recovered behavior:

- Allocate a 13-entry trail event adjustment list and clear it through
  `OtClearEventAdjustmentList`.
- For each supply category, roll `OtRandomBelow(2)` as a gate. If the gate is
  nonzero, roll a loss up to the current journey count plus one.
- Loss slots use the shared adjustment-list layout:
  `entries[1]` clothing, `entries[2]` bullets, `entries[3]` wagon wheels,
  `entries[4]` wagon axles, `entries[5]` wagon tongues, and `entries[6]`
  combined food.
- Prime the active trail event context, apply clamped losses, format the
  destroyed-item list, format message `0x33c`, and post the message with
  `SendMessageA(..., 0x477, event->message_count, g_trailEventMessageBuffer)`
  when the party is still alive or the runner has exactly one message queued.

Important layout notes:

- `JourneyState +0x9a`: clothing count.
- `JourneyState +0x9c`: bullet count.
- `JourneyState +0x9e`: wagon wheel count.
- `JourneyState +0xa0`: wagon axle count.
- `JourneyState +0xa2`: wagon tongue count.
- `JourneyState +0xa4`: whole food count.
- `JourneyState +0xa6`: fractional food count.
- `TrailEventRunner +0x06`: message count.

## WIP Source

The candidate is default-disabled:

```text
/DOTWIN_ENABLE_RUN_WAGON_FIRE_EVENT_20260603_WIP=1
```

Focused candidate symbol:

```text
?OtRunWagonFireEvent_20260603_Wip@TrailEventRunner_00418040_20260603@@QAEXXZ
```

Initial source shape:

- Uses a global `new EventAdjustmentList_00418040_20260603` expression so VC4
  has a chance to reproduce the original EH/new/delete frame.
- Keeps the source-level roll order from the original disassembly:
  wheels, combined food, axles, tongues, bullets, clothing.
- Uses unique dependency stubs for the apply-loss, format-list, format-message,
  and prime-context member calls so the accepted manifest symbols remain
  untouched.

## Validation

Commands used:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40-wagonfire-disabled-20260603 `
  -DefaultOptimization /Od -SemanticOptimization /O1

powershell -NoProfile -ExecutionPolicy Bypass `
  -Command "& tools\otmatch\build-match-candidates.ps1 `
    -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
    -OutputDirectory artifacts\otmatch\vc40-wagonfire-enabled-gx-20260603 `
    -DefaultOptimization /Od -SemanticOptimization /O1 `
    -ExtraCompileFlags @('/GX','/DOTWIN_ENABLE_RUN_WAGON_FIRE_EVENT_20260603_WIP=1')"

C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /GX `
  /DOTWIN_ENABLE_RUN_WAGON_FIRE_EVENT_20260603_WIP=1 `
  /Foartifacts\otmatch\vc40-wagonfire-focused-link-20260603\run_wagon_fire_event_20260603_wip.obj `
  src\otwin\_recovery\trail\run_wagon_fire_event_20260603_wip.cpp

C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF `
  /DEBUG /FORCE:UNRESOLVED `
  /MAP:artifacts\otmatch\vc40-wagonfire-focused-link-20260603\wagonfire-focused.map `
  /PDB:artifacts\otmatch\vc40-wagonfire-focused-link-20260603\wagonfire-focused.pdb `
  /OUT:artifacts\otmatch\vc40-wagonfire-focused-link-20260603\wagonfire-focused.dll `
  artifacts\otmatch\vc40-wagonfire-focused-link-20260603\run_wagon_fire_event_20260603_wip.obj

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00018040 -Size 0x1d7 `
  -CandidatePath artifacts\otmatch\vc40-wagonfire-focused-link-20260603\wagonfire-focused.dll `
  -CandidateMapPath artifacts\otmatch\vc40-wagonfire-focused-link-20260603\wagonfire-focused.map `
  -CandidateSymbol "?OtRunWagonFireEvent_20260603_Wip@TrailEventRunner_00418040_20260603@@QAEXXZ" `
  -DumpHex
```

Results:

- Default-disabled full build compiled the new TU but failed at the final link
  step with `LINK : fatal error LNK1141: failure during build of exports file`.
  The same failure reproduced in the enabled full build, including the `/GX`
  focused build, so no full candidate DLL diff was possible.
- The `/GX` object is the meaningful candidate shape. Without `/GX`, VC4 emits
  no original-style compiler EH frame, saves only `esi`/`edi`, and uses `edi`
  for `this`; that shape is not close.
- A focused `/FORCE:UNRESOLVED` link of only the `/GX` object produced
  `artifacts/otmatch/vc40-wagonfire-focused-link-20260603/wagonfire-focused.dll`
  and map. This is not promotion-quality verification because unresolved
  dependency operands are forced, but it gives a stable byte and disassembly
  comparison for the candidate body.
- Focused candidate symbol:
  `?OtRunWagonFireEvent_20260603_Wip@TrailEventRunner_00418040_20260603@@QAEXXZ`
- Focused candidate RVA: `0x00001020`
- Raw focused-link residual: `136/471`.

Raw focused-link diff offsets:

```text
0x5, 0xc, 0xd, 0xe, 0xf, 0x17, 0x23, 0x24, 0x25, 0x26,
0x2e, 0x2f, 0x3c, 0x40, 0x42, 0x43, 0x44, 0x45, 0x47,
0x52, 0x53, 0x5e, 0x5f, 0x60, 0x61, 0x6c, 0x6d, 0x72,
0x7a, 0x7b, 0x86, 0x87, 0x88, 0x89, 0x8c, 0x8d, 0x8e,
0x8f, 0xa4, 0xa5, 0xaa, 0xb2, 0xb3, 0xbe, 0xbf, 0xc0,
0xc1, 0xcc, 0xcd, 0xd2, 0xda, 0xdb, 0xe6, 0xe7, 0xe8,
0xe9, 0xf4, 0xf5, 0xfa, 0x102, 0x103, 0x10e, 0x10f,
0x110, 0x111, 0x11c, 0x11d, 0x122, 0x12a, 0x12b, 0x136,
0x137, 0x138, 0x139, 0x144, 0x145, 0x14a, 0x152, 0x153,
0x157, 0x159, 0x15a, 0x15b, 0x15c, 0x15e, 0x160, 0x161,
0x162, 0x163, 0x169, 0x16a, 0x16b, 0x16c, 0x16e, 0x170,
0x171, 0x172, 0x173, 0x176, 0x177, 0x178, 0x179, 0x180,
0x181, 0x182, 0x183, 0x185, 0x186, 0x187, 0x188, 0x18b,
0x18c, 0x18d, 0x18e, 0x190, 0x191, 0x192, 0x193, 0x1a1,
0x1a2, 0x1a3, 0x1a4, 0x1ad, 0x1ae, 0x1af, 0x1b0, 0x1ba,
0x1bb, 0x1bc, 0x1bd, 0x1be, 0x1c0, 0x1c1, 0x1c2, 0x1c3,
0x1cf
```

The focused link leaves normal address/call operands different, and because
the dependency symbols were unresolved the three `__except_list` bytes at
`0x005`, `0x017`, and `0x1cf` are link artifacts rather than source-shape
differences.

Non-maskable blocker:

```text
0x02e, 0x02f, 0x03c, 0x040, 0x047, 0x072, 0x0aa, 0x0d2,
0x0fa, 0x122, 0x14a, 0x157, 0x15e, 0x16e, 0x1be
```

Those bytes are the `esi`/`edi` adjustment-list role inversion:

- Original after `operator new`: raw allocation temp in `edi`, constructed and
  durable adjustment-list pointer in `esi`.
- Current `/GX` candidate: raw allocation temp in `esi`, constructed and
  durable adjustment-list pointer in `edi`.
- The rest of the branch layout, EH prologue/epilogue length, random-roll
  order, journey-state load schedule, message dispatch tail, and function size
  align in the `/GX` candidate.

Tried source-shaping levers:

- Plain compiler-managed `new EventAdjustmentList`.
- `register` on the adjustment-list local.
- Split declaration/assignment for the adjustment-list local.
- Separate allocation/result alias locals.
- Manual `operator new` plus explicit construct helper. This got the durable
  list into `esi` but lost the compiler-managed EH frame and `ebx` this-pointer
  shape, so it was worse and was not retained.

Current endpoint: not byte-close. Leave the TU default-disabled. The next
productive lever is a per-file `/GX` build-script hook plus further
source-shaping specifically aimed at swapping VC4's raw allocation temp and
durable list pointer roles without losing the compiler-generated new cleanup
frame.

## 2026-06-04 Follow-Up

See `run_wagon_fire_event_2026_06_03_attempt2_notes.md` for the continuation
result. Removing the explicit `event = this` local in the attempt2 TU made the
focused `/GX` candidate use the original allocator roles (`EDI` raw allocation
temp, `ESI` durable adjustment list) and reduced the focused residual to
`121/471`, with the remaining bytes classified as address/import/direct-call or
focused-link SEH artifacts. Full candidate DLL verification is still blocked by
`LNK1141`, so the row was not promoted.
