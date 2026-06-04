// Isolated semantic WIP for OtRunIllnessEvent @ 0x00417b90.
//
// Default-disabled so normal match builds keep the manifest-owned broad WIP
// symbol in src/otwin/_recovery/root/scaffold_drain_to_100_wip.cpp.
// Enable for focused probes with:
//   /DOTWIN_ENABLE_RUN_ILLNESS_EVENT_20260603_WIP=1

#ifndef OTWIN_ENABLE_RUN_ILLNESS_EVENT_20260603_WIP
#define OTWIN_ENABLE_RUN_ILLNESS_EVENT_20260603_WIP 0
#endif

#if OTWIN_ENABLE_RUN_ILLNESS_EVENT_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);
extern "C" short __fastcall OtChooseRandomLivingPartyMemberSlotDependency_RealCpp(
    const void* party);
extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(
    const void* party);
extern "C" unsigned long (__stdcall *PTR_SendMessageA_0040feb0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

#pragma pack(push, 1)
struct RouteDescriptor_00417b90_20260603 {
    char reserved_00[2];
    short route_kind;
};

struct TrailEventDate_00417b90_20260603 {
    char bytes[0x1a];

    void OtAdvanceGameDateDependency_00417b90();
};

struct JourneyState_00417b90_20260603 {
    char reserved_000[0x8a];
    short doctor_seen_today;
    char reserved_08c[0x20];
    short trail_condition;
    char reserved_0ae[0x10];
    short health_score;
    char party_member_names[5][15];
    char reserved_10b[1];
    short recovery_days[5];
    short member_state[5];
    char reserved_120[4];
    TrailEventDate_00417b90_20260603 current_date;
    TrailEventDate_00417b90_20260603 founder_death_date;
};

struct TrailEventTextState_00417b90_20260603 {
    void* first_argument;

    void OtFormatGameMessageTextDependency_00417b90(int string_id);
};

struct TrailEventDeathDispatcher_00417b90_20260603 {
    virtual void OtDispatchIllnessDeathFollowupDependency_00417b90(int reason);
};

struct TrailEventRunner_00417b90_20260603 {
    char reserved_00[6];
    short message_count;

    void OtPrimeActiveTrailEventContextDependency_00417b90();
    void OtRunIllnessEvent_20260603_Wip();
    void OtRunIllnessEventAlt2_20260603_Wip();
};
#pragma pack(pop)

extern "C" JourneyState_00417b90_20260603* g_journeyState;
extern "C" RouteDescriptor_00417b90_20260603* DAT_0043a094;
extern "C" TrailEventTextState_00417b90_20260603 g_trailEventRuntimeState;
extern "C" TrailEventDeathDispatcher_00417b90_20260603* g_pendingTrailEventDispatcher;
extern "C" void* g_trailEventDialogWindow;
extern "C" char g_trailEventMessageBuffer[];
extern "C" int g_founderDeathDatePending_00417b90_20260603 = 0;

void TrailEventRunner_00417b90_20260603::
    OtPrimeActiveTrailEventContextDependency_00417b90()
{
}

void TrailEventTextState_00417b90_20260603::
    OtFormatGameMessageTextDependency_00417b90(int)
{
}

void TrailEventDate_00417b90_20260603::
    OtAdvanceGameDateDependency_00417b90()
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

// Assigns or worsens an illness for one living party member. A first illness
// records recovery time; an already-ill member may receive a doctor/recovery
// message, otherwise the event marks the member dead and posts the follow-up.
void TrailEventRunner_00417b90_20260603::
    OtRunIllnessEvent_20260603_Wip()
{
    TrailEventRunner_00417b90_20260603* event = this;
    int already_ill = 0;
    short member = OtChooseRandomLivingPartyMemberSlotDependency_RealCpp(
        g_journeyState);
    short illness = static_cast<short>(OtRandomBelow_RealCpp(6) + 1);
    int member_index = member;
    int message_id = illness + 0x2bb;
    short* illness_slot;
    short old_illness;
    short doctor_threshold;

    g_trailEventRuntimeState.first_argument =
        &g_journeyState->party_member_names[member_index][0];

    illness_slot = &g_journeyState->member_state[member_index];
    old_illness = *illness_slot;
    if (old_illness != 0) {
        int near_doctor;

        already_ill = 1;
        if (g_journeyState->doctor_seen_today != 0 ||
            DAT_0043a094->route_kind != 2) {
            near_doctor = 0;
        } else {
            near_doctor = 1;
        }

        if (member != 0 &&
            (near_doctor != 0 || g_journeyState->trail_condition == 3)) {
            if (old_illness == 7 || old_illness == 8) {
                doctor_threshold = 0x32;
            } else {
                doctor_threshold = 0x1e;
            }

            if (OtRandomBelow_RealCpp(100) < doctor_threshold) {
                g_trailEventRuntimeState.
                    OtFormatGameMessageTextDependency_00417b90(0x2c9);

                if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                    event->message_count == 1) {
                    PTR_SendMessageA_0040feb0(
                        g_trailEventDialogWindow,
                        0x477,
                        static_cast<unsigned short>(event->message_count),
                        reinterpret_cast<long>(g_trailEventMessageBuffer));
                }

                member = g_journeyState->recovery_days[member_index];
                if (member >= 3) {
                    return;
                }

                {
                    short updated_recovery_days =
                        static_cast<short>(
                            OtRandomBelow_RealCpp(3) + member);
                    g_journeyState->recovery_days[member_index] =
                        updated_recovery_days;
                }
                return;
            }
        }
    } else {
        *illness_slot = illness;
        g_journeyState->recovery_days[member_index] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 9);
    }

    if (already_ill != 0) {
        message_id += 6;
        g_journeyState->member_state[member_index] = 0x0f;
        if (g_journeyState->health_score > 0x69) {
            g_journeyState->health_score = 0x69;
        }

        if (member == 0) {
            g_founderDeathDatePending_00417b90_20260603 = 1;
            g_journeyState->founder_death_date = g_journeyState->current_date;
            g_journeyState->founder_death_date.
                OtAdvanceGameDateDependency_00417b90();
        }
    }

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00417b90(
        message_id);

    if (already_ill != 0) {
        g_pendingTrailEventDispatcher->
            OtDispatchIllnessDeathFollowupDependency_00417b90(1);
        return;
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}

