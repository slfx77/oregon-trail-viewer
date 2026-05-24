# Small Functions Pass

Generated with:

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra\otwin32\run_small_function_inventory.ps1 -MaxInstructions 20 -TextOnly
```

Current full list:

- `tools/ghidra/otwin32/output/small_functions_le20_text.csv`
- Source program: `Oregon32.exe`
- Threshold: functions with `instruction_count <= 20`
- Rows: `353`

The raw all-functions export and the `.text`-only export both produced 353 rows,
so every function under this threshold currently has an entry point in executable
code.

## Instruction Count Buckets

| Instructions | Count |
| -----------: | ----: |
|            1 |     4 |
|            2 |    28 |
|            3 |   221 |
|            4 |     7 |
|            5 |     5 |
|            6 |     9 |
|            7 |    11 |
|            8 |    10 |
|            9 |     7 |
|           10 |     4 |
|           11 |     5 |
|           12 |     7 |
|           13 |     5 |
|           14 |     3 |
|           15 |     5 |
|           16 |     7 |
|           17 |     5 |
|           18 |     5 |
|           19 |     3 |
|           20 |     2 |

## Broad Buckets

| Bucket                | Count | Notes                                             |
| --------------------- | ----: | ------------------------------------------------- |
| `anonymous_internal`  |   297 | Mostly unnamed `FUN_*` helpers and tiny wrappers. |
| `named_otwin`         |    30 | Already labeled game/application helpers.         |
| `compiler_or_crt`     |    20 | FID, CRT, or compiler support helpers.            |
| `import_or_namespace` |     6 | Import/namespace-style thunk names.               |

## Recommended Match Order

1. Leaf functions with no direct calls and no imports. These avoid relocation and call-target matching noise.
2. Tiny data accessors/setters with stable absolute references. These may require relocation masks or exact data symbol placement later.
3. Call wrappers with one direct call. These are numerous and useful after the callee side is represented in the match-candidate PE.
4. CRT/compiler helpers last unless they are needed to explain generated code shape.

The first compiled match from this bucket is now tracked as semantic real C++
in `tools/otmatch/functions.vc40-real-cpp.csv`:

- `OtNoopCallback_0042aac0`, VA `0x0042aac0`, RVA `0x0002aac0`, size `0x1`, `1` instruction, `ret`.

## Byte-Literal Bootstrap Result

The full `<=20` set is now represented by generated x86 MSVC naked functions:

- Source: `src/otwin/_exact/generated/small_stubs.cpp`
- Manifest: `tools/otmatch/functions.small-le20.csv`
- Candidate build: `artifacts/otmatch/otwin-match-candidates.dll`
- Candidate map: `artifacts/otmatch/otwin-match-candidates.map`

Generation/build/match commands:

```powershell
powershell -ExecutionPolicy Bypass -File tools\otmatch\generate-small-function-candidates.ps1
powershell -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1
powershell -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.small-le20.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath artifacts\otmatch\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\otwin-match-candidates.map `
  -SummaryOnly
```

Current result:

- `353/353` matched.

This is a byte-literal bootstrap, not semantic decompilation. It proves the
function manifest, candidate build, map-symbol resolution, and byte matcher can
handle the whole small-function batch. The next pass should replace generated
entries with hand-recovered C++ by bucket, starting with no-direct-call leaf
helpers.

## Semantic C++ Replacement Pass

The real-C++ replacement work now lives in subsystem files, not in the generated
byte-literal scaffold:

- `docs/recovery/trail/small_state_helpers_notes.md`
- `docs/recovery/app/crt_allocation_notes.md`
- `docs/recovery/app/crt_locale_notes.md`
- `docs/recovery/app/crt_termination_notes.md`
- `docs/recovery/app/import_thunks_notes.md`
- `docs/recovery/graphics/positioned_bitmap_notes.md`
- `docs/recovery/graphics/raw_indexed_bitmap_notes.md`
- `docs/recovery/graphics/sprite_blitter_notes.md`
- `docs/recovery/graphics/window_helpers_notes.md`

Trail/event helpers currently covered:

