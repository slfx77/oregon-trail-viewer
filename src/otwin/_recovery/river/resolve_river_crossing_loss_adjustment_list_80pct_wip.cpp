// Isolated WIP candidates for OtResolveRiverCrossingLossAdjustmentList @ 0x0040f000.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);
extern "C" void __cdecl OtApplyLossEventAdjustmentList_0001a660_Exact_RealCpp();
extern "C" int __fastcall OtHasEventAdjustmentEntries_RealCpp(
    const short* adjustments);
extern "C" void __cdecl OtQueuePartyDeathEventForMember_RealCpp(
    short member_index);

#pragma pack(push, 1)
struct RiverLossJourneyState_0040f000 {
    char reserved_000[0x9a];
    short clothing;
    short ammunition;
    short wheel;
    short axle;
    short tongue;
    short food_from_plants;
    short food_from_hunting;
};

struct EventAdjustmentListFormatter_0041a320 {
    short entries[13];

    void OtApplyLossEventAdjustmentListDependency_0040f000();
    short OtFormatEventAdjustmentList_0041a320_RealCpp(
        const char* person_event_text);
};
#pragma pack(pop)

extern "C" void* g_appInstance;
extern "C" RiverLossJourneyState_0040f000* g_journeyState;
extern "C" short g_eventAdjustmentFormattedCount_0040f000 = 0;
extern "C" int (__stdcall *PTR_LoadStringA_0040f000)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max) = 0;

#pragma code_seg(".wip")
void EventAdjustmentListFormatter_0041a320::
    OtApplyLossEventAdjustmentListDependency_0040f000()
{
    OtApplyLossEventAdjustmentList_0001a660_Exact_RealCpp();
}

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" int __cdecl
OtResolveRiverCrossingLossAdjustmentList_0000f000_WipA(
    short probability,
    short* loss_adjustments)
{
    char drowned_text[12];
    register int chance = probability;
    register short* adjustments = loss_adjustments;
    register int member_index;

    PTR_LoadStringA_0040f000(g_appInstance, 0x3af, drowned_text, 10);

    if (OtRandomBelow_RealCpp(100) < chance) {
        adjustments[1] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->clothing + 1));
    }
    if (OtRandomBelow_RealCpp(100) < chance) {
        adjustments[2] = static_cast<short>(
            OtRandomBelow_RealCpp(g_journeyState->ammunition + 1));
    }
    if (OtRandomBelow_RealCpp(100) < chance) {
        adjustments[3] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->wheel + 1));
    }
    if (OtRandomBelow_RealCpp(100) < chance) {
        adjustments[4] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->axle + 1));
    }
    if (OtRandomBelow_RealCpp(100) < chance) {
        adjustments[5] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->tongue + 1));
    }
    if (OtRandomBelow_RealCpp(100) < chance) {
        adjustments[6] = static_cast<short>(OtRandomBelow_RealCpp(
            static_cast<short>(
                g_journeyState->food_from_plants +
                g_journeyState->food_from_hunting) +
            1));
    }

    member_index = 8;
    ((EventAdjustmentListFormatter_0041a320*)adjustments)->
        OtApplyLossEventAdjustmentListDependency_0040f000();
    g_eventAdjustmentFormattedCount_0040f000 =
        ((EventAdjustmentListFormatter_0041a320*)adjustments)->
            OtFormatEventAdjustmentList_0041a320_RealCpp(drowned_text);

    do {
        if (adjustments[member_index] != 0) {
            OtQueuePartyDeathEventForMember_RealCpp(
                static_cast<short>(member_index - 8));
        }
        ++member_index;
    } while (member_index < 13);

    return OtHasEventAdjustmentEntries_RealCpp(adjustments);
}

extern "C" int __cdecl
OtResolveRiverCrossingLossAdjustmentList_0000f000_WipB(
    short probability,
    short* loss_adjustments)
{
    char drowned_text[12];
    register short* adjustments = loss_adjustments;
    register int chance = probability;
    register int index = 1;

    PTR_LoadStringA_0040f000(g_appInstance, 0x3af, drowned_text, 10);

    do {
        if (OtRandomBelow_RealCpp(100) < chance) {
            adjustments[index] = static_cast<short>(OtRandomBelow_RealCpp(
                *(short*)((char*)g_journeyState + 0x98 + index * 2) + 1));
        }
        ++index;
    } while (index < 6);

    if (OtRandomBelow_RealCpp(100) < chance) {
        adjustments[6] = static_cast<short>(OtRandomBelow_RealCpp(
            static_cast<short>(
                g_journeyState->food_from_plants +
                g_journeyState->food_from_hunting) +
            1));
    }

    ((EventAdjustmentListFormatter_0041a320*)adjustments)->
        OtApplyLossEventAdjustmentListDependency_0040f000();
    g_eventAdjustmentFormattedCount_0040f000 =
        ((EventAdjustmentListFormatter_0041a320*)adjustments)->
            OtFormatEventAdjustmentList_0041a320_RealCpp(drowned_text);

    index = 8;
    do {
        if (adjustments[index] != 0) {
            OtQueuePartyDeathEventForMember_RealCpp(
                static_cast<short>(index - 8));
        }
        ++index;
    } while (index < 13);

    return OtHasEventAdjustmentEntries_RealCpp(adjustments);
}

