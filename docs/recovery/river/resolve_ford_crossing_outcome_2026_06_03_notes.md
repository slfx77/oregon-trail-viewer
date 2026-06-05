# OtResolveFordCrossingOutcome_0000f270 Recovery Notes

Date: 2026-06-03

Continuation: 2026-06-04

## Dossier

- Manifest row: `OtResolveFordCrossingOutcome_0000f270`, `Oregon32.exe`, VA
  `0x0040f270`, RVA `0x0000f270`, size `0x0000021b` / 539 bytes.
- Accepted manifest symbol at start of pass:
  `_OtResolveFordCrossingOutcome_0000f270_Wip`.
- Current accepted row note says the root WIP semantic conversion measured
  `527/539` residual on 2026-05-21.
- Exact scaffold:
  `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`, generated symbol
  `OtResolveFordCrossingOutcome_0000f270_Exact_RealCpp`.
- Ghidra decompile source:
  `tools/ghidra/otwin32/output/onehundredsecond_graphics_decompile.c`,
  function `OtResolveFordCrossingOutcome`.
- Existing close semantic trial:
  `src/otwin/_recovery/river/resolve_ford_float_crossing_outcome_wip.cpp`,
  symbol `_OtResolveFordCrossingOutcomeGx_0000f270_RealCpp`.
- Assigned isolated WIP:
  `src/otwin/_recovery/river/resolve_ford_crossing_outcome_20260603_wip.cpp`,
  symbol `_OtResolveFordCrossingOutcome_0000f270_20260603_Wip`.

## Semantics

The function resolves a ford crossing outcome and returns a message id. It
allocates a 26-byte adjustment list, clears it through the list constructor,
sets the river scene mode to 0, computes:

```cpp
risk = river_depth * 2 / 10 + weather_factor * 10;
```

Outcomes:

- `risk < 25`: river id 2 can produce message `0x3f9` with trouble and scene
  mode 1, otherwise `0x3fa`; river ids 9 and 12 start at `0x3fb`, can move to
  `0x3fc` with scene mode 3, and can become `0x3fd` if the randomized loss
  adjustment list is non-empty.
- `25 <= risk < 30`: sets trouble flag and returns `0x3fe`.
- `risk >= 30`: rolls ox losses with `(risk - 10) / difficulty`, rolls party
  casualties with `(risk - 25) / difficulty`, resolves the loss list with
  `risk / difficulty`, and returns `0x3ff` with scene mode 2 if losses were
  applied. Otherwise it remains at default `0x3f8`.

Key dependencies observed in original disassembly:

- `operator new(0x1a)` at `0x00430a40`.
- adjustment-list constructor call at `0x0041a300`, which calls
  `OtClearEventAdjustmentList`.
- `OtRandomBelow_RealCpp` / original `0x0040d4f0`.
- `OtResolveRiverCrossingLossAdjustmentList` / original `0x0040f000`.
- `OtRollRiverCrossingOxLosses` / original `0x0040f180`.
- `OtRollRiverCrossingPartyCasualties` / original `0x0040f1e0`.
- `operator delete` / original `0x00430730`.
- globals: journey state pointer `0x00439d58`, route state pointer
  `0x0043a094`, difficulty `0x0043b5a8`, trouble flag `0x0043b5b0`, scene mode
  `0x0043b5b4`.

## Build And Diff Status

Baseline command attempted:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\vc40 `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

The shared-tree candidate build did not complete. VC4 compiled through the
current recovery sources, then `link.exe` failed with:

```text
LINK : fatal error LNK1141: failure during build of exports file
```

The failed link left no `artifacts/otmatch/vc40/otwin-match-candidates.dll`, so
the normal `diff-symbol-bytes.ps1` and `diff-symbol-disasm.ps1` PE comparisons
could not run in this pass.

Manual isolated object compile for the assigned WIP succeeded. The file is
macro-gated so it does not add an experimental symbol to default shared builds;
define `OTWIN_ENABLE_RESOLVE_FORD_CROSSING_OUTCOME_20260603_WIP=1` when
measuring it:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /GX `
  /DOTWIN_ENABLE_RESOLVE_FORD_CROSSING_OUTCOME_20260603_WIP=1 `
  /Foartifacts\otmatch\f270_20260603\resolve_ford_crossing_outcome_20260603_wip.obj `
  src\otwin\_recovery\river\resolve_ford_crossing_outcome_20260603_wip.cpp