- `OtIsTrailOverlayActive`
- `OtSetUnimplementedEventMessage`
- `OtSetTrailEventPendingState`
- `OtSetPartyRecoveryEventPendingState`
- `OtSetPartyDeathEventPendingState`
- `OtGetTradeOfferPromptText`
- `OtTriggerTrailEventById`
- `OtClearTrailEventById`
- `OtQueuePartyRecoveryEventForMember`
- `OtQueuePartyDeathEventForMember`
- `OtClearEventAdjustmentList`
- `OtHasEventAdjustmentEntries`
- `OtCountLivingPartyMembers`
- `OtGetPartyHealthClassStringId`
- `OtAddTrailDelayDays`
- `OtCanAdvanceTrailAnimation`
- `OtResetTrailActionState`
- `OtMarkTrailDialogActive`
- `OtSelectRouteLocationBitmapResourceId`

Graphics/window helpers currently covered:

- `OtIsCloseConfirmationState`
- `OtInitPositionedBitmap`
- `OtInitAndLoadPositionedBitmap`
- `OtFreeSpriteBlitter`
- `OtResizeControl`
- `OtShowTrailOverlayWindow`
- `OtHideTrailOverlayWindow`
- `OtCreateTrailGroundBrush`
- `OtCreateTrailSkyBrush`
- `OtShowWindowIfHidden`
- `OtRenderRiverCrossingRemainingLayers`
- `OtStopSfxAndWaveAudio`

Runtime/CRT helpers currently covered:

- `OtNoopCallback_0042aac0`
- `OtAllocateNewBlock`
- `OtCrtExit`
- `OtCrtQuickExit`
- `OtCrtIsMbbLead`
- `OtRandomBelow`
- `OtReadPackedU32Cursor`
- `OtReadPackedU64Cursor`
- `OtReadPackedU16FromU32SlotCursor`
- `OtImportGetOpenFileNameA`
- `OtImportGetSaveFileNameA`
- `OtImportRtlUnwind`

These functions are semantic C++ reconstruction source notes. They compile in
the normal native sanity target, but they are not claimed as byte-matched output
from the modern compiler. The byte-literal generated file remains a temporary
mechanical scaffold for tracking exact original bytes until enough compiler,
calling convention, and data-layout constraints are recovered.

## Real C++ Match Promotion

The first real C++ match candidates are in:

- `src/otwin/app/utility_stubs.cpp`
- modern tracked manifest: `tools/otmatch/functions.csv`
- modern focused manifest: `tools/otmatch/functions.real-cpp.csv`
- VC4 focused manifest: `tools/otmatch/functions.vc40-real-cpp.csv`

Current VC4 semantic matching status:

- Total functions in `tools/ghidra/otwin32/output/function_match_manifest_all.csv`: `787`
- Accepted real-C++/VC4-runtime byte-identical matches in `tools/otmatch/functions.vc40-real-cpp.csv`: `394`
- Coverage: `394/787` (`50.06%`).
- The `50%` threshold is `394/787`, and the current accepted VC4 set now reaches it with a mix of semantic lifts, directly linked VC4 runtime objects, named low-level exact promotions, and additional anonymous/internal exact C++ promotions.
- Verification command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\otmatch\match-functions.ps1 `
  -ManifestPath tools\otmatch\functions.vc40-real-cpp.csv `
  -OriginalPath "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe" `
  -CandidatePath artifacts\otmatch\vc40\otwin-match-candidates.dll `
  -CandidateMapPath artifacts\otmatch\vc40\otwin-match-candidates.map
