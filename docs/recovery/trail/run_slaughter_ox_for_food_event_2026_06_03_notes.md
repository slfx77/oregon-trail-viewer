# OtRunSlaughterOxForFoodEvent WIP - 2026-06-03

## Target

- Function: `OtRunSlaughterOxForFoodEvent_00016680`
- Original: `Oregon32.exe` VA `0x00416680`, RVA `0x00016680`
- Size: `0x21e` / 542 bytes
- Active manifest symbol:
  `_OtRunSlaughterOxForFoodEvent_00016680_Wip`
- Current manifest note: WIP semantic conversion replacing the exact scaffold,
  measured `528/542` residual in the drain-to-100 pass.
- Exact scaffold:
  `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`, generated symbol
  `_OtRunSlaughterOxForFoodEvent_00016680_Exact_RealCpp`.
- Primary decompiler sources:
  `tools/ghidra/otwin32/output/ninetythird_graphics_decompile.c` and
  `tools/ghidra/otwin32/output/wip_cluster_decompile.c`.
- Existing broad WIP source:
  `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp`.

## Dossier

Recovered behavior:

- Prime the active trail-event context.
- Continue only when runner `+0x2a` is set and journey `+0x9c` is zero.
- Format the no-food prompt with the current ox count and an `ox` / `oxen`
  resource string, then set the message argument and format message `0x2cc`.
- Set the dialog choice global to `-1` and post `SendMessageA(..., 0x477,
  event->message_count, g_trailEventMessageBuffer)` when the party is alive
  or `event->message_count == 1`.
- If the response is neither `6` nor `1`, clear runner `+0x2a` and return.
- On acceptance, add one trail-delay day, roll `OtRandomBelow(100) + 175`
  pounds of meat, cap the added hunting-food component against the 2000-pound
  total, clear the sick-ox field, decrement oxen, update the no-oxen shortage
  flag, format message `0x2cd`, and post it with the same message-gate tail.

Important recovered offsets:

- `TrailEventRunner +0x06`: message count.
- `TrailEventRunner +0x2a`: pending no-food follow-up flag.
- `JourneyState +0x5a`: shortage/stop flags; bit `0x01` is no usable oxen.
- `JourneyState +0x96`: oxen count.
- `JourneyState +0x98`: sick ox flag.
- `JourneyState +0x9c`: event gate checked before prompting.
- `JourneyState +0xa4` and `+0xa6`: food components used for the 2000-pound cap.

Nearby pattern anchors:

- `OtRunNoGrassForOxenEvent` supplies the ox/oxen resource-string prompt shape.
- `OtRunWildFruitEvent` and `OtRunIndianFoodGiftEvent` supply the short food-cap
  accumulator pattern.
- `OtRunOxDeathEvent` and `OtApplyLossEventAdjustmentList` supply the ox-count
  and shortage-flag decrement pattern.

## WIP Source

Isolated source:

```text
src/otwin/_recovery/trail/run_slaughter_ox_for_food_event_20260603_wip.cpp
```

The source is default-disabled. Enable with:

```text
/DOTWIN_ENABLE_RUN_SLAUGHTER_OX_FOR_FOOD_EVENT_20260603_WIP=1
```

Focused candidate symbol:

```text
?OtRunSlaughterOxForFoodEvent_20260603_Wip@TrailEventRunner_00416680_20260603@@QAEXXZ
```

The candidate is intentionally isolated and uses local unique data/import names
so it cannot collide with product or shared WIP symbols. It compiles to an empty
object without the macro.

## Validation

Baseline:

- `git status --short --branch` showed existing dirty shared files and many
  unrelated untracked WIPs before this work.
- The standard VC4 candidate build failed before any edits at final link:
  `LINK : fatal error LNK1141: failure during build of exports file`.
  The build compiled many existing WIP files first and removed the main
  `artifacts/otmatch/vc40/otwin-match-candidates.dll`, so the normal manifest
  diff could not be used in that artifact directory.

Focused commands used:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /DOTWIN_ENABLE_RUN_SLAUGHTER_OX_FOR_FOOD_EVENT_20260603_WIP=1 `
  /Foartifacts\otmatch\vc40-slaughter-ox-focused-20260603\run_slaughter_ox_for_food_event_20260603_wip.obj `
  src\otwin\_recovery\trail\run_slaughter_ox_for_food_event_20260603_wip.cpp

