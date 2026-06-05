// Source-only semantic WIP for OtRefreshTrailStatusPanel @ 0x0042d5d0.
//
// Kept disabled by default so accepted manifest rows and link order remain
// stable. Define OTWIN_ENABLE_REFRESH_TRAIL_STATUS_PANEL_20260603_WIP for
// local source-shape experiments.

#if defined(OTWIN_ENABLE_REFRESH_TRAIL_STATUS_PANEL_20260603_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_0042d5d0;
typedef void* HDC_0042d5d0;
typedef unsigned int UINT_0042d5d0;
typedef unsigned int WPARAM_0042d5d0;
typedef long LPARAM_0042d5d0;

extern "C" __declspec(dllimport) HWND_0042d5d0 __stdcall GetDlgItem(
    HWND_0042d5d0 window,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall GetWindowTextA(
    HWND_0042d5d0 window,
    char* text,
    int max_count);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    HWND_0042d5d0 window,
    const char* text);
extern "C" __declspec(dllimport) HDC_0042d5d0 __stdcall GetDC(
    HWND_0042d5d0 window);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(
    HWND_0042d5d0 window,
    HDC_0042d5d0 dc);
extern "C" __declspec(dllimport) void* __stdcall SelectPalette(
    HDC_0042d5d0 dc,
    void* palette,
    int force_background);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(
    HDC_0042d5d0 dc);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* instance,
    unsigned int id,
    char* buffer,
    int max_count);
extern "C" __declspec(dllimport) int __stdcall IsWindow(
    HWND_0042d5d0 window);
extern "C" __declspec(dllimport) int __stdcall PostMessageA(
    HWND_0042d5d0 window,
    unsigned int message,
    WPARAM_0042d5d0 wparam,
    LPARAM_0042d5d0 lparam);

extern "C" char* __cdecl strncpy(char* dest, const char* source, unsigned int count);
extern "C" char* __cdecl strcpy(char* dest, const char* source);
extern "C" char* __cdecl strcat(char* dest, const char* source);
extern "C" int __cdecl strcmp(const char* left, const char* right);
extern "C" char* __cdecl _itoa(int value, char* buffer, int radix);

#pragma pack(push, 1)
struct JourneyState_0042d5d0_20260603 {
    char reserved_000[0x5a];
    unsigned short route_stop_flags;
    short month_count;
    char reserved_05e[0x2c];
    short miles_to_next_landmark;
    char reserved_08c[4];
    short occupation_id;
    short condition_id;
    char reserved_094[0x10];
    short oxen_count;
    short spare_parts_count;
    char reserved_0a8[0x16];
    short weather_index;
    char reserved_0c0[0x64];
    char location_name[0x28];
};

struct ActiveRouteDescriptor_0042d5d0_20260603 {
    unsigned short route_id;
};

struct TrailStatusPanelState_0042d5d0_20260603 {
    char reserved_000[0x0a1c];
    int stopped;
    int river_crossing_mode;
    char reserved_a24[0x24];
    unsigned int travelled_distance;
    unsigned int total_distance;

    void OtDrawTrailConditionGaugeDependency_20260603(HDC_0042d5d0 dc);
    void OtDrawTrailSuppliesGaugeDependency_20260603(HDC_0042d5d0 dc);
    void OtRefreshTrailStatusPanelWip1_20260603(HWND_0042d5d0 owner);
    void OtRefreshTrailStatusPanelWip2_20260603(HWND_0042d5d0 owner);
    void OtRefreshTrailStatusPanelWip3_20260603(HWND_0042d5d0 owner);
    void OtRefreshTrailStatusPanelWip4_20260604(HWND_0042d5d0 owner);
    void OtRefreshTrailStatusPanelWip5_20260604(HWND_0042d5d0 owner);
    void OtRefreshTrailStatusPanelWip6_20260604(HWND_0042d5d0 owner);
    void OtRefreshTrailStatusPanelWip7_20260604(HWND_0042d5d0 owner);
};
#pragma pack(pop)

extern "C" JourneyState_0042d5d0_20260603* g_journeyState_0042d5d0_20260603 = 0;
extern "C" ActiveRouteDescriptor_0042d5d0_20260603*
    g_activeRouteDescriptor_0042d5d0_20260603 = 0;