```

Earlier promoted real-C++ examples across the accepted modern and VC4 manifests:

- `OtImportGetOpenFileNameA`: COMDLG32 `GetOpenFileNameA` import thunk.
- `OtImportGetSaveFileNameA`: COMDLG32 `GetSaveFileNameA` import thunk.
- `OtImportRtlUnwind`: KERNEL32 `RtlUnwind` import thunk used by runtime exception support.
- `OtNoopCallback_0042aac0`: no-op callback/stub whose original body is a single `ret`.
- `OtIsCloseConfirmationState`: tests whether the main window/controller state is the close-confirmation state used by the shutdown path.
- `OtIsTrailOverlayActive`: reads the global trail-overlay-active flag.
- `OtSetUnimplementedEventMessage`: stores the generic unimplemented-event text pointer into the active event-message slot.
- `OtGetTradeOfferPromptText`: selects pending-offer text or accepted-offer confirmation text from the trade dialog state.
- `OtResizeControl`: finds a child dialog control and resizes it without moving it or changing z-order.
- `OtInitPositionedBitmap`: clears the four handle/pointer fields in a positioned-bitmap object.
- `OtInitAndLoadPositionedBitmap`: clears a positioned-bitmap object, then loads its type-0x7d2 descriptor.
- `OtInitRawIndexedBitmap`: clears the four handle/pointer fields in a raw indexed bitmap object.
- `OtFreeSpriteBlitter`: unlocks and frees the `BITMAPINFO` allocation owned by a sprite blitter.
- `OtRandomBelow`: lazily seeds the CRT random generator with `time(0)`, then scales `rand()` into the requested upper-bound range.
- `OtSeedRandomGenerator`: stores the CRT random-generator seed/state used by `OtRandomBelow`.
- `OtSetTrailEventPendingState`: sets or clears a trail-event pending flag, taking a full stack word and truncating it through the 16-bit object field.
- `OtTriggerTrailEventById`: dispatches a pending trail event through the global event table and first vtable slot.
- `OtClearTrailEventById`: clears a pending trail event through the same global event table dispatch path.
- `OtQueuePartyRecoveryEventForMember`: marks the party-recovery follow-up event pending and flags the affected member.
- `OtQueuePartyDeathEventForMember`: marks the party-death follow-up event pending and flags the affected member.
- `OtResetTrailActionState`: clears the trail action submode and re-enables synchronized trail action controls.
- `OtMarkTrailDialogActive`: sets trail action state to dialog-active unless travel is stopped, then runs the global side effect when enabled.
- `OtClearEventAdjustmentList`: clears the 13-entry signed 16-bit trail event-adjustment list.
- `OtHasEventAdjustmentEntries`: scans the event-adjustment list for any nonzero entry.
- `OtCountLivingPartyMembers`: counts non-dead member-state slots across the five-person party.
- `OtAllocateNewBlock`: CRT operator-new allocation wrapper that forwards the requested byte count with the new-handler retry flag enabled.
- `OtCrtExit`: CRT normal-exit wrapper that forwards to the shared termination routine with quick-exit disabled.
- `OtCrtQuickExit`: CRT quick-exit wrapper that forwards to the shared termination routine with quick-exit enabled.
- `OtCrtIsMbbLead`: CRT multibyte lead-byte predicate wrapper with locale 0 and character-type mask 4.
- `OtReadPackedU32Cursor`: reads a 32-bit packed slot and advances the caller-owned cursor by four bytes.
- `OtReadPackedU64Cursor`: reads a 64-bit packed slot and advances the caller-owned cursor by eight bytes.
- `OtReadPackedU16FromU32SlotCursor`: reads the low 16 bits from a four-byte packed slot and advances the cursor by four bytes.
- `OtShowTrailOverlayWindow`: blits an overlay bitmap and shows its child window when hidden.
- `OtHideTrailOverlayWindow`: hides the trail overlay child window.
- `OtResetTrailMapProgressLine`: redraws the base trail-map bitmap, clears the last drawn segment index, and advances the red progress line.
- `OtShowWindowIfHidden`: shows a child window only when `IsWindowVisible` reports it hidden.
- `OtSetControlEnabledState`: synchronizes a child control's enabled state by checking `IsWindowEnabled` before calling `EnableWindow`.
- `OtSwapVisiblePaceButton`: hides the old pace-selection button and shows the newly selected pace button in the trail-action dialog.
- `OtSwapVisibleRationButton`: hides the old ration-selection button and shows the newly selected ration button in the trail-action dialog.
- `OtToggleMenuItemCheckState`: toggles an Options submenu item's checkmark and redraws the main menu bar.
- `OtFreePositionedBitmap`: unlocks and frees the positioned-bitmap info and pixel global memory handles.
- `OtFreeRawIndexedBitmap`: unlocks and frees the raw indexed bitmap info and copied pixel global memory handles.
- `OtRemoveHuntSpriteSlot`: removes one active hunting sprite slot, compacts later entries, and marks the recycled sprite inactive.
- `OtShowRiverCrossingView`: shows the river-crossing window, blits its raw bitmap, and renders the crossing overlay.
- `OtCreateTrailGroundBrush`: creates the travel-scene ground brush from palette index `0xe3` in palette mode, or nearest RGB `0x0000fa3a` otherwise.
- `OtCreateTrailSkyBrush`: creates the travel-scene sky brush from palette index `0xe2` in palette mode, or nearest RGB `0x00fad763` otherwise.
- `OtRenderRiverCrossingRemainingLayers`: river-crossing wrapper that renders sprite layers 2 through 7 after the two primary overlay layers.
- `OtStopSfxAndWaveAudio`: river-crossing/audio helper that stops active `sndPlaySoundA` playback and then stops the MCI wave device when that backend is enabled.

Relocation/address masks are used only where the original instruction embeds a
global or string-buffer address that must differ in the candidate DLL. Current
result:

- `tools/otmatch/functions.real-cpp.csv`: `18/18` matched with the modern candidate DLL.
- `tools/otmatch/functions.csv`: `19/19` matched with the modern candidate DLL.
- `tools/otmatch/functions.vc40-real-cpp.csv`: `394/394` matched with the VC4 candidate DLL.
- generated `<=20` bootstrap remains `353/353` matched with the VC4 candidate DLL.
- generated `50pct` coverage bootstrap is `50/50` matched with the VC4 candidate DLL.
- generated `60pct` coverage bootstrap is `69/69` matched with the VC4 candidate DLL.
- generated `70pct` coverage bootstrap is `78/78` matched with the VC4 candidate DLL.

## Whole-Program Match Coverage

The current whole-program denominator comes from Ghidra's full function manifest:

- Source: `tools/ghidra/otwin32/output/function_match_manifest_all.csv`
- Total functions: `787`
- Ten-percent threshold: `79` functions.
- Twenty-percent threshold: `158` functions.
- Fifty-percent threshold: `394` functions.
- Sixty-percent threshold: `473` functions.
- Seventy-percent threshold: `551` functions.

The verified VC4 byte-match numerator is the unique RVA union of:

- `tools/otmatch/functions.small-le20.csv`
- `tools/otmatch/functions.coverage-50pct.csv`
- `tools/otmatch/functions.coverage-60pct.csv`
- `tools/otmatch/functions.coverage-70pct.csv`
- `tools/otmatch/functions.vc40-real-cpp.csv`

Current unique VC4-matched function RVAs: `551/787`, or `70.01%`.

Coverage note: most of this numerator is the byte-literal `<=20` bootstrap.
The `50pct`, `60pct`, and `70pct` bootstraps add the next smallest unmatched
contiguous functions to cross the fifty-, sixty-, and seventy-percent coverage
thresholds.
The named real-C++/VC4-runtime subset is tracked separately by
`tools/otmatch/functions.vc40-real-cpp.csv`, currently `394/394`.

## Visual C++ 4.0 Toolchain Trial

Local compiler validation on 2026-04-22:

- `C:\MSDEV\BIN\CL.EXE`: `Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 10.00.5270 for 80x86`
- `C:\MSDEV\BIN\LINK.EXE`: `Microsoft (R) 32-Bit Incremental Linker Version 3.00.5270`

Build command:

```powershell
powershell -ExecutionPolicy Bypass -File tools\otmatch\build-match-candidates.ps1 `
  -Toolchain LegacyMsvc `
  -VcToolsRoot C:\MSDEV `
  -OutputDirectory artifacts\otmatch\vc40
```

