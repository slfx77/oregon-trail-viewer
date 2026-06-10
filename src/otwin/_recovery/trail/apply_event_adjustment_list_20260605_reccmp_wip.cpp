// Isolated source-shape probes for OtApplyEventAdjustmentList @ 0x0041a430.
// Default-disabled so the accepted WIP manifest row remains unchanged.

#if defined(OTWIN_ENABLE_APPLY_EVENT_ADJUSTMENT_LIST_20260605_RECCMP_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" char* g_journeyState_0041a430 = 0;

#pragma pack(push, 1)
struct EventAdjustmentListApplier_0041a430 {
    short entries[13];

    void OtApplyEventAdjustmentList_0041a430_20260605_ReccmpWip();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void EventAdjustmentListApplier_0041a430::
    OtApplyEventAdjustmentList_0041a430_20260605_ReccmpWip()
{
    short value;
    short* count;
    unsigned short flags;
    unsigned short flag;

    value = (short)(20 - *(short*)(g_journeyState_0041a430 + 0x96));
    if (value < entries[0]) {
        entries[0] = value;
    }

    value = (short)(50 - *(short*)(g_journeyState_0041a430 + 0x9a));
    if (value < entries[1]) {
        entries[1] = value;
    }

    value = (short)(2000 - *(short*)(g_journeyState_0041a430 + 0x9c));
    if (value < entries[2]) {
        entries[2] = value;
    }

    value = (short)(3 - *(short*)(g_journeyState_0041a430 + 0x9e));
    if (value < entries[3]) {
        entries[3] = value;
    }

    value = (short)(3 - *(short*)(g_journeyState_0041a430 + 0xa0));
    if (value < entries[4]) {
        entries[4] = value;
    }

    value = (short)(3 - *(short*)(g_journeyState_0041a430 + 0xa2));
    if (value < entries[5]) {
        entries[5] = value;
    }

    value = (short)((2000 - *(short*)(g_journeyState_0041a430 + 0xa4)) -
                    *(short*)(g_journeyState_0041a430 + 0xa6));
    if (value < entries[6]) {
        entries[6] = value;
    }

    {
        char* count_journey;
        register unsigned short* flag_count;
        register unsigned short flag;
        register short oxen_value;
        register char* sick_journey;
        unsigned short flags;

        oxen_value = entries[0];
        count_journey = g_journeyState_0041a430;
        oxen_value = (short)(oxen_value + *(short*)(count_journey + 0x96));
        count = (short*)(count_journey + 0x96);
        sick_journey = g_journeyState_0041a430;
        flag_count = (unsigned short*)(sick_journey + 0x5a);
        flags = *flag_count;
        flag = flags;
        flag = (unsigned short)(flag & 1);
        if (flag != 0 && oxen_value > 0) {
            if (flag != 0) {
                *flag_count = (unsigned short)(flags ^ 1);
            }
            if (*(short*)(sick_journey + 0x98) != 0) {
                *(short*)(sick_journey + 0x98) = 0;
                --oxen_value;
            }
        }
        *count = oxen_value;
    }

    *(short*)(g_journeyState_0041a430 + 0x9a) =
        (short)(*(short*)(g_journeyState_0041a430 + 0x9a) + entries[1]);
    *(short*)(g_journeyState_0041a430 + 0x9c) =
        (short)(*(short*)(g_journeyState_0041a430 + 0x9c) + entries[2]);

    {
        char* flag_journey;
        char* count_journey;
        unsigned short* flag_count;

        value = entries[3];
        flag_journey = g_journeyState_0041a430;
        count_journey = g_journeyState_0041a430;
        flags = *(unsigned short*)(flag_journey + 0x5a);
        flag_count = (unsigned short*)(flag_journey + 0x5a);
        value = (short)(value + *(short*)(count_journey + 0x9e));
        count = (short*)(count_journey + 0x9e);
        flag = flags;
        flag = (unsigned short)(flag & 2);
        if (flag != 0 && value > 0) {
            if (flag != 0) {
                *flag_count = (unsigned short)(flags ^ 2);
            }
            --value;
        }
        *count = value;
    }

    count = (short*)(g_journeyState_0041a430 + 0xa0);
    value = (short)(entries[4] + *count);
    flags = *(unsigned short*)(g_journeyState_0041a430 + 0x5a);
    flag = (unsigned short)(flags & 4);
    if (flag != 0 && value > 0) {
        if (flag != 0) {
            *(unsigned short*)(g_journeyState_0041a430 + 0x5a) =
                (unsigned short)(flags ^ 4);
        }
        --value;
    }
    *count = value;

    count = (short*)(g_journeyState_0041a430 + 0xa2);
    value = (short)(*(short*)(g_journeyState_0041a430 + 0xa2) + entries[5]);
    flags = *(unsigned short*)(g_journeyState_0041a430 + 0x5a);
    flag = (unsigned short)(flags & 8);
    if (flag != 0 && value > 0) {
        if (flag != 0) {
            *(unsigned short*)(g_journeyState_0041a430 + 0x5a) =
                (unsigned short)(flags ^ 8);
        }
        --value;
    }
    *count = value;

    *(short*)(g_journeyState_0041a430 + 0xa4) =
        (short)(*(short*)(g_journeyState_0041a430 + 0xa4) + entries[6]);
    *(int*)(g_journeyState_0041a430 + 0xa8) =
        *(int*)(g_journeyState_0041a430 + 0xa8) + entries[7] * 100;
}

#pragma optimize("", on)

#endif