extern "C" void* g_appInstance_0042d5d0_20260603 = 0;
extern "C" void* g_resourceInstance_0042d5d0_20260603 = 0;
extern "C" void* g_trailPalette_0042d5d0_20260603 = 0;
extern "C" HWND_0042d5d0 g_trailStatusNotifyWindow_0042d5d0_20260603 = 0;

extern "C" const char g_trailStatusPrefix_0042d5d0_20260603[] = "";
extern "C" const char g_trailStatusSuffix_0042d5d0_20260603[] = "";
extern "C" const char g_trailMotionRiverCrossing_0042d5d0_20260603[] = "River crossing";
extern "C" const char g_trailMotionMoving_0042d5d0_20260603[] = "Moving";
extern "C" const char g_trailMotionWaiting_0042d5d0_20260603[] = "Waiting";
extern "C" const char g_trailMotionCamping_0042d5d0_20260603[] = "Camping";
extern "C" const char g_trailMotionDelayed_0042d5d0_20260603[] = "Delayed";
extern "C" const char g_trailMotionResting_0042d5d0_20260603[] = "Resting";
extern "C" const char g_trailMotionStopped_0042d5d0_20260603[] = "Stopped";

extern "C" UINT_0042d5d0 __cdecl OtResolveTrailConditionStringId_20260603(void)
{
    return 0;
}

void TrailStatusPanelState_0042d5d0_20260603::
    OtDrawTrailConditionGaugeDependency_20260603(HDC_0042d5d0)
{
}

void TrailStatusPanelState_0042d5d0_20260603::
    OtDrawTrailSuppliesGaugeDependency_20260603(HDC_0042d5d0)
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

static void ClearStatusText_0042d5d0(char* text)
{
    int index;

    for (index = 0; index < 40; ++index) {
        text[index] = 0;
    }
}

static void RefreshControlTextIfChanged_0042d5d0(
    HWND_0042d5d0 owner,
    int control_id,
    const char* text,
    char* current_text)
{
    HWND_0042d5d0 control;

    control = GetDlgItem(owner, control_id);
    GetWindowTextA(control, current_text, 0x27);
    if (strcmp(current_text, text) != 0) {
        SetWindowTextA(GetDlgItem(owner, control_id), text);
    }
}

static const char* ResolveTrailMotionText_0042d5d0(
    TrailStatusPanelState_0042d5d0_20260603* state)
{
    unsigned short flags;

    if (state->stopped == 1) {
        return g_trailMotionStopped_0042d5d0_20260603;
    }

    flags = g_journeyState_0042d5d0_20260603->route_stop_flags;
    if ((flags & 0x10) != 0) {
        return g_trailMotionResting_0042d5d0_20260603;
    }
    if ((flags & 0x20) != 0) {
        return g_trailMotionDelayed_0042d5d0_20260603;
    }
    if (state->travelled_distance >= state->total_distance) {
        return g_trailMotionCamping_0042d5d0_20260603;
    }
    if ((flags & 0x40) != 0) {
        return g_trailMotionWaiting_0042d5d0_20260603;
    }
    if (state->river_crossing_mode == 0) {
        return g_trailMotionMoving_0042d5d0_20260603;
    }
    return g_trailMotionRiverCrossing_0042d5d0_20260603;
}

