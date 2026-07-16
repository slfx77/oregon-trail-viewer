// Recovery history for OtRollHuntTargetSpawnChance @ 0x004128c0.
//
// Product closure on 2026-07-16:
// - Source: src/otwin/hunt/roll_hunt_target_spawn_chance.cpp
// - Symbol: _OtRollHuntTargetSpawnChance_004128c0_RealCpp@4
// - Object: src_otwin_hunt_roll_hunt_target_spawn_chance.obj
// - Size: 258 bytes (68 instructions), matching the original exactly after
//   six validated address-operand masks.
// - The clean source groups the probability and journey pointer in a small
//   semantic HuntSpawnChanceEvaluator object. VC4 inlines the constructor and
//   Roll method completely, preserving the original table-value load before
//   the next journey-state load without a volatile barrier.
// - Product-policy audit reports no volatile, register, ASM, entropy marker,
//   recovery include, or placeholder dependency in the full Product closure.
//
// The earlier volatile candidate below remains only as recovery history. It is
// not the credited manifest candidate.
//
// Closed candidate from the 2026-06-02 hunt lane:
// - _OtRollHuntTargetSpawnChanceAlt7_004128c0_RealCpp@4
// - Built with LegacyMsvc via tools\otmatch\build-match-candidates.ps1.
// - Raw residual: 20/258 bytes.
// - Raw diff offsets:
//   0x43, 0x44, 0x45, 0x46, 0x6d, 0x6e, 0x6f, 0x70,
//   0x7b, 0x7c, 0x7d, 0x7e, 0xab, 0xac, 0xcc, 0xcd,
//   0xce, 0xcf, 0xde, 0xdf.
// - Proposed manifest mask string:
//   67-70 109-112 123-126 171-174 204-207 222-225
//
// Mask legality:
// - 0x43-0x46: abs32 operand of `mov eax,[g_journeyState]`.
// - 0x6d-0x70: abs32 operand of `mov eax,[DAT_0043a094]`.
// - 0x7b-0x7e: abs32 operand of the second `mov eax,[g_journeyState]`.
// - 0xab-0xae: rel32 operand of the first direct OtRandomBelow call.
// - 0xcc-0xcf: abs32 operand of the money-check `mov eax,[g_journeyState]`.
// - 0xde-0xe1: rel32 operand of the second direct OtRandomBelow call.
// All opcodes, register selections, stack offsets, branch displacements,
// epilogues, and non-relocated immediates match the original disassembly.
//
// Source-shaping notes:
// - Alt7 replaces the prior Alt16 60/258 best. It uses a volatile read of
//   g_journeyState only after the probability table fetch, which prevents VC4
//   from hoisting the next journey-state load ahead of the table-value load.
// - Writing table_index_by_target[8] before [9] in source makes VC4 schedule
//   the original stack-store order: [esp+0x2c] = 9, then [esp+0x28] = 7.
// - Return-expression comparisons (`return OtRandomBelow(...) < limit`) are
//   needed for the original `cmp eax,reg; mov eax,1; jl ...` shape. Equivalent
//   explicit `if (roll < limit) return 1;` forms compile to `cmp reg,eax; jg`.
// - The special money path must be written as `if (money >= 400) { ... }`
//   followed by `return 0` so VC4 emits the original `jl` to the shared zero
//   epilogue before the scaled random roll.
//
// Historical non-closing characterization:
// - The no-barrier control candidate preserved the original target-index /
//   route-segment register roles in the remap arithmetic, but VC4 hoisted the
//   next g_journeyState load before the table-value load.
// - Adding an empty asm barrier forced the table-value load before the next
//   journey-state load, matching the original order, but it swapped the ECX/EDX
//   roles in the remap/distance setup and left a different table-value-5 tail.
// - Both forms are readable behavioral references, but neither is safe for
//   manifest promotion because the residual is real instruction-shape drift.