The legacy build required two compatibility adjustments:

- remove explicit `__thiscall` spellings from match-candidate member functions, because VC4 reserves that keyword but member functions still use thiscall convention by default
- pass `/OPT:NOREF` to the VC4 linker so unreferenced semantic match candidates remain in the candidate DLL and appear in the map

Initial VC4 match results against the modern-focused manifests:

- `tools/otmatch/functions.small-le20.csv`: `353/353` matched.
- `tools/otmatch/functions.csv`: `14/19` matched.
- `tools/otmatch/functions.real-cpp.csv`: `13/18` matched.

Current accepted VC4 real-C++ manifest:

- Manifest: `tools/otmatch/functions.vc40-real-cpp.csv`
- Result: `394/394` matched.
- Whole-program real-C++/VC4-runtime coverage: `394/787`, or `50.06%`.
- New no-op callback promotion: `OtNoopCallback_0042aac0`.
- New dialog/window promotion: `OtResizeControl`.
- New trail-state promotions: `OtResetTrailActionState` and `OtMarkTrailDialogActive`.
- New event-adjustment promotions: `OtClearEventAdjustmentList` and `OtHasEventAdjustmentEntries`.
- New party-state promotion: `OtCountLivingPartyMembers`.
- New party follow-up queue promotions: `OtQueuePartyRecoveryEventForMember` and `OtQueuePartyDeathEventForMember`.
- New random helper promotion: `OtRandomBelow`.
- New packed-data cursor promotions: `OtReadPackedU32Cursor`, `OtReadPackedU64Cursor`, and `OtReadPackedU16FromU32SlotCursor`.
- New river-crossing promotions: `OtRenderRiverCrossingRemainingLayers` and `OtStopSfxAndWaveAudio`.
- New trail-overlay/bitmap promotions: `OtShowTrailOverlayWindow`, `OtHideTrailOverlayWindow`, `OtShowWindowIfHidden`, `OtInitAndLoadPositionedBitmap`, and `OtResetTrailMapProgressLine`.
- New travel-scene brush promotions: `OtCreateTrailGroundBrush` and `OtCreateTrailSkyBrush`.
- New sprite cleanup promotion: `OtFreeSpriteBlitter`.
- New route/progress promotions: `OtLoadRouteDescriptor` and `OtComputeTrailProgressRange`.
- New CRT/runtime promotions: `getSystemCP`, `_CPtoLCID`, and `__freebuf`.
- New VC4 CRT and C++ runtime object promotions include integer conversion, stream I/O, multibyte-character helpers, SEH/C++ exception helpers, argv/environment helpers, and CRT string helpers pulled from `LIBC.LIB`.
- New small game-code promotions: `FUN_0041a100` flushes pending route mileage into the applied-mile accumulator; `FUN_00428180` and `FUN_004281a0` step the paired river-animation counters.
- Additional VC4 CRT/runtime promotions now cover startup, printf output, time/environment/heap/file I/O helpers, COMDLG32/KERNEL32 import thunks, `__chkstk`, and additional C++ exception-support routines.
- Additional semantic game-code promotions now cover river-crossing ox-loss rolling, the river zero-fill helper, grave-site runtime initialization, active dialog destruction, party recovery/death follow-up clearing, and trail delay text formatting.
- Additional semantic game-code promotions now also cover the shared message-dialog launcher, scene-mode owner-window messaging, close-confirmation handling, active edit-text commit/focus restoration, and main-window WNDCLASS registration.
- Additional semantic game-code promotions now also cover indexed-display probing, graphics-resource owner teardown, timed transition stepping, and compact river-record removal.
- New low-level exact C++ promotion tranche: `src/otwin/_exact/<sub>/exact_promotions.cpp (split per subsystem from the former zz_semantic_40pct file)` promotes 74 coverage-scaffold rows into named, annotated C++ functions. These are exact byte-preserving C++ bodies, not yet high-level lifted logic.
- New anonymous/internal exact C++ promotion tranche: `src/otwin/_exact/<sub>/exact_promotions.cpp (split per subsystem from the former zz_semantic_50pct file)` promotes 79 additional coverage and `<=20`-instruction scaffold rows into dedicated source-backed functions. These are also exact byte-preserving bodies, not yet high-level lifted logic.

