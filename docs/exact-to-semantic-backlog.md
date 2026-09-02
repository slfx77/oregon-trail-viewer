# Exact-To-Semantic Backlog

This backlog tracks remaining semantic-recovery WIPs, accepted promotion
history, measured residuals, and the evidence needed to revisit them.

Current denominator (after the 2026-09-02 final 55% gate):

- Total functions: `788` (EXE) + `69` (DLL) = `857`.
- Fresh matcher baseline: **`748/857`** actual matches and `109/857` expected
  WIP mismatches, with zero verifier errors or uncredited matching WIPs.
- Last full byte-perfect manifest verification before the WIP redirect:
  `856/856` on 2026-05-21.
- Inventory denominators: EXE `788` functions / `61,746` instructions /
  `199,963` body bytes; DLL `69` functions / `2,753` instructions / `7,765`
  body bytes.
- Provisional policy-compliant masked coverage is **`35,926/64,499`
  instructions (`55.70%`)** and `111,910/207,728` body bytes (`53.87%`) across
  748 accepted rows. The 55% checkpoint is complete; the 60% checkpoint is
  `2,774` accepted instructions away.
- The original-side mask audit validates all `5,471` ranges and `21,984`
  masked bytes across 700 rows, with no partial/unexplained or full-function
  masks. Schema-4 paired validation rejects one expected WIP row's candidate
  operand shape; no accepted row carries that debt. Import identity is checked
  on both sides, while non-import data/rel32 target identity remains an explicit
  review item, so this metric is still provisional.
- The canonical no-ASM Product EXE now links under VC4 without `/FORCE` from
  `250` Product objects plus the synthetic CRT anchor, with zero recovery
  objects and zero unresolved symbols. This proves strict symbol closure, not
  a runnable or complete game: the synthetic `WinMain` returns `0`. The
  3,995,648-byte candidate has 1,160,564 matching compared positions
  (`29.045702%`) against the 3,994,624-byte original and `3.778197%` agreement
  in `.text`; both are layout-sensitive diagnostics, not semantic-completion
  scores. The whole-file count can move by a few linker timestamp bytes
  between clean builds.
- Product semantic rows now require product-tree source: no ASM, readable
  domain names, subsystem headers, and byte closure. Buildable recovery WIP
  candidates do not count as product semantic until they move out of
  `src/otwin/_recovery/`.
- 2026-07-14 audit: rebuilt with VC4 `CL 10.00.5270`, redirected every
  explicitly ASM-selected row to pure C++, and added fail-closed status/kind
  metadata. A follow-up provenance check found two nominal C++ rows whose raw
  candidate RVAs actually landed inside a naked `_emit` scaffold; both are now
  unmasked WIPs. Historical ASM remains source/link-layout cleanup debt and is
  excluded from the strict product graph.

## Historical session log

All dated counts below describe the named session and are retained as recovery
provenance. They do not supersede the current 2026-09-02 baseline above.

- 55% Product-semantic checkpoint (2026-09-02): the final cold recovery-wave
  gate reports 748 accepted matches, 109 allowed WIP mismatches, and zero
  verifier errors. Relative to the reviewed 50% checkpoint, the session added
  22 accepted Product-reachable C++ rows, 3,543 instructions, and 11,623 body
  bytes. The closing `OtInitTradeSelectionDialog` promotion contributed 565
  instructions and cleared the threshold by 451 instructions after complete
  paired-operand and manual non-import target review. The strict 250-object
  Product EXE graph and Product DLL both link. Recovery-wave run
  `20260902T145125285Z-3ef54b16` and the pinned decomp-harness 0.1.1 agree on
  all 857 row outcomes, credit decisions, and inventory totals.

- 55% Product-semantic session, indexed-display ownership wave (2026-07-18):
  `OtProbeIndexedDisplayCapability` moved from an honest WIP to readable
  Product C++ after five genuine main-window helpers at RVAs `0x3320`,
  `0x3390`, `0x3410`, `0x3470`, and `0x3480` were consolidated in
  original-RVA order. This evidence-motivated source-boundary reconstruction
  removes the prohibited unreferenced predecessor used by the former exact
  result while preserving all four accepted preceding identities. All 29
  instructions align: 24 are raw-exact and five differ only in complete
  address operands for the indexed-color global, `GetDC`, `GetDeviceCaps`,
  and `ReleaseDC`. Policy coverage rises by 29 instructions from 33,146 to
  `33,175/64,499` (51.43%), leaving 2,300 instructions to 55%. The full matcher
  reports 732 accepted passes, 124 allowed WIP mismatches, one uncredited
  matching WIP, and zero errors.

- 55% Product-semantic session, General Store population wave (2026-07-18):
  `OtPopulateGeneralStoreForm_00007a10` moved from a compact 207-instruction
  WIP to an exact 445-instruction VC4 shape in
  `src/otwin/trade/populate_general_store_form.cpp`. The recovered fixed
  seven-row layout writes capacities or current inventory, localized names,
  route-adjusted prices, the original `"Have"` label, and available cash. A
  manual non-import target audit caught and corrected the initial empty-label
  stand-in before promotion; all 45 final mask ranges are complete address or
  `_itoa` call operands with reviewed target identity. Policy coverage is now
  730 rows and `33,124/64,499` instructions (`51.36%`), leaving 2,351
  instructions to 55%. The full matcher reports 730 passes, 126 allowed WIPs,
  one uncredited matching WIP, and zero errors.

- 50% Product-semantic checkpoint (2026-07-16): policy coverage increased by
  254 rows, 3,271 instructions, and 11,317 body bytes over the reviewed 45%
  state. The final wave exact-closed hunt outcome/spawn/paint logic, menu check
  state, weather advancement, and river raft animation. The 483-instruction
  `OtPaintHuntResultsText` body crossed the threshold. The full matcher reports
  727 matches, 130 allowed WIPs, one uncredited promotion-ready WIP, and zero
  errors; policy coverage is 726 rows and 32,383 instructions. All masks pass
  strict validation, and the strict 225-object Product EXE graph links with no
  recovery objects, `_exact` objects, or unresolved symbols. Near matches were
  left WIP rather than accepting ASM, `volatile`, fake dependencies, invalid
  register masks, or compiler-entropy shaping.

- 45% Product-semantic checkpoint (2026-07-16): the policy audit promoted 28
  substantial functions worth 5,020 instructions while demoting 271 rows worth
  2,058 instructions whose prior credit depended on legacy exact/compiler
  fragments, recovery-only placement, or fake/shape-only dependencies. The net
  gain is 2,962 instructions. The new closures span dialog setup, trail-event
  construction/dispatch, journal and leaderboard handling, hunt setup and
  lifecycle, graphics loading, river loss handling, and trail-game
  initialization. The final matcher reports 477 matches, 380 allowed WIPs,
  five promotion-ready WIPs, and zero errors; policy coverage is 472 rows and
  29,112 instructions. All masks pass strict validation, and the strict
  206-object Product EXE graph links without recovery or unresolved objects.
  `OtProbeIndexedDisplayCapability` was included in the honesty demotions after
  its apparent match proved dependent on an unreferenced translation-unit
  context predecessor; the clean semantic implementation remains WIP, and the
  Product audit now rejects compiler-entropy markers.
  Seven DLL aliases were reattributed to genuine `LIBCMT` functions without a
  coverage change. The authentic hunt-state constructor closes Product
  dependencies for `OtSetupInitHuntDialog` but remains WIP and receives no
  byte-match credit.

- 40% Product-semantic checkpoint (2026-07-15): ten pure-C++ functions were
  promoted for `+1,607` instructions: `OtRunFoodSpoilageEvent`,
  `OtRefreshTrailTravelView`, `OtSyncTrailActionControls`, the ford/float/ferry
  outcome resolvers, `OtProcessRiverCrossingChoice`,
  `OtFinalizeRiverCrossingChoice`, `OtSampleSpriteBufferPixel`, and
  `OtLayoutGeneralStoreControls`. The sampler is raw byte-exact. Every range in
  the other nine masks is fully validated as an image-address or direct-call
  operand. The full matcher closes `715/857` with 142 allowed WIPs and zero
  errors; the strict 165-object Product graph links with zero recovery objects
  and zero unresolved references. `OtScaleDialogChildFromDialogUnits` also
  moved from a recovery-only TU into the Product tree without changing its
  already-accepted match status.

- Historical 2026-06-05 WIP verification: `728/856` after promoting
  `FUN_00404950_00004950` from the reccmp-guided product-tree source in
  `src/otwin/app/main_window_command_latch_20260605.cpp`. The promoted shape
  opens `product.pf`, handles open/read/identification failure dialogs, and
  draws the licensed-to prefix and licensed name on the main-window DC. The
  closing source detail was using direct WinAPI imports for `FatalAppExitA`,
  `SetBkMode`, and `TextOutA`, which restored the original VC4 call scheduling.
  Masks cover only static string/data operands, CRT direct-call displacements,
  and WinAPI import operands. Adding this shim shifted the brittle CRT
  `write_char` helper window, so that hardcoded manifest candidate RVA was
  re-anchored to `0x0007dae0`. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` against
  `a\command_latch_product_promote_probe1` reports the remaining `128`
  failures as WIP semantic conversions.
- Previous WIP manifest verification: `727/856` on 2026-06-05 after promoting
  `OtRunTheftEvent_00017de0` from the reccmp-guided readable product-tree
  source in `src/otwin/trail/run_theft_event_20260605.cpp`. The promoted shape
  preserves the compiler-managed adjustment-list allocation and cleanup, stolen
  item selection, fallback cash-loss path, event message formatting, living
  party/message-count gate, and dialog message dispatch. The closing source
  detail was writing the case-0 stolen oxen amount through a slot pointer before
  assigning the logical slot id, which restored the original journey-state load
  and zero-slot register order. The product shim compiles with `/GX` and places
  the semantic candidate in `.otsem`, leaving existing hardcoded `.text` RVA
  anchors stable. Masks cover only VC4 EH metadata, the switch jump-table
  operand, global/data operands, USER32 import/function-pointer operands, and
  direct/member-call displacements. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` against
  `a\run_theft_product_promote_probe1` reports the remaining `129` failures as
  WIP semantic conversions.