void TrailStatusPanelState_0042d5d0_20260603::
    OtRefreshTrailStatusPanelWip1_20260603(HWND_0042d5d0 owner)
{
    char desired_text[40];
    char current_text[40];
    int miles;
    HDC_0042d5d0 dc;

    strncpy(desired_text, g_journeyState_0042d5d0_20260603->location_name, 0x27);
    RefreshControlTextIfChanged_0042d5d0(owner, 0x1069, desired_text, current_text);

    dc = GetDC(owner);
    SelectPalette(dc, g_trailPalette_0042d5d0_20260603, 0);
    RealizePalette(dc);
    this->OtDrawTrailConditionGaugeDependency_20260603(dc);
    this->OtDrawTrailSuppliesGaugeDependency_20260603(dc);
    ReleaseDC(owner, dc);

    ClearStatusText_0042d5d0(desired_text);
    strcpy(desired_text, g_trailStatusPrefix_0042d5d0_20260603);
    LoadStringA(
        g_appInstance_0042d5d0_20260603,
        g_activeRouteDescriptor_0042d5d0_20260603->route_id * 0x10 + 0xdb,
        desired_text + 3,
        0x23);
    strcat(desired_text, g_trailStatusSuffix_0042d5d0_20260603);
    RefreshControlTextIfChanged_0042d5d0(owner, 0x106c, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    miles = g_journeyState_0042d5d0_20260603->miles_to_next_landmark;
    if (miles < 0) {
        miles = 0;
    }
    _itoa(miles, desired_text, 10);
    RefreshControlTextIfChanged_0042d5d0(owner, 0x106d, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    _itoa(g_journeyState_0042d5d0_20260603->month_count, desired_text, 10);
    RefreshControlTextIfChanged_0042d5d0(owner, 0x106f, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    _itoa(
        g_journeyState_0042d5d0_20260603->oxen_count +
            g_journeyState_0042d5d0_20260603->spare_parts_count,
        desired_text,
        10);
    RefreshControlTextIfChanged_0042d5d0(owner, 0x1071, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->weather_index / 0x23 + 0xb0,
        desired_text,
        0x27);
    RefreshControlTextIfChanged_0042d5d0(owner, 0x1073, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->occupation_id + 0x50,
        desired_text,
        0x27);
    RefreshControlTextIfChanged_0042d5d0(owner, 0x1075, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->condition_id + 0x60,
        desired_text,
        0x27);
    RefreshControlTextIfChanged_0042d5d0(owner, 0x1077, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        OtResolveTrailConditionStringId_20260603(),
        desired_text,
        0x27);
    RefreshControlTextIfChanged_0042d5d0(owner, 0x1079, desired_text, current_text);

    SetWindowTextA(
        GetDlgItem(owner, 0x107b),
        ResolveTrailMotionText_0042d5d0(this));

    if (IsWindow(g_trailStatusNotifyWindow_0042d5d0_20260603) != 0) {
        PostMessageA(g_trailStatusNotifyWindow_0042d5d0_20260603, 0x47e, 0, 0);
    }
}

void TrailStatusPanelState_0042d5d0_20260603::
    OtRefreshTrailStatusPanelWip2_20260603(HWND_0042d5d0 owner)
{
    char desired_text[40];
    char current_text[40];
    int miles;
    HDC_0042d5d0 dc;

    strncpy(desired_text, g_journeyState_0042d5d0_20260603->location_name, 0x27);
    GetWindowTextA(GetDlgItem(owner, 0x1069), current_text, 0x27);
    if (strcmp(desired_text, current_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x1069), g_journeyState_0042d5d0_20260603->location_name);
    }

    dc = GetDC(owner);
    SelectPalette(dc, g_trailPalette_0042d5d0_20260603, 0);
    RealizePalette(dc);
    this->OtDrawTrailConditionGaugeDependency_20260603(dc);
    this->OtDrawTrailSuppliesGaugeDependency_20260603(dc);
    ReleaseDC(owner, dc);

    ClearStatusText_0042d5d0(desired_text);
    strcpy(desired_text, g_trailStatusPrefix_0042d5d0_20260603);
    LoadStringA(
        g_appInstance_0042d5d0_20260603,
        g_activeRouteDescriptor_0042d5d0_20260603->route_id * 0x10 + 0xdb,
        desired_text + 3,
        0x23);
    strcat(desired_text, g_trailStatusSuffix_0042d5d0_20260603);
    GetWindowTextA(GetDlgItem(owner, 0x106c), current_text, 0x27);
    if (strcmp(current_text, desired_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x106c), desired_text);
    }

    ClearStatusText_0042d5d0(desired_text);
    miles = g_journeyState_0042d5d0_20260603->miles_to_next_landmark;
    if (miles < 0) {
        miles = 0;
    }
    _itoa(miles, desired_text, 10);
    GetWindowTextA(GetDlgItem(owner, 0x106d), current_text, 0x27);
    if (strcmp(current_text, desired_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x106d), desired_text);
    }

    ClearStatusText_0042d5d0(desired_text);
    _itoa(g_journeyState_0042d5d0_20260603->month_count, desired_text, 10);
    GetWindowTextA(GetDlgItem(owner, 0x106f), current_text, 0x27);
    if (strcmp(current_text, desired_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x106f), desired_text);
    }

    ClearStatusText_0042d5d0(desired_text);
    _itoa(
        g_journeyState_0042d5d0_20260603->oxen_count +
            g_journeyState_0042d5d0_20260603->spare_parts_count,
        desired_text,
        10);
    GetWindowTextA(GetDlgItem(owner, 0x1071), current_text, 0x27);
    if (strcmp(current_text, desired_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x1071), desired_text);
    }

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->weather_index / 0x23 + 0xb0,
        desired_text,
        0x27);
    GetWindowTextA(GetDlgItem(owner, 0x1073), current_text, 0x27);
    if (strcmp(current_text, desired_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x1073), desired_text);
    }

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->occupation_id + 0x50,
        desired_text,
        0x27);
    GetWindowTextA(GetDlgItem(owner, 0x1075), current_text, 0x27);
    if (strcmp(current_text, desired_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x1075), desired_text);
    }

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->condition_id + 0x60,
        desired_text,
        0x27);
    GetWindowTextA(GetDlgItem(owner, 0x1077), current_text, 0x27);
    if (strcmp(current_text, desired_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x1077), desired_text);
    }

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        OtResolveTrailConditionStringId_20260603(),
        desired_text,
        0x27);
    GetWindowTextA(GetDlgItem(owner, 0x1079), current_text, 0x27);
    if (strcmp(current_text, desired_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x1079), desired_text);
    }

    SetWindowTextA(
        GetDlgItem(owner, 0x107b),
        ResolveTrailMotionText_0042d5d0(this));

    if (IsWindow(g_trailStatusNotifyWindow_0042d5d0_20260603) != 0) {
        PostMessageA(g_trailStatusNotifyWindow_0042d5d0_20260603, 0x47e, 0, 0);
    }
}

