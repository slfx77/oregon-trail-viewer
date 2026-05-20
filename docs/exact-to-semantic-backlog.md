# Exact-To-Semantic Backlog

This backlog tracks the accepted VC4 byte-matched rows that still rely on
low-level exact C++ promotions instead of readable semantic C++.

Current denominator (after the main window paint promotion, 2026-05-20):

- Total functions: `787` (EXE) + `69` (DLL) = `856`
- Accepted VC4 matches: **`856` (100.00%)** — full byte-match achieved via path B
- EXE function coverage: `787/787` (100.00%); instruction coverage: `61483/61483` (100.00%)
- DLL function coverage: `69/69` (100.00%); instruction coverage: `2753/2753` (100.00%)
- Low-level exact accepted rows: `218`
- Semantic accepted rows: **`638` (74.53%)**. The 70% target (`600`) is cleared;
  47 more promotions are needed for 80%.
- Latest full manifest verification: `856/856` on 2026-05-20 after re-anchoring
  `write_char` to candidate RVA `0x0004ee80`.

The cleanup phase replaces these scaffolds one-by-one with semantic C++ that
compiles byte-identical. The known-good byte target is the scaffold itself.

The named OT rows should be drained first. The anonymous `FUN_*` rows mostly
need more neighborhood recovery and naming before they can honestly be moved
into the "meaningfully decompiled" bucket.

## Completed Micro-Batches

- **80pct main window paint continuation (2026-05-20):** promoted
  `OtPaintMainWindow` `0x00004880` from the anonymous exact scaffold to
  readable VC4 C++ in `src/otwin/app/main_window_paint.cpp`. The helper begins
  the main-window paint, selects and realizes the game palette, blits the title
  and backdrop positioned bitmaps, optionally draws the active overlay and
  product-license text, starts timer `0x2bc`, and ends painting. Mask
  `18-21 27-30 35-38 42-45 55-56 68-69 81-82 97-98 122-123 128-131
  137-140 162-165 183-186` covers only USER32/GDI import operands, globals,
  and direct helper-call displacements. Full verification remains `856/856`
  after re-anchoring shifted EH helper candidate RVAs and `write_char` to
  `0x0004ee80`. Current semantic count is `638/856 = 74.53%`; 47 more
  promotions are needed for 80%.
- **80pct secondary application option continuation (2026-05-20):** promoted
  `OtToggleOtherApplicationOption` `0x00005770` from the exact scaffold to
  readable VC4 C++ in `src/otwin/app/toggle_other_application_option.cpp`. The
  helper copies the secondary option's on/off INI value, updates the option
  flag, posts the matching enable/disable notification when the active screen
  is visible, persists the setting, and refreshes menu item `0x79`. Mask
  `5-8 18-21 57-60 67-70 74-77 88-91 108-111 147-150 157-160 164-167
  178-181 196-199 203-206 208-211 219-222 224-227 230-233 241-244` covers
  only globals, imported USER32/KERNEL32 operands, and the direct menu-check
  helper call displacement. Full verification remains `856/856` after
  re-anchoring shifted EH helper candidate RVAs and `write_char` to
  `0x0004edb0`. Current semantic count is `637/856 = 74.42%`; 48 more
  promotions are needed for 80%.
- **80pct app window-object dispatch continuation (2026-05-20):** promoted
  `OtDispatchStoredWindowObject` `0x00005980` from the anonymous exact scaffold
  to readable VC4 C++ in `src/otwin/app/window_object_dispatch.cpp`. The helper
  fetches the stored object pointer with `GetWindowLongA(window, 0)`, installs
  `CREATESTRUCT.lpCreateParams` on `WM_CREATE` through `SetWindowLongA`,
  virtual-dispatches message triples to the stored object, and falls back to
  `DefWindowProcA` when no object has been attached. Mask `13-16 43-46 77-80`
  covers only USER32 import-address operands. Full verification remains
  `856/856` after re-anchoring shifted EH helper candidate RVAs and `write_char`
  to `0x0004eca0`. Current semantic count is `636/856 = 74.30%`; 49 more
  promotions are needed for 80%.
- **80pct app/audio sound-toggle continuation (2026-05-20):** promoted
  `OtToggleSoundEnabled_00005870` from the bulk exact scaffold to readable
  VC4 C++ in `src/otwin/app/toggle_sound_enabled.cpp`. The helper copies the
  on/off INI value, updates the sound-enabled flag, posts the matching
  enable/disable notification when the active screen is visible, stops async
  sound on disable, persists the setting, and refreshes the menu check state.
  Mask `5-8 18-21 57-60 67-70 80-83 91-94 105-108 115-118 122-125
  161-164 171-174 184-187 195-198 209-212 214-217 225-228 230-233
  236-239 247-250` covers only globals, imported USER32/WINMM/KERNEL32
  operands, and the direct menu-check helper call displacement. Full
  verification remains `856/856` after re-anchoring shifted EH helper
  candidate RVAs and `write_char` to `0x0004ec10`. Current semantic count is
  `635/856 = 74.18%`; 50 more promotions are needed for 80%.
- **80pct graphics beveled-rect continuation (2026-05-20):** promoted
  `OtDrawBeveledRect_0000b4c0` from the exact scaffold to readable VC4 C++
  in `src/otwin/graphics/draw_beveled_rect.cpp`. The recovered helper draws
  the three-pen beveled frame around the rectangle coordinates with direct
  GDI imports. Mask `32-35 44-47 59-62 77-80 139-142 151-154 269-272
  281-284 409-412 419-422` covers only imported GDI operand slots. Full
  verification remains `856/856` after re-anchoring shifted EH helper
  candidate RVAs and `write_char` to `0x0004eae0`. Current semantic count is
  `634/856 = 74.07%`; 51 more promotions are needed for 80%.
- **80pct app confirmation continuation (2026-05-20):** promoted
  `OtConfirmStateTransitionMsgBox` `0x00003390` from the exact scaffold to
  readable VC4 C++ in `src/otwin/app/confirm_state_transition_msgbox.cpp`.
  The helper shows the pending state-transition confirmation dialog, accepts
  on confirm, clears the pending flag on confirm/cancel, and rejects closed
  dialogs. Mask `17-20 30-33 36-39 49-52 65-68 76-79 99-102` covers only
  pending-state/app globals, dialog proc/import operands, and the accepted
  helper call displacement. Full verification remains `856/856` after
  re-anchoring shifted EH helper candidate RVAs and `write_char` to
  `0x0004e8f0`. Current semantic count is `633/856 = 73.95%`; 52 more
  promotions are needed for 80%.
- **80pct trail event-overlay continuation (2026-05-20):** promoted
  `OtRenderTrailEventOverlayFrame_00006760` from the exact scaffold to
  readable VC4 C++ in `src/otwin/trail/render_trail_event_overlay_frame.cpp`.
  The recovered source switches on the active scripted trail scene, draws the
  matching scene overlay, fills the event ground region for the event-fill
  scenes, and falls back to the stopped or animated travel frame. Mask
  `3-6 24-27 31-34 37-39 66-67 93-94 119-120 145-146 171-172 197-198
  215-216 229-232 236-239 262-263` covers only active-scene/journey globals,
  switch-table operands, imports, and direct helper-call displacements. Full
  verification remained `856/856` after re-anchoring `write_char` to
  `0x0004e870`.
- **80pct trail rendering/map continuation (2026-05-20):** promoted
  `OtRenderTrailTravelScene` `0x00006510` and
  `OtSelectTrailMapPolylineVariant_00006290` from exact scaffolds to readable
  VC4 C++ in `src/otwin/trail/render_trail_travel_scene.cpp` and
  `src/otwin/trail/trail_map_polyline_variant.cpp`. The travel scene body
  selects/realizes the palette, refreshes animated sky/ground brushes, blits
  the scrolling strips, and delegates overlay rendering; mask
  `2-5 21-24 28-31 40-43 48-51 62-65 69-72 77-80 91-94 98-101 113-116
  142-145 171-174` covers globals, imports, and helper-call displacements.
  The polyline selector scans the copied route-history window for Fort
  Bridger/Walla Walla and chooses the active point list; mask
  `16-19 37-40 94-97` covers only the journey-state global operands. Full
  verification remains `856/856` after re-anchoring `write_char` to
  `0x0004e680`. The current semantic count is `631/856 = 73.71%`; 54 more
  promotions are needed for 80%.
