// Product semantic WIP for OtRefreshTrailStatusPanel @ 0x0042d5d0.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
#endif

typedef void* WindowHandle_0042d5d0;
typedef void* DeviceContext_0042d5d0;

extern "C" void* g_journeyState;
extern "C" void* g_activeRouteDescriptor;
extern "C" void* g_appInstance;
extern "C" void* g_resourceModule;
extern "C" void* g_gamePalette;

extern "C" __declspec(dllimport) WindowHandle_0042d5d0 __stdcall GetDlgItem(
    WindowHandle_0042d5d0 window,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall GetWindowTextA(
    WindowHandle_0042d5d0 window,
    char* text,
    int max_count);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    WindowHandle_0042d5d0 window,
    const char* text);
extern "C" __declspec(dllimport) DeviceContext_0042d5d0 __stdcall GetDC(
    WindowHandle_0042d5d0 window);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(
    WindowHandle_0042d5d0 window,
    DeviceContext_0042d5d0 dc);
extern "C" __declspec(dllimport) void* __stdcall SelectPalette(
    DeviceContext_0042d5d0 dc,
    void* palette,
    int force_background);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(
    DeviceContext_0042d5d0 dc);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* instance,
    unsigned int id,
    char* buffer,
    int max_count);
extern "C" __declspec(dllimport) int __stdcall IsWindow(
    WindowHandle_0042d5d0 window);
extern "C" __declspec(dllimport) int __stdcall PostMessageA(
    WindowHandle_0042d5d0 window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

extern "C" char* __cdecl strncpy(
    char* destination,
    const char* source,
    unsigned int count);
extern "C" char* __cdecl strcpy(char* destination, const char* source);
extern "C" char* __cdecl strcat(char* destination, const char* source);
extern "C" int __cdecl strcmp(const char* left, const char* right);
extern "C" char* __cdecl _itoa(int value, char* buffer, int radix);

extern "C" int __cdecl
OtGetPartyHealthClassStringIdAlt3_004195c0_39pct();

#pragma pack(push, 1)
struct JourneyStatusState_0042d5d0_ProductWip {
    char reserved_000[0x5a];
    unsigned short route_stop_flags;
    short current_route_mile;
    char reserved_05e[0x2c];
    short miles_to_next_landmark;
    char reserved_08c[4];
    short ration_level;
    short pace;
    char reserved_094[0x10];
    short food_whole;
    short food_fraction;
    char reserved_0a8[0x16];
    short daily_condition_value;
    char reserved_0c0[0x64];
    char date_text[0x28];
};

struct RouteDescriptor_0042d5d0_ProductWip {
    unsigned short route_id;
};

struct TrailConditionGaugeState_0042ad80_ProductWip {
    void OtDrawTrailConditionGauge_0042ad80_ProductWip(
        DeviceContext_0042d5d0 dc);
};

struct TrailSceneCaptionState_0042af80_20260603 {
    void OtDrawTrailSceneCaptionDirect_0042af80_RealCpp(
        DeviceContext_0042d5d0 dc);
};

struct TrailStatusPanelState_0042d5d0_ProductWip {
    char reserved_000[0x0a1c];
    int stopped;
    int river_crossing_mode;
    char reserved_a24[0x24];
    unsigned int travelled_distance;
    unsigned int total_distance;

    void OtRefreshTrailStatusPanel_0042d5d0_ProductWip(
        WindowHandle_0042d5d0 owner);
};

// Most trail runtimes hold this same object under its owning UI-state type.
// Keep the measured status-panel implementation above as the verifier target
// and expose the owner-class ABI as a semantic forwarding entry point.
struct TrailUiState_0042b370 {
    void OtRefreshTrailStatusPanel_0042d5d0_ProductWip(
        WindowHandle_0042d5d0 owner);
};
#pragma pack(pop)

#pragma data_seg(".otdat")
extern "C" __declspec(allocate(".otdat"))
WindowHandle_0042d5d0 g_trailStatusNotifyWindow_004390d0 = 0;
#pragma data_seg()

static const char g_trailLocationPrefix_0042d5d0[] = "To ";
static const char g_trailLocationSuffix_0042d5d0[] = ":";
static const char g_trailMotionStopped_0042d5d0[] = "Stopped";
static const char g_trailMotionRiverCrossing_0042d5d0[] = "River-crossing";
static const char g_trailMotionMoving_0042d5d0[] = "Moving";
static const char g_trailMotionWaiting_0042d5d0[] = "Waiting";
static const char g_trailMotionCamping_0042d5d0[] = "Camping";
static const char g_trailMotionDelayed_0042d5d0[] = "Delayed";
static const char g_trailMotionResting_0042d5d0[] = "Resting";

#pragma code_seg(".otsem")
#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma intrinsic(strcmp)

static void ClearStatusText_0042d5d0(char* text)
{
    unsigned long* clear = reinterpret_cast<unsigned long*>(text);
    for (int index = 0; index < 10; ++index) {
        clear[index] = 0;
    }
}

static void RefreshControlTextIfChanged_0042d5d0(
    WindowHandle_0042d5d0 owner,
    int control_id,
    const char* desired_text,
    char* current_text)
{
    GetWindowTextA(
        GetDlgItem(owner, control_id),
        current_text,
        0x27);
    if (strcmp(current_text, desired_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, control_id), desired_text);
    }
}