#define OTWIN_REFRESH_STATUS_COMPARE_LEFT_RIGHT(left_text, right_text, compare_result) \
    { \
        unsigned char* compare_left = (unsigned char*)(left_text); \
        unsigned char* compare_right = (unsigned char*)(right_text); \
        unsigned char compare_char; \
        for (;;) { \
            compare_char = *compare_left; \
            if (compare_char != *compare_right) { \
                compare_result = (compare_char < *compare_right) ? -1 : 1; \
                break; \
            } \
            if (compare_char == 0) { \
                compare_result = 0; \
                break; \
            } \
            compare_char = compare_left[1]; \
            if (compare_char != compare_right[1]) { \
                compare_result = (compare_char < compare_right[1]) ? -1 : 1; \
                break; \
            } \
            compare_left += 2; \
            compare_right += 2; \
            if (compare_char == 0) { \
                compare_result = 0; \
                break; \
            } \
        } \
    }

#define OTWIN_REFRESH_STATUS_UPDATE(control_id, desired_arg, current_arg) \
    GetWindowTextA(GetDlgItem(owner, control_id), current_arg, 0x27); \
    OTWIN_REFRESH_STATUS_COMPARE_LEFT_RIGHT(current_arg, desired_arg, compare_result); \
    if (compare_result != 0) { \
        SetWindowTextA(GetDlgItem(owner, control_id), desired_arg); \
    }

