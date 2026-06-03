# OtInitializeJourneyRuntime 2026-06-03 WIP Notes

Target: `OtInitializeJourneyRuntime_0001a120`, `Oregon32.exe` RVA
`0x0001a120`, VA `0x0041a120`, manifest size `0x12e` / 302 bytes.
Current manifest candidate symbol remains `_OtInitializeJourneyRuntime_0001a120_Wip`.

Owned WIP artifact:
`src/otwin/_recovery/trail/initialize_journey_runtime_20260603_wip.cpp`.
The TU is default-disabled behind
`OTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260603_WIP` and exposes focused
20260603 candidate symbols only when enabled.

Builds:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory a\ijr1 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_INITIALIZE_JOURNEY_RUNTIME_20260603_WIP=1
```

The standard focused build succeeds, but without `/GX` the candidates do not
emit the original VC4 C++ cleanup frame and diff at `296/302`, `296/302`,
`297/302`, and `301/302` raw bytes for `ModuleLocal`, `GlobalFirstArg`,
`AssignInCall`, and `CommaNameAssign` respectively.

The useful comparison path is the same as the 2026-06-02 attempt: recompile
only this WIP object with `/GX`, then relink the focused object set into
`a\ijr1\otwin-match-candidates-gx.dll`.

Best `/GX` result:

- Symbol: `_OtInitializeJourneyRuntime_0001a120_20260603_GlobalFirstArg`
- Artifact: `a\ijr1\otwin-match-candidates-gx.dll`
- Map: `a\ijr1\otwin-match-candidates-gx.map`
- Candidate RVA: `0x00051520`
- Raw diff: `94 / 302`

Other `/GX` results:

- `_OtInitializeJourneyRuntime_0001a120_20260603_ModuleLocal`: candidate RVA
  `0x000513d0`, raw diff `96 / 302`.
- `_OtInitializeJourneyRuntime_0001a120_20260603_AssignInCall`: candidate RVA
  `0x00051670`, raw diff `95 / 302`.
- `_OtInitializeJourneyRuntime_0001a120_20260603_CommaNameAssign`: candidate
  RVA `0x000517c0`, raw diff `96 / 302`.
- `_OtInitializeJourneyRuntime_0001a120_20260603_NoGlobalOpt`: candidate RVA
  `0x00051910`, raw diff `274 / 302`; scoped `#pragma optimize("g", off)`
  changes the prologue, frame layout, and allocation blocks, so it is not a
  close path.

Best raw diff offsets for `GlobalFirstArg`:

```text
0xd, 0xe, 0xf, 0x1d, 0x1e, 0x1f, 0x20, 0x2b, 0x2c, 0x4a,
0x4b, 0x56, 0x57, 0x58, 0x59, 0x5c, 0x5d, 0x5e, 0x5f, 0x69,
0x6a, 0x71, 0x72, 0x73, 0x74, 0x77, 0x78, 0x79, 0x7a, 0x81,
0x82, 0x9b, 0x9c, 0xa6, 0xa7, 0xb8, 0xb9, 0xba, 0xbb, 0xbc,
0xbd, 0xbe, 0xbf, 0xc0, 0xc1, 0xc2, 0xc3, 0xc4, 0xc5, 0xc8,
0xc9, 0xca, 0xcb, 0xcf, 0xd0, 0xd1, 0xd2, 0xd7, 0xd8, 0xd9,
0xda, 0xdd, 0xde, 0xdf, 0xe0, 0xe3, 0xe4, 0xe5, 0xe6, 0xe8,
0xe9, 0xea, 0xeb, 0xed, 0xee, 0xf3, 0xf4, 0xf5, 0xf6, 0xfc,
0x102, 0x103, 0x104, 0x105, 0x10d, 0x10e, 0x10f, 0x110,
0x113, 0x114, 0x115, 0x116, 0x11c, 0x11d
```

The best candidate matches the EH prologue shape, allocation blocks, cleanup
state stores, grave-runtime delete funclet, post-init global tests, and direct
call instruction forms. The remaining promotability blocker is the
weather-resource argument schedule:

```text
Original 0xbc-0xc6:
68 b0 04 00 00 8b 35 a8 90 43 00
push 4b0h; mov esi,[g_resourceModule]

Best candidate 0xbc-0xc6:
8b 35 14 80 07 10 68 b0 04 00 00
mov esi,[g_resourceModule]; push 4b0h
```

Offsets `0xbc-0xc5` are therefore non-maskable instruction-order drift. They
are not address/import/direct-call operands. The later weather bytes keep the
right semantic call chain (`FindResourceA`, `LoadResource`, `LockResource`) and
the right registers once alignment resumes, but this one schedule inversion
prevents promotion.

Mask ranges that would be legal after fixing the schedule are address,
import, EH handler, or direct-call operands only:

- `0x0c-0x0f`: EH handler address operand.
- `0x1d-0x20`, `0x56-0x59`, `0x5c-0x5f`, `0x71-0x74`,
  `0x77-0x7a`, `0xb8-0xbb`, `0xc3-0xc6`, `0xc8-0xcb`,
  `0xf3-0xf6`, `0x102-0x105`, `0x113-0x116`: global/data/string
  address operands.
- `0xcf-0xd2`, `0xd7-0xda`, `0xe3-0xe6`: `FindResourceA`,
  `LoadResource`, and `LockResource` IAT operands.
- `0xdd-0xe0`, `0xe8-0xeb`: weather resource handle/data global stores.
- `0x2b-0x2e`, `0x4a-0x4d`, `0x69-0x6c`, `0x81-0x84`,
  `0x9b-0x9e`, `0xa6-0xa9`, `0xed-0xf0`, `0xfc-0xff`,
  `0x10d-0x110`, `0x11c-0x11f`: direct-call displacements.

Conclusion: not promotable. Preserve
`_OtInitializeJourneyRuntime_0001a120_20260603_GlobalFirstArg` as the best
readable WIP for the next source-shaping pass.
