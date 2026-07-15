// Focused exact-to-semantic trials for OtChooseRandomLivingPartyMemberSlot.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);

#pragma pack(push, 1)
struct JourneyState_004195f0_40pct {
    char reserved_000[0x116];
    short member_state[5];
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt8_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    short slot;
    register short count;
    register int death_state;

    slot = 1;
    count = 0;
    living_slots[0] = count;
    death_state = 0x0f;
    living_slots[1] = count;
    living_slots[2] = count;
    living_slots[3] = count;
    living_slots[4] = count;

    while (1) {
        if (slot >= 5) {
            break;
        }

        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt9_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    register short count;
    short slot;
    register int death_state;

    count = 0;
    slot = 1;
    living_slots[0] = count;
    death_state = 0x0f;
    living_slots[1] = count;
    living_slots[2] = count;
    living_slots[3] = count;
    living_slots[4] = count;

    while (slot < 5) {
        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt10_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5] = {0, 0, 0, 0, 0};
    short slot;
    register short count;
    register int death_state;

    slot = 1;
    count = living_slots[0];
    death_state = 0x0f;

    while (slot < 5) {
        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt11_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    struct LocalFrame {
        short living_slots[5];
        short pad;
    } frame;
    short slot;
    register short count;
    register int death_state;

    slot = 1;
    count = 0;
    frame.living_slots[0] = count;
    death_state = 0x0f;
    frame.living_slots[1] = count;
    frame.living_slots[2] = count;
    frame.living_slots[3] = count;
    frame.living_slots[4] = count;

    while (slot < 5) {
        if (journey->member_state[slot] != death_state) {
            frame.living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return frame.living_slots[OtRandomBelow_RealCpp(count)];
}

extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt1_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    register short count = 0;
    short slot = 1;

    living_slots[0] = count;
    register int death_state = 0x0f;
    living_slots[1] = count;
    living_slots[2] = count;
    living_slots[3] = count;
    living_slots[4] = count;

    while (1) {
        if (slot >= 5) {
            break;
        }

        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt2_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    register short count = 0;
    register short slot = 1;

    living_slots[0] = count;
    register int death_state = 0x0f;
    living_slots[1] = count;
    living_slots[2] = count;
    living_slots[3] = count;
    living_slots[4] = count;

    while (1) {
        if (slot >= 5) {
            break;
        }

        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt3_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    short slot = 1;
    register short count = 0;

    living_slots[0] = count;
    register int death_state = 0x0f;
    living_slots[1] = count;
    living_slots[2] = count;
    living_slots[3] = count;
    living_slots[4] = count;

    while (1) {
        if (slot >= 5) {
            break;
        }

        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt4_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    register short slot = 1;
    short count = 0;

    living_slots[0] = count;
    register int death_state = 0x0f;
    living_slots[1] = count;
    living_slots[2] = count;
    living_slots[3] = count;
    living_slots[4] = count;

    while (1) {
        if (slot >= 5) {
            break;
        }

        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt5_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    register short slot = 1;
    register unsigned short count = 0;

    living_slots[0] = (short)count;
    register int death_state = 0x0f;
    living_slots[1] = (short)count;
    living_slots[2] = (short)count;
    living_slots[3] = (short)count;
    living_slots[4] = (short)count;

    while (1) {
        if (slot >= 5) {
            break;
        }

        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp((short)count)];
}

#pragma optimize("a", on)
extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt6_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    short slot = 1;
    register short count = 0;

    living_slots[0] = count;
    register int death_state = 0x0f;
    living_slots[1] = count;
    living_slots[2] = count;
    living_slots[3] = count;
    living_slots[4] = count;

    while (1) {
        if (slot >= 5) {
            break;
        }

        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}
#pragma optimize("a", off)

#pragma optimize("t", off)
#pragma optimize("s", on)
extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt7_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    short slot = 1;
    register short count = 0;

    living_slots[0] = count;
    register int death_state = 0x0f;
    living_slots[1] = count;
    living_slots[2] = count;
    living_slots[3] = count;
    living_slots[4] = count;

    while (1) {
        if (slot >= 5) {
            break;
        }

        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}
#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt12_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    register short slot;
    register short count = 0;

    living_slots[0] = count;
    slot = static_cast<short>(living_slots[0] + 1);
    register int death_state = 0x0f;
    living_slots[1] = count;
    living_slots[2] = count;
    living_slots[3] = count;
    living_slots[4] = count;

    while (1) {
        if (slot >= 5) {
            break;
        }

        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt13_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    register short count = 0;
    register short slot;

    living_slots[0] = count;
    slot = 1;
    register int death_state = static_cast<int>(living_slots[0]) + 0x0f;
    living_slots[1] = count;
    living_slots[2] = count;
    living_slots[3] = count;
    living_slots[4] = count;

    while (1) {
        if (slot >= 5) {
            break;
        }

        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt14_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    register short count = 0;
    register short slot;
    register int death_state;

    living_slots[0] = count;
    death_state = static_cast<int>(living_slots[0]) + 0x0f;
    slot = static_cast<short>(living_slots[0] + 1);
    living_slots[1] = count;
    living_slots[2] = count;
    living_slots[3] = count;
    living_slots[4] = count;

    while (1) {
        if (slot >= 5) {
            break;
        }

        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt15_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    short* first_slot = living_slots;
    register short count = 0;
    register short slot = 1;

    *first_slot = count;
    register int death_state = static_cast<int>(*first_slot) + 0x0f;
    living_slots[1] = count;
    living_slots[2] = count;
    living_slots[3] = count;
    living_slots[4] = count;

    while (1) {
        if (slot >= 5) {
            break;
        }

        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt16_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    register short count = 0;
    register int death_state;
    short slot;

    living_slots[0] = count;
    death_state = 0x0f;
    living_slots[1] = count;
    living_slots[2] = count;
    living_slots[3] = count;
    living_slots[4] = count;

    for (slot = 1; slot < 5; ++slot) {
        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt17_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    register short count;
    register int death_state;
    short slot;

    count = 0;
    living_slots[0] = count;
    death_state = 0x0f;
    living_slots[1] = count;
    living_slots[2] = count;
    living_slots[3] = count;
    living_slots[4] = count;

    for (slot = static_cast<short>(count + 1); slot < 5; ++slot) {
        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotAlt18_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    short slot;
    register short count;
    register int death_state;

    count = 0;
    living_slots[0] = count;
    death_state = static_cast<int>(living_slots[0]) + 0x0f;
    living_slots[1] = count;
    living_slots[2] = count;
    living_slots[3] = count;
    living_slots[4] = count;

    for (slot = static_cast<short>(living_slots[0] + 1); slot < 5; ++slot) {
        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

extern "C" short __fastcall
OtChooseRandomLivingPartyMemberSlotAlt25_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    short slot;
    register short count;
    register int death_state;

    slot = 1;
    count = 0;
    living_slots[0] = count;
    death_state = 0x0f;
    living_slots[1] = count;
    living_slots[2] = count;
    living_slots[3] = count;
    living_slots[4] = count;

    while (1) {
        if (slot >= 5) {
            break;
        }

        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

extern "C" short __fastcall
OtChooseRandomLivingPartyMemberSlotAlt26NoAsm_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5];
    short slot;
    register short count;
    register int death_state;

    slot = 1;
    count = 0;
    living_slots[0] = count;
    death_state = 0x0f;
    living_slots[1] = count;
    living_slots[2] = count;
    living_slots[3] = count;
    living_slots[4] = count;

    while (1) {
        if (slot >= 5) {
            break;
        }

        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

#if defined(OTWIN_ENABLE_STAGED_RANDOM_MEMBER_ALT27)
extern "C" short __fastcall
OtChooseRandomLivingPartyMemberSlotAlt27NoAsm_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5] = {0, 0, 0, 0, 0};
    short slot;
    register short count;
    register int death_state;

    slot = 1;
    count = living_slots[0];
    death_state = 0x0f;

    while (1) {
        if (slot >= 5) {
            break;
        }

        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}
#endif

extern "C" short __fastcall
OtChooseRandomLivingPartyMemberSlotAlt28NoAsm_004195f0_40pct(
    JourneyState_004195f0_40pct* journey)
{
    short living_slots[5] = {0, 0, 0, 0, 0};
    short slot;
    register short count;
    register int death_state;

    count = living_slots[0];
    slot = 1;
    death_state = 0x0f;

    while (1) {
        if (slot >= 5) {
            break;
        }

        if (journey->member_state[slot] != death_state) {
            living_slots[count] = slot;
            ++count;
        }

        ++slot;
    }

    if (count == 0) {
        return 0;
    }

    return living_slots[OtRandomBelow_RealCpp(count)];
}

#pragma optimize("", on)
