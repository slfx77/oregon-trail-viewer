# Exact-To-Semantic Backlog

This backlog tracks the accepted VC4 byte-matched rows that still rely on
low-level exact C++ promotions instead of readable semantic C++.

Current denominator (after the trail progress and wrapped-blit promotions, 2026-05-08):

- Total functions: `787`
- Accepted VC4 matches: `642`
- Low-level exact accepted rows: `316`
- Named OT/application exact rows: `313` (was 55 before Track 7 batch 2)
- Anonymous `FUN_*` exact rows: `3` (was 86 before Track 7 batch 2; see "Track 7 batch 2 unidentified holdouts" below for the residuals)

The named OT rows should be drained first. The anonymous `FUN_*` rows mostly
need more neighborhood recovery and naming before they can honestly be moved
into the "meaningfully decompiled" bucket.

## Completed Micro-Batches

- Dialog wrapper: `OtRunModalDialogAndRefreshParent` `0x00001530`
- Edit caret helper: `OtMoveEditCaretToEnd` `0x0000feb0`
- Party-health class wrapper: `OtGetPartyHealthClassStringId` `0x000195c0`
- Sprite sampler: `OtSampleSpriteBufferPixel` `0x00010cf0`
- Control-state helper: `OtSetControlEnabledState` `0x0002c070`
- Pace button visibility helper: `OtSwapVisiblePaceButton` `0x0002a510`
- Ration button visibility helper: `OtSwapVisibleRationButton` `0x0002a550`
- River crossing view helper: `OtShowRiverCrossingView` `0x00027f00`
- Hunt sprite slot removal helper: `OtRemoveHuntSpriteSlot` `0x00012ea0`
- Positioned bitmap cleanup helper: `OtFreePositionedBitmap` `0x0000b760`
- Raw indexed bitmap cleanup helper: `OtFreeRawIndexedBitmap` `0x00010550`
- Options menu check toggle helper: `OtToggleMenuItemCheckState` `0x00005720`
- Sprite blitter BITMAPINFO reset helper: `OtResetSpriteBlitterBitmapInfo` `0x000107b0`
- Wrapped positioned bitmap blitter: `OtBlitWrappedPositionedBitmap` `0x0000b7b0`
- Trail map progress-line advance helper: `OtAdvanceTrailMapProgressLine` `0x00006370`

## Batch 1: Graphics Primitives

The five originally-prioritized UI/Dialog/Trail-Graphics rows
(`OtMoveControlToDialogCoords`, `OtInitPaletteBrushes`,
`OtUpdateLabeledBitmapDisplay`, `OtDrawTrailMapProgressSegment`,
`OtAdvanceTrailMapProgressLine`) have all been attempted under VC4.
`OtAdvanceTrailMapProgressLine` was promoted on 2026-05-08; the remaining
unpromoted rows are tracked in the "Blocked on VC4 Codegen Choices" section
below. The
remaining unpromoted graphics primitives have also been attempted in
`src/otwin/graphics/graphics_pipeline_recovery.cpp`:

- `OtBlitRawIndexedBitmap` `0x000105a0`

## Batch 2: Trail Travel View

- `OtRenderTrailTravelScene` `0x00006510`
- `OtRenderTrailTravelOverlay` `0x000066c0`
- `OtRenderTrailConditionOverlayFrame` `0x000068a0`
- `OtDestroyTrailTravelViewport` `0x00006e70`
- `OtUpdateTrailViewportRouteStripState` `0x00006f70`
- `OtAdvanceTrailViewportStripScroll` `0x00007000`
- `OtRefreshTrailAnimationFrame` `0x0002a3d0`
- `OtHandleTrailSceneStop` `0x0002a480`
- `OtDestroyTrailGameDialogOwnedResources` `0x0002a6f0`
- `OtResolveActiveTrailOverlay` `0x0002a8a0`
- `OtRefreshTrailTravelView` `0x0002acc0`
- `OtAdvanceTrailOverlayStartPhase` `0x0002dc20`
- `OtAdvanceTrailOverlayCompletionPhase` `0x0002dc80`

