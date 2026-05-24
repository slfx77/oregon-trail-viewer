// Notes-only 80pct semantic recovery pass for compact trail event/state helpers.
// This file is intentionally excluded from match builds by the *_notes.cpp rule.
//
// Baseline before this pass:
// - Full VC4 manifest verification: 856/856.
// - Existing best OtRunBrokenWagonWheelEvent variant:
//   ?OtRunBrokenWagonWheelEventAlt7_004173d0_RealCpp@
//   TrailEventRunner_004173d0@@QAEXXZ = 41/112 raw residual.
// - Existing best OtAddTrailDelayDays variant:
//   _OtAddTrailDelayDaysAlt5_00416380_40pct@4 = 51/61 raw residual.
// - Existing best OtSetOccupationAndStartingCash variant:
//   ?OtSetOccupationAndStartingCash_00419760_RealCpp@
//   JourneyOccupationState_00419760@@QAEXF@Z = 78/161 raw residual.
//
// Focused attempts in this pass:
// - Broken-wagon inline/member supply access: regressed to 99-103 raw residual.
//   The member accessor did not preserve the target call setup; VC4 moved too
//   much around the LoadStringA/ResolveBrokenSupply sequence.
// - Occupation switch gotos / volatile cash writes / per-function /Oa:
//   either stayed at the 78/161 merged-case shape or regressed to 100+ raw
//   residual. VC4 still coalesces duplicate 80000/120000 switch bodies, while
//   the original keeps distinct case blocks at 0x1979a, 0x197a6, 0x197be,
//   and 0x197ca.
// - OtAddTrailDelayDays pointer-mutation variants:
//   /Oa can produce the desired requested-delay register (`cx`), but the
//   pointer expression either becomes `lea edx,[esi+94h]` with store/order
//   drift, or drops the original saved-ESI shape entirely.
//
// Best hard residuals to revisit:
// - OtRunBrokenWagonWheelEvent Alt7:
//   hard bytes after relocation/call operands are concentrated at 0x1c-0x23
//   (original `push 2; mov ecx,[g_journeyState]`, candidate `mov edx,[global];
//   push 2`) and 0x45-0x63 (original route-flag pointer in ESI with
//   `dx/cx`, candidate pointer in ECX with `dx/si`).
// - OtAddTrailDelayDays Alt5:
//   first 8 bytes and the final thiscall calendar dispatch shape are close,
//   but 0x0c-0x23 uses `lea edx,[esi+94h]`, stores after the OR, and avoids
//   the original `add esi,94h; store; reload g_journeyState into edx` order.
// - OtSetOccupationAndStartingCash RealCpp:
//   prologue and tail call shape match apart from relocation operands. The
//   real blocker is the compacted switch body: candidate common tail starts at
//   0x68, original common tail starts at 0x80 after seven explicit store
//   blocks.
