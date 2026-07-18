# OtRunHuntRoundLoop 0x00414ba0 WIP Notes

Target:

- Original: `Oregon32.exe` VA `0x00414ba0`, RVA `0x00014ba0`, size
  `0x15b` / 347 bytes.
- Manifest row: `OtRunHuntRoundLoop_00014ba0`
- Current manifest symbol:
  `?OtRunHuntRoundLoopAlt6_20260602_RealCpp@HuntRuntimeState_00414ba0_20260602@@QAEHPAX@Z`
- Current manifest notes: semantic recovery close on 2026-06-02; masks cover
  only USER32/WINMM import function-pointer operands, globals, and direct-call
  displacements.
- Exact scaffold: `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`,
  `OtRunHuntRoundLoop_00014ba0_Exact_RealCpp`.
- Existing semantic probe:
  `src/otwin/_recovery/hunt/hunt_loop_projectile_shape_wip.cpp`,
  `?OtRunHuntRoundLoopAlt1_00414ba0_RealCpp@HuntRuntimeState_00414ba0_Shape@@QAEHPAX@Z`.
- Ghidra source:
  `tools/ghidra/otwin32/output/onehundredfiftyfirst_hunt_sprite_lifecycle_decompile.c`.

Behavior:

- `this` is the hunt runtime state.
- Clears `state->redraw_pending` at `+0x000`.
- Starts a round timer from `timeGetTime`.
- Pumps the dialog message queue with `PeekMessageA`; `WM_QUIT` sets the
  return value to `0` and marks `state->round_done` at `+0xb4`.
- Non-dialog messages pass through `TranslateAcceleratorA`,
  `IsDialogMessageA`, `TranslateMessage`, and `DispatchMessageA`.
- While `state->round_running` at `+0xac` is set, elapsed time is compared to
  `DAT_004390e4 * 1000`; timeout marks `round_done`.
- If `state->active_round` at `+0xa8` is set, it spawns targets and advances
  projectile/targets/projectile using `state->render_context` at `+0xb8`.

## Isolated WIP

Added a target-only TU:

```text
src/otwin/_recovery/hunt/run_hunt_round_loop_20260602_wip.cpp
```

Enable only for local measurements:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\run-hunt-round-loop-20260602-wip3 `
  -DefaultOptimization /Od -SemanticOptimization /O1 `
  -ExtraCompileFlags /DOTWIN_ENABLE_RUN_HUNT_ROUND_LOOP_20260602_WIP=1
```

Best symbol:

```text
?OtRunHuntRoundLoopAlt6_20260602_RealCpp@HuntRuntimeState_00414ba0_20260602@@QAEHPAX@Z
```

Focused diff:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00014ba0 -Size 0x15b `
  -CandidatePath artifacts\otmatch\run-hunt-round-loop-20260602-wip3\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\run-hunt-round-loop-20260602-wip3\otwin-match-candidates.map `
  -CandidateSymbol "?OtRunHuntRoundLoopAlt6_20260602_RealCpp@HuntRuntimeState_00414ba0_20260602@@QAEHPAX@Z" `
  -ContextBytes 0x0
```

Result:

```text
Candidate RVA: 0x00044d90
Differences: 44 / 347
Artifact: artifacts/otmatch/run-hunt-round-loop-20260602-wip3/run-hunt-round-loop-alt6-disasm.txt
```

The instruction stream, register assignment, stack layout, branch shape, and
call schedule match the original. The remaining raw differences are address
operands only.

Legal mask ranges if this is promoted later:

```text
0x16-0x19   PTR_timeGetTime_00414ba0_20260602 operand
0x44-0x47   PTR_PeekMessageA_00414ba0_20260602 operand
0x74-0x77   PTR_PeekMessageA_00414ba0_20260602 operand
0x7e-0x81   DAT_004390b4 operand
0x8b-0x8e   PTR_TranslateAcceleratorA_00414ba0_20260602 operand
0x9f-0xa2   PTR_IsDialogMessageA_00414ba0_20260602 operand
0xb2-0xb5   PTR_TranslateMessage_00414ba0_20260602 operand
0xbd-0xc0   PTR_DispatchMessageA_00414ba0_20260602 operand
0xd3-0xd6   DAT_004390e4 operand
0x100-0x103 direct call displacement to OtSpawnRandomHuntTarget dependency
0x120-0x123 direct call displacement to first OtAdvanceHuntProjectile dependency
0x12e-0x131 direct call displacement to OtAdvanceHuntTargets dependency
0x13c-0x13f direct call displacement to second OtAdvanceHuntProjectile dependency
```

Hard blocker bytes:

```text
None found in Alt6. All observed raw differences are legal relocation/global or
direct-call operand bytes after instruction-shape closure.
```

## Promotion

Alt6 was promoted in `tools/otmatch/functions.vc40-real-cpp.csv` on
2026-06-02. The WIP TU now defaults enabled so the manifest-selected symbol is
present in normal VC4 candidate builds. Focused and full-manifest verification
confirmed the remaining raw differences are limited to the legal address
operands listed above.

## Guardrail

Pre-promotion default-disabled build:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc -VcToolsRoot C:\msdev `
  -OutputDirectory artifacts\otmatch\run-hunt-round-loop-20260602-default `
  -DefaultOptimization /Od -SemanticOptimization /O1
```

