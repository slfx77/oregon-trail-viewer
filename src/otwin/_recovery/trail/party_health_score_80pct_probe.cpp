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

#if defined(OTWIN_ENABLE_STAGED_PARTY_HEALTH_ALT1)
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
#endif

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

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt5_00419560_80pct() const
{
    short divisor = 20;
    short score = static_cast<short>(health_penalty_b / divisor);

    {
        short term = wagon_wheels;
        term = static_cast<short>(term * divisor);
        score = static_cast<short>(score + term);
    }
    {
        short term = wagon_tongues;
        term = static_cast<short>(term + 10);
        term = static_cast<short>(term * 25);
        score = static_cast<short>(score + term);
    }
    {
        short term = wagon_axles;
        term = static_cast<short>(term * 35);
        score = static_cast<short>(score + term);
    }

    {
        short term = health_penalty_a;
        term = static_cast<short>(term * 3);
        score = static_cast<short>(term + score * 2);
    }

    score = static_cast<short>(score + food_from_plants);
    score = static_cast<short>(score + food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt6_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;
    short term;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
    score = static_cast<short>(score + term * scale);
    term = state->wagon_tongues;
    term = static_cast<short>(term + 10);
    score = static_cast<short>(score + term * 25);
    term = state->wagon_axles;
    score = static_cast<short>(score + term * 35);
    term = state->health_penalty_a;
    score = static_cast<short>(term * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt7_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt8_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    register short score = state->health_penalty_b;
    register short term;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
    score = static_cast<short>(score + term * scale);
    term = state->wagon_tongues;
    term = static_cast<short>(term + 10);
    score = static_cast<short>(score + term * 25);
    term = state->wagon_axles;
    score = static_cast<short>(score + term * 35);
    term = state->health_penalty_a;
    score = static_cast<short>(term * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt9_00419560_80pct() const
{
    register short scale = 20;
    const volatile short* fields =
        reinterpret_cast<const volatile short*>(
            reinterpret_cast<const volatile char*>(this) + 0x9a);
    short score = fields[1];
    short term;

    score = static_cast<short>(score / scale);
    term = fields[2];
    score = static_cast<short>(score + term * scale);
    term = fields[4];
    term = static_cast<short>(term + 10);
    score = static_cast<short>(score + term * 25);
    term = fields[3];
    score = static_cast<short>(score + term * 35);
    term = fields[0];
    score = static_cast<short>(term * 3 + score * 2);
    score = static_cast<short>(score + fields[5]);
    score = static_cast<short>(score + fields[6]);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt10_00419560_80pct() const
{
    register short scale = 20;
    const volatile short* fields =
        reinterpret_cast<const volatile short*>(
            reinterpret_cast<const volatile char*>(this) + 0x9a);
    short score = fields[1];

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + fields[2] * scale);
    score = static_cast<short>(score + (fields[4] + 10) * 25);
    score = static_cast<short>(score + fields[3] * 35);
    score = static_cast<short>(fields[0] * 3 + score * 2);
    score = static_cast<short>(score + fields[5]);
    score = static_cast<short>(score + fields[6]);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt11_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    register short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt12_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score /= scale;
    score += static_cast<short>(state->wagon_wheels * scale);
    score += static_cast<short>((state->wagon_tongues + 10) * 25);
    score += static_cast<short>(state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score += state->food_from_plants;
    score += state->food_from_hunting;
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt13_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    {
        short term = state->wagon_wheels;
        term = static_cast<short>(term * scale);
        score = static_cast<short>(score + term);
    }
    {
        short term = state->wagon_tongues;
        term = static_cast<short>(term + 10);
        term = static_cast<short>(term * 25);
        score = static_cast<short>(score + term);
    }
    {
        short term = state->wagon_axles;
        term = static_cast<short>(term * 35);
        score = static_cast<short>(score + term);
    }
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt14_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    {
        short term = state->wagon_wheels;
        term = static_cast<short>(term * scale);
        score += term;
    }
    {
        short term = state->wagon_tongues;
        term = static_cast<short>(term + 10);
        term = static_cast<short>(term * 25);
        score += term;
    }
    {
        short term = state->wagon_axles;
        term = static_cast<short>(term * 35);
        score += term;
    }
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score += state->food_from_plants;
    score += state->food_from_hunting;
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt15_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(
        score + static_cast<short>(state->wagon_wheels * scale));
    score = static_cast<short>(
        score + static_cast<short>((state->wagon_tongues + 10) * 25));
    score = static_cast<short>(
        score + static_cast<short>(state->wagon_axles * 35));
    score = static_cast<short>(
        static_cast<short>(state->health_penalty_a * 3) +
        static_cast<short>(score * 2));
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt16_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    int score = state->health_penalty_b;

    score = static_cast<short>(static_cast<short>(score) / scale);
    score = static_cast<short>(
        static_cast<short>(score) +
        static_cast<short>(state->wagon_wheels * scale));
    score = static_cast<short>(
        static_cast<short>(score) +
        static_cast<short>((state->wagon_tongues + 10) * 25));
    score = static_cast<short>(
        static_cast<short>(score) +
        static_cast<short>(state->wagon_axles * 35));
    score = static_cast<short>(
        static_cast<short>(state->health_penalty_a * 3) +
        static_cast<short>(static_cast<short>(score) * 2));
    score = static_cast<short>(
        static_cast<short>(score) + state->food_from_plants);
    score = static_cast<short>(
        static_cast<short>(score) + state->food_from_hunting);
    return static_cast<short>(score);
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt17_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(score * 2 + state->health_penalty_a * 3);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt18_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(
        static_cast<short>(state->wagon_wheels * scale) + score);
    score = static_cast<short>(
        static_cast<short>((state->wagon_tongues + 10) * 25) + score);
    score = static_cast<short>(
        static_cast<short>(state->wagon_axles * 35) + score);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt19_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(
        (short)(state->wagon_wheels * scale) + score);
    score = static_cast<short>(
        (short)((state->wagon_tongues + 10) * 25) + score);
    score = static_cast<short>(
        (short)(state->wagon_axles * 35) + score);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt20_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + (short)(state->wagon_wheels * scale));
    score = static_cast<short>(
        score + (short)((state->wagon_tongues + 10) * 25));
    score = static_cast<short>(score + (short)(state->wagon_axles * 35));
    score = static_cast<short>(
        (short)(state->health_penalty_a * 3) + (short)(score * 2));
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

#pragma optimize("", on)
short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt21_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

#pragma optimize("s", on)
short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt22_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}
#pragma optimize("s", off)

#pragma optimize("t", off)
short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt23_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}
#pragma optimize("t", on)

#pragma optimize("a", on)
short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt24_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}
#pragma optimize("a", off)

#pragma optimize("a", off)
short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt25_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}
#pragma optimize("a", off)

#pragma optimize("g", off)
short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt26_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}
#pragma optimize("g", on)

