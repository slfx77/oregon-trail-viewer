// Notes-only dossier for OtComputePartyHealthScore @ original RVA 0x00419560.
//
// Manifest row, as of the 2026-06-02 closure:
// - Symbol: OtComputePartyHealthScore
// - Original RVA: 0x00019560
// - Size: 0x5d
// - Accepted candidate:
//   ?OtComputePartyHealthScoreAlt1_00419560_80pct@
//   PartyHealthScoreState_00419560_80pct@@QBEFXZ in
//   src/otwin/_recovery/trail/party_health_score_80pct_probe.cpp
// - Mask: none. The selected candidate is byte-identical for the full
//   0x5d-byte original range.
//
// Semantic behavior:
//   score = health_penalty_b / 20;
//   score += wagon_wheels * 20;
//   score += (wagon_tongues + 10) * 25;
//   score += wagon_axles * 35;
//   score = health_penalty_a * 3 + score * 2;
//   score += food_from_plants;
//   score += food_from_hunting;
//
// Original code shape:
// - ECX is the journey-state pointer.
// - AX holds the subtotal from the initial load/divide through the final return.
// - SI is saved, loaded with 20, and used only for the divisor/wagon-wheel scale.
// - DX is the product scratch for +0x9e, +0xa2, +0xa0, then +0x9a.
// - ESI is restored immediately after the +0xa0 term, before the +0x9a term.
// - There are no calls/imports/relocations in this function.
//
// Focused source-shaping attempts temporarily tested in
// party_health_score_80pct_probe.cpp, then removed so the brittle hardcoded
// CRT write_char row stays clean without a manifest re-anchor:
// - Alt5: direct one-accumulator expression with register scale. Same bad VC4
//   shape as the earlier probes: VC4 hoists +0xa2, saves EDI, and uses SI as
//   the subtotal. Diff: 76 / 93 bytes.
// - Alt6: volatile state reads to anchor load order. Best current candidate.
//   It matches the opening sequence through the +0x9e multiply, then diverges
//   when VC4 materializes subtotal in SI with lea esi,[edx+eax]. Diff: 40 / 93
//   bytes over the target-sized prefix; candidate body is 0x60 bytes.
// - Alt7: register term scratch. Same bad VC4 shape as Alt5. Diff: 76 / 93
//   bytes.
//
// 2026-06-02 closure:
// - Current full-build alt scan found Alt1 at candidate RVA 0x00059150 with
//   DiffCount 0 against the 0x5d-byte original body.
// - Manifest now points directly at Alt1. The old @OtComputePartyHealthScore_RealCpp@4
//   row remains a useful shared scorer, but it is not the byte-match body for
//   this original function.
//
// Earlier best candidate symbol:
//   ?OtComputePartyHealthScoreAlt6_00419560_80pct@
//   PartyHealthScoreState_00419560_80pct@@QBEFXZ
//
// Alt6 source body tested:
//   register short scale = 20;
//   const volatile PartyHealthScoreState_00419560_80pct* state = this;
//   short score = state->health_penalty_b;
//   short term;
//   score = static_cast<short>(score / scale);
//   term = state->wagon_wheels;
//   score = static_cast<short>(score + term * scale);
//   term = state->wagon_tongues;
//   term = static_cast<short>(term + 10);
//   score = static_cast<short>(score + term * 25);
//   term = state->wagon_axles;
//   score = static_cast<short>(score + term * 35);
//   term = state->health_penalty_a;
//   score = static_cast<short>(term * 3 + score * 2);
//   score = static_cast<short>(score + state->food_from_plants);
//   score = static_cast<short>(score + state->food_from_hunting);
//   return score;
//
// Hard residual for Alt6:
// - 0x1c-0x1e: original add ax,dx; candidate lea esi,[edx+eax].
// - 0x21, 0x27-0x2c, 0x30, 0x33, 0x3a, 0x3e-0x43:
//   AX vs DX/SI accumulator and term-register drift through the +0xa2/+0xa0
//   terms.
// - 0x46-0x5c: candidate delays pop esi, loads +0xa4 early, and combines into
//   AX after computing the doubled subtotal in EDX.
//
// Mask conclusion:
// - No mask ranges are justified for Alt6. The function has no import loads,
//   direct calls, or relocation-bearing addresses. All residual differences are
//   opcode/register/lifetime/scheduling differences and must remain unmasked.