extern "C" int __cdecl
OtResolveRiverCrossingLossAdjustmentList_0000f000_WipC(
    short probability,
    short* loss_adjustments)
{
    short roll_probability;
    int roll;
    int member_index;
    char drowned_text[12];

    PTR_LoadStringA_0040f000(g_appInstance, 0x3af, drowned_text, 10);
    roll_probability = probability;

    roll = OtRandomBelow_RealCpp(100);
    if (roll < roll_probability) {
        loss_adjustments[1] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->clothing + 1));
    }
    roll = OtRandomBelow_RealCpp(100);
    if (roll < roll_probability) {
        loss_adjustments[2] = static_cast<short>(
            OtRandomBelow_RealCpp(g_journeyState->ammunition + 1));
    }
    roll = OtRandomBelow_RealCpp(100);
    if (roll < roll_probability) {
        loss_adjustments[3] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->wheel + 1));
    }
    roll = OtRandomBelow_RealCpp(100);
    if (roll < roll_probability) {
        loss_adjustments[4] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->axle + 1));
    }
    roll = OtRandomBelow_RealCpp(100);
    if (roll < roll_probability) {
        loss_adjustments[5] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->tongue + 1));
    }
    roll = OtRandomBelow_RealCpp(100);
    if (roll < roll_probability) {
        loss_adjustments[6] = static_cast<short>(OtRandomBelow_RealCpp(
            static_cast<short>(
                g_journeyState->food_from_plants +
                g_journeyState->food_from_hunting) +
            1));
    }

    member_index = 8;
    ((EventAdjustmentListFormatter_0041a320*)loss_adjustments)->
        OtApplyLossEventAdjustmentListDependency_0040f000();
    g_eventAdjustmentFormattedCount_0040f000 =
        ((EventAdjustmentListFormatter_0041a320*)loss_adjustments)->
            OtFormatEventAdjustmentList_0041a320_RealCpp(drowned_text);

    do {
        if (loss_adjustments[member_index] != 0) {
            OtQueuePartyDeathEventForMember_RealCpp(
                static_cast<short>(member_index - 8));
        }
        ++member_index;
    } while (member_index < 13);

    return OtHasEventAdjustmentEntries_RealCpp(loss_adjustments);
}

extern "C" int __cdecl
OtResolveRiverCrossingLossAdjustmentList_0000f000_WipD(
    short probability,
    short* loss_adjustments)
{
    char drowned_text[12];
    register short* adjustments;
    register int chance;
    register int member_index;

    adjustments = loss_adjustments;
    chance = static_cast<int>(probability);

    PTR_LoadStringA_0040f000(g_appInstance, 0x3af, drowned_text, 10);

    if (OtRandomBelow_RealCpp(100) < chance) {
        *(short*)((char*)adjustments + 2) =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->clothing + 1));
    }
    if (OtRandomBelow_RealCpp(100) < chance) {
        *(short*)((char*)adjustments + 4) = static_cast<short>(
            OtRandomBelow_RealCpp(g_journeyState->ammunition + 1));
    }
    if (OtRandomBelow_RealCpp(100) < chance) {
        *(short*)((char*)adjustments + 6) =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->wheel + 1));
    }
    if (OtRandomBelow_RealCpp(100) < chance) {
        *(short*)((char*)adjustments + 8) =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->axle + 1));
    }
    if (OtRandomBelow_RealCpp(100) < chance) {
        *(short*)((char*)adjustments + 10) =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->tongue + 1));
    }
    if (OtRandomBelow_RealCpp(100) < chance) {
        *(short*)((char*)adjustments + 12) = static_cast<short>(
            OtRandomBelow_RealCpp(static_cast<int>(static_cast<short>(
                g_journeyState->food_from_plants +
                g_journeyState->food_from_hunting)) + 1));
    }

    member_index = 8;
    ((EventAdjustmentListFormatter_0041a320*)adjustments)->
        OtApplyLossEventAdjustmentListDependency_0040f000();
    g_eventAdjustmentFormattedCount_0040f000 =
        ((EventAdjustmentListFormatter_0041a320*)adjustments)->
            OtFormatEventAdjustmentList_0041a320_RealCpp(drowned_text);

    do {
        if (*(short*)((char*)adjustments + member_index * 2) != 0) {
            OtQueuePartyDeathEventForMember_RealCpp(
                static_cast<short>(member_index - 8));
        }
        ++member_index;
    } while (member_index < 13);

    return OtHasEventAdjustmentEntries_RealCpp(adjustments);
}