C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF `
  /DEBUG /FORCE:UNRESOLVED `
  /MAP:artifacts\otmatch\vc40-slaughter-ox-focused-20260603\slaughter-ox-focused.map `
  /PDB:artifacts\otmatch\vc40-slaughter-ox-focused-20260603\slaughter-ox-focused.pdb `
  /OUT:artifacts\otmatch\vc40-slaughter-ox-focused-20260603\slaughter-ox-focused.dll `
  artifacts\otmatch\vc40-slaughter-ox-focused-20260603\run_slaughter_ox_for_food_event_20260603_wip.obj

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00016680 -Size 0x21e `
  -CandidatePath artifacts\otmatch\vc40-slaughter-ox-focused-20260603\slaughter-ox-focused.dll `
  -CandidateMapPath artifacts\otmatch\vc40-slaughter-ox-focused-20260603\slaughter-ox-focused.map `
  -CandidateSymbol "?OtRunSlaughterOxForFoodEvent_20260603_Wip@TrailEventRunner_00416680_20260603@@QAEXXZ" `
  -DumpHex
```

Results:

- Focused candidate RVA: `0x00001000`.
- Initial source shape: `351/542` raw residual.
- Removing the extra saved pre-decrement ox-count temp matched the original
  `sub esp,24h` frame and improved the residual to `340/542`.
- A follow-up register-biased source pass for the food/ox block did not move
  the residual.
- Default-disabled compile check passed.

This focused link is not promotion-quality verification because dependency
calls and data operands are unresolved and forced. It is only a stable
instruction-shape comparison for the candidate body.

## Blockers

Not byte-closed, and not mask-close.

Maskable-only address/call operand drift is present throughout because the
focused DLL uses local unique data symbols and forced unresolved dependencies.
That is expected. The remaining mismatch is much larger than address operands:

- LoadString setup diverges near offset `0x2b`: the original pushes the max
  length and buffer pointer before loading the `LoadStringA` function pointer,
  then uses `ecx` for both the journey load and the call target. The candidate
  loads the function pointer first and uses `edx` for the journey count check.
- Food-cap block diverges near `0x117`: the original keeps recovered food in
  `ebx`, loads journey into `edi`, stores `ebx` at `[esp+0x10]`, uses `dx` for
  food component `+0xa4`, and accumulates in `ecx`. The candidate keeps the
  recovered-food integer in `ecx`, uses `edx` for journey/sum work, and writes
  through a later `ecx` reload.
- Ox decrement block diverges near `0x15b`: the original reloads journey into
  both `ebp` and `ebx`, uses `ebp` as `&oxen_count`, `edi/di` as the remaining
  ox count, `edx` as the flags pointer, `cx` as the flags word, and `ax` as the
  no-oxen flag mask. The candidate compacts this to one journey pointer in
  `ecx`, uses `edx` for `&oxen_count`, `eax` for the flags pointer, `di` for
  remaining oxen, and `bx/bp` for the flags word/mask.
- The focused candidate body ends at `0x21a` bytes while the original function
  body is `0x21e`; the four-byte shortfall follows from the more compact food
  and ox reload schedule, not a maskable relocation.

Current endpoint: preserve the readable WIP source and notes; leave the exact
scaffold and manifest row unchanged.

## 2026-06-04 Follow-up

Scope:

- Owned files only:
  `src/otwin/_recovery/trail/run_slaughter_ox_for_food_event_20260603_wip.cpp`
  and this note.
- Scratch/build outputs used only under
  `a\slaughterox_codex_20260604_*`.
- No manifest, backlog, exact scaffold, root scaffold, generated source, or
  product TU edits.

Focused final-check commands:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /DOTWIN_ENABLE_RUN_SLAUGHTER_OX_FOR_FOOD_EVENT_20260603_WIP=1 `
  /Foa\slaughterox_codex_20260604_finalcheck\run_slaughter_ox_for_food_event_20260603_wip.obj `
  src\otwin\_recovery\trail\run_slaughter_ox_for_food_event_20260603_wip.cpp

C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF `
  /DEBUG /FORCE:UNRESOLVED `
  /MAP:a\slaughterox_codex_20260604_finalcheck\slaughter-ox-focused.map `
  /PDB:a\slaughterox_codex_20260604_finalcheck\slaughter-ox-focused.pdb `
  /IMPLIB:a\slaughterox_codex_20260604_finalcheck\slaughter-ox-focused.lib `
  /OUT:a\slaughterox_codex_20260604_finalcheck\slaughter-ox-focused.dll `
  a\slaughterox_codex_20260604_finalcheck\run_slaughter_ox_for_food_event_20260603_wip.obj

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00016680 -Size 0x21e `
  -CandidatePath a\slaughterox_codex_20260604_finalcheck\slaughter-ox-focused.dll `
  -CandidateMapPath a\slaughterox_codex_20260604_finalcheck\slaughter-ox-focused.map `
  -CandidateSymbol "?OtRunSlaughterOxForFoodEvent_20260603_Wip@TrailEventRunner_00416680_20260603@@QAEXXZ"
```