Default build result:

```text
Build passed.
_OtRunHuntRoundLoop_00014ba0_Wip remains 334 / 347.
Alt6 is absent from the default map.
```

The generated exact scaffold and unrelated WIPs were not edited.

## 2026-07-18 Product-policy re-audit

The historical Alt6 result above is useful compiler-shape evidence but is no
longer eligible for coverage. It reads six synthetic global function pointers
and calls three empty recovery-only member dependencies. Those stand-ins emit
the original register schedule, but they are not the authentic USER32/WINMM
imports or recovered Hunt methods required by the Product graph.

The retained Product source is now
`src/otwin/hunt/run_hunt_round_loop.cpp` at SHA-256
`5fbb299f3b7808c9dfb175ba8f5fbdd2f8e777b6ca942a2dd21dfd08defca270`.
It uses the real imports and Product methods, has the exact `0x15b` size and
102-instruction count, and differs in `81/347` unmasked bytes.

Structural evidence under
`artifacts/otmatch/sessions/55pct-v5/lanes/a006-hunt-round-loop/structural.json`
classifies 12 instructions as paired-address-only. The remaining 29 structural
records describe one coupled register web: the original keeps the Hunt owner
in EBX, cached `timeGetTime` import in ESI, and dialog in EDI; the Product
candidate hoists the authentic IAT load into EBX, moving the owner to EDI and
dialog to ESI.

Nine focused ordinary-C++ variants all compiled byte-identically at `81/347`:

- `register` and non-`register` owner/tick combinations;
- assigning the owner before the redraw field store;
- declaration-time owner initialization; and
- moving the authentic tick-pointer declaration/initialization to its first
  semantic use, with both implicit and explicit address-of spelling.

The runner restored the retained source and candidate graph after both batches.
Do not re-credit the historical fake-pointer Alt6 or repeat these declaration,
`register`, or address-of permutations. Revisit only with authentic type or
aliasing evidence that explains why the original VC4 scheduler retained the
redraw store before the IAT load.

### Final bounded Product variants and freeze

A tenth Product variant called the authentic `timeGetTime` import directly;
VC4 still cached it in EBX and emitted the same `81/347` body. The final
eleventh variant removed the redundant `state = this` alias and used implicit
member access throughout. It was also byte-identical at `81/347`.

The final runner evidence is
`artifacts/otmatch/sessions/55pct-v10/lanes/hunt-implicit-this/focused-results.evidence.json`.
The exact source was restored at SHA-256
`5fbb299f3b7808c9dfb175ba8f5fbdd2f8e777b6ca942a2dd21dfd08defca270`;
the restored VC4 object SHA-256 is
`459f4e4cac1baa95e54febebb14ea83d7734e940c5dca136014830b1161bda08`.
The current linked candidate and function SHA-256 values are respectively
`1474199ee59a24bdad6c16ee0d17e9c45125eb4e94a152f9ec120d20583422a3`
and `0b3df344dfe3e6385bbf42c16c8741fab665fb04b5ca4debc22add122927c08b`.

This lane is frozen. Eleven clean owner, tick, dialog, direct-import, and
implicit-this variants cannot alter the coupled EBX/ESI/EDI allocation. Reopen
only with authentic Hunt method ABI/type changes, original source/PDB evidence,
or controlled VC4 evidence explaining the original owner-before-IAT schedule;
do not repeat declaration, `register`, address-of, direct-import, or
implicit-this spellings.
