// Isolated byte-closure candidates for compact trail event WIP rows.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *LoadStringAFn_004177e0_TrailClosed)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);

extern "C" void* g_appInstance;
extern "C" unsigned int g_trailEventTextArgument;
extern "C" void* g_trailEventDialogWindow;
extern "C" char g_trailEventMessageBuffer[];
extern "C" const LoadStringAFn_004177e0_TrailClosed PTR_LoadStringA_004177e0;
extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(const void* party);
extern "C" unsigned long (__stdcall *PTR_SendMessageA_0040feb0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

#pragma pack(push, 1)
struct JourneyState_00416b90_TrailClosed {
    char reserved_000[0xa4];
    short food_from_plants;
    short food_from_hunting;
};

struct JourneyState_00417520_TrailClosed {
    char reserved_000[0x56];
    short route_progress_marker;
    char reserved_058[0x36];
    short current_route;
    char reserved_090[0x14];
    short food_from_plants;
    short food_from_hunting;
};

struct JourneyState_004177e0_TrailClosed {
    char reserved_000[0x96];
    short oxen_count;
};

struct TrailEventJourneyState_TrailClosed {
    char reserved_000[0x56];
    short route_progress_marker;
    char reserved_058[0x36];
    short current_route;
    char reserved_090[0x06];
    short oxen_count;
    char reserved_098[0x0c];
    short food_from_plants;
    short food_from_hunting;
};

struct TrailEventTextState_TrailClosed {
    void* first_argument;

    void OtSetTrailEventTextDependency_0041ac80_TrailClosed(int string_id);
    void OtSetTrailEventTextDependency_00417520_TrailClosed(int string_id);
    void OtSetTrailEventTextDependency_004177e0_TrailClosed(int string_id);
};

struct TrailEventRunner_00416b90_TrailClosed {
    char reserved_00[6];
    short message_count;
    char reserved_08[0x22];
    int party_member_event_pending[5];

    void OtPrimeActiveTrailEventContextDependency_00416b90_TrailClosed();
    void OtRunWildFruitEventAlt2_00016b90_TrailClosed();
    void OtRunWildFruitEventAlt3_00016b90_TrailClosed();
};

struct TrailEventRunner_00417520_TrailClosed {
    char reserved_00[6];
    short message_count;
    char reserved_08[8];
    unsigned short food_gift_message_ids[8];

    void OtPrimeActiveTrailEventContextDependency_00417520_TrailClosed();
    void OtRunIndianFoodGiftEventAlt5_00017520_TrailClosed();
};

struct TrailEventRunner_004177e0_TrailClosed {
    char reserved_00[6];
    short message_count;

    void OtPrimeActiveTrailEventContextDependency_004177e0_TrailClosed();
    void OtRunNoGrassForOxenEventAlt2_000177e0_TrailClosed();
};
#pragma pack(pop)

extern "C" TrailEventJourneyState_TrailClosed* g_journeyState;
extern "C" TrailEventTextState_TrailClosed g_trailEventRuntimeState;

void TrailEventRunner_00416b90_TrailClosed::
    OtPrimeActiveTrailEventContextDependency_00416b90_TrailClosed()
{
}

void TrailEventTextState_TrailClosed::
    OtSetTrailEventTextDependency_0041ac80_TrailClosed(int)
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

// Awards the wild-fruit food bonus, preserving VC4's short accumulator shape.
void TrailEventRunner_00416b90_TrailClosed::
    OtRunWildFruitEventAlt2_00016b90_TrailClosed()
{
    short bonus = 0x14;
    short total_food = static_cast<short>(
        g_journeyState->food_from_plants + g_journeyState->food_from_hunting);
    TrailEventRunner_00416b90_TrailClosed* event = this;

    event->OtPrimeActiveTrailEventContextDependency_00416b90_TrailClosed();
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

    g_trailEventRuntimeState.OtSetTrailEventTextDependency_0041ac80_TrailClosed(
        0x2dc);

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}

void TrailEventRunner_00416b90_TrailClosed::
    OtRunWildFruitEventAlt3_00016b90_TrailClosed()
{
    short bonus = 0x14;
    short total_food = static_cast<short>(
        g_journeyState->food_from_plants + g_journeyState->food_from_hunting);
    TrailEventRunner_00416b90_TrailClosed* event = this;

    event->OtPrimeActiveTrailEventContextDependency_00416b90_TrailClosed();
    if (2000 < total_food + 0x14) {
        bonus = static_cast<short>(2000 - total_food);
    }

    short* dst = &g_journeyState->food_from_hunting;
    register short new_food_hunting = static_cast<short>(*dst + bonus);
    int combined_food = g_journeyState->food_from_plants;
    combined_food += new_food_hunting;

    if (combined_food > 2000) {
        *dst = static_cast<short>(2000 - g_journeyState->food_from_plants);
    } else {
        *dst = new_food_hunting;
    }

    g_trailEventRuntimeState.OtSetTrailEventTextDependency_0041ac80_TrailClosed(
        0x2dc);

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

void TrailEventRunner_00417520_TrailClosed::
    OtPrimeActiveTrailEventContextDependency_00417520_TrailClosed()
{
}

void TrailEventTextState_TrailClosed::
    OtSetTrailEventTextDependency_00417520_TrailClosed(int)
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

// Selects the route-specific food-gift text and caps the added food at 2000 lb.
void TrailEventRunner_00417520_TrailClosed::
    OtRunIndianFoodGiftEventAlt5_00017520_TrailClosed()
{
    int message_index;
    int current_route = g_journeyState->current_route;
    TrailEventRunner_00417520_TrailClosed* event = this;
    TrailEventJourneyState_TrailClosed* journey;
    short* food_from_hunting;
    short plant_food;
    short new_hunting_food;

    event->OtPrimeActiveTrailEventContextDependency_00417520_TrailClosed();

    if (g_journeyState->route_progress_marker <= 10) {
        switch (current_route) {
        case 0:
        case 1:
        case 2:
        case 3:
            message_index = 2;
            break;
        case 4:
        case 5:
            message_index = 3;
            break;
        case 6:
        case 7:
            message_index = 4;
            break;
        case 8:
        case 9:
        case 10:
            message_index = 5;
            break;
        case 11:
        case 12:
        case 13:
            message_index = 6;
            break;
        default:
            message_index = 7;
            break;
        }
    } else {
        if (g_journeyState->current_route <= 10) {
            message_index = 0;
        } else {
            message_index = 1;
        }
    }

    journey = g_journeyState;
    g_trailEventTextArgument = event->food_gift_message_ids[message_index];
    food_from_hunting = &journey->food_from_hunting;
    journey = g_journeyState;

    new_hunting_food = static_cast<short>(*food_from_hunting + 30);
    plant_food = journey->food_from_plants;
    if (new_hunting_food + plant_food > 2000) {
        *food_from_hunting = static_cast<short>(2000 - plant_food);
    } else {
        *food_from_hunting = new_hunting_food;
    }

    g_trailEventRuntimeState.OtSetTrailEventTextDependency_00417520_TrailClosed(
        0x310);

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

void TrailEventRunner_004177e0_TrailClosed::
    OtPrimeActiveTrailEventContextDependency_004177e0_TrailClosed()
{
}

void TrailEventTextState_TrailClosed::
    OtSetTrailEventTextDependency_004177e0_TrailClosed(int)
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

// Formats the current ox count as "ox"/"oxen" and posts the no-grass event.
void TrailEventRunner_004177e0_TrailClosed::
    OtRunNoGrassForOxenEventAlt2_000177e0_TrailClosed()
{
    char ox_text[12];
    TrailEventRunner_004177e0_TrailClosed* event = this;

    if (g_journeyState->oxen_count != 0) {
        event->OtPrimeActiveTrailEventContextDependency_004177e0_TrailClosed();

        PTR_LoadStringA_004177e0(
            g_appInstance,
            (g_journeyState->oxen_count > 1) + 0x384,
            ox_text,
            9);

        g_trailEventTextArgument = (unsigned int)ox_text;
        g_trailEventRuntimeState.OtSetTrailEventTextDependency_004177e0_TrailClosed(
            0x320);

        if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
            event->message_count == 1) {
            PTR_SendMessageA_0040feb0(
                g_trailEventDialogWindow,
                0x477,
                static_cast<unsigned short>(event->message_count),
                reinterpret_cast<long>(g_trailEventMessageBuffer));
        }
    }
}

#pragma optimize("", on)