Final focused result after reverting unhelpful probes:

- Candidate RVA: `0x00001000`.
- Raw residual: `340/542`.
- Candidate body length remains `0x21a`, four bytes shorter than original
  `0x21e`.
- Default-disabled compile check passed:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /Foa\slaughterox_codex_20260604_disabled\run_slaughter_ox_for_food_event_20260603_wip.obj `
  src\otwin\_recovery\trail\run_slaughter_ox_for_food_event_20260603_wip.cpp
```

Probes tried and rejected:

- Explicit `ox_unit_string_id` local before the `LoadStringA` function-pointer
  local worsened the focused residual to `474/542`.
- Decompiler-literal food and ox locals moved part of the ox block into saved
  registers, but grew the frame and worsened the focused residual to `341/542`.
- Calling `PTR_LoadStringA_00416680_20260603` directly matched the original
  early argument push order, but emitted `call dword ptr [...]` instead of the
  original `mov ecx, [...]` / `call ecx` form and worsened the focused residual
  to `446/542`.
- Marking `PTR_LoadStringA_00416680_20260603` volatile did not change that
  direct-call form.

Current blocker state:

- Not byte-closed and not mask-close.
- Legal relocation/IAT/direct-call/address operand masks still explain many
  address bytes in focused forced-unresolved output, but the first divergent
  `LoadStringA` block remains an instruction-shape mismatch unless the source
  can produce both the original argument order and the original register-call
  form.
- The food-cap block still keeps the recovered-food text value in `ecx` before
  spilling, while the original uses `ebx`, stores it at `[esp+0x10]`, and uses
  `edi`/`dx`/`ecx` for the journey and cap calculation.
- The ox-decrement block still compacts journey aliases compared with the
  original `ebp`/`ebx` reload schedule and `edx` flag pointer.
- No semantic closure was found; the default-disabled WIP source remains the
  useful readable candidate, and the accepted exact scaffold/manifest row
  should remain unchanged.

## 2026-06-04 Worker Continuation

Scope:

- Owned source remained
  `src/otwin/_recovery/trail/run_slaughter_ox_for_food_event_20260603_wip.cpp`;
  all source-shape probes were reverted after measurement.
- Scratch/build outputs used only under
  `a\slaughter_ox_20260604_worker`.
- No manifest, backlog, exact scaffold, root scaffold, generated source, or
  product TU edits.

Focused remeasure commands:

```powershell
C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /DOTWIN_ENABLE_RUN_SLAUGHTER_OX_FOR_FOOD_EVENT_20260603_WIP=1 `
  /Foa\slaughter_ox_20260604_worker\run_slaughter_ox_for_food_event_20260603_wip.obj `
  src\otwin\_recovery\trail\run_slaughter_ox_for_food_event_20260603_wip.cpp

C:\msdev\bin\link.exe /nologo /DLL /NOENTRY /INCREMENTAL:NO /OPT:NOREF `
  /DEBUG /FORCE:UNRESOLVED `
  /MAP:a\slaughter_ox_20260604_worker\slaughter-ox-focused.map `
  /PDB:a\slaughter_ox_20260604_worker\slaughter-ox-focused.pdb `
  /IMPLIB:a\slaughter_ox_20260604_worker\slaughter-ox-focused.lib `
  /OUT:a\slaughter_ox_20260604_worker\slaughter-ox-focused.dll `
  a\slaughter_ox_20260604_worker\run_slaughter_ox_for_food_event_20260603_wip.obj

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-bytes.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00016680 -Size 0x21e `
  -CandidatePath a\slaughter_ox_20260604_worker\slaughter-ox-focused.dll `
  -CandidateMapPath a\slaughter_ox_20260604_worker\slaughter-ox-focused.map `
  -CandidateSymbol "?OtRunSlaughterOxForFoodEvent_20260603_Wip@TrailEventRunner_00416680_20260603@@QAEXXZ" `
  -DumpHex

powershell -NoProfile -ExecutionPolicy Bypass `
  -File tools\otmatch\diff-symbol-disasm.ps1 `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -OriginalRva 0x00016680 -Size 0x21e `
  -CandidatePath a\slaughter_ox_20260604_worker\slaughter-ox-focused.dll `
  -CandidateMapPath a\slaughter_ox_20260604_worker\slaughter-ox-focused.map `
  -CandidateSymbol "?OtRunSlaughterOxForFoodEvent_20260603_Wip@TrailEventRunner_00416680_20260603@@QAEXXZ"
