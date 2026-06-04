// Isolated source-shape probes for OtApplyLossEventAdjustmentList @ 0x0041a660.
// Default-disabled so the accepted WIP manifest row remains unchanged.

#if defined(OTWIN_ENABLE_APPLY_LOSS_EVENT_ADJUSTMENT_LIST_20260603_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" char* g_journeyState_0041a660 = 0;

#pragma pack(push, 1)
struct LossEventAdjustmentListApplier_0041a660 {
    short entries[13];

    void OtApplyLossEventAdjustmentList_0041a660_20260603_Wip();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void LossEventAdjustmentListApplier_0041a660::
    OtApplyLossEventAdjustmentList_0041a660_20260603_Wip()
{
    short value;
    char* count;
    char* flags_ptr;
    unsigned short flags;
    unsigned short flag;
    char* journey;

    value = *(short*)(g_journeyState_0041a660 + 0x96);
    if (entries[0] > value) {
        entries[0] = value;
    }

    value = *(short*)(g_journeyState_0041a660 + 0x9a);
    if (entries[1] > value) {
        entries[1] = value;
    }

    value = *(short*)(g_journeyState_0041a660 + 0x9c);
    if (entries[2] > value) {
        entries[2] = value;
    }

    value = *(short*)(g_journeyState_0041a660 + 0x9e);
    if (entries[3] > value) {
        entries[3] = value;
    }

    value = *(short*)(g_journeyState_0041a660 + 0xa0);
    if (entries[4] > value) {
        entries[4] = value;
    }

    value = *(short*)(g_journeyState_0041a660 + 0xa2);
    if (entries[5] > value) {
        entries[5] = value;
    }

    value = (short)(*(short*)(g_journeyState_0041a660 + 0xa4) +
                    *(short*)(g_journeyState_0041a660 + 0xa6));
    if (entries[6] > value) {
        entries[6] = value;
    }

    count = g_journeyState_0041a660 + 0x96;
    journey = g_journeyState_0041a660;
    value = *(short*)count;
    value = (short)(value - entries[0]);
    flags_ptr = journey + 0x5a;
    flags = *(unsigned short*)flags_ptr;
    flag = flags;
    flag = (unsigned short)(flag & 1);
    if (flag != 0 && value > 0) {
        if (flag != 0) {
            *(unsigned short*)flags_ptr = (unsigned short)(flags ^ 1);
        }
        if (*(short*)(journey + 0x98) != 0) {
            *(short*)(journey + 0x98) = 0;
            --value;
        }
    }
    *(short*)count = value;

    *(short*)(g_journeyState_0041a660 + 0x9a) =
        (short)(*(short*)(g_journeyState_0041a660 + 0x9a) - entries[1]);
    *(short*)(g_journeyState_0041a660 + 0x9c) =
        (short)(*(short*)(g_journeyState_0041a660 + 0x9c) - entries[2]);

    count = g_journeyState_0041a660 + 0x9e;
    value = *(short*)count;
    value = (short)(value - entries[3]);
    flags_ptr = g_journeyState_0041a660 + 0x5a;
    flags = *(unsigned short*)flags_ptr;
    flag = flags;
    flag = (unsigned short)(flag & 2);
    if (flag != 0 && value > 0) {
        if (flag != 0) {
            *(unsigned short*)flags_ptr = (unsigned short)(flags ^ 2);
        }
        --value;
    }
    *(short*)count = value;

    count = g_journeyState_0041a660 + 0xa0;
    value = *(short*)count;
    value = (short)(value - entries[4]);
    flags_ptr = g_journeyState_0041a660 + 0x5a;
    flags = *(unsigned short*)flags_ptr;
    flag = flags;
    flag = (unsigned short)(flag & 4);
    if (flag != 0 && value > 0) {
        if (flag != 0) {
            *(unsigned short*)flags_ptr = (unsigned short)(flags ^ 4);
        }
        --value;
    }
    *(short*)count = value;

    count = g_journeyState_0041a660 + 0xa2;
    value = *(short*)count;
    value = (short)(value - entries[5]);
    flags_ptr = g_journeyState_0041a660 + 0x5a;
    flags = *(unsigned short*)flags_ptr;
    flag = flags;
    flag = (unsigned short)(flag & 8);
    if (flag != 0 && value > 0) {
        if (flag != 0) {
            *(unsigned short*)flags_ptr = (unsigned short)(flags ^ 8);
        }
        --value;
    }
    *(short*)count = value;

    value = entries[6];
    count = g_journeyState_0041a660 + 0xa6;
    if (*(short*)count >= value) {
        value = (short)(*(short*)count - value);
        if ((short)(value + *(short*)(g_journeyState_0041a660 + 0xa4)) >
            2000) {
            value = (short)(2000 - *(short*)(g_journeyState_0041a660 + 0xa4));
        }
        *(short*)count = value;
    } else {
        value = (short)(value - *(short*)count);
        entries[6] = value;
        if (*(short*)(g_journeyState_0041a660 + 0xa4) > 2000) {
            *(short*)(g_journeyState_0041a660 + 0xa6) =
                (short)(2000 - *(short*)(g_journeyState_0041a660 + 0xa4));
        } else {
            *(short*)(g_journeyState_0041a660 + 0xa6) = 0;
        }
        *(short*)(g_journeyState_0041a660 + 0xa4) =
            (short)(*(short*)(g_journeyState_0041a660 + 0xa4) - entries[6]);
    }

    *(int*)(g_journeyState_0041a660 + 0xa8) =
        *(int*)(g_journeyState_0041a660 + 0xa8) - entries[7] * 100;

    {
        short member_slot;
        register short member_index;
        register int member_state_dead;

        member_state_dead = 0x0f;
        member_index = 8;
        while (member_index < 13) {
            member_slot = (short)(member_index - 8);
            if (entries[member_index] != 0 &&
                *(short*)(g_journeyState_0041a660 +
                          0x116 + member_slot * 2) == member_state_dead) {
                entries[member_index] = 0;
            }
            ++member_index;
        }
    }

    {
        short member_slot;
        register int member_state_dead;
        register short member_index;

        member_state_dead = 0x0f;
        member_index = 8;
        while (member_index < 13) {
            if (entries[member_index] != 0) {
                member_slot = (short)(member_index - 8);
                *(short*)(g_journeyState_0041a660 +
                          0x116 + member_slot * 2) = member_state_dead;
            }
            ++member_index;
        }
    }
}

#pragma optimize("", on)

#endif