- Previous WIP manifest verification: `726/856` on 2026-06-05 after promoting
  `FUN_00404b30_00004b30` as the menu command range dispatcher from readable
  source surfaced through `src/otwin/app/menu_command_range_dispatch_20260605.cpp`.
  The promoted shape dispatches commands `0x64` through `0x69` for close
  confirmation, load/save/export, active-dialog refresh notifications, and
  state-transition teardown. The closing source detail was preserving the
  direct `IsWindow(g_activeScreenDialogWindow)` calls so VC4 caches the import
  after loading the active-dialog global. The product shim places the semantic
  candidate in `.otsem`, leaving existing hardcoded `.text` RVA anchors stable.
  Masks cover only the jump-table operand, static/global operands, USER32 IAT
  operands, and direct helper-call displacements. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` against
  `a\menu_command_range_product_promote_probe2` reports the remaining `130`
  failures as WIP semantic conversions. Current diagnostics:
  `artifacts\otmatch\vc40\wip-residuals-current-20260605-menu-command-range`
  and `artifacts\otmatch\vc40\reccmp-wip-current-20260605-menu-command-range`.
- Previous WIP manifest verification: `725/856` on 2026-06-05 after promoting
  `OtOpenWaveAudioFile_0000d110` from readable product-tree source in
  `src/otwin/audio/audio_device_management.cpp`. The promoted shape preserves
  the wave-disabled guard, busy cursor, clip stem truncation, existing-device
  status/close path, stereo probe/play command, mono fallback open, disabled
  flag update, and out-of-memory message path. The closing source detail was
  spelling the final status update as a success-first branch to restore the
  original branch orientation. A 16-byte local layout pad keeps downstream
  hardcoded exact-thunk RVAs stable. Masks cover only global/static address
  operands, USER32/WINMM IAT operands, and direct helper-call displacements.
  Full `match-functions.ps1 -SummaryOnly -AllowMismatches` against
  `a\open_wave_product_promote_probe2` reports the remaining `131` failures as
  WIP semantic conversions.
- Previous WIP manifest verification: `724/856` on 2026-06-05 after promoting
  `OtAdvanceTrailAnimationState_0002d490` from readable product-tree source in
  `src/otwin/trail/advance_trail_animation_state_20260605.cpp`. The promoted
  shape preserves the trail travel metric recompute, progress-range
  calculation, stop/river/overlay phase dispatch, status-panel refresh,
  elapsed-tick increment, and progress-meter update. The closing source detail
  was spelling the route-stop low-byte `0x30` test as two independent bit
  checks so VC4 kept the original word load plus `test al,30h` shape. Masks
  cover only direct-call displacements and absolute global/data operands. The
  layout-sensitive `write_char` and `OtMfcSehUnwindFunclet_00422080`
  hardcoded candidate RVAs were re-anchored to `0x0007da90` and `0x00075130`.
  Full `match-functions.ps1 -SummaryOnly -AllowMismatches` against
  `a\advance_trail_animation_promote_probe1` reports the remaining `132`
  failures as WIP semantic conversions.
- Previous WIP manifest verification: `723/856` on 2026-06-05 after promoting
  `FUN_00416120_00016120` as the welcome loss event setup from readable
  product-tree source in
  `src/otwin/trail/welcome_loss_event_setup_20260605.cpp`. The promoted shape
  preserves the initial party/supply loss rolls, one-member versus multi-member
  loss branch, adjustment-list apply/format flow, selected trail message
  formatting, destructor cleanup, and shared message-buffer return. Masks cover
  only VC4 EH metadata, global/IAT operands, and direct-call displacements. The
  layout-sensitive `write_char` and `OtMfcSehUnwindFunclet_00422080`
  hardcoded candidate RVAs were re-anchored to `0x0007d860` and `0x00074f00`.
  Full `match-functions.ps1 -SummaryOnly -AllowMismatches` against
  `a\welcome_loss_promote_probe1` reports the remaining `133` failures as WIP
  semantic conversions.
- Previous WIP manifest verification: `722/856` on 2026-06-05 after promoting
  `FUN_0040c880_0000c880` as the save-game path dialog/write helper from
  readable product-tree source in
  `src/otwin/app/save_game_path_dialog_helper_20260605.cpp`. The promoted
  shape preserves the 0x378-byte save-dialog frame, `OPENFILENAMEA` setup,
  previous save-title copy, disk-free check, optional extension append, save
  header write, edit/global text payload write, close-handle/result schedule,
  and INI game-directory refresh. Masks cover only static string/global
  operands, imported API operands, and direct helper-call displacements. The
  layout-sensitive `write_char` and `OtMfcSehUnwindFunclet_00422080`
  hardcoded candidate RVAs were re-anchored to `0x0007d560` and `0x00074c00`.
  Full `match-functions.ps1 -SummaryOnly -AllowMismatches` against
  `a\c880_20260605_promoted2` reports the remaining `134` failures as WIP
  semantic conversions.
- Previous WIP manifest verification: `721/856` on 2026-06-05 after promoting
  `FUN_00426880_00026880` as the rafting obstacle advance step from readable
  product-tree source in
  `src/otwin/river/rafting_obstacle_advance_20260605.cpp`. The promoted shape
  preserves the 60-entry local x-coordinate table, obstacle tick gating, y/x
  coordinate update, sprite-region extraction/compositing/blit sequence, and
  frame-completion return value. The closing source detail was using a normal
  source-order local initializer rather than hand-writing the Ghidra optimized
  store order, which made VC4 reproduce the original grouped table-store
  schedule. Masks cover only the `timeGetTime` import operand and three direct
  sprite-helper call displacements. The layout-sensitive `write_char` and
  `OtMfcSehUnwindFunclet_00422080` hardcoded candidate RVAs were re-anchored to
  `0x0007d2c0` and `0x00074960`. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` against
  `a\raft26880_product_probe1` reports the remaining `135` failures as WIP
  semantic conversions.
- Previous WIP manifest verification: `716/856` on 2026-06-05 after promoting
  `FUN_00401110_00001110` as the startup persisted-window bounds parser from
  readable product-tree source in
  `src/otwin/app/startup_command_line_normalize_20260605.cpp`. The promoted
  shape preserves the INI profile read, default/empty-rect rejection, nested
  space-tokenized coordinate parsing, desktop-rectangle bounds check, and
  original inline `strcmp`/`strlen` tests. Masks cover only global/string
  addresses, USER32/KERNEL32 IAT operands, and direct CRT call displacements.
  Full `match-functions.ps1 -SummaryOnly -AllowMismatches` reports the
  remaining `140` failures as deliberate WIP semantic conversions.
- Previous WIP manifest verification: `706/856` on 2026-06-05 after
  refreshing `artifacts\otmatch\vc40`, running the WIP reccmp sidecar, and
  re-anchoring seven layout-sensitive blank-symbol MFC EH rows to the current
  VC4 link. The remaining `150` failures are deliberate WIP semantic
  conversions.
