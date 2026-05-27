// Isolated no-ASM candidate for OtComputePartyHealthScore @ 0x00419560.
// The larger probe TU perturbs VC4 register allocation for this body, so keep
// the byte-closed source shape in its own translation unit.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct PartyHealthScoreState_00419560_Isolated {
    char reserved_000[0x9a];
    short health_penalty_a;
    short health_penalty_b;
    short wagon_wheels;
    short wagon_axles;
    short wagon_tongues;
    short food_from_plants;
    short food_from_hunting;

    short OtComputePartyHealthScore_00419560_Isolated() const;
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

short PartyHealthScoreState_00419560_Isolated::
    OtComputePartyHealthScore_00419560_Isolated() const
{
    register short health_scale = 20;
    short score = health_penalty_b;
    score = static_cast<short>(score / health_scale);

    short supply_term = wagon_wheels;
    supply_term = static_cast<short>(supply_term * health_scale);
    score = static_cast<short>(score + supply_term);

    supply_term = wagon_tongues;
    supply_term = static_cast<short>(supply_term + 10);
    supply_term = static_cast<short>(supply_term * 25);
    score = static_cast<short>(score + supply_term);

    supply_term = wagon_axles;
    supply_term = static_cast<short>(supply_term * 35);
    score = static_cast<short>(score + supply_term);

    supply_term = health_penalty_a;
    supply_term = static_cast<short>(supply_term * 3);
    score = static_cast<short>(supply_term + score * 2);
    score = static_cast<short>(score + food_from_plants);
    score = static_cast<short>(score + food_from_hunting);
    return score;
}

#pragma optimize("", on)