- **80pct river/trade continuation (2026-05-19):** promoted
  `OtCommitAcceptedTradeOffer_00027d70` from the exact scaffold to readable
  VC4 `/GX` C++ in `src/otwin/river/commit_accepted_trade_offer.cpp`. The
  recovered source allocates and clears the offered/received adjustment lists,
  writes the traded item deltas, applies both sides of the trade, formats
  message `0x450`, deletes both lists, and marks the trade offer accepted.
  Mask `12-15 38-41 64-65 80-83 111-112 126-129 133-136 144-145 151-154
  158-161 169-170 179-182 184-185 190-191 199-200 222-225` covers only VC4
  EH state operands plus relocation/direct-call operands. Full verification
  remains `856/856` after re-anchoring the shifted CRT `write_char` row to
  `0x0004d8f0`. The current semantic count is `629/856 = 73.48%`; 56 more
  promotions are needed for 80%.
- **80pct audio continuation (2026-05-19):** promoted
  `OtCloseMidiAudioDevice` `0x0000ccf0` from the exact scaffold to the
  readable VC4 C++ MIDI close helper in
  `src/otwin/audio/audio_device_management.cpp`. A narrow empty asm
  scheduling barrier preserves the original `edi=0` and `esi=mciSendCommandA`
  register schedule across the MCI status/close calls and the zero stores.
  Mask `5-8 15-18 26-29 33-36 39-42 51-54 58-61 63-66 79-82 88-91`
  covers only MIDI globals and the WINMM `mciSendCommandA` import operand.
  Full verification remains `856/856` after re-anchoring shifted helper rows
  and CRT `write_char` to `0x0004d020`. The current semantic count is
  `628/856 = 73.36%`; 57 more promotions are needed for 80%.
- **80pct continuation checkpoint (2026-05-19):** promoted
  `OtDestroyTrailTravelViewport` `0x00006e70` from the exact scaffold to the
  readable VC4 `/GX` destructor in
  `src/otwin/trail/destroy_trail_travel_viewport.cpp`. Switching the two
  resource releases to direct `GDI32` `DeleteObject` imports restored the
  original `push sky_region` then `mov esi,[DeleteObject]` schedule; the
  compiler-generated positioned-bitmap cleanup labels already matched the
  original destructor tail. Mask `12-15 48-51 58-61` covers only the generated
  EH handler address and `DeleteObject` import relocation operands. Full
  verification remains `856/856` after re-anchoring shifted blank-RVA helper
  rows and CRT `write_char` to `0x0004ca30`. At that checkpoint the semantic
  count was `627/856 = 73.25%`; 58 more promotions were needed for 80%.
- **MFC C++ EH unwind epilogue probe (2026-05-19):** promoted six named
  `OtMfcSehUnwindFunclet_*` rows from exact scaffolds to compiler-generated
  VC4 `/GX` C++ EH epilogue slices emitted by
  `src/otwin/app/mfc_seh_unwind_recovery.cpp`. The source is ordinary
  `try`/`catch (...)` C++ around stdcall callback probes; no raw byte emit,
  naked-asm oracle, or stack-slot masking is used. The remaining
  `OtMfcSehUnwindFunclet_00422080` row stays exact-backed because current
  C++ EH source shapes still emit an extra saved-register pop rather than the
  original `fs:[0]` restore/`pop esi`/`leave` tail. Full verification remains
  `856/856` after re-anchoring shifted positioned-bitmap EH helper slices and
  CRT `write_char` to `0x0004ca30`. Follow-up promoted
  `FUN_0042207a` as `OtMfcCxxCatchReturnZeroFragment_0042207a`, using the
  generated `catch (...) { return 0; }` prefix immediately before the shared
  EH unwind tail.
- **Odd-slot positioned-bitmap EH cleanup follow-up (2026-05-19):** promoted
  the four `OtFreePositionedBitmapEhThunk_0040df*` rows whose original
  cleanup tails load the dialog owner from `[ebp-14h]`. The source uses a
  readable `TradeDialogBitmapOwnerSlotEhRecovery` owner in
  `src/otwin/graphics/positioned_bitmap_eh_recovery.cpp`, plus an external
  bitmap-member destructor/helper TU in
  `src/otwin/graphics/positioned_bitmap_odd_slot_helpers.cpp`, so VC4 `/O1`
  emits the natural `/GX` tail-jump cleanup funclets without masking the stack
  slot byte. Masks cover only the generated `jmp` rel32 displacement. The two
  `[ebp-4ch]` positioned-bitmap rows remain exact-backed; frame-struct and
  many-pointer probes still produce either `[ebp-10h]`/`[ebp-14h]` labels or a
  direct destructor call at `[ebp-4ch]`, not the target tail-jump labels. Full
  verification remains `856/856` after re-anchoring the shifted CRT
  `write_char` row to `0x0004c230`.
- **Remaining positioned-bitmap EH drain batch (2026-05-19):** promoted 51
  more `OtFreePositionedBitmapEhThunk_*` rows from exact scaffolds to
  compiler-generated VC4 `/GX` cleanup labels emitted by four small synthetic
  owner layouts in `src/otwin/graphics/positioned_bitmap_eh_recovery.cpp`.
  The batch covers the remaining `[ebp-10h]` positioned-bitmap cleanup offset
  classes (`0x04`-base, `0x14`-base, sparse `0x1c`, and sparse
  `0x174`/`0x278`). Masks cover only the generated direct `jmp` rel32
  displacement to the candidate destructor. At the end of this batch, six
  positioned-bitmap EH rows remained exact-backed because their original
  cleanup tails load from `[ebp-14h]` or `[ebp-4ch]`; the later odd-slot
  follow-up above drains the four `[ebp-14h]` rows. Full verification remained
  `856/856` after re-anchoring the shifted CRT `write_char` row to
  `0x0004c120`.
- **65pct sparse positioned-bitmap EH recovery batch (2026-05-19):**
  promoted 50 more `OtFreePositionedBitmapEhThunk_*` rows from exact
  scaffolds to compiler-generated VC4 `/GX` cleanup labels emitted by
  `LargePositionedBitmapOwner50EhRecovery` in
  `src/otwin/graphics/positioned_bitmap_eh_recovery.cpp`. The synthetic owner
  models sparse `PositionedBitmap` subobjects from offset `0x8` through
  `0x9e0`, including the large original cleanup cluster at `0x42e325` through
  `0x42e5ef`. Masks cover only the generated direct `jmp` rel32 displacement
  to the candidate destructor (`10-13` for imm32-add tails and `7-10` for
  imm8-add tails). Full verification remains `856/856` after re-anchoring the
  shifted CRT `write_char` row to `0x0004bad0`.
- **60pct positioned-bitmap/vector EH recovery batch (2026-05-19):**
  promoted 40 more exact-backed EH rows. Thirty-six
  `OtFreePositionedBitmapEhThunk_*` rows now point at existing
  `PositionedBitmapEhOwner18` VC4 `/GX` cleanup labels, one additional
  offset-`0x2d0` cleanup tail is emitted by the new
  `PositionedBitmapEhOwner19`, and three `OtMfcCxxFrameRegister_*` rows now
  point at compiler-generated vector-destructor cleanup helpers emitted by
  packed synthetic owners for `PositionedBitmap` arrays at offsets `0xac`,
  `0x19c`, and `0x7a0`. Masks cover only generated direct `jmp` rel32
  displacements or the pushed destructor pointer plus vector-iterator call
  displacement. Full verification remains `856/856` after re-anchoring the
  shifted CRT `write_char` row to `0x0004b060`.