```

Artifacts:

- Baseline remeasure:
  `a\slaughter_ox_20260604_worker\current_bytes.txt` and
  `a\slaughter_ox_20260604_worker\current_disasm.txt`.
- Per-probe outputs:
  `a\slaughter_ox_20260604_worker\probe1_loadstring_rawptr_cast`,
  `probe2_food_text_no_register`, `probe3_food_current_food_local`,
  `probe4_volatile_journey_slot`,
  `probe5_ox_block_volatile_pointer_reads`,
  `probe6_loadstring_buffer_pointer_local`, and
  `probe7_loadstring_no_register_local`.

Best focused result:

- Candidate symbol:
  `?OtRunSlaughterOxForFoodEvent_20260603_Wip@TrailEventRunner_00416680_20260603@@QAEXXZ`
- Candidate RVA: `0x00001000`.
- Raw residual: `340/542`.
- Candidate body length: `0x21a`; original size remains `0x21e`.
- This is not mask-valid. Legal relocation/IAT/direct-call/address operand
  masks would cover only address operands in the forced-unresolved focused DLL;
  the remaining differences include instruction order, register allocation,
  branch displacement, and body-length mismatches.

Additional probes tried and rejected:

- `probe1_loadstring_rawptr_cast`: declaring the `LoadStringA` slot as
  `void*` and casting at the call site again produced the direct-call shape and
  measured `446/542`.
- `probe2_food_text_no_register`: removing `register` from
  `recovered_food_for_text` was a byte no-op at `340/542`.
- `probe3_food_current_food_local`: adding an explicit `current_food` short
  local for the cap expression was a byte no-op at `340/542`.
- `probe4_volatile_journey_slot`: making the whole journey-state pointer slot
  volatile expanded the body to `0x222` and worsened to `393/542`.
- `probe5_ox_block_volatile_pointer_reads`: forcing only the two ox-block
  journey pointer reads through volatile pointer dereferences expanded the body
  to `0x21c` and worsened to `390/542`.
- `probe6_loadstring_buffer_pointer_local`: hoisting the `ox_unit_text` buffer
  address into a local pointer was optimized away and remained `340/542`.
- `probe7_loadstring_no_register_local`: removing `register` from the
  `LoadStringA` function-pointer local was a byte no-op at `340/542`.

Current hard-byte blockers:

- The first hard mismatch is still the prompt `LoadStringA` setup. The
  readable indirect-call source emits `mov ecx,[PTR_LoadStringA]` before
  pushing the max length and buffer pointer; the original computes the buffer,
  pushes max and buffer, checks the ox-count string id, then loads the
  function pointer into `ecx` immediately before the final two pushes and
  `call ecx`.
- Direct-call forms can improve the early push order but lose the original
  `mov ecx,[slot]` / `call ecx` pair, so they are instruction-shape
  mismatches rather than mask candidates.
- The food-cap block remains allocator-bound: the candidate uses `ecx`/`edx`
  and reloads the journey pointer for the store, while the original uses
  `ebx` for the recovered-food text value, `edi` for the journey pointer,
  `dx` for the current food component, and `ecx` for the sum.
- The ox-decrement block remains alias-coalesced: attempts to force the
  original two journey reloads grew the body or moved the mask/test registers
  away from the original `ebp`/`ebx`/`edx`/`cx`/`ax` schedule.

Endpoint:

- No mask-valid candidate was found in this continuation.
- Final verification after reverting all probes reproduced `340/542` in
  `a\slaughter_ox_20260604_worker\finalcheck\bytes.txt`; the focused link
  still emits the expected unresolved external diagnostics under `/FORCE`.
- Default-disabled compile passed in
  `a\slaughter_ox_20260604_worker\disabledcheck`.
- The source file was returned to the prior best readable candidate; keep the
  WIP default-disabled and leave the exact scaffold/manifest row unchanged.

## 2026-06-04 Codex Continuation

Scope:

- Owned source changed only in
  `src/otwin/_recovery/trail/run_slaughter_ox_for_food_event_20260603_wip.cpp`.
- Notes updated here; scratch/build outputs stayed under
  `a\slaughter_ox_20260604_worker`.
- No manifest, backlog, product source, exact scaffold, generated source, or
  build-script edits.

Accepted WIP source-shape change:

- Changed the unique `PTR_LoadStringA_00416680_20260603` slot to
  `const LoadStringAFn_00416680_20260603` and called it directly, matching the
  accepted no-grass event pattern.
- This fixes the prompt `LoadStringA` instruction schedule from the prior hard
  mismatch: the candidate now emits `lea`/`push 0x1d`/`push buffer`, reloads
  journey for the ox-count test, then loads the function pointer into `ecx`
  immediately before pushing the string id and app instance and emitting
  `call ecx`.

Focused final-check commands:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File a\slaughter_ox_20260604_worker\run_probe.ps1 `
  -SourcePath src\otwin\_recovery\trail\run_slaughter_ox_for_food_event_20260603_wip.cpp `
  -OutDir a\slaughter_ox_20260604_worker\codex_run2_final_enabled

C:\msdev\bin\cl.exe /nologo /c /Gd /Zl /O1 `
  /Foa\slaughter_ox_20260604_worker\codex_run2_disabledcheck\run_slaughter_ox_for_food_event_20260603_wip.obj `
  src\otwin\_recovery\trail\run_slaughter_ox_for_food_event_20260603_wip.cpp
```

