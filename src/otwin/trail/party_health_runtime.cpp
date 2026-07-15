// Canonical product implementation for the aggregate party-health score.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct PartyHealthScoreState_00419560_80pct {
    char reserved_00[0x9a];
    short health_penalty_a;
    short health_penalty_b;
    short wagon_wheels;
    short wagon_axles;
    short wagon_tongues;
    short food_from_plants;
    short food_from_hunting;

    short OtComputePartyHealthScoreAlt1_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt2_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt3_00419560_80pct() const;
    int OtComputePartyHealthScoreAlt4_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt5_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt6_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt7_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt8_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt9_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt10_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt11_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt12_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt13_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt14_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt15_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt16_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt17_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt18_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt19_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt20_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt21_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt22_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt23_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt24_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt25_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt26_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt27_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt28_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt29_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt30_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt31_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt32_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt33_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt34_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt35_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt36_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt37_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt38_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt39_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt40_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt41_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt42_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt43_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt44_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt45_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt46_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt47_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt48_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt49_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt50_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt51_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt52_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt53_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt54_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt55_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt56_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt57_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt58_00419560_80pct() const;
};
#pragma pack(pop)

static __inline short OtHealthScoreAddTerm_00419560_80pct(
    short score,
    short term)
{
    return static_cast<short>(score + term);
}

static __inline short __fastcall OtHealthScoreAddTermFast_00419560_80pct(
    short score,
    short term)
{
    return static_cast<short>(score + term);
}

static __inline short __cdecl OtHealthScoreAddTermCdecl_00419560_80pct(
    short score,
    short term)
{
    return static_cast<short>(score + term);
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt45_00419560_80pct(
    const PartyHealthScoreState_00419560_80pct* state);
extern "C" short __fastcall OtComputePartyHealthScoreAlt46_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state);

#pragma optimize("s", off)
#pragma optimize("t", on)

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt1_00419560_80pct() const
{
    register short scale = 20;
    register short score = health_penalty_b;
    score = static_cast<short>(score / scale);

    register short term = wagon_wheels;
    term = static_cast<short>(term * scale);
    score = static_cast<short>(score + term);

    term = wagon_tongues;
    term = static_cast<short>(term + 10);
    term = static_cast<short>(term * 25);
    score = static_cast<short>(score + term);

    term = wagon_axles;
    term = static_cast<short>(term * 35);
    score = static_cast<short>(score + term);

    term = health_penalty_a;
    term = static_cast<short>(term * 3);
    score = static_cast<short>(term + score * 2);
    score = static_cast<short>(score + food_from_plants);
    score = static_cast<short>(score + food_from_hunting);
    return score;
}

// The original entry is a thiscall routine, while the promoted product caller
// uses a one-argument fastcall. Both ABIs carry the state pointer in ECX. The
// member context above and this canonical body intentionally remain in VC4's
// normal .text segment; a named code segment changes the compiler's register
// schedule for this arithmetic even though the C++ semantics are unchanged.
extern "C" short __fastcall OtComputePartyHealthScore_RealCpp(
    const PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    register short score = state->health_penalty_b;
    score = static_cast<short>(score / scale);

    register short term = state->wagon_wheels;
    term = static_cast<short>(term * scale);
    score = static_cast<short>(score + term);

    term = state->wagon_tongues;
    term = static_cast<short>(term + 10);
    term = static_cast<short>(term * 25);
    score = static_cast<short>(score + term);

    term = state->wagon_axles;
    term = static_cast<short>(term * 35);
    score = static_cast<short>(score + term);

    term = state->health_penalty_a;
    term = static_cast<short>(term * 3);
    score = static_cast<short>(term + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

#pragma optimize("", on)