extern "C" int __cdecl
OtResolveRiverCrossingLossAdjustmentList_0000f000_WipE(
    short probability,
    short* loss_adjustments)
{
    register int roll_probability;
    int member_index;
    char drowned_text[12];

    PTR_LoadStringA_0040f000(g_appInstance, 0x3af, drowned_text, 10);
    roll_probability = probability;

    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[1] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->clothing + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[2] = static_cast<short>(
            OtRandomBelow_RealCpp(g_journeyState->ammunition + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[3] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->wheel + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[4] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->axle + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[5] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->tongue + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[6] = static_cast<short>(OtRandomBelow_RealCpp(
            static_cast<short>(
                g_journeyState->food_from_plants +
                g_journeyState->food_from_hunting) +
            1));
    }

    member_index = 8;
    ((EventAdjustmentListFormatter_0041a320*)loss_adjustments)->
        OtApplyLossEventAdjustmentListDependency_0040f000();
    g_eventAdjustmentFormattedCount_0040f000 =
        ((EventAdjustmentListFormatter_0041a320*)loss_adjustments)->
            OtFormatEventAdjustmentList_0041a320_RealCpp(drowned_text);

    do {
        if (loss_adjustments[member_index] != 0) {
            OtQueuePartyDeathEventForMember_RealCpp(
                static_cast<short>(member_index - 8));
        }
        ++member_index;
    } while (member_index < 13);

    return OtHasEventAdjustmentEntries_RealCpp(loss_adjustments);
}

extern "C" int __cdecl
OtResolveRiverCrossingLossAdjustmentList_0000f000_WipF(
    short probability,
    short* loss_adjustments)
{
    register int roll_probability;
    register EventAdjustmentListFormatter_0041a320* formatter;
    int member_index;
    char drowned_text[12];

    PTR_LoadStringA_0040f000(g_appInstance, 0x3af, drowned_text, 10);
    roll_probability = probability;

    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[1] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->clothing + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[2] = static_cast<short>(
            OtRandomBelow_RealCpp(g_journeyState->ammunition + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[3] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->wheel + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[4] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->axle + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[5] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->tongue + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[6] = static_cast<short>(OtRandomBelow_RealCpp(
            static_cast<short>(
                g_journeyState->food_from_plants +
                g_journeyState->food_from_hunting) +
            1));
    }

    formatter = (EventAdjustmentListFormatter_0041a320*)loss_adjustments;
    member_index = 8;
    formatter->OtApplyLossEventAdjustmentListDependency_0040f000();
    g_eventAdjustmentFormattedCount_0040f000 =
        formatter->OtFormatEventAdjustmentList_0041a320_RealCpp(drowned_text);

    do {
        if (loss_adjustments[member_index] != 0) {
            OtQueuePartyDeathEventForMember_RealCpp(
                static_cast<short>(member_index - 8));
        }
        ++member_index;
    } while (member_index < 13);

    return OtHasEventAdjustmentEntries_RealCpp(loss_adjustments);
}

extern "C" int __cdecl
OtResolveRiverCrossingLossAdjustmentList_0000f000_WipG(
    short probability,
    short* loss_adjustments)
{
    register int roll_probability;
    int member_index;
    char drowned_text[12];

    PTR_LoadStringA_0040f000(g_appInstance, 0x3af, drowned_text, 10);
    roll_probability = probability;

    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[1] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->clothing + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[2] = static_cast<short>(
            OtRandomBelow_RealCpp(g_journeyState->ammunition + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[3] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->wheel + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[4] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->axle + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[5] =
            static_cast<short>(OtRandomBelow_RealCpp(g_journeyState->tongue + 1));
    }
    if (OtRandomBelow_RealCpp(100) < roll_probability) {
        loss_adjustments[6] = static_cast<short>(OtRandomBelow_RealCpp(
            static_cast<short>(
                g_journeyState->food_from_plants +
                g_journeyState->food_from_hunting) +
            1));
    }

    ((EventAdjustmentListFormatter_0041a320*)loss_adjustments)->
        OtApplyLossEventAdjustmentListDependency_0040f000();
    member_index = 8;
    g_eventAdjustmentFormattedCount_0040f000 =
        ((EventAdjustmentListFormatter_0041a320*)loss_adjustments)->
            OtFormatEventAdjustmentList_0041a320_RealCpp(drowned_text);

    do {
        if (loss_adjustments[member_index] != 0) {
            OtQueuePartyDeathEventForMember_RealCpp(
                static_cast<short>(member_index - 8));
        }
        ++member_index;
    } while (member_index < 13);

    return OtHasEventAdjustmentEntries_RealCpp(loss_adjustments);
}

#pragma optimize("", on)
#pragma code_seg()