- Previous WIP manifest verification: `706/856` on 2026-06-04 after
  promoting `FUN_0042bea0_0002bea0` as trail action dialog case C from readable
  product-tree source in
  `src/otwin/trail/trail_action_dialog_case_c_20260604.cpp`. The promoted
  shape preserves the command-id dispatch for `0x0fd2..0x0fe1`, selecting each
  trail action control's inactive/default positioned-bitmap state and blitting
  it at `(0, 0)`. Masks cover only the switch jump-table address operand and
  the direct `OtBlitWrappedPositionedBitmap` call displacements. The
  layout-sensitive blank-symbol candidate RVAs were re-anchored to the current
  VC4 link; representative hardcoded rows include `write_char` at `0x00074620`
  and `OtMfcSehUnwindFunclet_00422080` at `0x0006bd20`. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` against
  `a\case_c_product_probe1` reports the remaining `150` failures as WIP
  semantic conversions. Previous WIP verification: `705/856` on 2026-06-04 after
  promoting `OtUpdateTrailModeAfterAction_0002a790` from readable product-tree
  source in `src/otwin/trail/update_trail_mode_after_action_20260604.cpp`.
  The promoted shape preserves the post-action audio cleanup, trail travel
  metric/progress recompute, continue-state validation, river crossing reset or
  decision-flow dispatch, active-overlay resolution, travel-view resume gate,
  and status-panel refresh. The isolated product TU uses a per-file `/d2nojmp`
  backend lever to keep the original branch span shape; masks cover only
  trail-mode/journey/stop globals and direct helper-call displacements. The
  layout-sensitive `write_char` and
  `OtMfcSehUnwindFunclet_00422080` hardcoded candidate RVAs were re-anchored
  to the current VC4 link at `0x00074210` and `0x0006b910`. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` against
  `a\update_mode_promote_probe1` reports the remaining `151` failures as WIP
  semantic conversions. Previous WIP verification: `704/856` on 2026-06-04 after
  promoting `OtHandleDropSuppliesAction_0002b0b0` from readable product-tree
  source in `src/otwin/trail/handle_drop_supplies_action_20260604.cpp`. The
  promoted shape preserves the drop-supplies dialog result handoff, diary
  prefix selection, dropped-amount/item text formatting, singular-item
  handling, bounded diary append, status refresh, and post-action gate. Masks
  cover only resource/journey/audio/post-action globals, dialog/string
  addresses, `LoadStringA` IAT operand, and direct helper-call displacements.
  The layout-sensitive `write_char` and
  `OtMfcSehUnwindFunclet_00422080` hardcoded candidate RVAs were re-anchored
  to the current VC4 link at `0x00074060` and `0x0006b760`. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` against
  `a\drop_promote_probe1` reports the remaining `152` failures as WIP
  semantic conversions. Previous WIP verification: `703/856` on 2026-06-04 after
  promoting `OtRunPartyDeathEvent_000168d0` from readable product-tree source
  in `src/otwin/trail/party_death_event_20260604.cpp`. The promoted shape
  preserves grouped drowned-member text formatting, queued member-death flag
  clearing, active-event priming/delay, dialog message posting, and follow-up
  event arming. Masks cover only global/string operands, `wsprintfA` and
  `SendMessageA` IAT operands, the switch jump-table operand, and direct helper
  call displacements. The layout-sensitive `write_char` and
  `OtMfcSehUnwindFunclet_00422080` hardcoded candidate RVAs were re-anchored
  to the current VC4 link at `0x00073d50` and `0x0006b450`. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` against
  `a\partydeath_promote_probe1` reports the remaining `153` failures as WIP
  semantic conversions. Previous WIP verification: `702/856` on 2026-06-04
  after promoting `FUN_0041a960_0001a960` as an inventory-limit predicate from
  readable product-tree source in
  `src/otwin/trail/inventory_limit_check_20260604.cpp`. The promoted shape
  preserves the selector dispatch and caps for oxen, clothing, ammunition,
  wagon wheels, axles, tongues, and combined food. Masks cover only the switch
  jump-table absolute operand and `g_journeyState` absolute operands. The
  layout-sensitive `write_char` and `OtMfcSehUnwindFunclet_00422080` hardcoded
  candidate RVAs were re-anchored to the current VC4 link at `0x00073b70` and
  `0x0006b270`. Full `match-functions.ps1 -SummaryOnly` against
  `a\inventory_limit_promote_probe1` reports the remaining `154` failures as
  WIP semantic conversions. Previous WIP verification: `701/856` on 2026-06-04
  after promoting `OtApplyTrailStepProgress_00019bd0` from readable product-tree
  source in `src/otwin/trail/apply_trail_step_progress_20260604.cpp`. The
  promoted shape preserves progress-percent mile updates, remaining-step
  clamping, weather and party-factor derivation, effective-oxen stop handling,
  the party-health score call, terrain/pace/weather/oxen/party travel-capacity
  product, and final daily-mile allowance clamp. The mask covers only the
  direct health-score call displacement. The layout-sensitive `write_char` and
  `OtMfcSehUnwindFunclet_00422080` hardcoded candidate RVAs were re-anchored
  to the current VC4 link at `0x00073a30` and `0x0006b130`. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` against
  `a\apply_step_promote_probe1` reports the remaining `155` failures as WIP
  semantic conversions. Previous WIP verification: `700/856` on 2026-06-04
  after promoting
  `OtRunWagonFireEvent_00018040` from readable product-tree source
  in `src/otwin/trail/wagon_fire_event_20260604.cpp`. The promoted shape
  preserves wagon-fire supply loss rolls for wheels, food, axles, tongues,
  bullets, and clothing, then primes the event context, applies/records
  clamped losses, formats message `0x33c`, and posts the trail-event dialog
  message when party/dialog state allows it. Masks cover only VC4 EH metadata,
  global data operands, USER32 import/function-pointer operands, and
  direct/member-call displacements. The layout-sensitive `write_char` and
  `OtMfcSehUnwindFunclet_00422080` hardcoded candidate RVAs were re-anchored
  to the current VC4 link at `0x00073fe0` and `0x0006b6e0`. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` against
  `a\current156` reports the remaining `156` failures as WIP semantic
  conversions. Previous WIP verification: `699/856` on 2026-06-03 after
  promoting `OtResumeTrailTravelView_0002a950` from readable product-tree
  source in `src/otwin/trail/resume_trail_travel_view_20260603.cpp`. The
  promoted shape preserves trail view repainting, map progress reset/advance,
  resume/pause handling, action-control synchronization, and MIDI/WAVE resume
  cleanup. Masks cover only GDI/USER32 import operands, global data operands,
  and direct/member-call displacements. The layout-sensitive `write_char` and
  `OtMfcSehUnwindFunclet_00422080` hardcoded candidate RVAs were re-anchored
  to the current VC4 link at `0x00073dd0` and `0x0006b4d0`. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` against
  `a\resume_promote1` reports the remaining `157` failures as WIP semantic
  conversions. Previous WIP verification: `698/856` on 2026-06-03 after
  promoting `OtResolveActiveTrailOverlay` from readable product-tree source in
  `src/otwin/trail/resolve_active_trail_overlay.cpp`. The promoted shape
  preserves trail divide choice handling, route sentinel handoff posting,
  normal route advancement, stop-pending clearing, branch variant selection,
  and route-strip refresh. Masks cover only absolute globals/IAT operands and
  direct-call displacements. The layout-sensitive `write_char` and
  `OtMfcSehUnwindFunclet_00422080` hardcoded candidate RVAs were re-anchored
  to the current VC4 link at `0x00073c00` and `0x0006b300`. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` against
  `a\current158b` reports the remaining `158` failures as WIP semantic
  conversions. Previous WIP verification: `697/856` on 2026-06-03 after
  promoting `OtRunIllnessEvent_00017b90` from readable product-tree source in
  `src/otwin/trail/illness_event_20260603.cpp`. The promoted shape preserves
  the illness assignment/worsening flow, doctor recovery chance, death
  follow-up dispatch, founder-death date capture, and trail-event message
  posting. Masks cover only direct-call displacements, absolute globals/data
  buffers, method-this immediates, and the `SendMessageA` IAT operand. The
  layout-sensitive `write_char` and `OtMfcSehUnwindFunclet_00422080`
  hardcoded candidate RVAs were re-anchored to the current VC4 link at
  `0x00073860` and `0x0006af60`. Full `match-functions.ps1 -SummaryOnly
  -AllowMismatches` against `a\illness-promote2` reports the remaining `159`
  failures as WIP semantic conversions. Previous WIP verification: `696/856`
  on 2026-06-03 after
  promoting `FUN_00411fd0_00011fd0` as the grave/epitaph INI cache refresh,
  `FUN_00405320_00005320` as option-menu font/state synchronization,
  `FUN_00405a40_00005a40` as WinMain startup/window-object attach dispatch,
  `FUN_0041f8f0_0001f8f0` as the talk-dialog response message builder, and
  `FUN_0042ff00_0002ff00` as the trail leaderboard profile writer from
  readable product-tree source. The promoted shapes preserve their original
  profile-string, font creation, startup path, message-dialog, and leaderboard
  serialization behavior. Masks cover only globals/string operands, imported
  USER32/KERNEL32/GDI operands, VC4 EH metadata, CRT direct-call displacements,
  and other direct helper-call operands. The layout-sensitive `write_char` and
  `OtMfcSehUnwindFunclet_00422080` hardcoded candidate RVAs were re-anchored
  to the current VC4 link at `0x00073610` and `0x0006ad10`. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` against `a\final160`
  reports the remaining `160` failures as WIP semantic conversions. Previous
  WIP verification: `691/856` on 2026-06-03 after
  promoting `FUN_0040f870_0000f870` as the trail-journal edit-control
  subclass proc and `FUN_004038d0_000038d0` as the string-resource-group
  bitmap loader from readable product-tree source. The edit subclass preserves
  the kill-focus selection notification, parent `WM_COMMAND` posts, scroll
  focus recovery, and saved previous-wndproc tail call. The string-resource
  loader preserves the owner client-rect query, positioned-bitmap descriptor
  load, 20-pixel padding clip, and right/bottom recompute. Masks cover only
  USER32/KERNEL32 import operands, data/global operands, the VC4 EH handler
  address, and direct-call displacements. The layout-sensitive `write_char`
  and `OtMfcSehUnwindFunclet_00422080` hardcoded candidate RVAs were
  re-anchored to the current VC4 link at `0x00073a80` and `0x0006b1c0`.
  Full `match-functions.ps1 -SummaryOnly -AllowMismatches` against
  `a\final165` reports the remaining `165` failures as WIP semantic
  conversions. Previous WIP verification: `689/856` on 2026-06-03 after
  promoting `OtInitLandmarkDisplay_00005bd0` from readable product-tree
  source. The landmark-display shape preserves descriptor resource load,
  failure message/quit handling, image and label rectangle setup, positioned
  bitmap allocation/loading, label string load, static-control creation, and
  descriptor cleanup. Masks cover only the VC4 EH handler address,
  USER32/KERNEL32 import operands, string/global data operands, and direct-call
  displacements. The layout-sensitive `write_char` and
  `OtMfcSehUnwindFunclet_00422080` hardcoded candidate RVAs were re-anchored
  to the current VC4 link at `0x00072700` and `0x00069e50`. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` against `a\landprod1`
  reports the remaining `167` failures as WIP semantic conversions. Previous
  WIP verification: `688/856` on 2026-06-03 after
  promoting `OtDrawTrailSceneCaption_0002af80` and
  `OtPrepareMessagePronounSet_0001aac0` from readable product-tree source
  shapes. The caption drawing shape preserves the backdrop blit, caption rect
  fill, text-mode/font/alignment setup, caption resource load, centered
  `TextOutA`, and font/alignment restore sequence. The pronoun-cache shape
  preserves the party-count singular/plural override, resource string loads,
  uppercase subject/verb cache entries, cached-mode update, and active-name
  pointer selection. Masks cover only globals, GDI/USER32 import operands, and
  direct-call displacements. The layout-sensitive `write_char` and
  `OtMfcSehUnwindFunclet_00422080` hardcoded candidate RVAs were re-anchored
  to the current VC4 link at `0x000724e0` and `0x00069c40`. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` against `a\final168`
  reports the remaining `168` failures as WIP semantic conversions. Previous
  WIP verification: `686/856` on 2026-06-03 after
  promoting `OtAddTrailDelayDays`, `OtBlitRawIndexedBitmap`, and
  `OtRiver_BlitDialogClientArea` from readable product/recovery source
  shapes; masks cover only globals, USER32/KERNEL32/GDI IAT operands, and
  direct-call/member-call displacements. The trail-delay shape preserves the
  pending-delay clamp and calendar update, the raw indexed bitmap shape
  rebuilds and blits the indexed DIB while recording draw coordinates, and the
  river dialog blit shape compacts the shared journal text buffer, redraws the
  edit control, moves the caret to the end, and unlocks the buffer. The
  layout-sensitive `write_char` and
  `OtMfcSehUnwindFunclet_00422080` hardcoded candidate RVAs were re-anchored
  to the current VC4 link at `0x00072230` and `0x000699b0`. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` reports the remaining
  `170` failures as WIP semantic conversions. Previous WIP verification:
  `683/856` on 2026-06-03 after promoting
  `OtAdvanceHuntProjectile_00014450` and
  `OtHandleChangeRationsAction_0002b610` from readable recovery WIP source
  shapes; masks cover only WINMM import function-pointer operands,
  globals/string addresses, IAT slots, VC4 switch jump-table addresses, and
  direct-call/member-call displacements. The hunt projectile shape preserves
  the active projectile update, hit/remove handling, and sprite redraw
  schedule, and the rations action preserves dialog result handling, journey
  ration mutation, diary message formatting, and the post-action gate. The
  layout-sensitive `FUN_00405bb9`, `write_char`, and
  `OtMfcSehUnwindFunclet_00422080` hardcoded candidate RVAs were re-anchored
  to the current VC4 link at `0x0004531b`, `0x000721d0`, and
  `0x00069950`; the `__strlwr` row mask was expanded to cover the full
  direct-call rel32 helper operand exposed by this link shift. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` reports the remaining
  `173` failures as WIP semantic conversions. Previous WIP verification:
  `681/856` on 2026-06-02 after
  promoting `OtRunHuntRoundLoop_00014ba0` and
  `OtDestroyRiverCrossingState_00028bf0` from readable recovery WIP source
  shapes; masks cover only USER32/KERNEL/WINMM import function-pointer
  operands, globals, and direct-call displacements. The hunt-round loop
  preserves the original dialog message pump and target/projectile update
  schedule, and the river-crossing teardown preserves the owned resource,
  bitmap/sprite cleanup, wave-device, and caption-window destruction order.
  The layout-sensitive `write_char` and
  `OtMfcSehUnwindFunclet_00422080` hardcoded candidate RVAs were re-anchored
  to the current VC4 link at `0x00071da0` and `0x00069520`. Full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` reports the remaining
  `175` failures as WIP semantic conversions. Previous WIP verification:
  `679/856` on 2026-06-02 after promoting
  `OtValidateTradeSelectionAndOpenOfferDialog_0000eb20`,
  `OtRiver_TickRaftAnimation`, and
  `OtDestroyTrailGameDialogOwnedResources` from readable recovery/product
  source shapes; masks cover only USER32/GDI/WINMM IAT operands, globals, and
  direct-call/member-call address operands. The scoped `/Ow` raft tick shape
  preserves the original first-call raster-op push schedule, and the trail
  owned-resource teardown `Wip53` shape preserves the original `IsBadCodePtr`
  callback prologue. The layout-sensitive `write_char` and
  `OtMfcSehUnwindFunclet_00422080` hardcoded candidate RVAs were re-anchored
  to the current VC4 link. Full `match-functions.ps1 -SummaryOnly
  -AllowMismatches` reports the remaining `177` failures as WIP semantic
  conversions. Previous WIP verification: `676/856` on 2026-06-02 after
  promoting `OtDestroyHuntDialogState_00012730`,
  `OtRollHuntTargetSpawnChance_000128c0`, and
  `OtAdvanceTrailFlaggedTransitionPhase_0002de80` from readable recovery WIP
  shapes; masks cover only EH handler, IAT, global, and direct/member-call
  address operands, and the layout-sensitive `FUN_00405bb9`, `write_char`,
  and `OtMfcSehUnwindFunclet_00422080` hardcoded candidate RVAs were
  re-anchored to the current VC4 link. Full `match-functions.ps1
  -SummaryOnly -AllowMismatches` reports the remaining `180` failures as WIP
  semantic conversions. Previous WIP verification: `673/856` on 2026-06-02 after
  promoting `OtLoadGlobalPalette_000036b0` to the product graphics source
  shape whose palette-copy loop preserves the original `ecx` index and `edi`
  source schedule; masks cover only resource/global/import address operands,
  and full `match-functions.ps1 -SummaryOnly -AllowMismatches` reports the
  remaining `183` failures as WIP semantic conversions. Previous WIP
  verification: `672/856` on 2026-06-02 after
  promoting `OtMfcSehUnwindFunclet_00422080` to the byte-identical
  compiler-generated constructor unwind tail in
  `src/otwin/_recovery/zzzz/mfc_seh_unwind_recovery.cpp`; full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` reports the remaining
  `184` failures as WIP semantic conversions. Previous WIP verification:
  `671/856` on 2026-06-02 after
  promoting `OtBlitSpriteBuffer_000106e0` to the readable `TailG`
  sprite-buffer blit shape, masking only the final `StretchDIBits` IAT
  operand; full `match-functions.ps1 -SummaryOnly -AllowMismatches` reports
  the remaining `185` failures as WIP semantic conversions. Previous WIP
  verification: `670/856` on 2026-06-02 after
  promoting `OtComputePartyHealthScore` to the byte-identical readable
  `Alt1` party-health source shape; full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` reports the remaining
  `186` failures as WIP semantic conversions. Previous WIP verification:
  `669/856` on 2026-05-26 after
  promoting `OtRefreshTrailWindowAndDispatchState`,
  `FUN_00401290_00001290`, `FUN_00401370_00001370`,
  `OtChooseHuntSceneResourceId_00012ee0`, and
  `FUN_0042fda0_0002fda0` from readable no-ASM WIP source shapes; full
  `match-functions.ps1 -SummaryOnly -AllowMismatches` reports the remaining
  `187` failures as WIP semantic conversions. Previous WIP verification:
  `664/856` on 2026-05-25 after
  promoting `OtResolveFerryCrossingOutcome_0000f650`,
  `OtAdvanceRiverCrashVariantA_00028020`,
  `OtAdvanceRiverCrashVariantB_000281c0`,
  `OtAdvanceRiverCrashVariantC_00028370`, and
  `OtResolveFloatCrossingOutcome_0000f4b0` from readable WIP source shapes;
  full `match-functions.ps1 -SummaryOnly -AllowMismatches` reports the
  remaining `192` failures as WIP semantic conversions. Previous WIP
  verification: `659/856` on 2026-05-25 after
  promoting `OtAnimateTrailTravelFrames_00006400`,
  `OtOpenMidiAudioFile_0000cd60`,
  `OtRunIndianFoodGiftEvent_00017520`,
  `FUN_00419660_00019660`, and `FUN_00427f40_00027f40` from
  readable WIP source shapes; full `match-functions.ps1 -SummaryOnly`
  reports the remaining `197` failures as WIP semantic conversions.
  Previous WIP verification: `654/856` on 2026-05-25 after
  promoting `OtSetOccupationAndStartingCash`,
  `OtPlayCurrentRouteAudioCue_00005e00`, `OtPlayMidiAudio_0000ced0`,
  `OtResolveRiverCrossingLossAdjustmentList_0000f000`, and
  `OtRunFoodSpoilageEvent_00017a10` from readable WIP source shapes; full
  `match-functions.ps1 -SummaryOnly` reports the remaining `202` failures as
  WIP semantic conversions. Previous WIP verification: `649/856` after
  promoting `OtRunNoGrassForOxenEvent`,
  `OtUpdateTrailViewportRouteStripState`, and
  `OtRunWildFruitEvent_00016b90` from readable WIP source shapes; full
  `match-functions.ps1 -SummaryOnly` reports the remaining `207` failures as
  WIP semantic conversions. Earlier WIP verification: `646/856` on
  2026-05-22 after
  redirecting `OtChooseRandomLivingPartyMemberSlot` to a readable no-ASM
  source shape, removing five unused empty-ASM occupation-cash barriers, and
  removing two inactive route-strip probe barriers. The first byte-closed
  active ASM-backed row interval also promoted
  `OtSelectTrailMapPolylineVariant` to a no-ASM source shape; the source-level
  interval then removed stale ASM-only probes from the finalized river choice,
  trail-map progress notes, labeled-bitmap WIP lanes, and confirm-state
  transition WIP/probe lanes.

