// Isolated source-shape probe for OtRunSlaughterOxForFoodEvent @ 0x00416680.
// Default-disabled so the accepted manifest WIP row remains unchanged.

#if defined(OTWIN_ENABLE_RUN_SLAUGHTER_OX_FOR_FOOD_EVENT_20260603_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *LoadStringAFn_00416680_20260603)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);

extern "C" char* g_journeyState_00416680_20260603 = 0;
extern "C" void* g_appInstance_00416680_20260603 = 0;
extern "C" void* g_trailEventDialogWindow_00416680_20260603 = 0;
extern "C" char g_trailEventMessageBuffer_00416680_20260603[1] = {0};
extern "C" void* g_slaughterOxTextArgument_00416680_20260603 = 0;
extern "C" short g_slaughterOxDialogChoice_00416680_20260603 = 0;
extern "C" char g_slaughterOxQuantityText_00416680_20260603[1] = {0};
extern "C" const char g_countAndUnitFormat_00416680_20260603[] = "";
extern "C" const char g_countOnlyFormat_00416680_20260603[] = "";

extern "C" LoadStringAFn_00416680_20260603
    PTR_LoadStringA_00416680_20260603 = 0;
extern "C" int (__cdecl *PTR_wsprintfA_00416680_20260603)(
    char* buffer,
    const char* format,
    ...) = 0;
extern "C" unsigned long (__stdcall *PTR_SendMessageA_00416680_20260603)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam) = 0;

extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(const void* party);
extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);

#pragma pack(push, 1)
struct TrailEventTextState_00416680_20260603 {
    char reserved_00[8];
    void* first_argument;

    void OtSetTrailEventTextDependency_20260603(int string_id);
};

struct TrailEventRunner_00416680_20260603 {
    char reserved_00[6];
    short message_count;
    char reserved_08[0x22];
    int no_food_followup_pending;

    void OtPrimeActiveTrailEventContextDependency_20260603();
    void OtSetTrailDelayDaysDependency_20260603(short days);
    void OtRunSlaughterOxForFoodEvent_20260603_Wip();
};
#pragma pack(pop)

extern "C" TrailEventTextState_00416680_20260603
    g_trailEventRuntimeState_00416680_20260603 = {{0}, 0};

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailEventRunner_00416680_20260603::
    OtRunSlaughterOxForFoodEvent_20260603_Wip()
{
    char ox_unit_text[32];
    register TrailEventRunner_00416680_20260603* event = this;

    event->OtPrimeActiveTrailEventContextDependency_20260603();
    if (event->no_food_followup_pending != 0 &&
        *(short*)(g_journeyState_00416680_20260603 + 0x9c) == 0) {
        register LoadStringAFn_00416680_20260603 load_string =
            PTR_LoadStringA_00416680_20260603;

        load_string(
            g_appInstance_00416680_20260603,
            (*(short*)(g_journeyState_00416680_20260603 + 0x96) > 1) + 0x384,
            ox_unit_text,
            0x1d);
        PTR_wsprintfA_00416680_20260603(
            g_slaughterOxQuantityText_00416680_20260603,
            g_countAndUnitFormat_00416680_20260603,
            (int)*(short*)(g_journeyState_00416680_20260603 + 0x96),
            ox_unit_text);

        g_slaughterOxTextArgument_00416680_20260603 =
            g_slaughterOxQuantityText_00416680_20260603;
        g_trailEventRuntimeState_00416680_20260603
            .OtSetTrailEventTextDependency_20260603(0x2cc);
        g_slaughterOxDialogChoice_00416680_20260603 = -1;

        if (OtCountLivingPartyMembers_RealCpp(
                g_journeyState_00416680_20260603) > 0 ||
            event->message_count == 1) {
            PTR_SendMessageA_00416680_20260603(
                g_trailEventDialogWindow_00416680_20260603,
                0x477,
                (unsigned short)event->message_count,
                (long)g_trailEventMessageBuffer_00416680_20260603);
        }

        if (g_slaughterOxDialogChoice_00416680_20260603 != 6 &&
            g_slaughterOxDialogChoice_00416680_20260603 != 1) {
            event->no_food_followup_pending = 0;
            return;
        }

        event->OtSetTrailDelayDaysDependency_20260603(1);

        short recovered_food =
            (short)(OtRandomBelow_RealCpp(100) + 0xaf);
        register int recovered_food_for_text = recovered_food;
        register char* food_journey = g_journeyState_00416680_20260603;
        if (2000 < *(short*)(food_journey + 0xa4) +
                   recovered_food_for_text) {
            recovered_food =
                (short)(2000 - *(short*)(food_journey + 0xa4));
        }
        *(short*)(food_journey + 0xa6) = recovered_food;
        *(short*)(g_journeyState_00416680_20260603 + 0x98) = 0;

        register char* count_journey = g_journeyState_00416680_20260603;
        register char* flag_journey = g_journeyState_00416680_20260603;
        short* oxen_count =
            (short*)(count_journey + 0x96);
        short oxen_remaining = *oxen_count;
        --oxen_remaining;
        unsigned short flags =
            *(unsigned short*)(flag_journey + 0x5a);
        unsigned short no_oxen_flag = (unsigned short)(flags & 1);

        if (no_oxen_flag != 0 && oxen_remaining > 0) {
            if (no_oxen_flag != 0) {
                *(unsigned short*)(flag_journey + 0x5a) =
                    (unsigned short)(flags ^ 1);
            }
            if (*(short*)(flag_journey + 0x98) != 0) {
                *(short*)(flag_journey + 0x98) = 0;
                --oxen_remaining;
            }
        }
        *oxen_count = oxen_remaining;

        if (*(short*)(g_journeyState_00416680_20260603 + 0x96) == 0) {
            *(unsigned char*)(g_journeyState_00416680_20260603 + 0x5a) =
                (unsigned char)(
                    *(unsigned char*)(
                        g_journeyState_00416680_20260603 + 0x5a) | 1);
        }

        PTR_wsprintfA_00416680_20260603(
            g_slaughterOxQuantityText_00416680_20260603,
            g_countOnlyFormat_00416680_20260603,
            recovered_food_for_text);
        g_trailEventRuntimeState_00416680_20260603
            .OtSetTrailEventTextDependency_20260603(0x2cd);

        if (OtCountLivingPartyMembers_RealCpp(
                g_journeyState_00416680_20260603) > 0 ||
            event->message_count == 1) {
            PTR_SendMessageA_00416680_20260603(
                g_trailEventDialogWindow_00416680_20260603,
                0x477,
                (unsigned short)event->message_count,
                (long)g_trailEventMessageBuffer_00416680_20260603);
        }
    }
}

#pragma optimize("", on)

#endif