#pragma optimize("s", off)
#pragma optimize("t", on)

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt27_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short subtotal = static_cast<short>(
        static_cast<short>(
            static_cast<short>(state->health_penalty_b / scale) +
            static_cast<short>(state->wagon_wheels * scale)) +
        static_cast<short>((state->wagon_tongues + 10) * 25));

    subtotal = static_cast<short>(
        subtotal + static_cast<short>(state->wagon_axles * 35));

    return static_cast<short>(
        static_cast<short>(
            static_cast<short>(state->health_penalty_a * 3 + subtotal * 2) +
            state->food_from_plants) +
        state->food_from_hunting);
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt28_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;

    return static_cast<short>(
        static_cast<short>(
            static_cast<short>(
                state->health_penalty_a * 3 +
                static_cast<short>(
                    static_cast<short>(
                        static_cast<short>(
                            static_cast<short>(
                                static_cast<short>(
                                    state->health_penalty_b / scale) +
                                static_cast<short>(
                                    state->wagon_wheels * scale)) +
                            static_cast<short>(
                                (state->wagon_tongues + 10) * 25)) +
                        static_cast<short>(state->wagon_axles * 35)) *
                    2)) +
            state->food_from_plants) +
        state->food_from_hunting);
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt29_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short subtotal = static_cast<short>(state->health_penalty_b / scale);

    subtotal = static_cast<short>(
        static_cast<short>(state->wagon_wheels * scale) + subtotal);
    subtotal = static_cast<short>(
        static_cast<short>((state->wagon_tongues + 10) * 25) + subtotal);
    subtotal = static_cast<short>(
        static_cast<short>(state->wagon_axles * 35) + subtotal);

    return static_cast<short>(
        static_cast<short>(
            state->health_penalty_a * 3 + subtotal * 2) +
        static_cast<short>(
            state->food_from_plants + state->food_from_hunting));
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt30_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short subtotal = static_cast<short>(
        static_cast<short>(state->health_penalty_b / scale) +
        static_cast<short>(state->wagon_wheels * scale));

    subtotal = static_cast<short>(
        subtotal +
        static_cast<short>(
            static_cast<short>((state->wagon_tongues + 10) * 25) +
            static_cast<short>(state->wagon_axles * 35)));

    return static_cast<short>(
        static_cast<short>(
            state->health_penalty_a * 3 + subtotal * 2) +
        static_cast<short>(
            state->food_from_plants + state->food_from_hunting));
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt31_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;
    short wheels;
    short tongues;
    short axles;
    short health;

    score = static_cast<short>(score / scale);
    wheels = state->wagon_wheels;
    score = static_cast<short>(score + wheels * scale);
    tongues = state->wagon_tongues;
    score = static_cast<short>(score + (tongues + 10) * 25);
    axles = state->wagon_axles;
    score = static_cast<short>(score + axles * 35);
    health = state->health_penalty_a;
    score = static_cast<short>(health * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt32_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    {
        short wheels = state->wagon_wheels;
        score = static_cast<short>(score + wheels * scale);
    }
    {
        short tongues = state->wagon_tongues;
        score = static_cast<short>(score + (tongues + 10) * 25);
    }
    {
        short axles = state->wagon_axles;
        score = static_cast<short>(score + axles * 35);
    }
    {
        short health = state->health_penalty_a;
        score = static_cast<short>(health * 3 + score * 2);
    }
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt33_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score;

    score = static_cast<short>(state->health_penalty_b / scale);
    {
        short wheels = state->wagon_wheels;
        score = static_cast<short>(score + wheels * scale);
    }
    {
        short tongues = state->wagon_tongues;
        score = static_cast<short>(score + (tongues + 10) * 25);
    }
    {
        short axles = state->wagon_axles;
        score = static_cast<short>(score + axles * 35);
    }
    {
        short health = state->health_penalty_a;
        score = static_cast<short>(health * 3 + score * 2);
    }
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt34_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;
    short wheels = state->wagon_wheels;
    short tongues = state->wagon_tongues;
    short axles = state->wagon_axles;
    short health = state->health_penalty_a;

    score = static_cast<short>(score / scale);
    wheels = static_cast<short>(wheels * scale);
    score = static_cast<short>(score + wheels);
    tongues = static_cast<short>(tongues + 10);
    tongues = static_cast<short>(tongues * 25);
    score = static_cast<short>(score + tongues);
    axles = static_cast<short>(axles * 35);
    score = static_cast<short>(score + axles);
    health = static_cast<short>(health * 3);
    score = static_cast<short>(health + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt35_00419560_80pct() const
{
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;
    register short scale = 20;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt36_00419560_80pct() const
{
    short score =
        reinterpret_cast<const volatile PartyHealthScoreState_00419560_80pct*>(
            this)->health_penalty_b;
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt37_00419560_80pct() const
{
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    register short score = state->health_penalty_b;
    register short scale = 20;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt38_00419560_80pct() const
{
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;
    short scale = 20;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt39_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(
        score - static_cast<short>(-(state->wagon_wheels * scale)));
    score = static_cast<short>(
        score - static_cast<short>(-((state->wagon_tongues + 10) * 25)));
    score = static_cast<short>(
        score - static_cast<short>(-(state->wagon_axles * 35)));
    score = static_cast<short>(
        score * 2 -
        static_cast<short>(-(state->health_penalty_a * 3)));
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt40_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score -= static_cast<short>(-(state->wagon_wheels * scale));
    score -= static_cast<short>(-((state->wagon_tongues + 10) * 25));
    score -= static_cast<short>(-(state->wagon_axles * 35));
    score = static_cast<short>(
        score * 2 -
        static_cast<short>(-(state->health_penalty_a * 3)));
    score += state->food_from_plants;
    score += state->food_from_hunting;
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt41_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score * 1 + state->wagon_wheels * scale);
    score = static_cast<short>(
        score * 1 + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score * 1 + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt42_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = OtHealthScoreAddTerm_00419560_80pct(
        score,
        static_cast<short>(state->wagon_wheels * scale));
    score = OtHealthScoreAddTerm_00419560_80pct(
        score,
        static_cast<short>((state->wagon_tongues + 10) * 25));
    score = OtHealthScoreAddTerm_00419560_80pct(
        score,
        static_cast<short>(state->wagon_axles * 35));
    score = OtHealthScoreAddTerm_00419560_80pct(
        static_cast<short>(score * 2),
        static_cast<short>(state->health_penalty_a * 3));
    score = OtHealthScoreAddTerm_00419560_80pct(
        score,
        state->food_from_plants);
    score = OtHealthScoreAddTerm_00419560_80pct(
        score,
        state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt43_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>((score << 0) + state->wagon_wheels * scale);
    score = static_cast<short>(
        (score << 0) + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>((score << 0) + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt44_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(
        (score | 0) + state->wagon_wheels * scale);
    score = static_cast<short>(
        (score | 0) + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>((score | 0) + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt45_00419560_80pct(
    const PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt46_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt47_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = OtHealthScoreAddTermFast_00419560_80pct(
        score,
        static_cast<short>(state->wagon_wheels * scale));
    score = OtHealthScoreAddTermFast_00419560_80pct(
        score,
        static_cast<short>((state->wagon_tongues + 10) * 25));
    score = OtHealthScoreAddTermFast_00419560_80pct(
        score,
        static_cast<short>(state->wagon_axles * 35));
    score = OtHealthScoreAddTermFast_00419560_80pct(
        static_cast<short>(score * 2),
        static_cast<short>(state->health_penalty_a * 3));
    score = OtHealthScoreAddTermFast_00419560_80pct(
        score,
        state->food_from_plants);
    score = OtHealthScoreAddTermFast_00419560_80pct(
        score,
        state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt48_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = OtHealthScoreAddTermCdecl_00419560_80pct(
        score,
        static_cast<short>(state->wagon_wheels * scale));
    score = OtHealthScoreAddTermCdecl_00419560_80pct(
        score,
        static_cast<short>((state->wagon_tongues + 10) * 25));
    score = OtHealthScoreAddTermCdecl_00419560_80pct(
        score,
        static_cast<short>(state->wagon_axles * 35));
    score = OtHealthScoreAddTermCdecl_00419560_80pct(
        static_cast<short>(score * 2),
        static_cast<short>(state->health_penalty_a * 3));
    score = OtHealthScoreAddTermCdecl_00419560_80pct(
        score,
        state->food_from_plants);
    score = OtHealthScoreAddTermCdecl_00419560_80pct(
        score,
        state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt49_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    int score = state->health_penalty_b;
    short term;

    score = static_cast<short>(static_cast<short>(score) / scale);
    term = state->wagon_wheels;
    term = static_cast<short>(term * scale);
    score = static_cast<short>(static_cast<short>(score) + term);
    term = state->wagon_tongues;
    term = static_cast<short>(term + 10);
    term = static_cast<short>(term * 25);
    score = static_cast<short>(static_cast<short>(score) + term);
    term = state->wagon_axles;
    term = static_cast<short>(term * 35);
    score = static_cast<short>(static_cast<short>(score) + term);
    term = state->health_penalty_a;
    term = static_cast<short>(term * 3);
    score = static_cast<short>(
        term + static_cast<short>(static_cast<short>(score) * 2));
    score = static_cast<short>(
        static_cast<short>(score) + state->food_from_plants);
    score = static_cast<short>(
        static_cast<short>(score) + state->food_from_hunting);
    return static_cast<short>(score);
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt50_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    int score = state->health_penalty_b;
    short term;

    score = static_cast<short>(static_cast<short>(score) / scale);
    score = static_cast<short>(static_cast<short>(score) + 0);
    term = state->wagon_wheels;
    term = static_cast<short>(term * scale);
    score = static_cast<short>(static_cast<short>(score) + term);
    term = state->wagon_tongues;
    term = static_cast<short>(term + 10);
    term = static_cast<short>(term * 25);
    score = static_cast<short>(static_cast<short>(score) + term);
    term = state->wagon_axles;
    term = static_cast<short>(term * 35);
    score = static_cast<short>(static_cast<short>(score) + term);
    term = state->health_penalty_a;
    term = static_cast<short>(term * 3);
    score = static_cast<short>(
        term + static_cast<short>(static_cast<short>(score) * 2));
    score = static_cast<short>(
        static_cast<short>(score) + state->food_from_plants);
    score = static_cast<short>(
        static_cast<short>(score) + state->food_from_hunting);
    return static_cast<short>(score);
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt51_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + 0);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt52_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;
    short& acc = score;

    acc = static_cast<short>(acc / scale);
    acc = static_cast<short>(acc + state->wagon_wheels * scale);
    acc = static_cast<short>(acc + (state->wagon_tongues + 10) * 25);
    acc = static_cast<short>(acc + state->wagon_axles * 35);
    acc = static_cast<short>(state->health_penalty_a * 3 + acc * 2);
    acc = static_cast<short>(acc + state->food_from_plants);
    acc = static_cast<short>(acc + state->food_from_hunting);
    return acc;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt53_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;
    short& acc = score;
    short term;

    acc = static_cast<short>(acc / scale);
    term = state->wagon_wheels;
    term = static_cast<short>(term * scale);
    acc = static_cast<short>(acc + term);
    term = state->wagon_tongues;
    term = static_cast<short>(term + 10);
    term = static_cast<short>(term * 25);
    acc = static_cast<short>(acc + term);
    term = state->wagon_axles;
    term = static_cast<short>(term * 35);
    acc = static_cast<short>(acc + term);
    term = state->health_penalty_a;
    term = static_cast<short>(term * 3);
    acc = static_cast<short>(term + acc * 2);
    acc = static_cast<short>(acc + state->food_from_plants);
    acc = static_cast<short>(acc + state->food_from_hunting);
    return acc;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt54_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;
    short term;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
    score = static_cast<short>(
        score + (term = static_cast<short>(term * scale)));
    term = state->wagon_tongues;
    term = static_cast<short>(term + 10);
    score = static_cast<short>(
        score + (term = static_cast<short>(term * 25)));
    term = state->wagon_axles;
    score = static_cast<short>(
        score + (term = static_cast<short>(term * 35)));
    term = state->health_penalty_a;
    score = static_cast<short>(
        (term = static_cast<short>(term * 3)) + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt55_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
after_divide_00419560:
    score = static_cast<short>(score + state->wagon_wheels * scale);
after_wheels_00419560:
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
after_tongues_00419560:
    score = static_cast<short>(score + state->wagon_axles * 35);
after_axles_00419560:
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
after_health_00419560:
    score = static_cast<short>(score + state->food_from_plants);
after_plants_00419560:
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt56_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    goto add_wheels_00419560;
add_wheels_00419560:
    score = static_cast<short>(score + state->wagon_wheels * scale);
    goto add_tongues_00419560;
add_tongues_00419560:
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    goto add_axles_00419560;
add_axles_00419560:
    score = static_cast<short>(score + state->wagon_axles * 35);
    goto add_health_00419560;
add_health_00419560:
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    goto add_plants_00419560;
add_plants_00419560:
    score = static_cast<short>(score + state->food_from_plants);
    goto add_hunting_00419560;
add_hunting_00419560:
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt57_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    short score = state->health_penalty_b;
    short term;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
    term = static_cast<short>(term * scale);
    score += term;
    term = state->wagon_tongues;
    term += 10;
    term = static_cast<short>(term * 25);
    score += term;
    term = state->wagon_axles;
    term = static_cast<short>(term * 35);
    score += term;
    term = state->health_penalty_a;
    term = static_cast<short>(term * 3);
    score = static_cast<short>(term + score * 2);
    score += state->food_from_plants;
    score += state->food_from_hunting;
    return score;
}

short PartyHealthScoreState_00419560_80pct::
    OtComputePartyHealthScoreAlt58_00419560_80pct() const
{
    register short scale = 20;
    const volatile PartyHealthScoreState_00419560_80pct* state = this;
    register short score = state->health_penalty_b;
    short term;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
    term = static_cast<short>(term * scale);
    score += term;
    term = state->wagon_tongues;
    term += 10;
    term = static_cast<short>(term * 25);
    score += term;
    term = state->wagon_axles;
    term = static_cast<short>(term * 35);
    score += term;
    term = state->health_penalty_a;
    term = static_cast<short>(term * 3);
    score = static_cast<short>(term + score * 2);
    score += state->food_from_plants;
    score += state->food_from_hunting;
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt57_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;
    short term;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
    term = static_cast<short>(term * scale);
    score += term;
    term = state->wagon_tongues;
    term += 10;
    term = static_cast<short>(term * 25);
    score += term;
    term = state->wagon_axles;
    term = static_cast<short>(term * 35);
    score += term;
    term = state->health_penalty_a;
    term = static_cast<short>(term * 3);
    score = static_cast<short>(term + score * 2);
    score += state->food_from_plants;
    score += state->food_from_hunting;
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt58_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    register short score = state->health_penalty_b;
    short term;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
    term = static_cast<short>(term * scale);
    score += term;
    term = state->wagon_tongues;
    term += 10;
    term = static_cast<short>(term * 25);
    score += term;
    term = state->wagon_axles;
    term = static_cast<short>(term * 35);
    score += term;
    term = state->health_penalty_a;
    term = static_cast<short>(term * 3);
    score = static_cast<short>(term + score * 2);
    score += state->food_from_plants;
    score += state->food_from_hunting;
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt59_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;
    register short term;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
    term = static_cast<short>(term * scale);
    score += term;
    term = state->wagon_tongues;
    term += 10;
    term = static_cast<short>(term * 25);
    score += term;
    term = state->wagon_axles;
    term = static_cast<short>(term * 35);
    score += term;
    term = state->health_penalty_a;
    term = static_cast<short>(term * 3);
    score = static_cast<short>(term + score * 2);
    score += state->food_from_plants;
    score += state->food_from_hunting;
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt60_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;
    short term = state->wagon_wheels;

    score = static_cast<short>(score / scale);
    term = static_cast<short>(term * scale);
    score += term;
    term = state->wagon_tongues;
    term = static_cast<short>(term + 10);
    term = static_cast<short>(term * 25);
    score += term;
    term = state->wagon_axles;
    term = static_cast<short>(term * 35);
    score += term;
    term = state->health_penalty_a;
    term = static_cast<short>(term * 3);
    score = static_cast<short>(term + score * 2);
    score += state->food_from_plants;
    score += state->food_from_hunting;
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt61_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;
    short term;

    score = static_cast<short>(score / scale);
    term = static_cast<short>(state->wagon_wheels * scale);
    score = static_cast<short>(score + term);
    term = static_cast<short>((state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + term);
    term = static_cast<short>(state->wagon_axles * 35);
    score = static_cast<short>(score + term);
    term = static_cast<short>(state->health_penalty_a * 3);
    score = static_cast<short>(term + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt62_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;
    short term;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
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
    score = static_cast<short>(score * 2 + term);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt63_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;
    short term;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
    score = static_cast<short>(score + static_cast<short>(term * scale));
    term = state->wagon_tongues;
    score = static_cast<short>(
        score + static_cast<short>(static_cast<short>(term + 10) * 25));
    term = state->wagon_axles;
    score = static_cast<short>(score + static_cast<short>(term * 35));
    term = state->health_penalty_a;
    score = static_cast<short>(
        static_cast<short>(term * 3) + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt64_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;

    return static_cast<short>(
        static_cast<short>(
            static_cast<short>(state->health_penalty_a * 3) +
            static_cast<short>(
                static_cast<short>(
                    static_cast<short>(
                        static_cast<short>(
                            static_cast<short>(
                                state->health_penalty_b / scale) +
                            static_cast<short>(
                                state->wagon_wheels * scale)) +
                        static_cast<short>(
                            (state->wagon_tongues + 10) * 25)) +
                    static_cast<short>(state->wagon_axles * 35)) *
                2)) +
        state->food_from_plants +
        state->food_from_hunting);
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt65_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;

    return static_cast<short>(
        static_cast<short>(
            state->health_penalty_a * 3 +
            static_cast<short>(
                static_cast<short>(
                    static_cast<short>(
                        static_cast<short>(
                            state->health_penalty_b / scale +
                            state->wagon_wheels * scale) +
                        (state->wagon_tongues + 10) * 25) +
                    state->wagon_axles * 35) *
                2)) +
        state->food_from_plants +
        state->food_from_hunting);
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt66_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = static_cast<short>(
        static_cast<short>(
            state->health_penalty_b / scale +
            state->wagon_wheels * scale) +
        static_cast<short>((state->wagon_tongues + 10) * 25));

    score = static_cast<short>(score + state->wagon_axles * 35);
    return static_cast<short>(
        static_cast<short>(
            state->health_penalty_a * 3 + score * 2) +
        state->food_from_plants +
        state->food_from_hunting);
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt67_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = static_cast<short>(
        static_cast<short>(
            static_cast<short>(state->health_penalty_b / scale) +
            static_cast<short>(state->wagon_wheels * scale)) +
        static_cast<short>((state->wagon_tongues + 10) * 25));

    score = static_cast<short>(
        score + static_cast<short>(state->wagon_axles * 35));
    return static_cast<short>(
        static_cast<short>(
            static_cast<short>(state->health_penalty_a * 3) +
            static_cast<short>(score * 2)) +
        state->food_from_plants +
        state->food_from_hunting);
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt68_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short base = state->health_penalty_b;
    short term = state->wagon_wheels;
    short score;

    score = static_cast<short>(base / scale);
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

extern "C" short __fastcall OtComputePartyHealthScoreAlt69_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score0 = state->health_penalty_b;
    short term1 = state->wagon_wheels;
    short score1;
    short term2;
    short score2;
    short term3;
    short score3;
    short term4;

    score0 = static_cast<short>(score0 / scale);
    term1 = static_cast<short>(term1 * scale);
    score1 = static_cast<short>(score0 + term1);

    term2 = state->wagon_tongues;
    term2 = static_cast<short>(term2 + 10);
    term2 = static_cast<short>(term2 * 25);
    score2 = static_cast<short>(score1 + term2);

    term3 = state->wagon_axles;
    term3 = static_cast<short>(term3 * 35);
    score3 = static_cast<short>(score2 + term3);

    term4 = state->health_penalty_a;
    term4 = static_cast<short>(term4 * 3);
    score3 = static_cast<short>(term4 + score3 * 2);
    score3 = static_cast<short>(score3 + state->food_from_plants);
    score3 = static_cast<short>(score3 + state->food_from_hunting);
    return score3;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt70_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score0 = state->health_penalty_b;
    short score1;
    short score2;
    short score3;

    score0 = static_cast<short>(score0 / scale);
    score1 = static_cast<short>(
        score0 + static_cast<short>(state->wagon_wheels * scale));
    score2 = static_cast<short>(
        score1 + static_cast<short>((state->wagon_tongues + 10) * 25));
    score3 = static_cast<short>(
        score2 + static_cast<short>(state->wagon_axles * 35));
    score3 = static_cast<short>(state->health_penalty_a * 3 + score3 * 2);
    score3 = static_cast<short>(score3 + state->food_from_plants);
    score3 = static_cast<short>(score3 + state->food_from_hunting);
    return score3;
}

extern "C" int __fastcall OtComputePartyHealthScoreAlt71_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt72_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    register short score = state->health_penalty_b;
    register short term;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
    term = static_cast<short>(term * scale);
    score += term;
    term = state->wagon_tongues;
    term += 10;
    term = static_cast<short>(term * 25);
    score += term;
    term = state->wagon_axles;
    term = static_cast<short>(term * 35);
    score += term;
    term = state->health_penalty_a;
    term = static_cast<short>(term * 3);
    score = static_cast<short>(term + score * 2);
    score += state->food_from_plants;
    score += state->food_from_hunting;
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt73_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;
    short term;

    score = static_cast<short>(score / scale);

    term = state->wagon_wheels;
    term = static_cast<short>(term * scale);
    score = static_cast<short>(score + term);

    term = static_cast<short>(state->wagon_tongues + (term - term));
    term = static_cast<short>(term + 10);
    term = static_cast<short>(term * 25);
    score = static_cast<short>(score + term);

    term = static_cast<short>(state->wagon_axles + (term - term));
    term = static_cast<short>(term * 35);
    score = static_cast<short>(score + term);

    term = static_cast<short>(state->health_penalty_a + (term - term));
    term = static_cast<short>(term * 3);
    score = static_cast<short>(term + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

#pragma optimize("g", off)
extern "C" short __fastcall OtComputePartyHealthScoreAlt74_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}
#pragma optimize("g", on)

#pragma optimize("s", on)
extern "C" short __fastcall OtComputePartyHealthScoreAlt75_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}
#pragma optimize("s", off)

#pragma optimize("t", off)
extern "C" short __fastcall OtComputePartyHealthScoreAlt76_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}
#pragma optimize("t", on)

#pragma optimize("s", on)
#pragma optimize("t", off)
extern "C" short __fastcall OtComputePartyHealthScoreAlt77_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}
#pragma optimize("s", off)
#pragma optimize("t", on)

#pragma optimize("", off)
extern "C" short __fastcall OtComputePartyHealthScoreAlt78_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}
#pragma optimize("s", off)
#pragma optimize("t", on)

#pragma optimize("", on)
#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" short __fastcall OtComputePartyHealthScoreAlt79_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(
        static_cast<unsigned short>(score) +
        static_cast<unsigned short>(state->wagon_wheels * scale));
    score = static_cast<short>(
        static_cast<unsigned short>(score) +
        static_cast<unsigned short>((state->wagon_tongues + 10) * 25));
    score = static_cast<short>(
        static_cast<unsigned short>(score) +
        static_cast<unsigned short>(state->wagon_axles * 35));
    score = static_cast<short>(
        static_cast<unsigned short>(state->health_penalty_a * 3) +
        static_cast<unsigned short>(score * 2));
    score = static_cast<short>(
        static_cast<unsigned short>(score) +
        static_cast<unsigned short>(state->food_from_plants));
    score = static_cast<short>(
        static_cast<unsigned short>(score) +
        static_cast<unsigned short>(state->food_from_hunting));
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt80_00419560_80pct(
    const volatile short* fields)
{
    register short scale = 20;
    short score = fields[0x4e];

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + fields[0x4f] * scale);
    score = static_cast<short>(score + (fields[0x51] + 10) * 25);
    score = static_cast<short>(score + fields[0x50] * 35);
    score = static_cast<short>(fields[0x4d] * 3 + score * 2);
    score = static_cast<short>(score + fields[0x52]);
    score = static_cast<short>(score + fields[0x53]);
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt81_00419560_80pct(
    const volatile short* fields)
{
    register short scale = 20;
    short score = fields[0x4e];
    short term;

    score = static_cast<short>(score / scale);
    term = fields[0x4f];
    score = static_cast<short>(score + term * scale);
    term = fields[0x51];
    term = static_cast<short>(term + 10);
    score = static_cast<short>(score + term * 25);
    term = fields[0x50];
    score = static_cast<short>(score + term * 35);
    term = fields[0x4d];
    score = static_cast<short>(term * 3 + score * 2);
    score = static_cast<short>(score + fields[0x52]);
    score = static_cast<short>(score + fields[0x53]);
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt82_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    short term;
    register short scale = 20;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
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

extern "C" short __fastcall OtComputePartyHealthScoreAlt83_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    short score = state->health_penalty_b;
    register short scale = 20;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt84_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    short term;
    short score = state->health_penalty_b;
    register short scale = 20;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
    score = static_cast<short>(score + term * scale);
    term = state->wagon_tongues;
    term = static_cast<short>(term + 10);
    score = static_cast<short>(score + term * 25);
    term = state->wagon_axles;
    score = static_cast<short>(score + term * 35);
    term = state->health_penalty_a;
    score = static_cast<short>(term * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt85_00419560_80pct(
    volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    score = static_cast<short>(score + state->wagon_wheels * scale);
    score = static_cast<short>(
        score + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(score + state->wagon_axles * 35);
    score = static_cast<short>(state->health_penalty_a * 3 + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt86_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;
    short term;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
    term = static_cast<short>(term * scale);
    term = static_cast<short>(score += term);
    term = state->wagon_tongues;
    term = static_cast<short>(term + 10);
    term = static_cast<short>(term * 25);
    term = static_cast<short>(score += term);
    term = state->wagon_axles;
    term = static_cast<short>(term * 35);
    term = static_cast<short>(score += term);
    term = state->health_penalty_a;
    term = static_cast<short>(term * 3);
    score = static_cast<short>(term + score * 2);
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt87_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    int score = state->health_penalty_b;

    score = static_cast<short>(static_cast<short>(score) / scale);
    score = static_cast<short>(
        static_cast<short>(score) + state->wagon_wheels * scale);
    score = static_cast<short>(
        static_cast<short>(score) + (state->wagon_tongues + 10) * 25);
    score = static_cast<short>(
        static_cast<short>(score) + state->wagon_axles * 35);
    score = static_cast<short>(
        state->health_penalty_a * 3 +
        static_cast<short>(score) * 2);
    score = static_cast<short>(
        static_cast<short>(score) + state->food_from_plants);
    score = static_cast<short>(
        static_cast<short>(score) + state->food_from_hunting);
    return static_cast<short>(score);
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt88_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;
    register short term;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
    term = static_cast<short>(term * scale);
    score += term;
    term = state->wagon_tongues;
    term += 10;
    term = static_cast<short>(term * 25);
    score += term;
    term = state->wagon_axles;
    term = static_cast<short>(term * 35);
    score += term;
    term = state->health_penalty_a;
    term = static_cast<short>(term * 3);
    return static_cast<short>(
        static_cast<short>(term + score * 2) +
        state->food_from_plants +
        state->food_from_hunting);
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt89_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    register short score = state->health_penalty_b;
    short term;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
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

extern "C" short __fastcall OtComputePartyHealthScoreAlt90_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;
    short term;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
    term *= scale;
    score = static_cast<short>(score + term);
    term = state->wagon_tongues;
    term += 10;
    term *= 25;
    score = static_cast<short>(score + term);
    term = state->wagon_axles;
    term *= 35;
    score = static_cast<short>(score + term);
    term = state->health_penalty_a;
    term *= 3;
    score = static_cast<short>(term + score * 2);
    score += state->food_from_plants;
    score += state->food_from_hunting;
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt91_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;
    short term;

    score = static_cast<short>(score / scale);
    term = state->wagon_wheels;
    term = static_cast<short>(term * scale);
    score = static_cast<short>(term + score);
    term = state->wagon_tongues;
    term = static_cast<short>(term + 10);
    term = static_cast<short>(term * 25);
    score = static_cast<short>(term + score);
    term = state->wagon_axles;
    term = static_cast<short>(term * 35);
    score = static_cast<short>(term + score);
    term = state->health_penalty_a;
    term = static_cast<short>(term * 3);
    score = static_cast<short>(term + score * 2);
    score = static_cast<short>(state->food_from_plants + score);
    score = static_cast<short>(state->food_from_hunting + score);
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt92_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;

    score = static_cast<short>(score / scale);
    {
        register short term = state->wagon_wheels;
        term = static_cast<short>(term * scale);
        score = static_cast<short>(score + term);
    }
    {
        register short term = state->wagon_tongues;
        term = static_cast<short>(term + 10);
        term = static_cast<short>(term * 25);
        score = static_cast<short>(score + term);
    }
    {
        register short term = state->wagon_axles;
        term = static_cast<short>(term * 35);
        score = static_cast<short>(score + term);
    }
    {
        register short term = state->health_penalty_a;
        term = static_cast<short>(term * 3);
        score = static_cast<short>(term + score * 2);
    }
    score = static_cast<short>(score + state->food_from_plants);
    score = static_cast<short>(score + state->food_from_hunting);
    return score;
}

extern "C" short __fastcall OtComputePartyHealthScoreAlt93_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    short score = state->health_penalty_b;
    register short term;

    score = static_cast<short>(score / scale);

    term = state->wagon_wheels;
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

extern "C" short __fastcall OtComputePartyHealthScoreAlt94_00419560_80pct(
    const volatile PartyHealthScoreState_00419560_80pct* state)
{
    register short scale = 20;
    register short score = state->health_penalty_b;
    short term;

    score = static_cast<short>(score / scale);

    term = state->wagon_wheels;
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