The cleanup phase replaces these scaffolds one-by-one with semantic C++ that
compiles byte-identical. The known-good byte target is the scaffold itself.

## Source Tiers

The source-hygiene split separates buildability from product semantic quality.
The 2026-07-16 broad directory scan reports 233 product-tier files, 271
recovery-tier files, and 26 exact-tier files. ASM-marker files are 0/16/18 in
those tiers respectively. These directory counts are not the strict Product
graph: its explicit manifest has 206 roots and a 229-file quoted-include
closure.

- **Product semantic:** `src/otwin/<subsystem>/`. These files are intended to be
  the recovered product source: no ASM, no recovery-marker filenames, readable
  names, and subsystem-header-backed imports/helpers. Current scan:
  `233` product files and `0` ASM-marker files.
- **Recovery WIP:** `src/otwin/_recovery/<subsystem>/`. These files remain in
  the VC4 candidate build for byte matching, but they are WIP/probe/hybrid or
  historical compiler-shaping source and are not counted as product semantic.
  Current scan: `271` recovery files and `16` ASM-marker files. ASM-bearing
  files are cleanup/oracle debt, never accepted Product source.
- **Exact/generated scaffold:** `src/otwin/_exact/<subsystem>/`. This tier keeps
  exact/generated byte targets and low-level promotions buildable for
  comparison. Current scan: `26` files, including `18` ASM-marker files. New
  work should only leave this tier by becoming product semantic or explicitly
  recovery WIP; exact/ASM material receives no progress credit.

Use `tools/otmatch/report-source-hygiene.ps1` to refresh the tier counts.

The named OT rows should be drained first. The anonymous `FUN_*` rows mostly
need more neighborhood recovery and naming before they can honestly be moved
into the "meaningfully decompiled" bucket.

At the 2026-05 checkpoint, low-level exact manifest rows had been redirected to
readable semantic or named WIP source. The current accepted metric is stricter:
historical exact/compiler fragments without acceptable Product source are WIP
and receive no credit.

The remainder of this section is a historical 2026-05 source-drain narrative;
its queue and marker counts are not the current checkpoint.

For remaining-queue tracking, the 2026-05-22 continuation baseline was
`215` WIP/ASM-drain rows. Thirty-eight successful byte closures leave `177` rows open.
The first source-level ASM interval tracks non-comment ASM occurrences outside
`src/otwin/_exact`: `57` down to `48` after the no-ASM living-party picker
redirect, the occupation-cash empty-barrier cleanup, and the inactive
route-strip probe cleanup, plus the no-ASM trail-map polyline selector, a
`9/57 = 15.79%` reduction. A follow-up stale-probe cleanup removed the
unused finalized-river-choice hybrid pointer setter, the notes-only trail-map
progress naked oracle, and the old labeled-bitmap Alt1 inline `SetWindowTextA`
probe, bringing the source count to `44`; that is a `13/57 = 22.81%`
reduction while preserving the expected `646/856` active WIP manifest
baseline. The next source-level interval removed six empty route-strip
source-shaping barriers from inactive variants, bringing the source count to
`38`; that is a `19/57 = 33.33%` reduction while preserving the expected
`646/856` active WIP manifest baseline. The next source-level interval rewrote
the old confirm-state transition naked ASM hybrid as readable C++ and removed
two empty confirm-state probe barriers, bringing the source count to `34`;
that is a `23/57 = 40.35%` reduction while preserving the expected `646/856`
active WIP manifest baseline. The 50% source-level interval then rewrote two
inactive route-strip inline-ASM probes as readable route-strip span/clip math
and removed two more inactive route-strip empty barriers, bringing the source
count to `28`; that is a `29/57 = 50.88%` reduction while preserving the same
accepted WIP manifest baseline. The 60% source-level interval removed three
more stale route-strip empty-barrier pairs from readable WIP variants, bringing
the source count to `22`; that is a `35/57 = 61.40%` reduction while preserving
the same accepted WIP manifest baseline. The 70% source-level interval removed
three additional inactive route-strip empty-barrier pairs while leaving the
manifest-selected `Alt14` route-strip WIP shape intact, bringing the source
count to `16`; that is a `41/57 = 71.93%` reduction while preserving the same
accepted WIP manifest baseline. The latest source-level push drained the
remaining stale route-strip barriers, rewrote the river-loss forwarding helper
plus inactive prime/river-sprite probes as readable C++, and promoted
`OtDestroyGraphicsResourceOwner` to a direct-call no-ASM source shape. The
next focused pass promoted `OtPrimeActiveTrailEventContext` from its inline-ASM
tail anchor to the readable `Alt9` source shape, with `/Oa` disabled for that
function so VC4 preserves the original two-load `g_journeyState` schedule. The
source count is now `3`; that is a `54/57 = 94.74%` reduction. The residual
three markers are active byte-shaping anchors for `OtProbeIndexedDisplayCapability`
and `OtInitRiverSpriteLayerFromResource`; current no-ASM variants do not
byte-close without non-maskable instruction-schedule/register drift, so they
are not promoted. A 2026-05-22 display follow-up found that direct imported
`GetDeviceCaps` calls can reproduce the original late import-load schedule,
but the match is TU-context-sensitive and loses the original ESI DC register
role once the naked body is removed. A 2026-05-24 continuation confirmed that
an unoptimized pure-C++ predecessor does not reproduce that TU perturbation;
direct-call variants still choose either the original late import load or the
original DC/register roles, but not both. The same pass retested the river
sprite-layer tail with volatile/dependency source shapes and a per-file
`/d2norecy` probe; the best no-ASM result remains the known 19-24 byte
residual, with hard drift in the `clip_y` load schedule or the `esi`/`eax`
tail register roles. The active byte-closed ASM-backed function
interval started at five rows; redirecting `OtSelectTrailMapPolylineVariant` to
the readable `NoAsm2` source shape, `OtDestroyGraphicsResourceOwner` to the
direct-call source shape, and `OtPrimeActiveTrailEventContext` to pure C++
closes `3/5 = 60.00%` of that smaller pool. The 2026-05-24 hygiene pass moved
the remaining ASM-backed anchors to `src/otwin/_recovery/`, so the product
source tree now has zero non-comment ASM markers while the recovery tier still
keeps those byte targets buildable.

## Historical WIP Semantic Scaffold Drain

This section preserves dated 2026-05/06 experiments and residual observations.
Use the current baseline at the top of this file plus fresh matcher/dashboard
output for prioritization; statements below using “current” are historical to
their named date.