- **55pct positioned-bitmap EH extension batch (2026-05-18):** promoted 45
  additional `OtFreePositionedBitmapEhThunk_*` rows from exact scaffolds to
  existing compiler-generated VC4 `/GX` cleanup labels emitted by
  `src/otwin/graphics/positioned_bitmap_eh_recovery.cpp`. The batch covers
  owner-frame `[ebp-10h]` cleanup tails for `PositionedBitmap` subobject
  offsets `0x28`, `0x50`, `0xa0`, and `0xc8`; masks cover only the direct
  `jmp` rel32 displacement to the candidate destructor (`7-10` for imm8-add
  tails, `10-13` for imm32-add tails). Full verification remains `856/856`
  after restoring the clean-build CRT `write_char` anchor to `0x0004a9d0`.
- **50pct positioned-bitmap EH recovery batch (2026-05-18):** promoted 53
  `OtFreePositionedBitmapEhThunk_*` rows from naked exact byte scaffolds to
  compiler-generated VC4 `/GX` cleanup funclets emitted by
  `src/otwin/graphics/positioned_bitmap_eh_recovery.cpp`. The recovered source
  models an owner with 18 constructed `PositionedBitmap` subobjects, causing
  VC4 to emit the same unwind tails (`mov ecx,[ebp-10h]`, optional
  `add ecx,{0x28,0x50,0x78}`, `jmp ~PositionedBitmap`) used by the original
  constructor/destructor cleanup states. Masks cover only the direct `jmp`
  rel32 displacement to the candidate destructor. Full verification remains
  `856/856` after re-anchoring the brittle CRT `write_char` row to
  `0x0004a9d0`.
- `OtLoadTrailEventDescriptor` `0x00016320` (2026-05-18): promoted in `src/otwin/trail/load_trail_event_descriptor_wip.cpp` as a semantic trail-event descriptor resource loader. The direct `KERNEL32` import form made VC4 emit the original resource API schedule, including caching `FindResourceA` in `ebp` before the indirect call. Mask `4-7 28-31 35-38 45-48 55-58 64-67 82-85` covers only the vtable relocation, resource-module globals, and `FindResourceA`/`LoadResource`/`LockResource`/`FreeResource` import operands.
- `OtInitPaletteBrushes` `0x00003530` (2026-05-18): promoted via `src/otwin/graphics/init_palette_brushes_direct_import_wip.cpp` as semantic palette brush initialization. Direct `USER32`/`GDI32` imports restored the original `g_gamePalette` register choice and delayed `CreateSolidBrush` import load after the branch-arm color push. Mask `11-14 20-23 28-31 34-37 41-44 48-51 54-57 76-79 83-86 95-98 103-106 113-116` covers only palette/brush globals and import operands.
- `OtPlayWaveAudio` `0x0000d3e0` (2026-05-18): promoted in `src/otwin/audio/audio_device_management.cpp` as a semantic wave-play helper. The direct USER32/WINMM import form restored the original indexed-color guard, wave open/status MCI sequence, zeroed seek parameters, and pending-play flag store. Mask `2-5 17-20 24-27 30-33 40-43 47-50 52-55 63-66 69-72 91-94 102-105 107-110 113-116 137-140` covers only display/wave globals and `IsWindow`/`mciSendCommandA` import operands.
- `OtCloseWaveAudioDevice` `0x0000d0a0` (2026-05-18): promoted in `src/otwin/audio/audio_device_management.cpp` as a semantic wave-device close helper. A narrow volatile guard plus direct WINMM imports restored the original `edi = 0`, `esi = mciSendCommandA`, close/status branch spans, and separate success/failure zero-store shapes. Mask `6-9 12-15 19-22 24-27 35-38 46-49 59-62 66-69 71-74 87-90 96-99` covers only wave MCI globals and `mciSendCommandA` import operands.
- `OtStopMidiAudio` `0x0000d010` (2026-05-18): promoted in `src/otwin/audio/audio_device_management.cpp` as a semantic MIDI stop helper. Direct USER32/WINMM imports restored the original `IsWindow` guard, `mciSendCommandA` cache, MIDI status setup, stop command, and stopped-flag cleanup branches. Mask `5-8 12-15 19-22 29-32 35-38 42-45 47-50 58-61 64-67 88-91 93-96 99-102 104-107 124-127` covers only MIDI MCI globals and `IsWindow`/`mciSendCommandA` import operands.
- `OtStopWaveAudio` `0x0000d480` (2026-05-18): promoted in `src/otwin/audio/audio_device_management.cpp` as a direct USER32/WINMM import semantic helper. The direct-import form made VC4 emit the original `IsWindow` guard, `mciSendCommandA` cached in `esi`, wave status-item setup, stop command, and pending-stop flag store. Mask `2-5 9-12 18-21 23-26 34-37 40-43 62-65 73-76 78-81 98-101` covers only wave globals and `IsWindow`/`mciSendCommandA` import operands. The same direct-import attempt did **not** close `OtCloseMidiAudioDevice`; it remained a register/schedule mismatch.
- `OtPlayEmbeddedRaftCrashSound` `0x00028e10` (2026-05-18): promoted in `src/otwin/river/play_embedded_raft_crash_sound.cpp` using direct `WINMM`/`KERNEL32` imports for `sndPlaySoundA` and resource APIs. This validated the Windows import-library lever: direct imports made VC4 cache `sndPlaySoundA` in `esi` after the zero-argument pushes while keeping `this` in `edi`, matching the original schedule. Mask `10-13 26-29 40-43 52-55 59-62 66-69 75-78 83-86 97-100` covers only import/global operands and the direct close-wave helper call.
- `OtPopulatePartyStatsDialogList` `0x00019830` (2026-05-18): promoted via `src/otwin/trail/populate_party_stats_dialog_list.cpp` as a semantic party-stat dialog name loader. The closure uses a 21-entry local used-name table, unique random string-id selection, `LoadStringA`, and `strncpy` into five fixed 15-byte member-name slots before restoring the default first member name. Mask `34-37 49-52 74-77 123-126 141-144 147-150` covers only `LoadStringA`, `OtRandomBelow`, `g_resourceModule`, `strncpy`, and default-name relocations/call displacements.
- `OtRiver_DialogInvokeWithDeviceContext` `0x0000fb70` (2026-05-18): promoted in `src/otwin/river/river_dialog_device_context.cpp` as a semantic river dialog confirmation/focus helper. The closing source detail was using direct imported `GetParent`, `IsWindowVisible`, `SendMessageA`, `MessageBoxA`, and `SetFocus` calls so VC4 cached the same imports in `ebx`/`edi` while keeping `this` in `esi`. Mask `10-13 19-22 46-49 54-57 59-62 64-67 85-88 101-104 106-109 128-131` covers only USER32 import pointers, string globals, and the direct `OtRiver_BlitDialogClientArea` call displacement.
- `OtFinalizeRiverCrossingChoice` `0x0000f760` (2026-05-18): promoted via `src/otwin/river/finalize_river_crossing_choice_wip.cpp` as a pure semantic C++ river-crossing choice finalizer. The closing detail was the comma-expression prompt-pointer helper, which preserved the original `eax` choice load, `edx = choice + 0x385`, switch dispatch, optional event-text refresh, and final prompt/follow-up pointer stores. Mask `3-6 18-21 24-27 46-49 53-56 60-63 73-76 78-81 84-91 94-101 104-107` covers only global address operands and direct helper-call displacements. This supersedes the earlier F4 classification for this row.
- `OtChooseRandomLivingPartyMemberSlot` `0x000195f0` (2026-05-18): promoted in `src/otwin/trail/choose_random_member_slot_wip.cpp` as a semantic-hybrid living-party member chooser. The closing detail was replacing the full-body naked-asm oracle with regular VC4 C++ plus an empty asm scheduling barrier at entry, preserving the original local setup order, scan loop, dead-member comparison, and random slot lookup. Mask `93-96` covers only the final direct `OtRandomBelow_RealCpp` call displacement.
- `OtInitRiverSpriteLayerFromResource` `0x00028d70` (2026-05-15): promoted in `src/otwin/river/river_sprite_layer_resource.cpp` as a semantic-hybrid river sprite-layer initializer. The closing detail was extending the inline-asm anchor to the full tail store-order cluster after the `width` assignment, which restored the original `field_1c` / `source_y` / `clip_x` / `clip_y` load-store schedule while keeping the resource lookup and setup logic readable in C++. Mask `15-18 23-26 46-49 133-135` covers only the `FindResourceA` / `LoadResource` / `LockResource` IAT bytes and the final direct `OtResetSpriteBlitterBitmapInfo` call displacement.
- `OtRenderTrailTravelOverlay` `0x000066c0` (2026-05-14): promoted in `src/otwin/trail/render_trail_travel_overlay.cpp`. The closing source detail was reusing the `dc` parameter directly at each call site instead of pinning a function-scope `device_context` local, which restored the original `ebp = dc`, `ebx = clip_end`, and `edi = clip_start` register roles through the clip/palette tail. Mask `21-24 28-31 74-77 99-102 112-115 127-130 133-136 149-152` covers only the 6 direct helper-call displacements plus the `g_journeyState` and `g_trailPaletteAnimationEnabled` absolute globals.
- `OtPrimeActiveTrailEventContext` `0x000163c0` (2026-05-14): promoted in `src/otwin/app/prime_active_trail_event_context_wip.cpp` as a semantic-hybrid match. The readable C++ front half preserves the event-context semantics, and a narrow inline-asm anchor fixes the VC4-only register schedule for the journey-state variant selection and final message-buffer stores. Mask `3-6 15-18 26-29 31-34 42-45 48-51 86-89 95-98 106-109 118-125 128-135 142-145` covers only absolute global destination bytes, the 2 `g_journeyState` absolute loads, and the prompt/followup pointer immediates.
- `OtRollRiverCrossingPartyCasualties` `0x0000f1e0` (2026-05-14): promoted in `src/otwin/river/river_party_casualties.cpp`. The closing source detail was rewriting the second scan loop from a bottom-tested `while (scan_index < 13)` form to an explicit top-tested `while (1) { if (scan_index >= 13) break; ... }`, which restored the original `cmp cx,0Dh` / `jge` gate before the loop body. Mask `25-28 73-76 117-120` covers only the 2 direct `OtRandomBelow_RealCpp` call displacements and the `g_journeyState` absolute load.