void TrailStatusPanelState_0042d5d0_20260603::
    OtRefreshTrailStatusPanelWip3_20260603(HWND_0042d5d0 owner)
{
    char desired_text[40];
    char current_text[40];
    int compare_result;
    int miles;
    HDC_0042d5d0 dc;

    strncpy(desired_text, g_journeyState_0042d5d0_20260603->location_name, 0x27);
    GetWindowTextA(GetDlgItem(owner, 0x1069), current_text, 0x27);
    OTWIN_REFRESH_STATUS_COMPARE_LEFT_RIGHT(desired_text, current_text, compare_result);
    if (compare_result != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x1069), g_journeyState_0042d5d0_20260603->location_name);
    }

    dc = GetDC(owner);
    SelectPalette(dc, g_trailPalette_0042d5d0_20260603, 0);
    RealizePalette(dc);
    this->OtDrawTrailConditionGaugeDependency_20260603(dc);
    this->OtDrawTrailSuppliesGaugeDependency_20260603(dc);
    ReleaseDC(owner, dc);

    ClearStatusText_0042d5d0(desired_text);
    strcpy(desired_text, g_trailStatusPrefix_0042d5d0_20260603);
    LoadStringA(
        g_appInstance_0042d5d0_20260603,
        g_activeRouteDescriptor_0042d5d0_20260603->route_id * 0x10 + 0xdb,
        desired_text + 3,
        0x23);
    strcat(desired_text, g_trailStatusSuffix_0042d5d0_20260603);
    OTWIN_REFRESH_STATUS_UPDATE(0x106c, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    miles = g_journeyState_0042d5d0_20260603->miles_to_next_landmark;
    if (miles < 0) {
        miles = 0;
    }
    _itoa(miles, desired_text, 10);
    OTWIN_REFRESH_STATUS_UPDATE(0x106d, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    _itoa(g_journeyState_0042d5d0_20260603->month_count, desired_text, 10);
    OTWIN_REFRESH_STATUS_UPDATE(0x106f, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    _itoa(
        g_journeyState_0042d5d0_20260603->oxen_count +
            g_journeyState_0042d5d0_20260603->spare_parts_count,
        desired_text,
        10);
    OTWIN_REFRESH_STATUS_UPDATE(0x1071, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->weather_index / 0x23 + 0xb0,
        desired_text,
        0x27);
    OTWIN_REFRESH_STATUS_UPDATE(0x1073, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->occupation_id + 0x50,
        desired_text,
        0x27);
    OTWIN_REFRESH_STATUS_UPDATE(0x1075, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->condition_id + 0x60,
        desired_text,
        0x27);
    OTWIN_REFRESH_STATUS_UPDATE(0x1077, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        OtResolveTrailConditionStringId_20260603(),
        desired_text,
        0x27);
    OTWIN_REFRESH_STATUS_UPDATE(0x1079, desired_text, current_text);

    SetWindowTextA(
        GetDlgItem(owner, 0x107b),
        ResolveTrailMotionText_0042d5d0(this));

    if (IsWindow(g_trailStatusNotifyWindow_0042d5d0_20260603) != 0) {
        PostMessageA(g_trailStatusNotifyWindow_0042d5d0_20260603, 0x47e, 0, 0);
    }
}

#undef OTWIN_REFRESH_STATUS_UPDATE
#undef OTWIN_REFRESH_STATUS_COMPARE_LEFT_RIGHT

#pragma intrinsic(strcmp)

void TrailStatusPanelState_0042d5d0_20260603::
    OtRefreshTrailStatusPanelWip4_20260604(HWND_0042d5d0 owner)
{
    char desired_text[40];
    char current_text[40];
    int miles;
    HDC_0042d5d0 dc;

    strncpy(desired_text, g_journeyState_0042d5d0_20260603->location_name, 0x27);
    GetWindowTextA(GetDlgItem(owner, 0x1069), current_text, 0x27);
    if (strcmp(desired_text, current_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x1069), g_journeyState_0042d5d0_20260603->location_name);
    }

    dc = GetDC(owner);
    SelectPalette(dc, g_trailPalette_0042d5d0_20260603, 0);
    RealizePalette(dc);
    this->OtDrawTrailConditionGaugeDependency_20260603(dc);
    this->OtDrawTrailSuppliesGaugeDependency_20260603(dc);
    ReleaseDC(owner, dc);

    ClearStatusText_0042d5d0(desired_text);
    strcpy(desired_text, g_trailStatusPrefix_0042d5d0_20260603);
    LoadStringA(
        g_appInstance_0042d5d0_20260603,
        g_activeRouteDescriptor_0042d5d0_20260603->route_id * 0x10 + 0xdb,
        desired_text + 3,
        0x23);
    strcat(desired_text, g_trailStatusSuffix_0042d5d0_20260603);
    GetWindowTextA(GetDlgItem(owner, 0x106c), current_text, 0x27);
    if (strcmp(current_text, desired_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x106c), desired_text);
    }

    ClearStatusText_0042d5d0(desired_text);
    miles = g_journeyState_0042d5d0_20260603->miles_to_next_landmark;
    if (miles < 0) {
        miles = 0;
    }
    _itoa(miles, desired_text, 10);
    GetWindowTextA(GetDlgItem(owner, 0x106d), current_text, 0x27);
    if (strcmp(current_text, desired_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x106d), desired_text);
    }

    ClearStatusText_0042d5d0(desired_text);
    _itoa(g_journeyState_0042d5d0_20260603->month_count, desired_text, 10);
    GetWindowTextA(GetDlgItem(owner, 0x106f), current_text, 0x27);
    if (strcmp(current_text, desired_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x106f), desired_text);
    }

    ClearStatusText_0042d5d0(desired_text);
    _itoa(
        g_journeyState_0042d5d0_20260603->oxen_count +
            g_journeyState_0042d5d0_20260603->spare_parts_count,
        desired_text,
        10);
    GetWindowTextA(GetDlgItem(owner, 0x1071), current_text, 0x27);
    if (strcmp(current_text, desired_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x1071), desired_text);
    }

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->weather_index / 0x23 + 0xb0,
        desired_text,
        0x27);
    GetWindowTextA(GetDlgItem(owner, 0x1073), current_text, 0x27);
    if (strcmp(current_text, desired_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x1073), desired_text);
    }

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->occupation_id + 0x50,
        desired_text,
        0x27);
    GetWindowTextA(GetDlgItem(owner, 0x1075), current_text, 0x27);
    if (strcmp(current_text, desired_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x1075), desired_text);
    }

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->condition_id + 0x60,
        desired_text,
        0x27);
    GetWindowTextA(GetDlgItem(owner, 0x1077), current_text, 0x27);
    if (strcmp(current_text, desired_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x1077), desired_text);
    }

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        OtResolveTrailConditionStringId_20260603(),
        desired_text,
        0x27);
    GetWindowTextA(GetDlgItem(owner, 0x1079), current_text, 0x27);
    if (strcmp(current_text, desired_text) != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x1079), desired_text);
    }

    SetWindowTextA(
        GetDlgItem(owner, 0x107b),
        ResolveTrailMotionText_0042d5d0(this));

    if (IsWindow(g_trailStatusNotifyWindow_0042d5d0_20260603) != 0) {
        PostMessageA(g_trailStatusNotifyWindow_0042d5d0_20260603, 0x47e, 0, 0);
    }
}

