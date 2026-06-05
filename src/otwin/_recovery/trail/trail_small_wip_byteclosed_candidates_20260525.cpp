// Isolated readable candidates for compact trail WIP rows.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__cdecl *WsprintfAFn_00411fd0)(
    char* buffer,
    const char* format,
    ...);
typedef unsigned int (__stdcall *GetPrivateProfileIntAFn_00411fd0)(
    const char* section,
    const char* key,
    int default_value,
    const char* file_name);
typedef unsigned long (__stdcall *GetPrivateProfileStringAFn_00411fd0)(
    const char* section,
    const char* key,
    const char* default_value,
    char* buffer,
    unsigned int buffer_count,
    const char* file_name);
typedef int (__stdcall *LoadStringAFn_004177e0_20260525)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char* buffer,
    const char* format,
    ...);
extern "C" __declspec(dllimport) unsigned int __stdcall GetPrivateProfileIntA(
    const char* section,
    const char* key,
    int default_value,
    const char* file_name);
extern "C" __declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(
    const char* section,
    const char* key,
    const char* default_value,
    char* buffer,
    unsigned int buffer_count,
    const char* file_name);

extern "C" void* g_appInstance;
extern "C" unsigned long DAT_0043a094;
extern "C" unsigned int g_trailEventTextArgument;
extern "C" void* g_trailEventDialogWindow;
extern "C" char g_trailEventMessageBuffer[];
extern "C" const LoadStringAFn_004177e0_20260525 PTR_LoadStringA_004177e0;
extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(const void* party);
extern "C" unsigned long (__stdcall *PTR_SendMessageA_0040feb0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

extern "C" WsprintfAFn_00411fd0 PTR_wsprintfA_0041ac20;
extern "C" unsigned int (__stdcall *PTR_GetPrivateProfileIntA_0042fc30)(
    const char* section,
    const char* key,
    int default_value,
    const char* file_name) = 0;
extern "C" unsigned long (__stdcall *PTR_GetPrivateProfileStringA_0042fc30)(
    const char* section,
    const char* key,
    const char* default_value,
    char* buffer,
    unsigned int buffer_count,
    const char* file_name);

extern "C" short g_firstTrailRoute_00437008 = 0;
extern "C" short g_lastTrailRoute_0043700c = 0;
extern "C" void __fastcall OtResetRouteSegmentProgress_00418c90(int route);
extern "C" void __cdecl OtResetRouteSegmentProgressCdecl_00418c90(int route);
extern "C" char g_trailStatusDirty_0043b89c = 0;
extern "C" char g_trailDailyStateDirty_0043b70c = 0;

extern "C" const char g_zoneFormat_00439c28[] = "Zone %d";
extern "C" const char g_graveLastLandmark_00439c14[] = "GraveLastLandmark";
extern "C" const char g_graveNextLandmark_00439c00[] = "GraveNextLandmark";
extern "C" const char g_graveMilesToNext_00439bec[] = "GraveMilesToNext";
extern "C" const char g_graveName_00439be0[] = "GraveName";
extern "C" const char g_epitaph_00439bd8[] = "Epitaph";
extern "C" const char g_emptyString_004395ac[] = "";
extern "C" const char* PTR_s_oregon_ini_004390dc = "oregon.ini";

#pragma pack(push, 1)
struct GraveEpitaphState_00411fd0_20260525 {
    short cached_zone;
    short last_landmark;
    short next_landmark;
    short miles_to_next;
    char name[15];
    char epitaph[45];
    short reserved_44;
    short reserved_46;
};

struct JourneyState_0041a000_20260525 {
    char pad_000[0x58];
    short daily_distance;
    short daily_pace;
    short daily_rations;
    short daily_health;
    short daily_weather;
    short pad_060[20];
    short route_flags[5];
    short current_zone;
    short pace;
    short rations;
    short health;
    short weather;
    short oxen_state;
    short supplies_state;
    short food_from_plants;
    short food_from_hunting;
    short trade_state;
    short travel_state;
    short river_state;
    short trail_action;
    short location_state;
    short route_event;
    int last_random_event;
    short event_cooldown;
    short event_delay;
    short event_variant;
    short pad_0b0[48];
    short party_status[5];
    short party_pending[5];
    short trail_screen_state;
};

struct JourneyStateDefaults_0041a000_20260525 {
    char reserved_000[0x58];
    short daily_distance;
    short daily_pace;
    short daily_rations;
    short daily_health;
    unsigned long route_flags[10];
    short river_state;
    short trail_action;
    short current_zone;
    short oxen_state;
    short rations;
    short health;
    short weather;
    short trade_state;
    short supplies_state;
    short travel_state;
    short location_state;
    short route_event;
    short food_from_plants;
    short event_value_a;
    short event_value_b;
    short event_cooldown;
    int last_random_event;
    short food_from_hunting;
    char reserved_0ae[0x10];
    short event_delay;
    char reserved_0c0[0x4c];
    short party_status[5];
    short party_pending[5];
    short party_pending_tail;
    short trail_screen_state;

    void OtJourneyInitStateDefaultsOrdered_0041a000();
    void OtJourneyInitStateDefaultsOrderedAlt2_0041a000();
    void OtJourneyInitStateDefaultsOrderedAlt3_0041a000();
    void OtJourneyInitStateDefaultsOrderedAlt4_0041a000();
#if defined(OTWIN_ENABLE_JOURNEY_DEFAULTS_0041A000_PROBES)
    void OtJourneyInitStateDefaultsMaskClosedFELTDR_0041a000();
#endif
};

struct TrailEventJourneyState_20260525 {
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

struct TrailEventTextState_20260525 {
    void* first_argument;

    void OtSetText_0041ac80_20260525(int string_id);
    void OtSetText_00417520_20260525(int string_id);
    void OtSetText_004177e0_20260525(int string_id);
};

struct TrailEventRunner_00416b90_20260525 {
    char reserved_00[6];
    short message_count;
    char reserved_08[8];
    unsigned short food_gift_message_ids[8];
    char reserved_18[0x12];
    int party_member_event_pending[5];

    void OtPrime_00416b90_20260525();
    void OtRunWildFruitEvent_00416b90_20260525();
};

struct TrailEventRunner_00417520_20260525 {
    char reserved_00[6];
    short message_count;
    char reserved_08[8];
    unsigned short food_gift_message_ids[8];

    void OtPrime_00417520_20260525();
    void OtRunIndianFoodGiftEvent_00417520_20260525();
};

struct TrailEventRunner_004177e0_20260525 {
    char reserved_00[6];
    short message_count;

    void OtPrime_004177e0_20260525();
    void OtRunNoGrassForOxenEvent_004177e0_20260525();
};
#pragma pack(pop)

extern "C" TrailEventJourneyState_20260525* g_journeyState;
extern "C" TrailEventTextState_20260525 g_trailEventRuntimeState;

void TrailEventRunner_00416b90_20260525::OtPrime_00416b90_20260525() {}
void TrailEventRunner_00417520_20260525::OtPrime_00417520_20260525() {}
void TrailEventRunner_004177e0_20260525::OtPrime_004177e0_20260525() {}
void TrailEventTextState_20260525::OtSetText_0041ac80_20260525(int) {}
void TrailEventTextState_20260525::OtSetText_00417520_20260525(int) {}
void TrailEventTextState_20260525::OtSetText_004177e0_20260525(int) {}

extern "C" void __fastcall OtResetRouteSegmentProgress_00418c90(int)
{
}

extern "C" void __cdecl OtResetRouteSegmentProgressCdecl_00418c90(int)
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __fastcall OtRefreshGraveEpitaphIniCache_00411fd0_20260525(
    GraveEpitaphState_00411fd0_20260525* state)
{
    char section[12];
    short zone = *reinterpret_cast<short*>(DAT_0043a094 + 6);

    if (state->cached_zone != zone) {
        GetPrivateProfileIntAFn_00411fd0 get_int = GetPrivateProfileIntA;

        state->cached_zone = zone;
        wsprintfA(section, g_zoneFormat_00439c28, static_cast<int>(zone));
        state->last_landmark = static_cast<short>(
            get_int(
                section, g_graveLastLandmark_00439c14, -1, PTR_s_oregon_ini_004390dc));
        state->next_landmark = static_cast<short>(
            get_int(
                section, g_graveNextLandmark_00439c00, -1, PTR_s_oregon_ini_004390dc));
        state->miles_to_next = static_cast<short>(
            get_int(
                section, g_graveMilesToNext_00439bec, -1, PTR_s_oregon_ini_004390dc));
        GetPrivateProfileStringAFn_00411fd0 get_string = GetPrivateProfileStringA;
        get_string(
            section, g_graveName_00439be0, g_emptyString_004395ac,
            state->name, 0xf, PTR_s_oregon_ini_004390dc);
        get_string(
            section, g_epitaph_00439bd8, g_emptyString_004395ac,
            state->epitaph, 0x2d, PTR_s_oregon_ini_004390dc);
        *reinterpret_cast<unsigned long*>(&state->reserved_44) = 0;
    }
}

extern "C" void __fastcall OtJourneyInitStateDefaults_0041a000_20260525(
    JourneyState_0041a000_20260525* state)
{
    state->trail_action = 0;
    state->river_state = 0;
    state->daily_health = 0;
    state->daily_rations = 0;
    state->daily_pace = 0;
    state->trail_screen_state = 0;
    state->party_pending[4] = 0;
    state->event_delay = 0;
    state->weather = 0;
    state->health = 0;
    state->rations = 0;
    state->food_from_hunting = 0;
    state->daily_distance = 0;
    state->supplies_state = 0;
    state->current_zone = 0;
    state->event_cooldown = 0;
    state->last_random_event = 0;
    state->route_event = 0;
    state->location_state = 0;
    state->travel_state = 0;
    state->trade_state = 0;
    state->food_from_plants = 0;
    state->pace = 0;

    for (int party_slot = 0; party_slot < 5; ++party_slot) {
        state->party_pending[party_slot] = 0;
        state->party_status[party_slot] = 0;
    }

    for (int route_slot = 0; route_slot < 10; ++route_slot) {
        reinterpret_cast<unsigned long*>(state->route_flags)[route_slot] = 0;
    }

    state->oxen_state = 0;
    for (int route = static_cast<int>(g_firstTrailRoute_00437008);
         route <= static_cast<int>(g_lastTrailRoute_0043700c);
         ++route) {
        OtResetRouteSegmentProgress_00418c90(route);
    }

    g_trailStatusDirty_0043b89c = 0;
    g_trailDailyStateDirty_0043b70c = 0;
}

void JourneyStateDefaults_0041a000_20260525::
    OtJourneyInitStateDefaultsOrdered_0041a000()
{
    trail_action = 0;
    river_state = 0;
    daily_health = 0;
    daily_rations = 0;
    daily_pace = 0;
    trail_screen_state = 0;
    party_pending_tail = 0;
    event_delay = 0;
    weather = 0;
    health = 0;
    rations = 0;
    food_from_hunting = 0;
    daily_distance = 0;
    supplies_state = 0;
    current_zone = 0;
    event_cooldown = 0;
    event_value_b = 0;
    event_value_a = 0;
    food_from_plants = 0;
    last_random_event = 0;
    route_event = 0;
    location_state = 0;
    travel_state = 0;
    trade_state = 0;

    for (int party_slot = 0; party_slot < 5; ++party_slot) {
        party_pending[party_slot] = 0;
        party_status[party_slot] = 0;
    }

    for (int route_slot = 0; route_slot < 10; ++route_slot) {
        route_flags[route_slot] = 0;
    }

    oxen_state = 0;

    int route = g_firstTrailRoute_00437008;
    int last_route = g_lastTrailRoute_0043700c;
    while (route <= last_route) {
        OtResetRouteSegmentProgressCdecl_00418c90(route);
        ++route;
    }

    g_trailStatusDirty_0043b89c = 0;
    g_trailDailyStateDirty_0043b70c = 0;
}

void JourneyStateDefaults_0041a000_20260525::
    OtJourneyInitStateDefaultsOrderedAlt2_0041a000()
{
    int* random_event_slot = &last_random_event;

    trail_action = 0;
    river_state = 0;
    daily_health = 0;
    daily_rations = 0;
    daily_pace = 0;
    trail_screen_state = 0;
    party_pending_tail = 0;
    event_delay = 0;
    weather = 0;
    health = 0;
    rations = 0;
    food_from_hunting = 0;
    daily_distance = 0;
    supplies_state = 0;
    current_zone = 0;
    event_cooldown = 0;
    event_value_b = 0;
    event_value_a = 0;
    food_from_plants = 0;
    *random_event_slot = 0;
    route_event = 0;
    location_state = 0;
    travel_state = 0;
    trade_state = 0;

    for (int party_slot = 0; party_slot < 5; ++party_slot) {
        party_pending[party_slot] = 0;
        party_status[party_slot] = 0;
    }

    for (int route_slot = 0; route_slot < 10; ++route_slot) {
        route_flags[route_slot] = 0;
    }

    oxen_state = 0;

    int last_route;
    int route;
    route = g_firstTrailRoute_00437008;
    last_route = g_lastTrailRoute_0043700c;
    while (route <= last_route) {
        OtResetRouteSegmentProgressCdecl_00418c90(route);
        ++route;
    }

    g_trailStatusDirty_0043b89c = 0;
    g_trailDailyStateDirty_0043b70c = 0;
}

void JourneyStateDefaults_0041a000_20260525::
    OtJourneyInitStateDefaultsOrderedAlt3_0041a000()
{
    trail_action = 0;
    river_state = 0;
    daily_health = 0;
    daily_rations = 0;
    daily_pace = 0;
    trail_screen_state = 0;
    party_pending_tail = 0;
    event_delay = 0;
    weather = 0;
    health = 0;
    rations = 0;
    food_from_hunting = 0;
    daily_distance = 0;
    supplies_state = 0;
    current_zone = 0;
    event_cooldown = 0;
    event_value_b = 0;
    event_value_a = 0;
    food_from_plants = 0;
    last_random_event = 0;
    route_event = 0;
    location_state = 0;
    travel_state = 0;
    trade_state = 0;

    for (int party_slot = 0; party_slot < 5; ++party_slot) {
        party_pending[party_slot] = 0;
        party_status[party_slot] = 0;
    }

    for (int route_slot = 0; route_slot < 10; ++route_slot) {
        route_flags[route_slot] = 0;
    }

    oxen_state = 0;

    int route = g_firstTrailRoute_00437008;
    int last_route = g_lastTrailRoute_0043700c;
    while (route <= last_route) {
        OtResetRouteSegmentProgressCdecl_00418c90(route);
        ++route;
    }

    g_trailStatusDirty_0043b89c = 0;
    g_trailDailyStateDirty_0043b70c = 0;
}

void JourneyStateDefaults_0041a000_20260525::
    OtJourneyInitStateDefaultsOrderedAlt4_0041a000()
{
    int* random_event_slot = &last_random_event;

    trail_action = 0;
    river_state = 0;
    daily_health = 0;
    daily_rations = 0;
    daily_pace = 0;
    trail_screen_state = 0;
    party_pending_tail = 0;
    event_delay = 0;
    weather = 0;
    health = 0;
    rations = 0;
    food_from_hunting = 0;
    daily_distance = 0;
    supplies_state = 0;
    current_zone = 0;
    event_cooldown = 0;
    event_value_b = 0;
    event_value_a = 0;
    food_from_plants = 0;
    *random_event_slot = 0;
    route_event = 0;

    short* party_cursor = party_pending;
    location_state = 0;
    int party_count = 5;
    travel_state = 0;
    trade_state = 0;
    do {
        *party_cursor = 0;
        party_cursor[-5] = 0;
        ++party_cursor;
        --party_count;
    } while (party_count != 0);

    for (int route_slot = 0; route_slot < 10; ++route_slot) {
        route_flags[route_slot] = 0;
    }

    oxen_state = 0;

    int route = g_firstTrailRoute_00437008;
    int last_route = g_lastTrailRoute_0043700c;
    while (route <= last_route) {
        OtResetRouteSegmentProgressCdecl_00418c90(route);
        ++route;
    }

    g_trailStatusDirty_0043b89c = 0;
    g_trailDailyStateDirty_0043b70c = 0;
}

#if defined(OTWIN_ENABLE_JOURNEY_DEFAULTS_0041A000_PROBES)
void JourneyStateDefaults_0041a000_20260525::
    OtJourneyInitStateDefaultsMaskClosedFELTDR_0041a000()
{
    int* random_event_slot = &last_random_event;

    trail_action = 0;
    river_state = 0;
    daily_health = 0;
    daily_rations = 0;
    daily_pace = 0;
    trail_screen_state = 0;
    party_pending_tail = 0;
    event_delay = 0;
    weather = 0;
    health = 0;
    rations = 0;
    food_from_hunting = 0;
    daily_distance = 0;
    supplies_state = 0;
    current_zone = 0;
    event_cooldown = 0;
    event_value_b = 0;
    event_value_a = 0;
    food_from_plants = 0;
    route_event = 0;
    location_state = 0;
    travel_state = 0;
    trade_state = 0;
    last_random_event = 0;

    for (int party_slot = 0; party_slot < 5; ++party_slot) {
        party_pending[party_slot] = 0;
        party_status[party_slot] = 0;
    }

    for (int route_slot = 0; route_slot < 10; ++route_slot) {
        route_flags[route_slot] = 0;
    }

    oxen_state = 0;

    int last_route;
    int route;
    route = g_firstTrailRoute_00437008;
    last_route = g_lastTrailRoute_0043700c;
    while (route <= last_route) {
        OtResetRouteSegmentProgressCdecl_00418c90(route);
        ++route;
    }

    g_trailStatusDirty_0043b89c = 0;
    g_trailDailyStateDirty_0043b70c = 0;
}
#endif

void TrailEventRunner_00416b90_20260525::OtRunWildFruitEvent_00416b90_20260525()
{
    short bonus = 0x14;
    short total_food = static_cast<short>(
        g_journeyState->food_from_plants + g_journeyState->food_from_hunting);
    TrailEventRunner_00416b90_20260525* event = this;

    event->OtPrime_00416b90_20260525();
    if (2000 < total_food + 0x14) {
        bonus = static_cast<short>(2000 - total_food);
    }

    short* hunting_food = &g_journeyState->food_from_hunting;
    register short new_hunting_food = static_cast<short>(*hunting_food + bonus);
    int combined_food = new_hunting_food;
    combined_food += g_journeyState->food_from_plants;

    if (combined_food > 2000) {
        *hunting_food = static_cast<short>(2000 - g_journeyState->food_from_plants);
    } else {
        *hunting_food = new_hunting_food;
    }

    g_trailEventRuntimeState.OtSetText_0041ac80_20260525(0x2dc);

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}

void TrailEventRunner_00417520_20260525::OtRunIndianFoodGiftEvent_00417520_20260525()
{
    int message_index;
    int current_route = g_journeyState->current_route;
    TrailEventRunner_00417520_20260525* event = this;

    event->OtPrime_00417520_20260525();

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
    } else if (g_journeyState->current_route <= 10) {
        message_index = 0;
    } else {
        message_index = 1;
    }

    TrailEventJourneyState_20260525* journey = g_journeyState;
    g_trailEventTextArgument = event->food_gift_message_ids[message_index];
    short* hunting_food = &journey->food_from_hunting;
    journey = g_journeyState;

    short new_hunting_food = static_cast<short>(*hunting_food + 30);
    short plant_food = journey->food_from_plants;
    if (new_hunting_food + plant_food > 2000) {
        *hunting_food = static_cast<short>(2000 - plant_food);
    } else {
        *hunting_food = new_hunting_food;
    }

    g_trailEventRuntimeState.OtSetText_00417520_20260525(0x310);

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
        event->message_count == 1) {
        PTR_SendMessageA_0040feb0(
            g_trailEventDialogWindow,
            0x477,
            static_cast<unsigned short>(event->message_count),
            reinterpret_cast<long>(g_trailEventMessageBuffer));
    }
}

void TrailEventRunner_004177e0_20260525::OtRunNoGrassForOxenEvent_004177e0_20260525()
{
    char ox_text[12];
    TrailEventRunner_004177e0_20260525* event = this;

    if (g_journeyState->oxen_count != 0) {
        event->OtPrime_004177e0_20260525();

        PTR_LoadStringA_004177e0(
            g_appInstance,
            (g_journeyState->oxen_count > 1) + 0x384,
            ox_text,
            9);

        g_trailEventTextArgument = reinterpret_cast<unsigned int>(ox_text);
        g_trailEventRuntimeState.OtSetText_004177e0_20260525(0x320);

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
