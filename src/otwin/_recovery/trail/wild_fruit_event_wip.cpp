// Semantic recovery candidate for OtRunWildFruitEvent @ 0x00416b90.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_trailEventDialogWindow;
extern "C" char g_trailEventMessageBuffer[];
extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(const void* party);
extern "C" unsigned long (__stdcall *PTR_SendMessageA_0040feb0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

#pragma pack(push, 1)
struct JourneyState_00416b90 {
    char reserved_000[0xa4];
    short food_from_plants;
    short food_from_hunting;
};

struct TrailEventTextRuntime_0041aac0_20260603 {
    void* first_argument;

    char* OtFormatGameMessageText_0001ac80_ProductWip(int string_id);
};

struct TrailEventRunner_00416c50 {
    char reserved_00[6];
    short message_count;
    char reserved_08[0x22];
    int party_member_event_pending[5];

    void OtPrimeActiveTrailEventContextDependency_RealCpp();
    void OtRunWildFruitEvent_00016b90_SemanticCandidate();
    void OtRunWildFruitEventAlt1_00016b90_SemanticCandidate();
};
#pragma pack(pop)

extern "C" JourneyState_00416b90* g_journeyState;
extern "C" TrailEventTextRuntime_0041aac0_20260603 g_trailEventRuntimeState;

#pragma optimize("s", off)
#pragma optimize("t", on)

// Awards the wild-fruit food bonus, clamps the combined food supply to
// 2000 lb, then posts the event text when the party/dialog state allows it.
void TrailEventRunner_00416c50::OtRunWildFruitEvent_00016b90_SemanticCandidate()
{
    short bonus = 0x14;
    short total_food = static_cast<short>(
        g_journeyState->food_from_plants + g_journeyState->food_from_hunting);
    TrailEventRunner_00416c50* event = this;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    if (2000 < total_food + 0x14) {
        bonus = static_cast<short>(2000 - total_food);
    }

    short* dst = &g_journeyState->food_from_hunting;
    register short new_food_hunting = static_cast<short>(*dst + bonus);
    if (new_food_hunting + g_journeyState->food_from_plants > 2000) {
        *dst = static_cast<short>(2000 - g_journeyState->food_from_plants);
    } else {
        *dst = new_food_hunting;
    }

    g_trailEventRuntimeState.OtFormatGameMessageText_0001ac80_ProductWip(0x2dc);

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}

// Same event flow as the primary candidate, with the post-award total written
// as an explicit accumulator to test VC4's 16-bit register assignment.
void TrailEventRunner_00416c50::OtRunWildFruitEventAlt1_00016b90_SemanticCandidate()
{
    short bonus = 0x14;
    short total_food = static_cast<short>(
        g_journeyState->food_from_plants + g_journeyState->food_from_hunting);
    TrailEventRunner_00416c50* event = this;

    event->OtPrimeActiveTrailEventContextDependency_RealCpp();
    if (2000 < total_food + 0x14) {
        bonus = static_cast<short>(2000 - total_food);
    }

    short* dst = &g_journeyState->food_from_hunting;
    register short new_food_hunting = static_cast<short>(*dst + bonus);
    int combined_food = new_food_hunting;
    combined_food += g_journeyState->food_from_plants;

    if (combined_food > 2000) {
        *dst = static_cast<short>(2000 - g_journeyState->food_from_plants);
    } else {
        *dst = new_food_hunting;
    }

    g_trailEventRuntimeState.OtFormatGameMessageText_0001ac80_ProductWip(0x2dc);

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