## Batch 3: Audio / MCI

- `OtCloseMidiAudioDevice` `0x0000ccf0`
- `OtStopMidiAudio` `0x0000d010`
- `OtCloseWaveAudioDevice` `0x0000d0a0`
- `OtPlayWaveAudio` `0x0000d3e0`
- `OtStopWaveAudio` `0x0000d480`
- `OtPlayEmbeddedRaftCrashSound` `0x00028e10`

## Batch 4: Hunt / Sprite Lifecycle

- `OtShouldTriggerGraveSiteEvent` `0x00012220`
- `OtRedrawHuntSpriteSlot` `0x00014340`
- `OtRedrawHuntSceneWithoutSpriteSlot` `0x000143c0`

## Batch 5: Trail Events / Journey State

- `OtLoadTrailEventDescriptor` `0x00016320`
- `OtAddTrailDelayDays` `0x00016380`
- `OtPrimeActiveTrailEventContext` `0x000163c0`
- `OtRunPartyRecoveryEvent` `0x000165f0`
- `OtRunBrokenWagonAxleEvent` `0x000172d0`
- `OtRunBrokenWagonTongueEvent` `0x00017350`
- `OtRunBrokenWagonWheelEvent` `0x000173d0`
- `OtRunNoGrassForOxenEvent` `0x000177e0`
- `OtDispatchTrailScenePhaseCallbacks` `0x00019200`
- `OtAdvanceGameDate` `0x00019280`
- `OtComputePartyHealthScore` `0x00019560`
- `OtChooseRandomLivingPartyMemberSlot` `0x000195f0`
- `OtSetOccupationAndStartingCash` `0x00019760`
- `OtAdvanceToNextRouteSegment` `0x000198e0`
- `OtApplyTravelProgressEffects` `0x00019f60`
- `OtFormatLocationArrivalMessage` `0x00024e80`

## Batch 6: River / Rafting / Scene State

- `OtRollRiverCrossingPartyCasualties` `0x0000f1e0`
- `OtFinalizeRiverCrossingChoice` `0x0000f760`
- `OtDestroyRaftingDialogState` `0x00026680`
- `OtUpdateRiverCrossingOverlay` `0x00027e80`
- `OtRenderRiverCrossingBackdrop` `0x00028480`
- `OtRenderRiverCrossingSpriteLayer` `0x00028520`
- `OtInitRiverSpriteLayerFromResource` `0x00028d70`
- `OtRunTradeSelectionDialog` `0x0002ba70`
- `OtAdvanceRiverCrossingState` `0x0002dd40`

## Current Trial Files

These files hold ongoing semantic-shaping work for exact rows without changing
the accepted manifest yet:

- `src/otwin/graphics/graphics_pipeline_recovery.cpp`
- `src/otwin/_exact/graphics/labeled_bitmap_display.cpp`
- `src/otwin/trail/party_health_scoring.cpp`

Current near-match observations from this pass:

- `OtResetSpriteBlitterBitmapInfo` `0x000107b0`: promoted on 2026-05-06 as a
  byte-identical semantic C++ row. The closing source detail was rebuilding the
  full DIB header, including `compression`, and preserving the observed
  `colors_important`/`colors_used` store order before repopulating the palette
  index table.
- `OtBlitWrappedPositionedBitmap` `0x0000b7b0`: promoted on 2026-05-08 as a
  semantic C++ row. The closing source detail was using a lightweight width view
  for the source-span calculation while rereading `bitmap_info` and
  `indexed_pixels` from the object at the `StretchDIBits` call sites; the mask
  covers only the two `StretchDIBits` IAT slots.
- `OtAdvanceTrailMapProgressLine` `0x00006370`: promoted on 2026-05-08 as a
  semantic C++ row. The closing source detail was restoring the direct
  `RealizePalette` call under a scoped `/Oa` pragma and using a local predicate
  to preserve VC4's signed compare orientation in the progress-segment loop.