static const char* ResolveTrailMotionText_0042d5d0(
    const TrailStatusPanelState_0042d5d0_ProductWip* state,
    const JourneyStatusState_0042d5d0_ProductWip* journey)
{
    if (state->stopped == 1) {
        return g_trailMotionStopped_0042d5d0;
    }
    if ((journey->route_stop_flags & 0x10) != 0) {
        return g_trailMotionResting_0042d5d0;
    }
    if ((journey->route_stop_flags & 0x20) != 0) {
        return g_trailMotionDelayed_0042d5d0;
    }
    if (state->travelled_distance >= state->total_distance) {
        return g_trailMotionCamping_0042d5d0;
    }
    if ((journey->route_stop_flags & 0x40) != 0) {
        return g_trailMotionWaiting_0042d5d0;
    }
    if (state->river_crossing_mode == 0) {
        return g_trailMotionMoving_0042d5d0;
    }
    return g_trailMotionRiverCrossing_0042d5d0;
}

void TrailStatusPanelState_0042d5d0_ProductWip::
OtRefreshTrailStatusPanel_0042d5d0_ProductWip(
    WindowHandle_0042d5d0 owner)
{
    register TrailStatusPanelState_0042d5d0_ProductWip* state = this;
    JourneyStatusState_0042d5d0_ProductWip* journey =
        static_cast<JourneyStatusState_0042d5d0_ProductWip*>(
            g_journeyState);
    RouteDescriptor_0042d5d0_ProductWip* route =
        static_cast<RouteDescriptor_0042d5d0_ProductWip*>(
            g_activeRouteDescriptor);
    char desired_text[40];
    char current_text[40];
    int miles;
    DeviceContext_0042d5d0 dc;

    strncpy(desired_text, journey->date_text, 0x27);
    desired_text[0x27] = 0;
    RefreshControlTextIfChanged_0042d5d0(
        owner,
        0x1069,
        desired_text,
        current_text);

    dc = GetDC(owner);
    SelectPalette(dc, g_gamePalette, 0);
    RealizePalette(dc);
    reinterpret_cast<TrailConditionGaugeState_0042ad80_ProductWip*>(state)->
        OtDrawTrailConditionGauge_0042ad80_ProductWip(dc);
    reinterpret_cast<TrailSceneCaptionState_0042af80_20260603*>(state)->
        OtDrawTrailSceneCaptionDirect_0042af80_RealCpp(dc);
    ReleaseDC(owner, dc);

    ClearStatusText_0042d5d0(desired_text);
    strcpy(desired_text, g_trailLocationPrefix_0042d5d0);
    LoadStringA(
        g_appInstance,
        route->route_id * 0x10 + 0xdb,
        desired_text + 3,
        0x23);
    strcat(desired_text, g_trailLocationSuffix_0042d5d0);
    RefreshControlTextIfChanged_0042d5d0(
        owner,
        0x106c,
        desired_text,
        current_text);

    ClearStatusText_0042d5d0(desired_text);
    miles = journey->miles_to_next_landmark;
    if (miles < 0) {
        miles = 0;
    }
    _itoa(miles, desired_text, 10);
    RefreshControlTextIfChanged_0042d5d0(
        owner,
        0x106d,
        desired_text,
        current_text);

    ClearStatusText_0042d5d0(desired_text);
    _itoa(journey->current_route_mile, desired_text, 10);
    RefreshControlTextIfChanged_0042d5d0(
        owner,
        0x106f,
        desired_text,
        current_text);

    ClearStatusText_0042d5d0(desired_text);
    _itoa(
        journey->food_whole + journey->food_fraction,
        desired_text,
        10);
    RefreshControlTextIfChanged_0042d5d0(
        owner,
        0x1071,
        desired_text,
        current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceModule,
        journey->daily_condition_value / 35 + 0xb0,
        desired_text,
        0x27);
    RefreshControlTextIfChanged_0042d5d0(
        owner,
        0x1073,
        desired_text,
        current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceModule,
        journey->ration_level + 0x50,
        desired_text,
        0x27);
    RefreshControlTextIfChanged_0042d5d0(
        owner,
        0x1075,
        desired_text,
        current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceModule,
        journey->pace + 0x60,
        desired_text,
        0x27);
    RefreshControlTextIfChanged_0042d5d0(
        owner,
        0x1077,
        desired_text,
        current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceModule,
        OtGetPartyHealthClassStringIdAlt3_004195c0_39pct(),
        desired_text,
        0x27);
    RefreshControlTextIfChanged_0042d5d0(
        owner,
        0x1079,
        desired_text,
        current_text);

    SetWindowTextA(
        GetDlgItem(owner, 0x107b),
        ResolveTrailMotionText_0042d5d0(state, journey));

    if (IsWindow(g_trailStatusNotifyWindow_004390d0) != 0) {
        PostMessageA(g_trailStatusNotifyWindow_004390d0, 0x47e, 0, 0);
    }
}

void TrailUiState_0042b370::
OtRefreshTrailStatusPanel_0042d5d0_ProductWip(
    WindowHandle_0042d5d0 owner)
{
    reinterpret_cast<TrailStatusPanelState_0042d5d0_ProductWip*>(this)
        ->OtRefreshTrailStatusPanel_0042d5d0_ProductWip(owner);
}

#pragma optimize("", on)
#pragma code_seg()
