// Isolated source-shaping probes for OtComputePartyHealthScore @ 0x00419560.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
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
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt1_00419560_80pct() const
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

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt2_00419560_80pct() const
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

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt3_00419560_80pct() const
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

int PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt4_00419560_80pct() const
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