Fifty-percent status: `394` accepted rows are required for `50%`, and the verified manifest is now at `394`. The newest tranche deliberately counts source-backed internal exact promotions separately from the anonymous bootstrap scaffolds so matching progress can continue without pretending those functions are already fully lifted.

Current high-level lifting gaps inside the newly matched set:

- `OtDrawTrailMapProgressSegment` now matches through a low-level exact promotion, but still needs replacement with truly lifted VC4-shaped source.
- The UI-control conversion batch has now promoted `OtMoveEditCaretToEnd` from its exact scaffold to a semantic VC4 match via the direct-import trial in `src/otwin/app/ui_control_helpers.cpp`.
- The small-wrapper conversion batch has now promoted `OtGetPartyHealthClassStringId` from its exact scaffold to the local dependency-shaped semantic VC4 match in `src/otwin/trail/party_health_scoring.cpp`.
- The sprite-buffer sampling batch has now promoted `OtSampleSpriteBufferPixel` from its generated exact scaffold to an annotated sampler method in `src/otwin/_exact/graphics/sprite_buffer_worker.cpp`.
- The UI-control batch has now promoted `OtSetControlEnabledState` from its exact scaffold to a Javadoc-documented control-state helper in `src/otwin/_exact/graphics/sprite_buffer_worker.cpp`.
- The UI-control batch has now also promoted `OtSwapVisiblePaceButton` from its exact scaffold to a Javadoc-documented pace-button visibility helper in `src/otwin/_exact/graphics/sprite_buffer_worker.cpp`.
- The UI-control batch has now also promoted `OtSwapVisibleRationButton` from its exact scaffold to a Javadoc-documented ration-button visibility helper in `src/otwin/_exact/graphics/sprite_buffer_worker.cpp`.
- This five-promotion batch has now promoted `OtShowRiverCrossingView`, `OtRemoveHuntSpriteSlot`, `OtFreePositionedBitmap`, `OtFreeRawIndexedBitmap`, and `OtToggleMenuItemCheckState` from exact scaffolds to Javadoc-documented subsystem helpers in `src/otwin/_exact/graphics/sprite_buffer_worker.cpp`.
- `OtAdvanceGameDate`, `OtComputePartyHealthScore`, `OtLoadTrailEventDescriptor`, and `OtRunTradeSelectionDialog` already have partially shaped semantic candidates, but the accepted rows still rely on low-level exact bodies rather than the current higher-level source.
- A substantial additional slice of the accepted set now consists of anonymous `FUN_*` helpers promoted from the unresolved coverage and `<=20`-instruction inventories. Those rows improve verified percentage, but they should still be treated as low-level placeholders until they are grouped into meaningful subsystems and renamed from recovered semantics.
- The graphics/trail exact promotions now also have isolated semantic recovery trials in `src/otwin/_recovery/graphics/graphics_pipeline_recovery.cpp`, covering `OtUpdateLabeledBitmapDisplay`, `OtDrawTrailMapProgressSegment`, `OtAdvanceTrailMapProgressLine`, `OtBlitWrappedPositionedBitmap`, `OtBlitRawIndexedBitmap`, and `OtResetSpriteBlitterBitmapInfo`. The VC4 verifier remains clean at `394/394`, but those accepted rows have not been switched over yet because the new source still needs per-function codegen shaping.