- `OtBlitRawIndexedBitmap` `0x000105a0`: **40/187 residual** after adding the
  missing `compression` header store and matching the DIB header store order.
  Bytes 0x00-0x82 now match; remaining drift is the final `StretchDIBits`
  setup plus one IAT site. Explicit call-argument locals regressed to 43/187
  and were removed.
- `OtComputePartyHealthScore` `0x00019560`: **76/93 residual**. Tested
  scale/term sequencing, a single 16-bit score accumulator, and local
  optimization-pragmas; none produced a durable final-layout improvement. VC4
  still reorders independent field reads and saves EDI where the original saves
  only ESI.
- `OtFreeRawIndexedBitmap` and the audio/MCI wrappers still need more
  deliberate source shaping before they can replace their exact accepted rows.

## Previously "Blocked on VC4 Codegen Choices" — actually source-structure RE

**Reframe (2026-05-06):** This section was actively misleading. The
"VC4 register-allocator wall" framing was empirically refuted on
2026-05-06 when `OtRecomputeTrailTravelMetrics` was promoted from
"154/192 blocked" to a fully matching readable C++ row in the manifest
(commit `d35f1a4`). The residual collapsed to 16/192 of which all 16
are pure abs32 relocation sites covered by mask. The path was
source-structure RE — see `src/otwin/trail/trail_travel_metrics.cpp`
for the model.

The pattern that closes most "blocked" residuals:

1. **Don't mirror Ghidra pseudocode literally.** Ghidra's synthetic
   pointer aliases (`puVar3 = &p->fieldA38`) are decompiler artifacts,
   not original source. Use direct `*(unsigned*)(param_1 + offset)`
   member accesses.
2. **Match VC4/O1's no-aliasing-analysis behavior.** Globals
   referenced multiple times emit separate memory loads (or
   register-cached ones where a register survives). Don't pre-cache
   globals into locals — match the binary's reload pattern.
3. **Use symmetric if/else for shared epilogues.** The "if X return;
   else Y" pattern often emits a divergent epilogue layout.
4. **Match conditional encoding.** `<= 2` compiles to `cmp x,2; jg`
   while `< 3` compiles to `cmp x,3; jge` — different opcode bytes for
   semantically equivalent C++.
5. **Set `#pragma optimize("s", off)` and `#pragma optimize("t",
   on)`.** Default `/O1` is size-favoring (`imul reg, reg, imm`); the
   original was speed-favoring within `/O1` (`shl + LEA` chains for
   constant multiplication).
6. **Mask is for relocations.** Once the structural-RE work is done,
   abs32 sites for globals/IAT entries are legitimate mask material —
   the candidate's globals link at different addresses than the
   original's, but the addresses are not behavior, just relocations.

The four rows below remain unpromoted but are now considered "needs
RE work" rather than "blocked." Each should be revisited with the
above pattern; small residuals (15/86, 28/99) are very likely close
to fully matching once source structure is corrected.

All trial skeletons live in
`src/otwin/graphics/graphics_pipeline_recovery.cpp` and
`src/otwin/audio/audio_device_management.cpp`. Each
has a comment block documenting the specific VC4 vs original divergence.

- `OtDrawTrailMapProgressSegment` `0x00005fb0`: **15/86 residual**. Bytes
  0x00–0x34 match exactly. After the MoveToEx call VC4 reloads
  `progress_points` into ECX where the original picked EAX, causing 7 ripple
  bytes around the LineTo argument setup; the remaining 8 are IAT bytes that
  would be legitimate mask material once the function otherwise matches.