Focused final result:

- Candidate symbol:
  `?OtRunSlaughterOxForFoodEvent_20260603_Wip@TrailEventRunner_00416680_20260603@@QAEXXZ`
- Candidate DLL/map/object:
  `a\slaughter_ox_20260604_worker\codex_run2_final_enabled\probe.dll`,
  `a\slaughter_ox_20260604_worker\codex_run2_final_enabled\probe.map`,
  `a\slaughter_ox_20260604_worker\codex_run2_final_enabled\probe.obj`.
- Candidate RVA: `0x00001000`.
- Raw residual improved from the remeasured baseline `340/542` to `319/542`.
- Candidate body length remains `0x21a`; original size remains `0x21e`.
- Default-disabled compile passed in
  `a\slaughter_ox_20260604_worker\codex_run2_disabledcheck`.

Rejected probes in this continuation:

- `codex_run2_probe_top_registers`: moving food-block register declarations to
  function scope was a byte no-op at `319/542`.
- `codex_run2_probe_struct_journey`: typed journey-state fields worsened to
  `323/542`.
- `codex_run2_probe_opt_a`: `#pragma optimize("a", on)` worsened to `469/542`.
- Command-line `/Og`, `/Op`, and `/Oy` stayed at `319/542`; `/Oy-` worsened to
  `414/542`.
- `codex_run2_probe_food_int_primary`: making the random-food text integer the
  primary local worsened to `329/542`.
- `codex_run2_probe_food_journey_first`,
  `codex_run2_probe_register_short`,
  `codex_run2_probe_food_cap_text_split`, and
  `codex_run2_probe_register_ox_ptr` were byte no-ops at `319/542`.
- `codex_run2_probe_ghidra_food_ox` worsened to `331/542`.
- `codex_run2_probe_ghidra_ox_only` worsened to `330/542`.
- `codex_run2_probe_oxdeath_macro` repeated the volatile journey-read expansion
  failure and worsened to `390/542`.

Current blocker state:

- No byte-identical or mask-valid candidate was found.
- No legal mask ranges are proposed. Address/IAT/direct-call operands in the
  focused forced-unresolved DLL are maskable in principle, but the remaining
  differences include instruction-shape, register-allocation, branch-displacement,
  and body-length mismatches.
- The first remaining hard mismatch is the food-cap block near original offset
  `0x117`: original uses `ebx` for the recovered-food text value, reloads
  journey into `edi`, spills `ebx` to `[esp+0x10]`, uses `dx` for food component
  `+0xa4`, and accumulates in `ecx`; the candidate still uses `ecx`/`edx`,
  spills `ecx`, and reloads journey for the store.
- The ox-decrement block remains alias-coalesced compared with the original
  `ebp`/`ebx` reload schedule and `edx`/`cx`/`ax` flag mask sequence.
  Attempts to force the original reload pattern grew or worsened the body.
- Keep the WIP default-disabled and leave the exact scaffold/manifest row
  unchanged.