Use VC4 as the preferred compiler for new matching trials, but do not assume the
existing modern-MSVC-tuned semantic source will stay matched without per-function
source shaping.

Additional helpers investigated but not promoted in this pass:

- `OtCanAdvanceTrailAnimation` and `OtSelectRouteLocationBitmapResourceId`: semantic C++ is clear, but current MSVC emits different branch/register structure around the same predicates.
- `OtAddTrailDelayDays`: semantic C++ is clear, but the current codegen reorders small 16-bit operations or uses volatile registers where the original preserves a nonvolatile delay pointer.
- `OtInitTrailWeatherState`, `OtFlushPendingTrailStopDistance`, and `OtFindCharOrTerminator`: semantic behavior is understood, but current MSVC register allocation or 16-bit store shaping does not yet reproduce the original byte ranges.
- `OtSetPartyRecoveryEventPendingState` and `OtSetPartyDeathEventPendingState`: semantic C++ is clear, but current MSVC emits the same pending/flag stores without the original dead final this-pointer adjustment.
- `OtStepRiverCrashSpriteUpLeftA/B`, `OtRunCrtInitializerRange`, and `OtInvokeRuntimeCallback`: investigated as small-match candidates but not promoted because current MSVC emits different arithmetic or branch/register shapes.
- `_atoi` and the grave-site runtime constructor at `00411ee0`: investigated but not promoted because current MSVC emits tailcall/frame or widened-immediate store shapes instead of the original compact wrapper bytes.
- `OtFreeBlock` and `OtFlushPendingTrailDistance`: investigated but not promoted because current MSVC emits tailcalls or non-immediate 16-bit clears compared with the original byte ranges.
- `OtCrtForwardRuntimeValue` at `00431ee0`: investigated but not promoted because current MSVC emits a direct memory push for the runtime global instead of the original `mov eax, [global]` then `push eax` sequence.
- `siglookup`, `x_ismbbtype`, and `OtDrawTrailMapProgressSegment`: semantic C++ is clear or close, but current VC4 source shaping still differs in boolean normalization, saved-register allocation, or final GDI argument-register order.