- `OtUpdateLabeledBitmapDisplay` `0x00005f00`: **28/99 residual**. 24 of 28
  are pure relocation (12 IAT, 8 data globals, 4 internal-call rel32). The
  other 4 are register-allocator choice around the SetWindowTextA argument
  setup (`{eax, ecx}` instead of original's `{ecx, edx}`).
- `OtInitPaletteBrushes` `0x00003530`: **98/121 residual**. Calling
  `create_brush()` inside both if/else arms restores the original
  `je; push 0x0288F4FC; jmp` branch-arm shape, but VC4 hoists the
  `CreateSolidBrush` pointer load before the branch where the original loads
  it after both arms have pushed the color argument. The DAT load at the start
  also picks different encoding (`mov eax, [DAT]; push eax` vs original's
  `mov ecx, [DAT]; push ecx`).
- `OtMoveControlToDialogCoords` `0x00001480`: **102/170 residual**. Original
  carefully reuses EBP — first holding `PTR_IsWindow`, then later overwriting
  with `PTR_ScreenToClient`. VC4 instead reloads EBP before each
  ScreenToClient call and schedules `mov ebx, [imp_GetDlgItem]` differently
  from the original's instruction order. Arithmetic for cx/cy uses different
  intermediate-register choice. A `child_id`/direct-rect rewrite regressed to
  144/170, and a combined `item_id`/screen-pointer/right-bottom-temp rewrite
  regressed to 138/170, so both were removed.

### Batch 3 (Audio / MCI) attempt, 2026-04-29

Four of the six audio MCI helpers were re-attempted under the new layout.
All four hit the same register-allocator wall and the readable forms were
removed from `_exact/audio/exact_promotions.cpp` (now contains only naked-
asm scaffolds). High-level intent stays in
[src/otwin/audio/mci_audio_notes.cpp](../src/otwin/audio/mci_audio_notes.cpp)
and [src/otwin/river/rafting_audio_notes.cpp](../src/otwin/river/rafting_audio_notes.cpp).
The two remaining audio MCI helpers (`OtStopMidiAudio`, `OtPlayWaveAudio`)
were not attempted because the prior probability of the same blocker is
high.

- `OtCloseMidiAudioDevice` `0x0000ccf0`: **89/99 residual**. Original caches
  `edi=0` (used as both shared zero-source AND as compare register against
  `DAT_0043b514`) AND `esi=PTR_mciSendCommandA` (call esi for both calls).
  Both readable forms tried (`OtCloseMidiAudioDevice_RealCpp` plain and
  `OtCloseMidiAudioDeviceExact_RealCpp` with `register` hints) emit
  immediate stores (`c7 05 ... imm32`) and indirect-memory calls (`ff 15`)
  instead. The `register` hint partially nudges VC4 (it caches the function
  pointer) but not enough.
- `OtCloseWaveAudioDevice` `0x0000d0a0`: same pattern as MIDI close.
- `OtStopWaveAudio` `0x0000d480`: same pattern.
- `OtPlayEmbeddedRaftCrashSound` `0x00028e10`: **106/109 residual**. C++
  method form. Original caches `this` in EDI AND `PTR_sndPlaySoundA` in
  ESI; modern VC4 only caches one (mov esi, ecx for `this`) and emits
  indirect-memory calls for `sndPlaySoundA`.

### Trail event hand-decompilation attempt, 2026-05-02 (RE-INTERPRETED 2026-05-06)

The original 2026-05-02 framing of this section ("the wall extends to
game-side code at the medium-complexity tier; revert and wait for
toolchain investigation") was wrong in light of the 2026-05-06
`OtRecomputeTrailTravelMetrics` promotion. The hand-translation of
Ghidra pseudocode for `OtRunWildFruitEvent` produced 128/189 (and an
agent's first re-RE attempt regressed it to 180/189) because the C++
source structure didn't match what the original devs wrote — not
because of any compiler-level wall. The function should be re-RE'd
with the source-structure pattern documented above; the 5-toolchain
convergence at 128 is a sign that the same-shape source compiles the
same across VC4 patch levels (which is what we want), not that "no
toolchain can match."

The "realistic exe coverage ceiling without toolchain-side
investigation: ~50%" claim was wrong. The real ceiling is ~100%
contingent on per-function source-structure RE work. Functions
already at small residuals (`OtDrawTrailMapProgressSegment` 15/86,
`OtUpdateLabeledBitmapDisplay` 28/99) are likely promotable with a
few hours of focused RE each.

### Track 7 batch 2 unidentified holdouts, 2026-05-04

After Track 7 batch 2, three EXE rows remain on `FUN_*` placeholders with
the byte shape decoded but the semantic role unconfirmed. Each was
deliberately not renamed rather than locked into a speculative name:

- `FUN_00405980` `0x00405980` (size 0x74). Decoded as 4-arg stdcall
  (`ret 0x10`) with 3-way dispatch: calls IAT `[0x43d694]` with
  `(0, arg4)`; on success vtable-calls the returned object; on failure
  branches on `arg5 == 1` to either (call IAT `[0x43d5b8]` then vtable
  on derived object) or (call IAT `[0x43d648]`). Behavior shape reads
  like MFC `CRuntimeClass::CreateObject` or a doc-template lookup with
  fallback, but the exact role needs the IAT names resolved at slots
  `0x43d694 / 0x43d5b8 / 0x43d648`.
- `FUN_00405bb9` `0x00405bb9` (size 0xb). MFC EH unwind funclet:
  `lea ecx, [ebp-0xd0]; jmp 0x404730`. Tail-calls into a non-manifested
  dtor at `0x404730` (a different parent than the 64
  `OtFreePositionedBitmap` thunks renamed in this batch). Once
  `0x404730` is itself identified and added to the manifest, this row
  gets named `<dtor>EhThunk_00405bb9` per the same pattern.
- `FUN_0042207a` `0x0042207a` (size 0x6). Six-byte fragment with no
  return / call / jmp: `xor eax,eax; mov ecx,[ebp-0Ch]; pop edi`. Looks
  like an entrypoint label inside a larger EH frame that Ghidra
  surfaced as a standalone function. Promoting to a name would encode
  incorrect semantics; leave for the surrounding-frame reconstruction
  pass to absorb.

The other 83 EXE rows of the original 86 anonymous `FUN_*` cohort were
renamed in this batch (64 `OtFreePositionedBitmapEhThunk_<addr>` plus 19
medium-size functions named per Ghidra-grade decode of byte streams
plus IAT call-target lookups). FUN_* placeholders in the manifest:
86 → 3 (EXE) + 0 (DLL) = 3 total.

### Outlook

OREGON32.DLL is essentially complete (98.55% function / 99.49%
instruction coverage). The remaining DLL function (`__amsg_exit` at
0x10001220) is a LIBCMT variant we cannot anchor without breaking other
matches. Oregon32.exe is stuck at 50.06% function / 22.72% instruction
coverage; the remaining 393 unmatched functions break down as:

- ~188 MFC C++ exception catch-block thunks (compiler-generated; cannot
  be expressed as readable C++)
- ~64 named OT* game functions in the 30-150 instruction range
  (universal VC4 register-allocator wall)
- ~73 large named OT* dialog procs (200+ instructions; same wall, harder)
- ~243 unidentified `FUN_*` (mix of game-side code, MFC EH runtime
  helpers, and possibly LIBC twins not yet probed)

Productive next directions:
1. **Toolchain investigation**: try VC4.1 / VC4.2 minor versions to see
   if a slightly different release matches the original's allocator
   choices. Could unlock a large fraction of the 64+73 = 137 OT*
   functions in one move.
2. **Naked-asm bulk scaffolding**: the 188 EH catch thunks are
   identifiable by shape and could be auto-generated as
   `_exact/generated/` exact rows. Adds +24% function count but
   doesn't advance "real decompilation."
3. **Targeted FUN_* probing**: the 243 unidentified non-tiny FUN_* may
   contain more LIBC twins. Bulk probing in the DLL succeeded
   spectacularly; same approach in the exe found zero hits in a
   30-functions x 30-symbols sample, suggesting the exe's FUN_* are
   mostly genuine game code.