```

Artifact directory: `artifacts/otmatch/f270_20260603`.

## Residual

Not byte-closed.

The existing two-function river trial
`_OtResolveFordCrossingOutcomeGx_0000f270_RealCpp` remains the best source
shape found in this pass. Its object disassembly matches the original prolog,
EH setup, branch layout, register roles (`esi` return message id, `ebx`
adjustment entries pointer), and most arithmetic scheduling. The main observed
structural drift is in the party-casualty call setup:

- Original offset `0x000000d8`: performs `idiv`, `imul`, `add ax,cx`, then
  `push ebx` at offset `0x000000e1`.
- Current close trial offset `0x000000d8`: emits `push ebx` before the
  `idiv`/`imul`/`add` sequence.

That is real instruction-order drift and is not maskable.

The assigned one-function WIP compiles cleanly, but as an isolated TU it is a
worse byte target: VC4 keeps the return message id in `ebx` and the adjustment
entries pointer in `esi`, while the original and existing two-function trial use
`esi` for the message id and `ebx` for the adjustment entries. Matching the
route/journey type layout, using private recovery globals, and testing explicit
`register` hints did not change that allocator choice.

## Candidate Relocation Ranges

These ranges are from the close river trial object's relocation table and would
be legal mask candidates only after the real instruction-order drift is fixed.
They are not a promotion mask for this pass.

- EH / FS and handler addresses: `0x02-0x05`, `0x0c-0x0f`, `0x14-0x17`,
  `0x211-0x214`.
- Direct calls: `0x26-0x29`, `0x45-0x48`, `0xba-0xbd`, `0xf4-0xf7`,
  `0x127-0x12a`, `0x17a-0x17d`, `0x1c1-0x1c4`, `0x1e1-0x1e4`,
  `0x1ee-0x1f1`, `0x200-0x203`.
- Global/data addresses: `0x53-0x56`, `0x5f-0x62`, `0x70-0x73`,
  `0x92-0x95`, `0xa8-0xab`, `0xc3-0xc6`, `0xcf-0xd2`, `0xe8-0xeb`,
  `0xfd-0x100`, `0x109-0x10c`, `0x121-0x124`, `0x139-0x13c`,
  `0x14a-0x14d`, `0x170-0x173`, `0x194-0x197`, `0x19a-0x19d`,
  `0x1b5-0x1b8`, `0x1d8-0x1db`.

Rationale: these are relocation-bearing 4-byte address or call-target fields.
Opcode bytes, register bytes, stack layout, branch conditions, and push/load
ordering remain non-maskable.

## Next Levers

- Fix the `push ebx` scheduling in the existing close trial or in a
  context-preserving clone. The source needs to delay pushing the adjustment
  pointer for the party-casualty helper until after the risk recomputation has
  completed.
- If this row is worked again in an isolated TU, preserve the two-function
  river trial's register context first; the clean one-function TU currently
  changes the allocator enough to obscure the smaller residual.
- Re-run the full candidate build after the shared `LNK1141` condition is
  cleared, then use `diff-symbol-disasm.ps1` against the candidate DLL before
  considering any masks.

## 2026-06-04 Continuation

Owned WIP source changed:

- `src/otwin/_recovery/river/resolve_ford_crossing_outcome_20260603_wip.cpp`
  now declares the ford/float globals as `extern "C"` instead of private static
  recovery globals. When the WIP macro is enabled in a full candidate build,
  these bind to the existing definitions from the river close-trial TU instead
  of producing private zero-address globals.
- Added a macro-gated context sibling,
  `_OtResolveFloatCrossingOutcome_0000f4b0_20260604_ContextWip`, in the same
  owned WIP TU. This preserves the two-function TU context that makes VC4 keep
  the ford result id in `esi` and the adjustment-list pointer in `ebx`.
- The normal default path remains disabled by
  `OTWIN_ENABLE_RESOLVE_FORD_CROSSING_OUTCOME_20260603_WIP=0`.

Object probe command that compiled successfully from `O:\`:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 /GX `
  /D OTWIN_ENABLE_RESOLVE_FORD_CROSSING_OUTCOME_20260603_WIP=1 `
  /FoO:\a\ford_outcome_20260604_worker\final_obj\resolve_ford_crossing_outcome_20260603_wip.obj `
  O:\src\otwin\_recovery\river\resolve_ford_crossing_outcome_20260603_wip.cpp