- `OtRefreshTrailTravelView` `0x0002acc0` (2026-05-14): promoted via new isolated TU `src/otwin/trail/refresh_trail_travel_view_wip.cpp`. The closing source detail was an explicit `register void* window = owner_window; register TrailAnimationFrameState_0042a3d0* state = this; register void* dc = PTR_GetDC_0042a3d0(window);` setup, which restored the original window-in-ESI / state-in-EDI register roles. Mask `12-15 21-24 29-32 36-39 42-45 58-60 72-73 99-102 160-162 168-171` covers only GetDC/SelectPalette/RealizePalette/ReleaseDC IAT bytes, global palette/stop-flag/caption-id relocations, and the 3 direct helper-call displacements. Full verification remains `856/856` after re-anchoring `write_char` candidate RVA to `0x00047dc0`.

- Dialog wrapper: `OtRunModalDialogAndRefreshParent` `0x00001530`
- Edit caret helper: `OtMoveEditCaretToEnd` `0x0000feb0`
- Party-health class wrapper: `OtGetPartyHealthClassStringId` `0x000195c0`
- Sprite sampler: `OtSampleSpriteBufferPixel` `0x00010cf0`
- Control-state helper: `OtSetControlEnabledState` `0x0002c070`
- Pace button visibility helper: `OtSwapVisiblePaceButton` `0x0002a510`
- Ration button visibility helper: `OtSwapVisibleRationButton` `0x0002a550`
- River crossing view helper: `OtShowRiverCrossingView` `0x00027f00`
- River trade bitmap repaint helper: `OtRiver_DrawTradeBitmap` `0x000278f0`
- Hunt sprite slot removal helper: `OtRemoveHuntSpriteSlot` `0x00012ea0`
- Positioned bitmap cleanup helper: `OtFreePositionedBitmap` `0x0000b760`
- Raw indexed bitmap cleanup helper: `OtFreeRawIndexedBitmap` `0x00010550`
- Options menu check toggle helper: `OtToggleMenuItemCheckState` `0x00005720`
- Sprite blitter BITMAPINFO reset helper: `OtResetSpriteBlitterBitmapInfo` `0x000107b0`
- Wrapped positioned bitmap blitter: `OtBlitWrappedPositionedBitmap` `0x0000b7b0`
- Trail map progress-line advance helper: `OtAdvanceTrailMapProgressLine` `0x00006370`
- Trail calendar daily advance helper: `OtAdvanceGameDate` `0x00019280`
- Grave-site trigger predicate: `OtShouldTriggerGraveSiteEvent` `0x00012220`
- Misc-shape EH thunk bulk scaffold (2026-05-08): 10 EH thunks (1 bare SEH unwind tail + 6 SEH unwind tails with edi/ebx pops + 3 `__CxxFrameHandler` frame-setup helpers) covering RVAs 0x22080, 0x1e12, 0x6f0c, 0x6f32, 0xc489, 0xe2eb, 0x1ef5a, 0x2e341, 0xb4a8, 0x21a5c — siblings of the 178 PositionedBitmap thunks but with different shapes; landed in `src/otwin/_exact/generated/eh_thunks_oregon32_misc.cpp`
- Switch-case fragment bulk scaffold (2026-05-08): 2 contiguous switch-case bodies (parents `switchD_0042e0aa::caseD_3b9` at 0x2e9a8 and `switchD_0040df35::caseD_110` at 0xe1b2). The third candidate (`switchD_0041bbbb::caseD_3b9` at 0x1bf92) is non-contiguous (69 actual bytes scattered across 396 reported bytes per Ghidra) and cannot be naked-asm-scaffolded as a single function.
- Switch-case fragment late add (2026-05-10): `switchD_0041eb52::caseD_111` at 0x1ee59 (202 B contiguous) added to the same misc-shape file. Brings switch-case fragment scaffold count to 3.
- **Path B bulk naked-asm scaffold (2026-05-10):** all 201 remaining unmatched EXE functions auto-scaffolded as `__declspec(naked)` byte-emit copies in `src/otwin/_exact/generated/coverage_bulk_scaffold.cpp`. Generator is `tools/otmatch/build_bulk_scaffold.ps1` (reads `function_metrics_oregon32_exe.csv`, dumps original PE bytes, emits `_emit 0XXh` per byte). 157 contiguous + 44 non-contiguous (the dialog procs and the one remaining non-contig switchD); for non-contig functions the emitted byte range includes interleaved foreign code that is matched separately by the neighbouring rows, which is fine because match-functions compares byte ranges per-row. **Manifest is now 856/856 = 100.00% byte match.**
- **DAT global naming pass (2026-05-10):** active non-generated source now uses purpose-first names for all former `DAT_########` data globals, with addresses removed from the identifiers. Covered clusters include app/resource instances, journey/trail event state, trail prompt strings, river crossing result state, MCI MIDI/wave state, CRT random/multibyte/signal state, window/dialog globals, and the DLL runtime stubs. Raw `DAT_` references remain only in notes/docs/manifest context; match count remains 856/856.
- **40pct semantic batch A (2026-05-10/11):** 7 trail-cluster methods promoted out of `src/otwin/_exact/{trail,river}/exact_promotions.cpp` into readable C++ in `src/otwin/trail/trail_overlay_animation.cpp` (4 methods on `TrailOverlayStartState_0042dc20`: `OtTrailActionGateForwarder` `0x0002d020`, `OtAdvanceTrailOverlayStartPhase` `0x0002dc20`, `OtAdvanceTrailOverlayCompletionPhase` `0x0002dc80`, `OtAdvanceRiverCrossingState` `0x0002dd40`) and `src/otwin/semantic_40pct_promotions.cpp` (`OtRiverEnsureScratchBuffer` `0x0000f7d0`, `OtRefreshTrailAnimationFrame` `0x0002a3d0`, `OtHandleTrailSceneStop` `0x0002a480`). All masks cover only DAT/IAT relocations plus direct call displacements; final match count is 856/856 after `write_char` candidate_rva re-anchor from `0x00043280` to `0x00043700` (layout shifted by removing 7 scaffold bodies).
- **40pct semantic batch B attempts (2026-05-11):** five parallel tracks; one closure landed (`OtCopyTrailDateNameTriple`), six hit VC4 register/schedule walls.
  - **Closure:** `OtCopyTrailDateNameTriple` `0x00019430` (size `0x77`). Three inline strcpy expansions (`repne scas` + `rep movsd`/`movsb`) copying the day/month/year name globals into adjacent calendar-state buffers. Promoted via new TU `src/otwin/trail/copy_trail_date_names.cpp` with `#pragma intrinsic(strcpy)`. Mask `10-13 41-44 78-81` covers the 3 source-string DAT relocations.
  - **Closure follow-up (2026-05-12):** `OtRiver_DrawTradeBitmap` `0x000278f0` (size `0x57`). The closing source detail was correcting the helper from `__stdcall` to `__cdecl`, then wrapping the function in scoped `#pragma optimize("a", on)` so VC4 keeps `window` in ESI, the DC in EDI, and later reuses EDI for the trade-view state exactly like the original. Mask `17-20 26-29 34-37 41-44 58-61 77-80` covers only IAT/DAT relocations and the direct `OtBlitRawIndexedBitmap` call displacement. The brittle CRT `write_char` row was re-anchored from candidate RVA `0x000439f0` to `0x00043990` after removing the exact scaffold shifted the DLL layout.
  - **OtIsCloseConfirmationState `MainWindowState_00403470`:** Source rewrite from `(value - 0xb) < 1` → `!(value - 0xb)` flipped VC4 from the `mov eax,1; adc eax,-1` boolean idiom to the `sbb eax,eax; neg eax` idiom that the original uses. The manifest row already pointed at the `MainWindowCloseState_00403470` variant (in `event_handlers.cpp`), so this didn't change the semantic count, but the simpler form in `utility_stubs.cpp` is now byte-identical too.
  - Audio MIDI/wave MCI Alts (`OtCloseMidiAudioDevice` `0x0000ccf0`, `OtStopWaveAudio` `0x0000d480`): pre-staged Alt1/2/3 variants in `src/otwin/audio/audio_device_management.cpp` produced 93–94/99 (MIDI) and 52–54/108 (wave) residuals. This reproduced the prior backlog "Batch 3 attempt" finding for pointer-global forms; `OtStopWaveAudio` was later closed by direct USER32/WINMM imports on 2026-05-18.
  - Unclosed `semantic_40pct_promotions.cpp` WIPs (`OtFormatTrailOverlayCaption` `0x0002fe90`, `OtConfirmStateTransitionMsgBox` `0x00003390`, `OtDestroyTrailGameDialogOwnedResources` `0x0002a6f0`, `OtRefreshTrailTravelView` `0x0002acc0`): residuals 28–91%. `OtDestroyTrailGameDialogOwnedResources` at 43/154 (28%) is blocked by an instruction-schedule difference: VC4 emits `mov esi,[PTR_IsBadCodePtr]` *before* `push eax` while the original interleaves the push between the mov and the call. `OtRefreshTrailTravelView` was re-measured after the 2026-05-12 continuation at 58/178 with scoped `/Oa`, improving from 64/178 but still blocked by a persistent `this`/window register-role swap.
  - Source-RE pass on existing `_RealCpp` candidates: `OtDrawTrailMapProgressSegment` 15/86 across 12 Alt shapes + isolated TU (VC4 consistently picks ECX as the second `view->progress_points` reload base, original picks EAX; 7 register-encoding bytes can't be coaxed). `OtUpdateLabeledBitmapDisplay` 28/99 across 7 Alt shapes (4 register bytes can't be coaxed; rest are relocations).
  - Source-RE pass on fresh decompiles: `OtComputePartyHealthScore` `0x00019560` 76/93 (VC4 picks SI as 16-bit accumulator vs original's AX), `OtRiver_DrawTradeBitmap` later closed as noted above, `OtFinalizeRiverCrossingChoice` later closed as noted above, and `OtLoadTrailEventDescriptor` later closed on 2026-05-18 by switching from pointer globals to direct `KERNEL32` imports.
  - Net result at the end of the 2026-05-11 batch: `336/856` (39.25%), `7` short of the 40% target. The 2026-05-12 continuation promoted `OtRiver_DrawTradeBitmap`, moving the total at that point to `337/856` (39.37%), `6` short. The remaining closures needed either (a) a way to influence VC4's register-allocator/scheduler beyond `register` keywords and source-expression rewrites, or (b) targeted per-function inline-asm spans (which would violate the "real C++" constraint). The structural-RE path for the small/medium scaffolds remained the most promising next pass; the residuals tabulated above were starting points.
- **40pct semantic batch C (2026-05-12):** 6 more named OT rows promoted from exact scaffolds, bringing the semantic total to `343/856 = 40.07%`. Full manifest verification remains `856/856` after re-anchoring the brittle CRT `write_char` candidate RVA to `0x00044850`.
  - `OtLoadFourStringIntoSubResources` `0x00003830`: semantic four-positioned-string resource loader; masks cover `g_resourceModule`, `GetClientRect`, and positioned-string loader relocations.
  - `OtDispatchControlNotification_6e_72` `0x00004a70`: semantic control-notification dispatcher for notifications `0x6e` through `0x72`; masks cover the `IsWindow`/`SendMessageA` IAT slots and jump-table address.
  - `OtDispatchMenuCommand_82_85` `0x00004ed0`: semantic menu-command dispatcher for help, internal command routing, and About dialog launch; masks cover help-file/resource globals, `WinHelpA`/`DialogBoxParamA`, the dialog proc, jump table, and one direct-call displacement.
  - `OtRenderRiverCrossingBackdrop` `0x00028480`: semantic river-crossing backdrop phase dispatcher for foreground override, approach, mid-crossing, loss, success, and idle states; masks cover direct helper-call displacements.
  - `OtRenderRiverCrossingSpriteLayer` `0x00028520`: semantic selected-layer extractor/compositor/blitter for active river crossing sprites; masks cover direct helper-call displacements.
  - `OtRunTradeSelectionDialog` `0x0002ba70`: existing semantic trail UI source now byte-closes after changing the dialog result local from initialized to dialog-filled; masks cover DAT relocations and direct-call displacements.
  - Still exact-backed/WIP after this pass: `OtInitRiverSpriteLayerFromResource` tail store-order mismatch, `OtDispatchTrailScenePhaseCallbacks` global-clear scheduling mismatch, `OtUpdateRiverCrossingOverlay` dead compare/stack-slot mismatch, `OtRedrawHuntSceneWithoutSpriteSlot` prologue/register scheduling mismatch, and the raft/audio/dialog allocator-sensitive residuals already documented below.
- **40pct semantic batch D (2026-05-12):** `OtMatchTrailDateNameTriple` `0x000194b0` promoted beside `OtCopyTrailDateNameTriple` in `src/otwin/trail/copy_trail_date_names.cpp`. The closing source detail was to use VC4 intrinsic `strcmp` expansions and keep the `year_compare > 0` result as an explicit local before combining the three predicates; that restored the original saved-register pressure and boolean tail. Mask `5-8 51-54 96-99` covers the day/month/year string-global abs32 relocations. Full manifest verification remains `856/856` after re-anchoring the brittle CRT `write_char` candidate RVA to `0x00044900`.
- **40pct semantic batch E (2026-05-13):** `OtFormatLocationArrivalMessage` `0x00024e80` promoted via new TU `src/otwin/trail/location_arrival_message.cpp`. The closing source detail was an explicit local frame struct with a 40-byte route-stop name buffer, 12-byte pad, and 0x1c-byte adjustment formatter so VC4 preserves the original `sub esp,50h` and local offsets. Mask `11-14 24-27 43-46 55-58 72-75 79-82 89-92 94-97 99-102 114-117 119-122 124-127` covers event-adjustment direct call, `g_resourceModule`, `LoadStringA`, event-text/follow-up globals, switch table addresses, and direct text-set call displacements. Full verification remains `856/856` after re-anchoring `write_char` candidate RVA to `0x000449d0`.
- **40pct semantic batch F (2026-05-13):** `OtCheckDiskFreeSpaceForSave` `0x0000c7e0` promoted via new TU `src/otwin/app/check_disk_free_space.cpp`. The closing source detail was an explicit 0x14-byte local frame matching the stack layout for the drive root path and `GetDiskFreeSpaceA` output slots, with signed `long` counters so VC4 emits the original signed `jge` free-space comparison. Mask `53-56 62-65 67-70 77-80 108-111 115-118 120-123 128-131` covers `GetDiskFreeSpaceA`, fatal text/calls, `MessageBeep`, disk-full text/caption, and `MessageBoxA` operands. Full verification remains `856/856` after re-anchoring `write_char` candidate RVA to `0x00044d80`.
- **40pct ceiling research + spike pass (2026-05-11/12):** three research tracks landed (`docs/research/external-decomp-tools.md`, `docs/research/vc4-codegen-heuristics.md`, `docs/research/induced-coaxing-patterns.md`) and four lever spikes were executed against the 4 hard residuals.
  - **Pattern 9 / comma idiom on `OtDestroyTrailGameDialogOwnedResources`** — no movement.
  - **Per-function `#pragma optimize` variants** (`a`, `g`, `e`, `egty`, `aegty`) on `OtDrawTrailMapProgressSegment` — no movement.
  - **C2 backend `/d2` flag sweep** — 21 single flags + 12 combos + 12 numerical-arg variants × 5 TUs ≈ 250 build/diff cycles. `/d2norecy` and `/d2norisc` (aliases) shrink `OtDrawTrailMapProgressSegment` from 15/86 → 12/86 (4 register-encoding bytes remain, not byte-identical). No other residual moves. Numerical-arg syntax cracked as `/d2sched<N>` (no separator). Documented in `docs/research/c2-flag-surface.md`.
  - **Entropy-header technique (LEGO Island compiler-entropy lever)** + TU isolation — `OtDestroyTrailGameDialogOwnedResources` moved to its own TU (`destroy_dialog_resources.cpp` — since removed after spike), 20 entropy header content variants tested. Residual stuck at 42/154 across all variants (1 byte better than 43 purely from layout shift). Confirmed insensitive to perturbation.
- **Final-ceiling research pass (2026-05-12):** two more agents ran the deepest unexplored levers.
  - **NT4 leak source archaeology** (`docs/research/nt4-vc4-source-archaeology.md`): The NT 4.0 source leak's `private/sdktools/vctools/` directory **does not contain the VC++ compiler source** — only CRT, MFC, linker, debugger, PDB/CV tools, and rcdll. The VC++ compiler proper was held in a separate Visual C++ team source repo that was not part of the leak. The avenue motivating the archaeology is dead. Agent pivoted to Open Watcom V2 as an era-comparable open compiler and extracted analog heuristic names (`CountRegMoves`, `GiveBestReg`, `TooGreedy`, `SortConflicts`, `StallCost`, `StackOp`, U/V-pipe `FUnits586`). These are analogies, not citations — VC4 names will differ.
  - **`reccmp-stackcmp` spike** (`docs/research/reccmp-spike.md`): Install blocked by sandbox (python/pip launches denied). Independently, `tools/otmatch/build-match-candidates.ps1` does not pass `/DEBUG` to `link.exe` — no PDB is emitted, which reccmp's compare path requires. The earlier `external-decomp-tools.md` claim of "VC4 link does emit a `.pdb`" is empirically incorrect. Agent pivoted to LEGO Island idiom cross-reference and proposed 4 untried source rewrites.
  - **4 rewrite recommendations tested and reverted:**
    - R2 (`char text[0x80]` power-of-two for `OtUpdateLabeledBitmapDisplay`): 28→93 **regression**, reverted.
    - R3 (templated `SafeDestroyOwned<T>` for `OtDestroyTrailGameDialogOwnedResources`): VC++ 4.0 doesn't deduce member-function-pointer template args (C2660); macro fallback regressed 43→135, reverted.
    - NT4 #4 (volatile-sink dead-use of FindResourceA for `OtLoadTrailEventDescriptor`): 68→83 regression, reverted.
    - Gap-sweep `/d2cost<N>` N=3,4,6,7,8,9: all baseline; `/d2sched<N>` N=4,6,7,8,9: all regressions.
  - **Final empirical floor for the remaining hard residuals stayed in force at the time.** The residuals (`OtUpdateLabeledBitmapDisplay`, `OtDestroyTrailGameDialogOwnedResources`, `OtLoadTrailEventDescriptor`) remained **F4-class** in that pass; `OtFinalizeRiverCrossingChoice` and `OtLoadTrailEventDescriptor` were later closed on 2026-05-18 by the source-shaping and direct-import retries documented above. The walls are generally at the VC4 allocator/scheduler decision level that is opaque from outside the compiler. Closing the remaining rows still likely requires either a new compiler-comparison capability, targeted per-function inline-asm spans, or acceptance of the floor. After 40pct semantic batch C the total was `343/856 = 40.07%`.

## Phase 2 source-structure RE attempts (2026-05-08/09)

Two named OT* event-runner attempts at source-structure RE on functions in the
51-75 instr "medium-low" tier hit register-allocator and reload-deduplication
residuals that could not be bridged by source rework alone:

- `OtRunWildFruitEvent` `0x00416b90` (189 B, 52 instr): closed structurally
  from 129/189 → 68/189 by applying the 6-point pattern (inverted if/else,
  pointer materialization, 16-bit truncation chain). Remaining residual is
  ~10 BX↔DI register-encoding bytes and ~16 push/load layout-reorder bytes.
  VC4/O1 picks `bonus → BX, total_food → DI`; original picked the inverse.
  Tried: `register` hints, declaration reorder, split-init, inserting
  `event = this` between locals, moving bonus init after the call (regressed
  to 176/189). None unlocked the swap. WIP source kept in
  `src/otwin/trail/event_handlers.cpp`; manifest row not added.
- `OtRunOxDeathEvent` `0x004164f0` (202 B, 56 instr): best attempt landed at
  168/202 (journey1/journey2 dual-pointer locals) and regressed to 177/202
  with single direct-DAT accesses. Original uses 3 separate `[DAT_00439d58]`
  reloads (eax/ebp/edi) with `add reg, offset` pointer transforms; VC4/O1
  deduplicates to 2 reloads with `lea reg2, [reg+offset]` pointer derivation.
  **Also caused a TU-level regression: adding the OxDeath function to
  `event_handlers.cpp` changed VC4's register allocation for the previously
  matching `OtPauseTrailTravel` in the same file (this↔owner register swap)**,
  forcing removal. Lesson: WIP partial-match functions in shared TUs can
  break sibling functions' codegen; either commit closures only, or place
  WIPs in a separate TU.

**Pattern observed:** the 6-point source-structure pattern works for
*structural* fixes (if/else inversion, pointer materialization, conditional
encoding) but cannot influence VC4's register-allocator and reload-dedup
decisions, which can leave 1-byte register-encoding residuals or major
structural-reorder residuals depending on the function's complexity. The
medium-low tier may have a higher failure rate than the previously-promoted
small functions where these decisions happened to align by accident.

### Phase 2.4: OtBlitSpriteBuffer 0x004106e0 (2026-05-10)

Source-structure RE attempt landed at **30/199 residual** (bytes 0x00-0x9c
match exactly; remaining 30-byte residual in the StretchDIBits arg-push
block at 0x9d-0xc6). VC4/O1 picks ESI to hold `clip_y` and computes it
*before* pushing args 9-4, while the original interleaves the
`movsx eax, clip_y` / `movsx ecx, clip_x` between the dest_height/dest_width
pushes (args 5/4) and the y_dest/x_dest pushes (args 3/2). The scheduling
cannot be controlled by source structure alone. Tried: lifting xdest/ydest
into local ints (regressed to 94/199), direct inline expression (current
30/199).

Like the OxDeath attempt, **adding the OtBlitSpriteBuffer body to
graphics_pipeline_recovery.cpp regressed `OtBlitWrappedPositionedBitmap`'s
codegen in the same TU** — confirmed the prior lesson that VC4 makes some
codegen decisions at TU granularity. Function body was removed entirely;
documented here for future revisit only.

### Lesson: WIP partial-match functions break sibling functions in the same TU

Twice in 2026-05-08/09 (OxDeath in event_handlers.cpp, OtBlitSpriteBuffer in
graphics_pipeline_recovery.cpp) adding a partial-match function to a TU that
already contains matching functions caused VC4 to re-make register-allocator
decisions for the sibling functions, regressing their byte match. Either:

1. Only commit *closed* functions to a shared TU.
2. Place WIP partial-match functions in a separate TU per function.

For now, partial WIP is documented in this backlog and not held in source
when sibling regressions occur.

## Cleanup phase plan (post-100%-binary-match)

With 856/856 byte match in place, the cleanup phase converts the 201 bulk
naked-asm scaffolds (and the existing 329 exact-row scaffolds) back to
semantic C++ — each function compiles byte-identical to its scaffold target.

Workflow per function:
1. Open the scaffold body in `coverage_bulk_scaffold.cpp` — it has the
   exact byte sequence to match.
2. Read the Ghidra decomp (`tools/ghidra/otwin32/output/*.c`) for semantic
   intent.
3. Place the rewritten function in the appropriate subsystem source file.
4. Update the manifest row's `candidate_symbol` to point at the new
   semantic function.
5. Build, diff against the original RVA. Use `diff-symbol-disasm.ps1` when
   byte offsets need instruction context, then iterate until byte-match is
   achieved.
6. Delete the scaffold from `coverage_bulk_scaffold.cpp`.
7. Verify `match-functions.ps1 -SummaryOnly` still reports 856/856.

**TU-effect caveat:** when adding a partial-match function to a TU that
contains matching functions, expect VC4 to potentially regress sibling
codegen. Options:
- Park WIPs in their own TU (`*_wip.cpp`) until they close.
- Only commit closed (byte-match) functions to shared TUs.
- Pre-/post-check sibling functions in the same TU after every rebuild.

Suggested cleanup ordering (cheapest semantic wins first):
1. Tier 5 small-residual functions previously documented (e.g.
   `OtDrawTrailMapProgressSegment` 15/86, `OtUpdateLabeledBitmapDisplay`
   28/99) — already attempted at low residual.
2. Medium-low named OT* with simple shape (single-write event runners).
3. Larger named OT* (dialog init helpers, RNG-driven helpers).
4. Big dialog procs (`Ot*DialogProc` family) — slowest path; do last.
5. Anonymous `FUN_*` and `switchD_*` fragments — likely defer indefinitely
   unless surrounding-context recovery names them.

## Batch 1: Graphics Primitives

The five originally-prioritized UI/Dialog/Trail-Graphics rows
(`OtMoveControlToDialogCoords`, `OtInitPaletteBrushes`,
`OtUpdateLabeledBitmapDisplay`, `OtDrawTrailMapProgressSegment`,
`OtAdvanceTrailMapProgressLine`) have all been attempted under VC4.
`OtAdvanceTrailMapProgressLine` was promoted on 2026-05-08 and
`OtInitPaletteBrushes` was promoted on 2026-05-18; the remaining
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

All rows in this batch are now promoted.

## Batch 4: Hunt / Sprite Lifecycle

- `OtRedrawHuntSpriteSlot` `0x00014340`
- `OtRedrawHuntSceneWithoutSpriteSlot` `0x000143c0`

## Batch 5: Trail Events / Journey State

- `OtAddTrailDelayDays` `0x00016380`
- `OtPrimeActiveTrailEventContext` `0x000163c0`
- `OtRunPartyRecoveryEvent` `0x000165f0`
- `OtRunBrokenWagonAxleEvent` `0x000172d0`
- `OtRunBrokenWagonTongueEvent` `0x00017350`
- `OtRunBrokenWagonWheelEvent` `0x000173d0`
- `OtRunNoGrassForOxenEvent` `0x000177e0`
- `OtDispatchTrailScenePhaseCallbacks` `0x00019200`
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
- `src/otwin/graphics/update_labeled_bitmap_display_wip.cpp`
- `src/otwin/app/confirm_state_transition_msgbox_wip.cpp`
- `src/otwin/audio/play_current_route_audio_cue.cpp`
- `src/otwin/trail/format_trail_overlay_caption_wip.cpp`
- `src/otwin/trail/party_health_scoring.cpp`
- `src/otwin/trail/trail_viewport_route_strip.cpp`
- `src/otwin/trail/party_recovery_event_wip.cpp`
- `src/otwin/trail/broken_wagon_axle_event_wip.cpp`
- `src/otwin/trail/broken_wagon_tongue_event_wip.cpp`
- `src/otwin/trail/no_grass_for_oxen_event_wip.cpp`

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
- `OtAdvanceGameDate` `0x00019280`: promoted on 2026-05-10 as a semantic C++
  row. The closing source detail was declaring `current_month` before
  `next_day` but assigning `next_day` first, which made VC4 keep month in AX
  and incremented day in DX while preserving the original load schedule. The
  mask covers only `DAT_00439cf0`/`DAT_00439cf2` abs32 sites and direct refresh
  call displacements.
- `OtBlitRawIndexedBitmap` `0x000105a0`: **40/187 residual** after adding the
  missing `compression` header store and matching the DIB header store order.
  Bytes 0x00-0x82 now match; remaining drift is the final `StretchDIBits`
  setup plus one IAT site. Explicit call-argument locals regressed to 43/187
  and were removed.
- `OtPlayCurrentRouteAudioCue` `0x00005e00`: readable WIP in
  `src/otwin/audio/play_current_route_audio_cue.cpp` is gated out of the
  default match build. The first direct semantic shape still had **224/254**
  residual bytes because VC4 chose a different resource-id setup and helper-call
  schedule in both wave and MIDI branches. Keep the gated source as a behavior
  reference, but do not promote it until the route-descriptor load and call
  schedule are byte-shaped.
- `OtUpdateTrailViewportRouteStripState` `0x00006f70`: **12/135 residual** in
  `src/otwin/trail/trail_viewport_route_strip.cpp`. Best current source shape
  is `OtUpdateTrailViewportRouteStripStateAlt16_00406f70_RealCpp`: it closes
  the descriptor reload, branch tail, signed route-strip origin load, journey
  progress scheduling, and all but five bytes of the pre-divide span
  arithmetic. The remaining 12 bytes split into 7 maskable bytes (the direct
  descriptor-loader call displacement and the `g_journeyState` absolute load)
  plus 5 hard bytes where VC4 still keeps the span accumulator in `eax` and
  the clip-right addend in `ecx`, while the original used `ecx` for the running
  span and `eax` for the clip-right term before `lea eax,[ecx+eax-2]`. Pure
  source variants through Alt20 did not unlock that register-role swap; the
  first targeted hybrid attempt regressed badly.
- `OtChooseRandomLivingPartyMemberSlot` `0x000195f0`: promoted on 2026-05-18.
  The final `Alt25` body is regular C++ with a single empty asm scheduling
  barrier; raw diff is **2/111**, both bytes in the final `OtRandomBelow_RealCpp`
  direct-call displacement covered by the manifest mask.
- `OtFormatTrailOverlayCaption` `0x0002fe90`: WIP full-body asm oracle in
  `src/otwin/trail/format_trail_overlay_caption_wip.cpp` reaches **22/108 raw
  residual, all relocation/IAT bytes** (`g_appInstance`, `FindResourceA`,
  `LoadResource`, `LockResource`, `FreeResource`). The readable C++ variants
  remain at 93/108 or worse because VC4 emits direct memory-indirect calls for
  `FindResourceA`/`LoadResource`; the original loads each pointer through EBP
  and calls `ebp`. Do not promote the asm oracle as semantic C++.
- `OtConfirmStateTransitionMsgBox` `0x00003390`: WIP semantic-hybrid asm in
  `src/otwin/app/confirm_state_transition_msgbox_wip.cpp` reaches **28/116 raw
  residual, all relocation/call operand bytes**. Pure C++ best remains
  101-104/116 with the known `accepted`/`state` register-role mismatch
  (`esi`/`edi` in original). Treat the hybrid as an oracle only unless the
  project explicitly accepts full naked-asm semantic rows.
- Trail-event scout rows (2026-05-18): `OtRunPartyRecoveryEvent` WIP landed at
  **113/139**, `OtRunBrokenWagonAxleEvent` and `OtRunBrokenWagonTongueEvent`
  at **90/113** each, and `OtRunNoGrassForOxenEvent` at **71/164**. All four
  have readable isolated WIP files, but each still has hard register/scheduling
  drift before the relocation-only ranges. These are not promotion candidates
  yet.
- 80pct subagent/main-thread scout rows (2026-05-19): `OtDestroyRaftingDialogState`
  is down to **48/179**, with all bytes maskable except the initial
  `push 0` / `lea edi,[esi+7c]` scheduling swap. `OtRiver_BlitDialogClientArea`
  is **58/168**, blocked by the tail choosing cached `SendMessageA` and direct
  `SetWindowTextA` where the original does the reverse. `OtRunBrokenWagonWheelEvent`
  remains **41/112**, blocked by the broken-supply source-register and
  route-flag pointer roles. `OtRiver_BeginRaftSession` remains **25/161**;
  the residual after call operands is the inactive-slot scan using `edx/eax`
  instead of original `eax/ecx`. `OtRunFoodSpoilageEvent` improved to
  **65/263** after subtotal sequencing; the remaining hard drift is the
  `LoadStringA` setup schedule. `OtRiver_TickRaftAnimation` remains **48/149**,
  blocked by `StretchDIBits` argument/function-pointer scheduling.
- `OtUpdateLabeledBitmapDisplay` `0x00005f00`: still **28/99 residual** after
  additional pure C++ WIP variants in
  `src/otwin/graphics/update_labeled_bitmap_display_wip.cpp`. The remaining
  hard bytes are still the optional label-text update register pair
  (`ecx`/`edx` in original versus `eax`/`ecx` from VC4); using inline asm fixes
  that pair but introduces an EBP frame and regresses the prologue, so it is
  not a viable semantic promotion path.
- `OtComputePartyHealthScore` `0x00019560`: **76/93 residual**. Tested
  scale/term sequencing, a single 16-bit score accumulator, and local
  optimization-pragmas; none produced a durable final-layout improvement. VC4
  still reorders independent field reads and saves EDI where the original saves
  only ESI.
- 80pct subagent/main-thread scout rows (2026-05-20): `OtRenderTrailTravelScene`
  and `OtSelectTrailMapPolylineVariant` were promoted as noted above. The same
  pass left these non-promotable residuals documented in isolated WIP files:
  `OtResolveRiverCrossingLossAdjustmentList` best **107/369**, blocked by the
  first probability load moving after `OtRandomBelow(100)` and a
  `mov edi,8`/`mov ecx,esi` apply-list schedule swap; `OtRunOxDeathEvent` best
  **164/202** with 149 hard bytes from journey reload/register-role drift;
  `OtClipTrailForegroundSpan` best **107/236**, blocked by fill-rect local
  scheduling and the second clipping branch; `OtPaintInitHuntDialog` best
  **220/241**, still structurally different in the FS/EH-style prologue and
  stack layout; `OtConfirmStateTransitionMsgBox` pure C++ best **102/116**,
  while the full-naked hybrid remains operand-only but not semantic; and
  `OtUpdateLabeledBitmapDisplay` improved only to **27/99**, still blocked by
  the four real `SetWindowTextA` register bytes.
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
- `OtInitPaletteBrushes` `0x00003530`: originally **98/121 residual** in the
  pointer-global form. The 2026-05-18 direct USER32/GDI32 import retry closed
  it by restoring both the `g_gamePalette` register choice and the delayed
  `CreateSolidBrush` import load.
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
The pointer-global forms hit the same register-allocator wall and the readable
forms were removed from `_exact/audio/exact_promotions.cpp` (now contains only
naked-asm scaffolds). High-level intent stays in
[src/otwin/audio/mci_audio_notes.cpp](../src/otwin/audio/mci_audio_notes.cpp)
and [src/otwin/river/rafting_audio_notes.cpp](../src/otwin/river/rafting_audio_notes.cpp).
The 2026-05-18 direct-import retry closed `OtStopMidiAudio`,
`OtCloseWaveAudioDevice`, `OtPlayWaveAudio`, and `OtStopWaveAudio`. The
2026-05-19 follow-up closed `OtCloseMidiAudioDevice` with the narrow scheduling
barrier documented in the completed micro-batches above, so this batch is now
fully drained.
- `OtCloseWaveAudioDevice` `0x0000d0a0`: originally looked like the same
  pattern as MIDI close, but the 2026-05-18 direct WINMM import retry closed
  it as noted above.
- `OtStopWaveAudio` `0x0000d480`: originally looked like the same pattern,
  but the 2026-05-18 direct USER32/WINMM import retry closed it as noted
  above.
- `OtPlayEmbeddedRaftCrashSound` `0x00028e10`: originally **106/109
  residual** in the pointer-global method form. The 2026-05-18 direct
  WINMM/KERNEL32 import retry closed it as noted above by restoring the
  original `this` in EDI plus `sndPlaySoundA` in ESI register roles.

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

After Track 7 batch 2, two EXE rows remain on `FUN_*` placeholders with
the byte shape decoded but the semantic role unconfirmed. Each is
deliberately not renamed rather than locked into a speculative name:

- `FUN_00405980` `0x00405980` (size 0x74) was resolved on 2026-05-20 as
  `OtDispatchStoredWindowObject`; the IAT slots are USER32
  `GetWindowLongA`, `SetWindowLongA`, and `DefWindowProcA`, not an MFC
  runtime-class lookup.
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
86 → 2 (EXE) + 0 (DLL) = 2 total.

### Outlook

**Stale (pre-Track 7 batch 2 + extension + 2026-05-08 promotions). Current numbers: DLL 100%/100% (the prior `__amsg_exit` holdout was resolved); EXE 74.33% function / 23.86% instruction; remaining unmatched 202 EXE functions, dominated by ~73 large dialog procs (201-1200 instr each totaling ~32K of the ~47K residual instructions). The "VC4 register-allocator wall" framing has been refuted (see top of file).**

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