- **WIP prioritization at 2026-05-24:** the active reshape queue was
  ranked by `tools/otmatch/scan-wip-residuals.ps1`, which emits
  `artifacts/otmatch/vc40/wip-residual-dashboard.csv` and `.md` from the
  `WIP semantic conversion*` manifest rows. The latest 50-row split scanned
  `210` open WIP rows and integrated the safe prebuilt/source-shape
  improvements from the local lane plus four subagent lanes. A 2026-05-25
  follow-up closed `OtRunNoGrassForOxenEvent` by declaring the `LoadStringA`
  import slot as a `const` function pointer and calling it directly, preserving
  VC4's delayed `ecx` load/call shape; the remaining raw bytes are only
  DAT/IAT operands and direct helper-call displacements. The current queue has
  `209` open WIP rows. A second 2026-05-25 follow-up closed
  `OtUpdateTrailViewportRouteStripState`; the final `Alt32` shape keeps the
  original route-span arithmetic and journey-progress load schedule, leaving
  only the descriptor-loader call displacement and relocated `g_journeyState`
  operand masked. A third follow-up closed `OtRunWildFruitEvent_00016b90`;
  the final `Alt1` shape keeps the original BX/DI 16-bit food accumulator
  roles by spelling the post-award cap test as an explicit signed accumulator.
  The current queue has `207` open WIP rows. The smallest
  local/subagent follow-up promoted five more WIP rows: route audio cue,
  MIDI playback, river crossing loss adjustment, food spoilage, and
  occupation starting cash. `OtSetOccupationAndStartingCash` closed after
  correcting the occupation 4/5/6 starting-cash mapping to the original switch
  table; the other four rows were already instruction-shape matches with only
  resource/IAT/direct-call operands left. A 2026-05-25 subagent-backed
  follow-up promoted five more WIP rows: trail travel animation, MIDI file
  open, Indian food gift, trail daily status message, and the river crash
  prelude. The river crash prelude is byte-identical without masks; the other
  four rows mask only relocation/IAT/direct-call/data operands. The next
  subagent-backed follow-up promoted five more river WIP rows: ferry crossing
  outcome, river crash variants A/B/C, and floating crossing outcome. The
  floating crossing outcome keeps the original loss-roll control flow, while
  the crash variants keep the readable raw-thiscall owner shape; masks cover
  only EH, relocation, global, and direct-call operands. A 2026-06-02 local
  alt-symbol scan found that `OtComputePartyHealthScore`'s readable `Alt1`
  probe in `party_health_score_80pct_probe.cpp` is byte-identical with no
  masks. A parallel 2026-06-02 sprite-buffer lane then found
  `OtBlitSpriteBuffer_000106e0`'s readable `TailG` shape is mask-only closed
  with only the final `StretchDIBits` IAT operand at `0xbc-0xbf` differing.
  Redirecting both manifest rows brings the queue to `185` open WIP rows. The
  same worker wave found that `OtMfcSehUnwindFunclet_00422080` byte-closes
  against a compiler-generated constructor unwind tail at symbol offset
  `+0x33`; the probe was moved to a late-link recovery TU before promotion so
  existing hardcoded EH/CRT candidate RVAs stayed stable. Redirecting that row
  brings the queue to `184` open WIP rows. A final graphics lane then closed
  `OtLoadGlobalPalette_000036b0` by shaping the product source palette-copy
  loop; that brought the queue to `183` open WIP rows. A six-worker
  2026-06-02 continuation then closed `OtRollHuntTargetSpawnChance_000128c0`
  with the volatile journey-state `Alt7` probability-table shape,
  `OtAdvanceTrailFlaggedTransitionPhase_0002de80` with an isolated thiscall
  transition-phase candidate, and `OtDestroyHuntDialogState_00012730` with a
  `/GX` hunt-state destructor candidate. All three remaining residuals are
  address operands, so redirecting the manifest rows brings the queue to
  `180` open WIP rows. A five-worker 2026-06-02 follow-up then promoted
  `OtValidateTradeSelectionAndOpenOfferDialog_0000eb20`,
  `OtRiver_TickRaftAnimation`, and
  `OtDestroyTrailGameDialogOwnedResources`, bringing the current queue to
  `177` open WIP rows. The same wave documented non-closing plateaus for
  `OtDispatchTrailScenePhaseCallbacks` (`26/119`, blocked by the
  flag-store/`edi` scheduling order), `OtBlitRawIndexedBitmap` (`40/187`,
  blocked by pre-call load scheduling), and `OtRiver_BlitDialogClientArea`
  (`58/168`, blocked by the final `GlobalUnlock` load/push opcode shape). The
  smallest named targets are now `OtAddTrailDelayDays` (`22/61`),
  `OtDispatchTrailScenePhaseCallbacks` (`26/119`),
  `OtBlitRawIndexedBitmap` (`40/187`),
  `OtRiver_BlitDialogClientArea` (`58/168`),
  `OtAdvanceTrailViewportStripScroll` (`62/157`), and
  `OtRunOxDeathEvent_000164f0` (`79/202`). A non-promoted ox-death WIP
  source-shape improvement reduced that row to `79/202`, but remaining
  register/schedule drift is still non-maskable.
  Source-shaping probes should use
  `tools/otmatch/invoke-source-shape-variants.ps1` so each trial build records
  residual bytes and restores the source snapshot before promotion decisions.
- **Initial WIP redirect (2026-05-21):** intentionally redirected 11 named
  rows from `_emit` exact scaffolds to readable subsystem candidates even
  though they do not yet byte-match. Current active manifest check is
  `845/856`; the failures are the reshape queue:
  `OtUpdateLabeledBitmapDisplay` `27/99` (closed later by direct USER32 import
  source shaping),
  `OtDrawTrailMapProgressSegment` `15/86` (closed later by direct GDI import
  source shaping),
  `OtUpdateTrailViewportRouteStripState` `12/135` (promoted 2026-05-25),
  `OtAdvanceTrailViewportStripScroll` `69/157`,
  `OtRiver_BlitDialogClientArea` `58/168`,
  `OtBlitRawIndexedBitmap` `40/187`,
  `OtAddTrailDelayDays` `55/61`,
  `OtRunBrokenWagonWheelEvent` `40/112`,
  `OtDispatchTrailScenePhaseCallbacks` `28/119`,
  and `OtDestroyRaftingDialogState` `48/179`. `OtRiver_BeginRaftSession`
  was later source-shaped to byte closure.
- **Second WIP redirect (2026-05-21):** redirected 12 more named or already
  identified bulk rows to readable candidates. Current active manifest check
  is expected at `833/856`; the added reshape targets are:
  `OtRunPartyRecoveryEvent` `112/139`,
  `OtRunBrokenWagonAxleEvent` `90/113`,
  `OtRunBrokenWagonTongueEvent` `90/113`,
  `OtRunNoGrassForOxenEvent` `68/164` (promoted 2026-05-25),
  `OtComputePartyHealthScore` `72/93`,
  `OtSetOccupationAndStartingCash` `78/161`,
  `OtRiver_TickRaftAnimation` `48/149`,
  `OtResolveActiveTrailOverlay` `100/172`,
  `OtFormatTrailOverlayCaption` `40/108`,
  `OtLoadRawIndexedBitmap_00010490` `113/191`,
  `OtPaintInitHuntDialog_000155b0` `221/241`, and
  `OtResolveFerryCrossingOutcome_0000f650` `240/249`.
- **Third WIP redirect (2026-05-21):** redirected 11 additional scaffolded
  rows that already had readable candidates in the candidate build. Current
  active manifest check is expected at `822/856`; the added reshape targets
  are:
  `OtMoveControlToDialogCoords` `102/170`,
  `OtUpdateRiverCrossingOverlay` `113/114`,
  `OtDestroyTrailGameDialogOwnedResources` `42/154`,
  `OtLoadGlobalPalette_000036b0` `255/383` (promoted 2026-06-02),
  `OtClipTrailForegroundSpan_000065d0` `107/236`,
  `OtResolveRiverCrossingLossAdjustmentList_0000f000` `114/369`,
  `OtChooseHuntSceneResourceId_00012ee0` `228/310`,
  `OtRunWildFruitEvent_00016b90` `64/189` (promoted 2026-05-25),
  `OtRunIndianFoodGiftEvent_00017520` `196/268` (promoted 2026-05-25),
  `OtRunFoodSpoilageEvent_00017a10` `65/263`, and
  `OtDrawTrailSceneCaption_0002af80` `222/298`.
- **Fourth WIP redirect (2026-05-21):** enabled previously guarded readable WIP
  bodies in the default candidate build, re-anchored the shifted EH/CRT rows,
  and redirected four more exact scaffolds. Current active manifest check is
  expected at `818/856`; the added reshape targets are:
  `OtPlayCurrentRouteAudioCue_00005e00` `224/254`,
  `OtAnimateTrailTravelFrames_00006400` `93/267` (promoted 2026-05-25),
  `OtBlitSpriteBuffer_000106e0` `39/199`, and
  `OtRunOxDeathEvent_000164f0` `165/202`. The existing
  `OtDrawTrailSceneCaption_0002af80` WIP row also moved to a better
  trail-overlay caption candidate, improving from `222/298` to `191/298`.
- **Fifth WIP redirect (2026-05-21):** added isolated readable WIP source for
  ten more named exact scaffolds and re-anchored the shifted CRT row. Current
  active manifest check is `808/856`; the added reshape targets are:
  `OtDestroyHuntDialogState_00012730` `308/319`,
  `OtRollHuntTargetSpawnChance_000128c0` `248/258`,
  `OtResolveBrokenSupplyEvent_00017190` `293/307`,
  `OtApplyTrailStepProgress_00019bd0` `340/365` (promoted 2026-06-04),
  `OtPrepareMessagePronounSet_0001aac0` `345/351`,
  `OtAdvanceRiverCrashVariantA_00028020` `320/337`,
  `OtAdvanceRiverCrashVariantB_000281c0` `266/285`,
  `OtAdvanceRiverCrashVariantC_00028370` `255/262`,
  `OtUpdateTrailModeAfterAction_0002a790` `247/262`, and
  `OtAdvanceTrailFlaggedTransitionPhase_0002de80` `266/275`.
- **Sixth WIP redirect (2026-05-21):** added readable daily trail-state WIP
  source for four more exact scaffolds and re-anchored `write_char` again.
  Current active manifest check is `804/856`; the added reshape targets are:
  `OtAdvanceWeatherState_000199a0` `398/412`,
  `OtAdvancePartyHealthState_00019d40` `469/530`,
  `OtApplyEventAdjustmentList_0001a430` `515/551`, and
  `OtApplyLossEventAdjustmentList_0001a660` `742/768`.
- **Seventh WIP redirect (2026-05-21):** added
  `src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp` with 66 readable replacements for
  large named `_emit` scaffolds across app/runtime setup, audio/resource load,
  store/trade, river/rafting, hunt, trail-event, trail-action, and dialog
  lanes. This deliberately drains the low-level exact pool to `100` rows while
  preserving a clear reshape queue. Current active manifest check is
  `738/856`; representative added residuals range from
  `OtValidateTradeSelectionAndOpenOfferDialog_0000eb20` `254/258` through
  `OtRollTrailRandomEvents_00018d50` `1166/1196`, with
  `OtInitTrailTravelViewport_000069c0` now present at `1050/1082`.
- **Eighth WIP redirect (2026-05-21):** added
  `src/otwin/_recovery/root/scaffold_drain_to_50_wip.cpp` plus wired 13 already-built WIP
  symbols from the previous drain, redirecting 50 more exact rows to readable
  semantic placeholders. The batch covers remaining general-store, guidebook,
  trade, hunt, title, trail-event, river-crossing, start-date, Willamette
  summary, who-am-I, occupation, trail-game dialog, EH cleanup, switch-case,
  and startup/helper fragments. This drains the low-level exact pool to `50`
  rows. Current active manifest check is `688/856`; representative added
  residuals range from the tiny cleanup/switch fragments
  `OtFreePositionedBitmapEhThunk_00429d40` `8/8` and
  `OtSwitchCaseFragment_0042e9a8` `69/69` through large dialog placeholders
  such as `OtValidateAndCommitGeneralStorePurchase_00007fa0` `3252/3316` and
  `OtInitWillametteValleySummaryDialog_000253a0` `3681/3763`.
