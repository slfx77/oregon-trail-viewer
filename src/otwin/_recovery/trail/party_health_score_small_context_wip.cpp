// Small-TU source-shaping probe for OtComputePartyHealthScore @ 0x00419560.
//
// The larger party_health_score_80pct_probe.cpp file perturbs VC4 register
// allocation for the original Alt1 body.  Keep the old four-method context
// available as a readable no-ASM candidate.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct PartyHealthScoreSmallContext_00419560 {
    char reserved_00[0x9a];
    short health_penalty_a;
    short health_penalty_b;
    short wagon_wheels;
    short wagon_axles;
    short wagon_tongues;
    short food_from_plants;
    short food_from_hunting;

    short ComputeScoreAlt1() const;
    short ComputeScoreAlt2() const;
    short ComputeScoreAlt3() const;
    int ComputeScoreAlt4() const;
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

short PartyHealthScoreSmallContext_00419560::ComputeScoreAlt1() const
{
    register short scale = 20;
    short score = health_penalty_b;
    score = static_cast<short>(score / scale);

    short term = wagon_wheels;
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

short PartyHealthScoreSmallContext_00419560::ComputeScoreAlt2() const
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

short PartyHealthScoreSmallContext_00419560::ComputeScoreAlt3() const
{
    const short scale = 20;
    short score = static_cast<short>(health_penalty_b / scale);
    score = static_cast<short>(score + wagon_wheels * scale);
    score = static_cast<short>(score + (wagon_tongues + 10) * 25);
    score = static_cast<short>(score + wagon_axles * 35);
    score = static_cast<short>(health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + food_from_plants);
    score = static_cast<short>(score + food_from_hunting);
    return score;
}

int PartyHealthScoreSmallContext_00419560::ComputeScoreAlt4() const
{
    register short scale = 20;
    short score = health_penalty_b;
    score = static_cast<short>(score / scale);

    short term = wagon_wheels;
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
    return static_cast<short>(
        static_cast<short>(term + score * 2) +
        food_from_plants +
        food_from_hunting);
}

#pragma optimize("", on)
