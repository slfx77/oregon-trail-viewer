// Notes-only dossier for OtUpdateRiverCrossingOverlay @ 0x00427e80, size 0x72.
//
// Accepted scaffold:
// - src/otwin/_exact/generated/coverage_batch_2.cpp, OtCoverage60Fn_00427e80.
// - The manifest row remains scaffold-owned; no promotion edits were made here.
//
// Recovered behavior:
// - Reads g_journeyState->overlay_gate with a dead compare against zero.
// - Advances river overlay layer 1 by x += 2, y += 1.
// - Advances river overlay layer 0 by x += 2, y += 1.
// - Renders the river-crossing backdrop, then sprite layers 1 and 0, then
//   delegates to OtRenderRiverCrossingRemainingLayers for layers 2 through 7.
//
// Exact instruction skeleton:
// - sub esp, 4
// - mov eax, [g_journeyState]
// - cmp word ptr [eax+0x56], 0
// - push ebx / esi / edi; this in esi
// - layer[1] x/y updates, owner in ebx
// - layer[0] x/y updates
// - thiscall OtRenderRiverCrossingBackdrop(owner)
// - dc in edi
// - thiscall OtRenderRiverCrossingSpriteLayer(dc, 1)
// - thiscall OtRenderRiverCrossingSpriteLayer(dc, 0)
// - thiscall OtRenderRiverCrossingRemainingLayers(dc, owner)
//
// Focused attempts tried in river_crossing_overlay_update.cpp, then removed to
// avoid compiled WIP link-layout drift:
// 1. Existing direct member-access shape: correct call/update skeleton, but no
//    sub esp,4 and VC4 emits test byte ptr [eax+0x56],0 for the dead compare.
// 2. Alt6: explicit stack-slot address expression plus volatile unsigned-short
//    gate cast. VC4 still optimized away the stack reserve and kept test-byte
//    gate code; register allocation drifted owner/dc between ebx/edi.
// 3. Alt7/Alt8: reloaded layer pointers and separated state/member accesses.
//    These preserved the semantic call chain but regressed byte alignment; no
//    byte-close candidate resulted.
//
// Best overlay residual:
// - The current Alt5-style skeleton remains the most readable near miss.
// - Structural blockers are the original prologue stack reservation and the
//   dead word compare. The observed semantic shapes produce test-byte or extra
//   volatile spill code, not the original cmp word ptr [eax+0x56],0.
// - No mask proposal: residual bytes include opcode/prologue/register schedule
//   differences, not only relocation/import/call operands.
//
// Fallback checked:
// - OtRiver_TickRaftAnimation @ 0x00426ad0, size 0x95 already has a close
//   semantic candidate in river_raft_animation.cpp. Raw diff was 48/149 for
//   the existing candidate; the remaining drift is mostly first StretchDIBits
//   argument scheduling and import/call operand bytes. A direct-call variant
//   worsened to 141/149 and was removed.