- **Ninth WIP redirect (2026-05-21):** added
  `src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp` with readable named models for the
  final 50 anonymous `FUN_*`/`switchD_*` coverage fragments and the remaining
  MFC cleanup sliver. This drains the low-level exact pool to `0` rows. Current
  active manifest check is `638/856`; representative residuals range from
  `FUN_00405bb9` `11/11`, `FUN_00402140_00002140` `537/557`, and
  `switchD_0040bb95__caseD_110_0000bea0` `859/873` through larger dialog and
  state-flow fragments such as `FUN_0041d650_0001d650` `3297/3357`,
  `FUN_0041efb0_0001efb0` `2274/2334`, and
  `FUN_0040bb30_0000bb30` `2328/2393`.

## Completed Micro-Batches

- **Positioned-bitmap odd-slot EH close (2026-05-22; invalidated 2026-07-14):** promoted the two
  remaining `[ebp-4Ch]` positioned-bitmap cleanup rows from dummy WIP scaffold
  symbols to compiler-generated VC4 `/GX` cleanup funclets emitted from the
  readable positioned-bitmap owner source. `OtFreePositionedBitmapEhThunk_00429d35`
  now points at candidate RVA `0x0002ab32` with mask `7-10`, freeing the member
  at offset `0x28`; `OtFreePositionedBitmapEhThunk_00429d40` now points at
  candidate RVA `0x0002ab3d` with mask `4-7`, freeing the owner slot itself.
  Both masks were believed to cover only generated tail-jump rel32 operands.
  The later source-provenance audit proved that both raw RVAs were inside
  `coverage_bulk_scaffold.cpp`, not compiler-generated semantic funclets.
  They now point to pure-C++ WIP symbols with no mask and receive no credit.
- **WIP no-ASM close continuation (2026-05-22):** promoted
  `OtFormatTrailOverlayCaption` `0x0002fe90` from the inline-ASM-barrier WIP
  candidate to a plain C++ direct-import body in
  `src/otwin/_recovery/trail/format_trail_overlay_caption_wip.cpp`. The accepted body
  uses ordinary `FindResourceA`, `LoadResource`, `LockResource`, and
  `FreeResource` declarations, copies the `0x136`-byte caption payload into
  the owner, sets the ten-line count, and returns success/failure. Mask
  `7-10 18-21 34-37 40-43 63-66 87-90` covers only `g_appInstance` and
  KERNEL32 IAT operands. The old WIP inline-ASM barrier variant and naked ASM
  oracle were removed from that TU. Current WIP manifest verification is
  `642/856 = 75.00%`; `214/215 = 99.53%` of the 2026-05-22 remaining queue is
  still open.
- **WIP reshape continuation (2026-05-21):** promoted two initial WIP
  residuals to readable VC4 C++ matches by compiling against the ordinary
  Windows imports instead of synthetic function-pointer globals.
  `OtUpdateLabeledBitmapDisplay` `0x00005f00` now uses imported
  `LoadStringA`, `ShowWindow`, and `SetWindowTextA`, which reproduced the
  original `SetWindowTextA` argument register setup without inline ASM. Mask
  `20-23 27-30 46-49 61-64 75-78 88-91` covers only the resource-module
  global, USER32 import operands, and direct bitmap-loader call displacement.
  `OtDrawTrailMapProgressSegment` `0x00005fb0` now uses imported
  `MoveToEx` and `LineTo`, with no-ASM neighboring source-shape probes left in
  the TU because VC4's allocator for this function is sensitive to nearby
  function bodies. Mask `53-56 76-79` covers only GDI import operands.
  Current WIP manifest verification is `641/856 = 74.88%`; 215 semantic WIP
  rows remain.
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
  `src/otwin/_recovery/app/mfc_seh_unwind_recovery.cpp`. The source is ordinary
  `try`/`catch (...)` C++ around stdcall callback probes; no raw byte emit,
  naked-asm oracle, or stack-slot masking is used. The
  `OtMfcSehUnwindFunclet_00422080` row initially stayed exact-backed because
  those C++ EH source shapes still emitted an extra saved-register pop rather
  than the original `fs:[0]` restore/`pop esi`/`leave` tail; the 2026-06-02
  constructor-tail probe in `src/otwin/_recovery/zzzz/mfc_seh_unwind_recovery.cpp`
  later closed that row without masks. Full verification remains
  `856/856` after re-anchoring shifted positioned-bitmap EH helper slices and
  CRT `write_char` to `0x0004ca30`. Follow-up promoted
  `FUN_0042207a` as `OtMfcCxxCatchReturnZeroFragment_0042207a`, using the
  generated `catch (...) { return 0; }` prefix immediately before the shared
  EH unwind tail.
- **Odd-slot positioned-bitmap EH cleanup follow-up (2026-05-19):** promoted
  the four `OtFreePositionedBitmapEhThunk_0040df*` rows whose original
  cleanup tails load the dialog owner from `[ebp-14h]`. The source uses a
  readable `TradeDialogBitmapOwnerSlotEhRecovery` owner in
  `src/otwin/_recovery/graphics/positioned_bitmap_eh_recovery.cpp`, plus an external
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
  owner layouts in `src/otwin/_recovery/graphics/positioned_bitmap_eh_recovery.cpp`.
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
  `src/otwin/_recovery/graphics/positioned_bitmap_eh_recovery.cpp`. The synthetic owner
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
  `src/otwin/_recovery/graphics/positioned_bitmap_eh_recovery.cpp`. The batch covers
  owner-frame `[ebp-10h]` cleanup tails for `PositionedBitmap` subobject
  offsets `0x28`, `0x50`, `0xa0`, and `0xc8`; masks cover only the direct
  `jmp` rel32 displacement to the candidate destructor (`7-10` for imm8-add
  tails, `10-13` for imm32-add tails). Full verification remains `856/856`
  after restoring the clean-build CRT `write_char` anchor to `0x0004a9d0`.
- **50pct positioned-bitmap EH recovery batch (2026-05-18):** promoted 53
  `OtFreePositionedBitmapEhThunk_*` rows from naked exact byte scaffolds to
  compiler-generated VC4 `/GX` cleanup funclets emitted by
  `src/otwin/_recovery/graphics/positioned_bitmap_eh_recovery.cpp`. The recovered source
  models an owner with 18 constructed `PositionedBitmap` subobjects, causing
  VC4 to emit the same unwind tails (`mov ecx,[ebp-10h]`, optional
  `add ecx,{0x28,0x50,0x78}`, `jmp ~PositionedBitmap`) used by the original
  constructor/destructor cleanup states. Masks cover only the direct `jmp`
  rel32 displacement to the candidate destructor. Full verification remains
  `856/856` after re-anchoring the brittle CRT `write_char` row to
  `0x0004a9d0`.
- `OtLoadTrailEventDescriptor` `0x00016320` (2026-05-18): promoted in `src/otwin/_recovery/trail/load_trail_event_descriptor_wip.cpp` as a semantic trail-event descriptor resource loader. The direct `KERNEL32` import form made VC4 emit the original resource API schedule, including caching `FindResourceA` in `ebp` before the indirect call. Mask `4-7 28-31 35-38 45-48 55-58 64-67 82-85` covers only the vtable relocation, resource-module globals, and `FindResourceA`/`LoadResource`/`LockResource`/`FreeResource` import operands.
- `OtInitPaletteBrushes` `0x00003530` (2026-05-18): promoted via `src/otwin/_recovery/graphics/init_palette_brushes_direct_import_wip.cpp` as semantic palette brush initialization. Direct `USER32`/`GDI32` imports restored the original `g_gamePalette` register choice and delayed `CreateSolidBrush` import load after the branch-arm color push. Mask `11-14 20-23 28-31 34-37 41-44 48-51 54-57 76-79 83-86 95-98 103-106 113-116` covers only palette/brush globals and import operands.
- `OtPlayWaveAudio` `0x0000d3e0` (2026-05-18): promoted in `src/otwin/audio/audio_device_management.cpp` as a semantic wave-play helper. The direct USER32/WINMM import form restored the original indexed-color guard, wave open/status MCI sequence, zeroed seek parameters, and pending-play flag store. Mask `2-5 17-20 24-27 30-33 40-43 47-50 52-55 63-66 69-72 91-94 102-105 107-110 113-116 137-140` covers only display/wave globals and `IsWindow`/`mciSendCommandA` import operands.
- `OtCloseWaveAudioDevice` `0x0000d0a0` (2026-05-18): promoted in `src/otwin/audio/audio_device_management.cpp` as a semantic wave-device close helper. A narrow volatile guard plus direct WINMM imports restored the original `edi = 0`, `esi = mciSendCommandA`, close/status branch spans, and separate success/failure zero-store shapes. Mask `6-9 12-15 19-22 24-27 35-38 46-49 59-62 66-69 71-74 87-90 96-99` covers only wave MCI globals and `mciSendCommandA` import operands.
- `OtStopMidiAudio` `0x0000d010` (2026-05-18): promoted in `src/otwin/audio/audio_device_management.cpp` as a semantic MIDI stop helper. Direct USER32/WINMM imports restored the original `IsWindow` guard, `mciSendCommandA` cache, MIDI status setup, stop command, and stopped-flag cleanup branches. Mask `5-8 12-15 19-22 29-32 35-38 42-45 47-50 58-61 64-67 88-91 93-96 99-102 104-107 124-127` covers only MIDI MCI globals and `IsWindow`/`mciSendCommandA` import operands.
- `OtStopWaveAudio` `0x0000d480` (2026-05-18): promoted in `src/otwin/audio/audio_device_management.cpp` as a direct USER32/WINMM import semantic helper. The direct-import form made VC4 emit the original `IsWindow` guard, `mciSendCommandA` cached in `esi`, wave status-item setup, stop command, and pending-stop flag store. Mask `2-5 9-12 18-21 23-26 34-37 40-43 62-65 73-76 78-81 98-101` covers only wave globals and `IsWindow`/`mciSendCommandA` import operands. The same direct-import attempt did **not** close `OtCloseMidiAudioDevice`; it remained a register/schedule mismatch.
- `OtPlayEmbeddedRaftCrashSound` `0x00028e10` (2026-05-18): promoted in `src/otwin/river/play_embedded_raft_crash_sound.cpp` using direct `WINMM`/`KERNEL32` imports for `sndPlaySoundA` and resource APIs. This validated the Windows import-library lever: direct imports made VC4 cache `sndPlaySoundA` in `esi` after the zero-argument pushes while keeping `this` in `edi`, matching the original schedule. Mask `10-13 26-29 40-43 52-55 59-62 66-69 75-78 83-86 97-100` covers only import/global operands and the direct close-wave helper call.
- `OtPopulatePartyStatsDialogList` `0x00019830` (2026-05-18): promoted via `src/otwin/trail/populate_party_stats_dialog_list.cpp` as a semantic party-stat dialog name loader. The closure uses a 21-entry local used-name table, unique random string-id selection, `LoadStringA`, and `strncpy` into five fixed 15-byte member-name slots before restoring the default first member name. Mask `34-37 49-52 74-77 123-126 141-144 147-150` covers only `LoadStringA`, `OtRandomBelow`, `g_resourceModule`, `strncpy`, and default-name relocations/call displacements.
- `OtRiver_DialogInvokeWithDeviceContext` `0x0000fb70` (2026-05-18): promoted in `src/otwin/river/river_dialog_device_context.cpp` as a semantic river dialog confirmation/focus helper. The closing source detail was using direct imported `GetParent`, `IsWindowVisible`, `SendMessageA`, `MessageBoxA`, and `SetFocus` calls so VC4 cached the same imports in `ebx`/`edi` while keeping `this` in `esi`. Mask `10-13 19-22 46-49 54-57 59-62 64-67 85-88 101-104 106-109 128-131` covers only USER32 import pointers, string globals, and the direct `OtRiver_BlitDialogClientArea` call displacement.
- `OtFinalizeRiverCrossingChoice` `0x0000f760` (2026-05-18): promoted via `src/otwin/_recovery/river/finalize_river_crossing_choice_wip.cpp` as a pure semantic C++ river-crossing choice finalizer. The closing detail was the comma-expression prompt-pointer helper, which preserved the original `eax` choice load, `edx = choice + 0x385`, switch dispatch, optional event-text refresh, and final prompt/follow-up pointer stores. Mask `3-6 18-21 24-27 46-49 53-56 60-63 73-76 78-81 84-91 94-101 104-107` covers only global address operands and direct helper-call displacements. This supersedes the earlier F4 classification for this row.
- `OtChooseRandomLivingPartyMemberSlot` `0x000195f0` (pure-C++ closure 2026-07-14): the selected `Alt27NoAsm` body in `src/otwin/_recovery/trail/choose_random_member_slot_wip.cpp` preserves the local setup, scan loop, dead-member comparison, and random-slot lookup without the former scheduling barrier. Mask `93-96` covers only the final direct `OtRandomBelow_RealCpp` call displacement.
- `OtInitRiverSpriteLayerFromResource` `0x00028d70` (pure-C++ closure 2026-07-14): the selected body in `src/otwin/_recovery/river/river_sprite_layer_resource.cpp` uses a volatile `clip_y` source and local volatile pointer to reproduce VC4's tail store order without inline ASM. Mask `15-18 23-26 46-49 133-135` covers only the three resource API operands and the final direct reset-helper displacement.
- `OtRenderTrailTravelOverlay` `0x000066c0` (2026-05-14): promoted in `src/otwin/trail/render_trail_travel_overlay.cpp`. The closing source detail was reusing the `dc` parameter directly at each call site instead of pinning a function-scope `device_context` local, which restored the original `ebp = dc`, `ebx = clip_end`, and `edi = clip_start` register roles through the clip/palette tail. Mask `21-24 28-31 74-77 99-102 112-115 127-130 133-136 149-152` covers only the 6 direct helper-call displacements plus the `g_journeyState` and `g_trailPaletteAnimationEnabled` absolute globals.
- `OtPrimeActiveTrailEventContext` `0x000163c0` (2026-05-14; pure C++ rewrite 2026-05-22): promoted in `src/otwin/_recovery/app/prime_active_trail_event_context_wip.cpp` as a semantic C++ match. The closing source detail is the `Alt9` blend of the two prior no-ASM shapes: keep the journey-state weather and route pointers as separate reads with `/Oa` disabled, store `field_24` through a 16-bit temp, and keep `message_count` as an unsigned int for the final `+0x258` tail. Mask `3-6 15-18 26-29 31-34 42-45 48-51 86-89 95-98 106-109 118-125 128-135 142-145` covers only absolute global destination bytes, the 2 `g_journeyState` absolute loads, and the prompt/followup pointer immediates.
- `OtRollRiverCrossingPartyCasualties` `0x0000f1e0` (2026-05-14): promoted in `src/otwin/river/river_party_casualties.cpp`. The closing source detail was rewriting the second scan loop from a bottom-tested `while (scan_index < 13)` form to an explicit top-tested `while (1) { if (scan_index >= 13) break; ... }`, which restored the original `cmp cx,0Dh` / `jge` gate before the loop body. Mask `25-28 73-76 117-120` covers only the 2 direct `OtRandomBelow_RealCpp` call displacements and the `g_journeyState` absolute load.

