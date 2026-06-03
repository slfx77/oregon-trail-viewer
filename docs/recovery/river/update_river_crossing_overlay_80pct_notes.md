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
// 2026-06-02 agent-river-overlay pass:
// - Built with tools/otmatch/build-match-candidates.ps1 into
//   artifacts/otmatch/agent-river-overlay using LegacyMsvc C:\msdev,
//   /Od default optimization, and /O1 semantic optimization.
// - Re-measured the manifest WIP symbol
//   ?OtUpdateRiverCrossingOverlayAlt3_00427e80_RealCpp@RiverCrossingOverlayState_00427e80@@QAEXPAX0@Z
//   with diff-symbol-bytes.ps1 at OriginalRva 0x00027e80, Size 0x72:
//   93/114 raw byte differences. The first three bytes (sub esp,4) and
//   final argument offsets match, but the gate read is
//   mov ax,[eax+0x56] / stack spill / test byte ptr [esp+0x0e],0 instead
//   of the original cmp word ptr [eax+0x56],0. Layer-0 update code also
//   uses eax with an early mov ecx,esi rather than the original ecx-held
//   layer pointer followed by mov ecx,esi immediately before the backdrop
//   call.
// - Temporary source probes were built and then removed because none improved
//   the retained WIP candidate:
//   Alt6 if(empty gate compare) 113/114; Alt7 inline word compare 113/114
//   (right compare/body shape, but no stack slot so argument offsets and
//   epilogue drift); Alt8 inline word compare plus volatile local read 105/114
//   (stack slot exists, but compare is scheduled after saved-register pushes
//   and an extra dead stack test remains); Alt9 pointer-local reload 113/114;
//   Alt10/Alt11 inline-first stack-slot probes 113/114; Alt12 volatile gate
//   read without initial compare 94/114; Alt13 volatile init without later
//   read 107/114 and owner/dc register assignment drift.
// - No byte-identical or mask-only-valid candidate found. Legitimate masks
//   would cover only the global load and direct call operands after instruction
//   structure matches; the current residual still includes opcode, stack
//   layout, instruction order, and register-allocation differences.
//
// Fallback checked:
// - OtRiver_TickRaftAnimation @ 0x00426ad0, size 0x95 already has a close
//   semantic candidate in river_raft_animation.cpp. Raw diff was 48/149 for
//   the existing candidate; the remaining drift is mostly first StretchDIBits
//   argument scheduling and import/call operand bytes. A direct-call variant
//   worsened to 141/149 and was removed.