#define OTWIN_REFRESH_STATUS_UPDATE_STRCMP(control_id, desired_arg, current_arg) \
    GetWindowTextA(GetDlgItem(owner, control_id), current_arg, 0x27); \
    compare_result = strcmp(current_arg, desired_arg); \
    if (compare_result != 0) { \
        SetWindowTextA(GetDlgItem(owner, control_id), desired_arg); \
    }

void TrailStatusPanelState_0042d5d0_20260603::
    OtRefreshTrailStatusPanelWip5_20260604(HWND_0042d5d0 owner)
{
    char desired_text[40];
    char current_text[40];
    int compare_result;
    int miles;
    HDC_0042d5d0 dc;

    strncpy(desired_text, g_journeyState_0042d5d0_20260603->location_name, 0x27);
    GetWindowTextA(GetDlgItem(owner, 0x1069), current_text, 0x27);
    compare_result = strcmp(desired_text, current_text);
    if (compare_result != 0) {
        SetWindowTextA(GetDlgItem(owner, 0x1069), g_journeyState_0042d5d0_20260603->location_name);
    }

    dc = GetDC(owner);
    SelectPalette(dc, g_trailPalette_0042d5d0_20260603, 0);
    RealizePalette(dc);
    this->OtDrawTrailConditionGaugeDependency_20260603(dc);
    this->OtDrawTrailSuppliesGaugeDependency_20260603(dc);
    ReleaseDC(owner, dc);

    ClearStatusText_0042d5d0(desired_text);
    strcpy(desired_text, g_trailStatusPrefix_0042d5d0_20260603);
    LoadStringA(
        g_appInstance_0042d5d0_20260603,
        g_activeRouteDescriptor_0042d5d0_20260603->route_id * 0x10 + 0xdb,
        desired_text + 3,
        0x23);
    strcat(desired_text, g_trailStatusSuffix_0042d5d0_20260603);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP(0x106c, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    miles = g_journeyState_0042d5d0_20260603->miles_to_next_landmark;
    if (miles < 0) {
        miles = 0;
    }
    _itoa(miles, desired_text, 10);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP(0x106d, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    _itoa(g_journeyState_0042d5d0_20260603->month_count, desired_text, 10);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP(0x106f, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    _itoa(
        g_journeyState_0042d5d0_20260603->oxen_count +
            g_journeyState_0042d5d0_20260603->spare_parts_count,
        desired_text,
        10);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP(0x1071, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->weather_index / 0x23 + 0xb0,
        desired_text,
        0x27);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP(0x1073, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->occupation_id + 0x50,
        desired_text,
        0x27);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP(0x1075, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->condition_id + 0x60,
        desired_text,
        0x27);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP(0x1077, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        OtResolveTrailConditionStringId_20260603(),
        desired_text,
        0x27);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP(0x1079, desired_text, current_text);

    SetWindowTextA(
        GetDlgItem(owner, 0x107b),
        ResolveTrailMotionText_0042d5d0(this));

    if (IsWindow(g_trailStatusNotifyWindow_0042d5d0_20260603) != 0) {
        PostMessageA(g_trailStatusNotifyWindow_0042d5d0_20260603, 0x47e, 0, 0);
    }
}

#undef OTWIN_REFRESH_STATUS_UPDATE_STRCMP

#define OTWIN_REFRESH_STATUS_UPDATE_STRCMP_TEMP(control_id, desired_arg) \
    text_pointer = current_text; \
    control = GetDlgItem(owner, control_id); \
    GetWindowTextA(control, text_pointer, 0x27); \
    compare_result = strcmp(current_text, desired_arg); \
    if (compare_result != 0) { \
        text_pointer = desired_arg; \
        control = GetDlgItem(owner, control_id); \
        SetWindowTextA(control, text_pointer); \
    }

void TrailStatusPanelState_0042d5d0_20260603::
    OtRefreshTrailStatusPanelWip6_20260604(HWND_0042d5d0 owner)
{
    char desired_text[40];
    char current_text[40];
    HWND_0042d5d0 control;
    char* text_pointer;
    int compare_result;
    int miles;
    HDC_0042d5d0 dc;

    strncpy(desired_text, g_journeyState_0042d5d0_20260603->location_name, 0x27);
    text_pointer = current_text;
    control = GetDlgItem(owner, 0x1069);
    GetWindowTextA(control, text_pointer, 0x27);
    text_pointer = desired_text;
    compare_result = strcmp(text_pointer, current_text);
    if (compare_result != 0) {
        text_pointer = g_journeyState_0042d5d0_20260603->location_name;
        control = GetDlgItem(owner, 0x1069);
        SetWindowTextA(control, text_pointer);
    }

    dc = GetDC(owner);
    SelectPalette(dc, g_trailPalette_0042d5d0_20260603, 0);
    RealizePalette(dc);
    this->OtDrawTrailConditionGaugeDependency_20260603(dc);
    this->OtDrawTrailSuppliesGaugeDependency_20260603(dc);
    ReleaseDC(owner, dc);

    ClearStatusText_0042d5d0(desired_text);
    strcpy(desired_text, g_trailStatusPrefix_0042d5d0_20260603);
    LoadStringA(
        g_appInstance_0042d5d0_20260603,
        g_activeRouteDescriptor_0042d5d0_20260603->route_id * 0x10 + 0xdb,
        desired_text + 3,
        0x23);
    strcat(desired_text, g_trailStatusSuffix_0042d5d0_20260603);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP_TEMP(0x106c, desired_text);

    ClearStatusText_0042d5d0(desired_text);
    miles = g_journeyState_0042d5d0_20260603->miles_to_next_landmark;
    if (miles < 0) {
        miles = 0;
    }
    _itoa(miles, desired_text, 10);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP_TEMP(0x106d, desired_text);

    ClearStatusText_0042d5d0(desired_text);
    _itoa(g_journeyState_0042d5d0_20260603->month_count, desired_text, 10);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP_TEMP(0x106f, desired_text);

    ClearStatusText_0042d5d0(desired_text);
    _itoa(
        g_journeyState_0042d5d0_20260603->oxen_count +
            g_journeyState_0042d5d0_20260603->spare_parts_count,
        desired_text,
        10);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP_TEMP(0x1071, desired_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->weather_index / 0x23 + 0xb0,
        desired_text,
        0x27);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP_TEMP(0x1073, desired_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->occupation_id + 0x50,
        desired_text,
        0x27);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP_TEMP(0x1075, desired_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->condition_id + 0x60,
        desired_text,
        0x27);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP_TEMP(0x1077, desired_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        OtResolveTrailConditionStringId_20260603(),
        desired_text,
        0x27);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP_TEMP(0x1079, desired_text);

    text_pointer = (char*)ResolveTrailMotionText_0042d5d0(this);
    control = GetDlgItem(owner, 0x107b);
    SetWindowTextA(control, text_pointer);

    if (IsWindow(g_trailStatusNotifyWindow_0042d5d0_20260603) != 0) {
        PostMessageA(g_trailStatusNotifyWindow_0042d5d0_20260603, 0x47e, 0, 0);
    }
}

#undef OTWIN_REFRESH_STATUS_UPDATE_STRCMP_TEMP

#define OTWIN_REFRESH_STATUS_UPDATE_STRCMP_OWNER(control_id, desired_arg, current_arg) \
    GetWindowTextA(GetDlgItem(owner_window, control_id), current_arg, 0x27); \
    compare_result = strcmp(current_arg, desired_arg); \
    if (compare_result != 0) { \
        SetWindowTextA(GetDlgItem(owner_window, control_id), desired_arg); \
    }

void TrailStatusPanelState_0042d5d0_20260603::
    OtRefreshTrailStatusPanelWip7_20260604(HWND_0042d5d0 owner)
{
    char desired_text[40];
    char current_text[40];
    register HWND_0042d5d0 owner_window = owner;
    int compare_result;
    int miles;
    HDC_0042d5d0 dc;

    strncpy(desired_text, g_journeyState_0042d5d0_20260603->location_name, 0x27);
    GetWindowTextA(GetDlgItem(owner_window, 0x1069), current_text, 0x27);
    compare_result = strcmp(desired_text, current_text);
    if (compare_result != 0) {
        SetWindowTextA(
            GetDlgItem(owner_window, 0x1069),
            g_journeyState_0042d5d0_20260603->location_name);
    }

    dc = GetDC(owner_window);
    SelectPalette(dc, g_trailPalette_0042d5d0_20260603, 0);
    RealizePalette(dc);
    this->OtDrawTrailConditionGaugeDependency_20260603(dc);
    this->OtDrawTrailSuppliesGaugeDependency_20260603(dc);
    ReleaseDC(owner_window, dc);

    ClearStatusText_0042d5d0(desired_text);
    strcpy(desired_text, g_trailStatusPrefix_0042d5d0_20260603);
    LoadStringA(
        g_appInstance_0042d5d0_20260603,
        g_activeRouteDescriptor_0042d5d0_20260603->route_id * 0x10 + 0xdb,
        desired_text + 3,
        0x23);
    strcat(desired_text, g_trailStatusSuffix_0042d5d0_20260603);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP_OWNER(0x106c, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    miles = g_journeyState_0042d5d0_20260603->miles_to_next_landmark;
    if (miles < 0) {
        miles = 0;
    }
    _itoa(miles, desired_text, 10);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP_OWNER(0x106d, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    _itoa(g_journeyState_0042d5d0_20260603->month_count, desired_text, 10);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP_OWNER(0x106f, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    _itoa(
        g_journeyState_0042d5d0_20260603->oxen_count +
            g_journeyState_0042d5d0_20260603->spare_parts_count,
        desired_text,
        10);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP_OWNER(0x1071, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->weather_index / 0x23 + 0xb0,
        desired_text,
        0x27);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP_OWNER(0x1073, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->occupation_id + 0x50,
        desired_text,
        0x27);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP_OWNER(0x1075, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        g_journeyState_0042d5d0_20260603->condition_id + 0x60,
        desired_text,
        0x27);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP_OWNER(0x1077, desired_text, current_text);

    ClearStatusText_0042d5d0(desired_text);
    LoadStringA(
        g_resourceInstance_0042d5d0_20260603,
        OtResolveTrailConditionStringId_20260603(),
        desired_text,
        0x27);
    OTWIN_REFRESH_STATUS_UPDATE_STRCMP_OWNER(0x1079, desired_text, current_text);

    SetWindowTextA(
        GetDlgItem(owner_window, 0x107b),
        ResolveTrailMotionText_0042d5d0(this));

    if (IsWindow(g_trailStatusNotifyWindow_0042d5d0_20260603) != 0) {
        PostMessageA(g_trailStatusNotifyWindow_0042d5d0_20260603, 0x47e, 0, 0);
    }
}

#undef OTWIN_REFRESH_STATUS_UPDATE_STRCMP_OWNER

#pragma optimize("", on)

#endif