- `OtRefreshTrailTravelView` `0x0002acc0` (2026-05-14): promoted via new isolated TU `src/otwin/_recovery/trail/refresh_trail_travel_view_wip.cpp`. The closing source detail was an explicit `register void* window = owner_window; register TrailAnimationFrameState_0042a3d0* state = this; register void* dc = PTR_GetDC_0042a3d0(window);` setup, which restored the original window-in-ESI / state-in-EDI register roles. Mask `12-15 21-24 29-32 36-39 42-45 58-60 72-73 99-102 160-162 168-171` covers only GetDC/SelectPalette/RealizePalette/ReleaseDC IAT bytes, global palette/stop-flag/caption-id relocations, and the 3 direct helper-call displacements. Full verification remains `856/856` after re-anchoring `write_char` candidate RVA to `0x00047dc0`.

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
- **40pct semantic batch A (2026-05-10/11):** 7 trail-cluster methods promoted out of `src/otwin/_exact/{trail,river}/exact_promotions.cpp` into readable C++ in `src/otwin/trail/trail_overlay_animation.cpp` (4 methods on `TrailOverlayStartState_0042dc20`: `OtTrailActionGateForwarder` `0x0002d020`, `OtAdvanceTrailOverlayStartPhase` `0x0002dc20`, `OtAdvanceTrailOverlayCompletionPhase` `0x0002dc80`, `OtAdvanceRiverCrossingState` `0x0002dd40`) and `src/otwin/_recovery/root/semantic_40pct_promotions.cpp` (`OtRiverEnsureScratchBuffer` `0x0000f7d0`, `OtRefreshTrailAnimationFrame` `0x0002a3d0`, `OtHandleTrailSceneStop` `0x0002a480`). All masks cover only DAT/IAT relocations plus direct call displacements; final match count is 856/856 after `write_char` candidate_rva re-anchor from `0x00043280` to `0x00043700` (layout shifted by removing 7 scaffold bodies).
- **40pct semantic batch B attempts (2026-05-11):** five parallel tracks; one closure landed (`OtCopyTrailDateNameTriple`), six hit VC4 register/schedule walls.
  - **Closure:** `OtCopyTrailDateNameTriple` `0x00019430` (size `0x77`). Three inline strcpy expansions (`repne scas` + `rep movsd`/`movsb`) copying the day/month/year name globals into adjacent calendar-state buffers. Promoted via new TU `src/otwin/trail/copy_trail_date_names.cpp` with `#pragma intrinsic(strcpy)`. Mask `10-13 41-44 78-81` covers the 3 source-string DAT relocations.
  - **Closure follow-up (2026-05-12):** `OtRiver_DrawTradeBitmap` `0x000278f0` (size `0x57`). The closing source detail was correcting the helper from `__stdcall` to `__cdecl`, then wrapping the function in scoped `#pragma optimize("a", on)` so VC4 keeps `window` in ESI, the DC in EDI, and later reuses EDI for the trade-view state exactly like the original. Mask `17-20 26-29 34-37 41-44 58-61 77-80` covers only IAT/DAT relocations and the direct `OtBlitRawIndexedBitmap` call displacement. The brittle CRT `write_char` row was re-anchored from candidate RVA `0x000439f0` to `0x00043990` after removing the exact scaffold shifted the DLL layout.
  - **OtIsCloseConfirmationState `MainWindowState_00403470`:** Source rewrite from `(value - 0xb) < 1` → `!(value - 0xb)` flipped VC4 from the `mov eax,1; adc eax,-1` boolean idiom to the `sbb eax,eax; neg eax` idiom that the original uses. The manifest row already pointed at the `MainWindowCloseState_00403470` variant (in `event_handlers.cpp`), so this didn't change the semantic count, but the simpler form in `utility_stubs.cpp` is now byte-identical too.
  - Audio MIDI/wave MCI Alts (`OtCloseMidiAudioDevice` `0x0000ccf0`, `OtStopWaveAudio` `0x0000d480`): pre-staged Alt1/2/3 variants in `src/otwin/audio/audio_device_management.cpp` produced 93–94/99 (MIDI) and 52–54/108 (wave) residuals. This reproduced the prior backlog "Batch 3 attempt" finding for pointer-global forms; `OtStopWaveAudio` was later closed by direct USER32/WINMM imports on 2026-05-18.
  - Unclosed `semantic_40pct_promotions.cpp` WIPs (`OtFormatTrailOverlayCaption` `0x0002fe90`, `OtConfirmStateTransitionMsgBox` `0x00003390`, `OtDestroyTrailGameDialogOwnedResources` `0x0002a6f0`, `OtRefreshTrailTravelView` `0x0002acc0`): residuals 28–91%. `OtDestroyTrailGameDialogOwnedResources` at 43/154 (28%) is blocked by an instruction-schedule difference: VC4 emits `mov esi,[PTR_IsBadCodePtr]` *before* `push eax` while the original interleaves the push between the mov and the call. `OtRefreshTrailTravelView` was re-measured after the 2026-05-12 continuation at 58/178 with scoped `/Oa`, improving from 64/178 but still blocked by a persistent `this`/window register-role swap.
  - Source-RE pass on existing `_RealCpp` candidates: at the time,
    `OtDrawTrailMapProgressSegment` remained 15/86 across 12 Alt shapes +
    isolated TU and `OtUpdateLabeledBitmapDisplay` remained 28/99 across 7 Alt
    shapes. Both were later closed on 2026-05-21 by replacing synthetic import
    pointer globals with ordinary imported Win32 APIs.
  - Source-RE pass on fresh decompiles: `OtComputePartyHealthScore` `0x00019560` 76/93 (VC4 picks SI as 16-bit accumulator vs original's AX), `OtRiver_DrawTradeBitmap` later closed as noted above, `OtFinalizeRiverCrossingChoice` later closed as noted above, and `OtLoadTrailEventDescriptor` later closed on 2026-05-18 by switching from pointer globals to direct `KERNEL32` imports.
  - Net result at the end of the 2026-05-11 batch: `336/856` (39.25%), `7` short of the 40% target. The 2026-05-12 continuation promoted `OtRiver_DrawTradeBitmap`, moving the total at that point to `337/856` (39.37%), `6` short. The remaining closures needed either (a) a way to influence VC4's register-allocator/scheduler beyond `register` keywords and source-expression rewrites, or (b) targeted per-function inline-asm spans (which would violate the "real C++" constraint). The structural-RE path for the small/medium scaffolds remained the most promising next pass; the residuals tabulated above were starting points.
- **40pct semantic batch C (2026-05-12):** 6 more named OT rows promoted from exact scaffolds, bringing the semantic total to `343/856 = 40.07%`. Full manifest verification remains `856/856` after re-anchoring the brittle CRT `write_char` candidate RVA to `0x00044850`.
  - `OtLoadFourStringIntoSubResources` `0x00003830`: semantic four-positioned-string resource loader; masks cover `g_resourceModule`, `GetClientRect`, and positioned-string loader relocations.
  - `OtDispatchControlNotification_6e_72` `0x00004a70`: semantic control-notification dispatcher for notifications `0x6e` through `0x72`; masks cover the `IsWindow`/`SendMessageA` IAT slots and jump-table address.
  - `OtDispatchMenuCommand_82_85` `0x00004ed0`: semantic menu-command dispatcher for help, internal command routing, and About dialog launch; revalidated on 2026-07-25 after replacing the filename-array regression with the canonical populated help-path pointer and restoring the shared switch epilogue. Masks cover help-file/resource globals, `WinHelpA`/`DialogBoxParamA`, the dialog proc, jump table, and one direct-call displacement.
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
  `src/otwin/trail/event_handlers.cpp`; manifest row not added in this early
  pass. A 2026-05-25 follow-up promoted the isolated WIP by preserving the
  original BX/DI post-award food accumulator roles with an explicit signed
  accumulator expression; the remaining bytes are DAT/IAT operands and direct
  helper-call displacements only.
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

## Historical cleanup plan from the scaffold-backed checkpoint

At the May 2026 scaffold-backed `856/856` checkpoint, this plan converted the
201 bulk naked-asm scaffolds (and the existing 329 exact-row scaffolds) back to
semantic C++. It is retained for its ordering notes, but `856/856` is no longer
the active manifest result; the current fail-closed baseline is 748 pass and
109 explicit WIP.

Workflow per function:
1. Open the scaffold body in `coverage_bulk_scaffold.cpp` — it has the
   exact byte sequence to match.
2. Read the Ghidra decomp (`tools/ghidra/otwin32/output/*.c`) for semantic
   intent.
3. Place the rewritten function in the appropriate subsystem source file.
4. Update the manifest row's `candidate_symbol` to point at the new semantic
   function. Use `expected_status=wip` with no mask until it closes; never
   select an ASM oracle to preserve an exact count.
5. Build, diff against the original RVA. Use `diff-symbol-disasm.ps1` when
   byte offsets need instruction context, then iterate until byte-match is
   achieved.
6. Delete the scaffold once no selected row or product-layout dependency needs
   it.
7. Regenerate schema-v4 matcher results. Verify the active expected split,
   zero regressions/errors, and the mask-audited progress report; do not use
   the historical `856/856` scaffold count as the acceptance gate.

**TU-effect caveat:** when adding a partial-match function to a TU that
contains matching functions, expect VC4 to potentially regress sibling
codegen. Options:
- Park WIPs in their own TU (`*_wip.cpp`) until they close.
- Only commit closed (byte-match) functions to shared TUs.
- Pre-/post-check sibling functions in the same TU after every rebuild.

Suggested cleanup ordering (cheapest semantic wins first):
1. Tier 5 small-residual functions previously documented. The former
   `OtDrawTrailMapProgressSegment` 15/86 and `OtUpdateLabeledBitmapDisplay`
   28/99 rows were closed on 2026-05-21 by direct-import source shaping.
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
`OtAdvanceTrailMapProgressLine` was promoted on 2026-05-08,
`OtInitPaletteBrushes` was promoted on 2026-05-18, and the
`OtUpdateLabeledBitmapDisplay`/`OtDrawTrailMapProgressSegment` pair was
promoted on 2026-05-21 by direct-import source shaping. The
remaining unpromoted graphics primitives have also been attempted in
`src/otwin/_recovery/graphics/graphics_pipeline_recovery.cpp`:

- `OtBlitRawIndexedBitmap` `0x000105a0`

## Batch 2: Trail Travel View

- `OtRenderTrailTravelScene` `0x00006510`
- `OtRenderTrailTravelOverlay` `0x000066c0`
- `OtRenderTrailConditionOverlayFrame` `0x000068a0`
- `OtDestroyTrailTravelViewport` `0x00006e70`
- `OtUpdateTrailViewportRouteStripState` `0x00006f70` (promoted 2026-05-25)
- `OtAdvanceTrailViewportStripScroll` `0x00007000`
- `OtRefreshTrailAnimationFrame` `0x0002a3d0`
- `OtHandleTrailSceneStop` `0x0002a480`
- `OtDestroyTrailGameDialogOwnedResources` `0x0002a6f0`
- `OtResolveActiveTrailOverlay` `0x0002a8a0` (promoted 2026-06-03)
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
- `OtRunNoGrassForOxenEvent` `0x000177e0` (promoted 2026-05-25)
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

## Historical Trial Files

This 2026-05 list records where trial work lived at that checkpoint. It is not
the current queue and some paths or manifest dispositions have since changed:

- `src/otwin/_recovery/graphics/graphics_pipeline_recovery.cpp`
- `src/otwin/_exact/graphics/labeled_bitmap_display.cpp`
- `src/otwin/_recovery/graphics/update_labeled_bitmap_display_wip.cpp`
- `src/otwin/_recovery/app/confirm_state_transition_msgbox_wip.cpp`
- `src/otwin/audio/play_current_route_audio_cue.cpp`
- `src/otwin/_recovery/trail/format_trail_overlay_caption_wip.cpp`
- `src/otwin/trail/party_health_scoring.cpp`
- `src/otwin/trail/trail_viewport_route_strip.cpp`
- `src/otwin/_recovery/trail/party_recovery_event_wip.cpp`
- `src/otwin/_recovery/trail/broken_wagon_axle_event_wip.cpp`
- `src/otwin/_recovery/trail/broken_wagon_tongue_event_wip.cpp`
- `src/otwin/_recovery/trail/no_grass_for_oxen_event_wip.cpp`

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
- `OtUpdateTrailViewportRouteStripState` `0x00006f70`: started at a
  **12/135 residual** in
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
  first targeted hybrid attempt regressed badly. A 2026-05-25 continuation
  promoted the later no-ASM `Alt32` body after a direct progress-distance load
  plus volatile journey-state pointer preserved the original instruction
  schedule; the remaining **8/135** bytes are relocation/call operands only.
- `OtChooseRandomLivingPartyMemberSlot` `0x000195f0`: promoted on 2026-05-18.
  The final `Alt25` body is regular C++ with a single empty asm scheduling
  barrier; raw diff is **2/111**, both bytes in the final `OtRandomBelow_RealCpp`
  direct-call displacement covered by the manifest mask.
- `OtFormatTrailOverlayCaption` `0x0002fe90`: closed on 2026-05-22 with
  readable direct-import C++. VC4 emits the original `ebp` import-cache shape
  when the source calls ordinary KERNEL32 imports rather than synthetic
  function-pointer globals. The prior full-body asm oracle and empty-asm
  barrier variant were removed from the WIP TU.
- `OtConfirmStateTransitionMsgBox` `0x00003390`: WIP semantic-hybrid asm in
  `src/otwin/_recovery/app/confirm_state_transition_msgbox_wip.cpp` reaches **28/116 raw
  residual, all relocation/call operand bytes**. Pure C++ best remains
  101-104/116 with the known `accepted`/`state` register-role mismatch
  (`esi`/`edi` in original). Treat the hybrid as an oracle only unless the
  project explicitly accepts full naked-asm semantic rows.
- Trail-event scout rows (2026-05-18): `OtRunPartyRecoveryEvent` WIP landed at
  **113/139**, `OtRunBrokenWagonAxleEvent` and `OtRunBrokenWagonTongueEvent`
  at **90/113** each, and `OtRunNoGrassForOxenEvent` at **71/164**. The
  no-grass row was promoted on 2026-05-25 after preserving the original
  delayed `LoadStringA` function-pointer call. The remaining three still have
  hard register/scheduling drift before the relocation-only ranges and are not
  promotion candidates yet.
- 80pct subagent/main-thread scout rows (2026-05-19): `OtDestroyRaftingDialogState`
  is down to **48/179**, with all bytes maskable except the initial
  `push 0` / `lea edi,[esi+7c]` scheduling swap. A 2026-05-21 follow-up
  tried moving the sprite cursor initialization after `sndPlaySoundA`; VC4
  then produced the desired `push 0; lea; push 0` order, but swapped the
  loop counter and sprite cursor into `edi`/`ebx` instead of the original
  `ebx`/`edi`, so the change was not retained. `OtRiver_BlitDialogClientArea`
  is **58/168**, blocked by the tail choosing cached `SendMessageA` and direct
  `SetWindowTextA` where the original does the reverse. `OtRunBrokenWagonWheelEvent`
  remains **41/112**, blocked by the broken-supply source-register and
  route-flag pointer roles. `OtRiver_BeginRaftSession` was promoted on
  2026-05-21 in `src/otwin/river/river_raft_session.cpp`: delaying the
  inactive-slot scan local initialization until after `last_obstacle_spawn_tick`
  is stored, and typing the scan index as unsigned with a 16-bit inactive
  sentinel, makes VC4 use the original `eax`/`ecx` register pair and unsigned
  `jae` loop test. Mask `12-15 34-37 97-100 137-140 153-156` covers only
  the `timeGetTime` import pointer and direct `OtRandomBelow`/sprite-reset call
  displacements. `OtRunFoodSpoilageEvent` improved to
  **65/263** after subtotal sequencing; the remaining hard drift is the
  `LoadStringA` setup schedule. `OtRiver_TickRaftAnimation` is down to
  **16/149** after direct `timeGetTime`/`StretchDIBits` source shaping; the
  residual is maskable import operands plus a hard first-call schedule
  inversion where VC4 loads `bitmap_bits` before `push 0CC0020h` and the
  original pushes the raster op first.
- `OtUpdateLabeledBitmapDisplay` `0x00005f00`: this 28/99 residual was later
  closed on 2026-05-21 by compiling against ordinary USER32 imports instead of
  synthetic function-pointer globals; no inline ASM was needed.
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
  while the full-naked hybrid remains operand-only but not semantic. The
  formerly blocked `OtUpdateLabeledBitmapDisplay` **27/99** row was later
  closed by compiling against ordinary USER32 imports, which reproduced the
  original `SetWindowTextA` register setup without inline ASM.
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
`src/otwin/_recovery/graphics/graphics_pipeline_recovery.cpp` and
`src/otwin/audio/audio_device_management.cpp`. Each
has a comment block documenting the specific VC4 vs original divergence.

- `OtDrawTrailMapProgressSegment` `0x00005fb0`: closed on 2026-05-21 by using
  ordinary imported `MoveToEx`/`LineTo` declarations and retaining nearby
  no-ASM source-shape probes that stabilize VC4's allocator for the matching
  body. The final mask covers only the two GDI import operands.
- `OtUpdateLabeledBitmapDisplay` `0x00005f00`: closed on 2026-05-21 by using
  ordinary imported `LoadStringA`/`ShowWindow`/`SetWindowTextA` declarations.
  The final mask covers only USER32 import operands, the resource-module
  global, and the direct positioned-bitmap loader call displacement.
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
[docs/recovery/audio/mci_audio_notes.md](../docs/recovery/audio/mci_audio_notes.md)
and [docs/recovery/river/rafting_audio_notes.md](../docs/recovery/river/rafting_audio_notes.md).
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
already at small residuals were likely promotable with a few hours of focused
RE each; the former `OtDrawTrailMapProgressSegment` 15/86 and
`OtUpdateLabeledBitmapDisplay` 28/99 rows did close on 2026-05-21 through the
direct-import source-shaping pattern.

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

### Historical outlook (superseded)

The former May outlook and its ASM/toolchain-switch recommendations were
removed because they conflict with the current pure-C++ VC4 policy and no
longer describe the measured queue. The authoritative continuation is the 60%
target at the top of this file: 2,774 additional Product-reachable or genuine
toolchain-library instructions, with no ASM or fake dependency shaping.