```

Final object artifact:

- `O:\a\ford_outcome_20260604_worker\final_obj\resolve_ford_crossing_outcome_20260603_wip.obj`

The final object restores the close-trial register roles:

- `esi` holds the result message id.
- `ebx` holds the constructed adjustment-list pointer.
- The prolog/EH shape matches the original/close trial pattern when compiled
  with `/GX`.

Remaining non-maskable blocker:

- Original relative offsets `0x00d8`-`0x00e1`:
  `idiv eax,edi`; `imul cx,di`; `add ax,cx`; then `push ebx`.
- Final owned WIP object relative offsets `0x00d8`-`0x00df`:
  `push ebx`; `idiv eax,edi`; `imul cx,di`; `add ax,cx`.

This is real instruction-scheduling drift in the party-casualty call setup and
is not maskable.

Source/C2 levers tested on 2026-06-04 without closing the blocker:

- Explicit `probability = risk_score; probability -= 25;` before the
  party-casualty call.
- A `loss_adjustments` local assigned after risk recomputation.
- A VC4 right-to-left argument-evaluation comma expression that recomputed
  `risk_score` in the second argument.
- A dependency-preserving zero offset on the adjustment pointer:
  `entries + (risk_score - risk_score)`.
- One-object backend flag probes: `/d2norecy` and `/d2nojmp`. Both changed
  scheduling elsewhere but did not produce the original ford call setup.
  `/d2noftol`, `/d2noepilog`, `/d2noeh`, and `/d2noalloca` were rejected by
  this VC4 toolchain.

Linked build status:

- Macro-enabled full probe:
  `O:\a\ford_outcome_20260604_worker\probe8_full`.
- Default-disabled probe:
  `O:\a\ford_outcome_20260604_worker\default_disabled`.
- Both compiled through the source set but failed at `link.exe` launch with:
  `The filename or extension is too long`.
- Earlier malformed macro-flag probe
  `O:\a\ford_outcome_20260604_worker\probe1` reproduced the current tree's
  `LINK : fatal error LNK1141: failure during build of exports file`.

Because no linked DLL/map was produced for the new owned WIP symbol,
`diff-symbol-bytes.ps1` could not produce a map-backed residual for
`_OtResolveFordCrossingOutcome_0000f270_20260603_Wip`. The existing close-trial
linked symbol remains the best residual measurement available in this tree:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath O:\a\ford_outcome_20260604_worker\tools\Oregon32.exe `
  -OriginalRva 0x0000f270 -Size 0x21b `
  -CandidatePath O:\a\river_overlay_20260604_worker\f\otwin-match-candidates.dll `
  -CandidateMapPath O:\a\river_overlay_20260604_worker\f\otwin-match-candidates.map `
  -CandidateSymbol _OtResolveFordCrossingOutcomeGx_0000f270_RealCpp
```

Measured result: raw `113/539` bytes differ. Most differences are legal
relocation/address fields listed above, but the party-casualty `push ebx`
scheduling drift remains a product-promotion blocker.

No mask-valid candidate was found in this pass.