// Variant with the prime-context call kept at the original first instruction
// site after this is copied to EBX. This checks whether source-visible event
// lifetime is enough to hold the original EBX role without perturbing the
// later member/illness locals.
void TrailEventRunner_00417b90_20260603::
    OtRunIllnessEventAlt2_20260603_Wip()
{
    TrailEventRunner_00417b90_20260603* event = this;
    int already_ill = 0;
    short member;
    short illness;
    int member_index;
    int message_id;
    short* illness_slot;
    short old_illness;
    short doctor_threshold;

    event->OtPrimeActiveTrailEventContextDependency_00417b90();
    member = OtChooseRandomLivingPartyMemberSlotDependency_RealCpp(
        g_journeyState);
    illness = static_cast<short>(OtRandomBelow_RealCpp(6) + 1);
    member_index = member;
    message_id = illness + 0x2bb;

    g_trailEventRuntimeState.first_argument =
        &g_journeyState->party_member_names[member_index][0];

    illness_slot = &g_journeyState->member_state[member_index];
    old_illness = *illness_slot;
    if (old_illness != 0) {
        int near_doctor;

        already_ill = 1;
        if (g_journeyState->doctor_seen_today != 0 ||
            DAT_0043a094->route_kind != 2) {
            near_doctor = 0;
        } else {
            near_doctor = 1;
        }

        if (member != 0 &&
            (near_doctor != 0 || g_journeyState->trail_condition == 3)) {
            if (old_illness == 7 || old_illness == 8) {
                doctor_threshold = 0x32;
            } else {
                doctor_threshold = 0x1e;
            }

            if (OtRandomBelow_RealCpp(100) < doctor_threshold) {
                g_trailEventRuntimeState.
                    OtFormatGameMessageTextDependency_00417b90(0x2c9);

                if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
                    event->message_count == 1) {
                    PTR_SendMessageA_0040feb0(
                        g_trailEventDialogWindow,
                        0x477,
                        static_cast<unsigned short>(event->message_count),
                        reinterpret_cast<long>(g_trailEventMessageBuffer));
                }

                member = g_journeyState->recovery_days[member_index];
                if (member >= 3) {
                    return;
                }

                {
                    short updated_recovery_days =
                        static_cast<short>(
                            OtRandomBelow_RealCpp(3) + member);
                    g_journeyState->recovery_days[member_index] =
                        updated_recovery_days;
                }
                return;
            }
        }
    } else {
        *illness_slot = illness;
        g_journeyState->recovery_days[member_index] =
            static_cast<short>(OtRandomBelow_RealCpp(3) + 9);
    }

    if (already_ill != 0) {
        message_id += 6;
        g_journeyState->member_state[member_index] = 0x0f;
        if (g_journeyState->health_score > 0x69) {
            g_journeyState->health_score = 0x69;
        }

        if (member == 0) {
            g_founderDeathDatePending_00417b90_20260603 = 1;
            g_journeyState->founder_death_date = g_journeyState->current_date;
            g_journeyState->founder_death_date.
                OtAdvanceGameDateDependency_00417b90();
        }
    }

    g_trailEventRuntimeState.OtFormatGameMessageTextDependency_00417b90(
        message_id);

    if (already_ill != 0) {
        g_pendingTrailEventDispatcher->
            OtDispatchIllnessDeathFollowupDependency_00417b90(1);
        return;
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}

#pragma optimize("", on)

#endif
