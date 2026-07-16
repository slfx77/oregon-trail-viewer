// Source-only semantic WIP probes for OtRefreshTrailStatusPanel @ 0x0042d5d0.
//
// Kept disabled by default so accepted manifest rows and link order remain
// stable. Define OTWIN_ENABLE_REFRESH_TRAIL_STATUS_PANEL_20260605_RECCMP_WIP
// for local reccmp/source-shape experiments.

#if defined(OTWIN_ENABLE_REFRESH_TRAIL_STATUS_PANEL_20260605_RECCMP_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_0042d5d0_20260605;
typedef void* HDC_0042d5d0_20260605;
typedef unsigned int UINT_0042d5d0_20260605;
typedef unsigned int WPARAM_0042d5d0_20260605;
typedef long LPARAM_0042d5d0_20260605;

extern "C" __declspec(dllimport) HWND_0042d5d0_20260605 __stdcall GetDlgItem(
    HWND_0042d5d0_20260605 window,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall GetWindowTextA(
    HWND_0042d5d0_20260605 window,
    char* text,
    int max_count);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    HWND_0042d5d0_20260605 window,
    const char* text);
extern "C" __declspec(dllimport) HDC_0042d5d0_20260605 __stdcall GetDC(
    HWND_0042d5d0_20260605 window);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(
    HWND_0042d5d0_20260605 window,
    HDC_0042d5d0_20260605 dc);
extern "C" __declspec(dllimport) void* __stdcall SelectPalette(
    HDC_0042d5d0_20260605 dc,
    void* palette,
    int force_background);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(
    HDC_0042d5d0_20260605 dc);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* instance,
    unsigned int id,
    char* buffer,
    int max_count);
extern "C" __declspec(dllimport) int __stdcall IsWindow(
    HWND_0042d5d0_20260605 window);
extern "C" __declspec(dllimport) int __stdcall PostMessageA(
    HWND_0042d5d0_20260605 window,
    unsigned int message,
    WPARAM_0042d5d0_20260605 wparam,
    LPARAM_0042d5d0_20260605 lparam);

extern "C" char* __cdecl strncpy(char* dest, const char* source, unsigned int count);
extern "C" char* __cdecl strcpy(char* dest, const char* source);
extern "C" char* __cdecl strcat(char* dest, const char* source);
extern "C" int __cdecl strcmp(const char* left, const char* right);
extern "C" void* __cdecl memset(void* dest, int value, unsigned int count);
extern "C" char* __cdecl _itoa(int value, char* buffer, int radix);

#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)
#pragma intrinsic(strcat)
#pragma intrinsic(memset)

#pragma pack(push, 1)
struct JourneyState_0042d5d0_20260605 {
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

    UINT_0042d5d0_20260605
        OtResolveTrailConditionStringIdDependency_20260605();
};

struct ActiveRouteDescriptor_0042d5d0_20260605 {
    unsigned short route_id;
};

struct TrailStatusPanelState_0042d5d0_20260605 {
    char reserved_000[0x0a1c];
    int stopped;
    int river_crossing_mode;
    char reserved_a24[0x24];
    unsigned int travelled_distance;
    unsigned int total_distance;

    void OtDrawTrailConditionGaugeDependency_20260605(HDC_0042d5d0_20260605 dc);
    void OtDrawTrailSuppliesGaugeDependency_20260605(HDC_0042d5d0_20260605 dc);
    void OtRefreshTrailStatusPanelReccmpA_20260605(HWND_0042d5d0_20260605 owner);
    void OtRefreshTrailStatusPanelReccmpB_20260605(HWND_0042d5d0_20260605 owner);
    void OtRefreshTrailStatusPanelReccmpC_20260605(HWND_0042d5d0_20260605 owner);
    void OtRefreshTrailStatusPanelReccmpD_20260605(HWND_0042d5d0_20260605 owner);
};
#pragma pack(pop)

extern "C" JourneyState_0042d5d0_20260605*
    g_journeyState_0042d5d0_20260605 = 0;
extern "C" ActiveRouteDescriptor_0042d5d0_20260605*
    g_activeRouteDescriptor_0042d5d0_20260605 = 0;
extern "C" void* g_appInstance_0042d5d0_20260605 = 0;
extern "C" void* g_resourceInstance_0042d5d0_20260605 = 0;
extern "C" void* g_trailPalette_0042d5d0_20260605 = 0;
extern "C" HWND_0042d5d0_20260605 g_trailStatusNotifyWindow_0042d5d0_20260605 = 0;

extern "C" const char g_trailStatusPrefix_0042d5d0_20260605[] = "";
extern "C" const char g_trailStatusSuffix_0042d5d0_20260605[] = "";
extern "C" const char g_trailMotionRiverCrossing_0042d5d0_20260605[] = "River crossing";
extern "C" const char g_trailMotionMoving_0042d5d0_20260605[] = "Moving";
extern "C" const char g_trailMotionWaiting_0042d5d0_20260605[] = "Waiting";
extern "C" const char g_trailMotionCamping_0042d5d0_20260605[] = "Camping";
extern "C" const char g_trailMotionDelayed_0042d5d0_20260605[] = "Delayed";
extern "C" const char g_trailMotionResting_0042d5d0_20260605[] = "Resting";
extern "C" const char g_trailMotionStopped_0042d5d0_20260605[] = "Stopped";

UINT_0042d5d0_20260605 JourneyState_0042d5d0_20260605::
OtResolveTrailConditionStringIdDependency_20260605()
{
    return 0;
}

void TrailStatusPanelState_0042d5d0_20260605::
    OtDrawTrailConditionGaugeDependency_20260605(HDC_0042d5d0_20260605)
{
}

void TrailStatusPanelState_0042d5d0_20260605::
    OtDrawTrailSuppliesGaugeDependency_20260605(HDC_0042d5d0_20260605)
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

#define OTWIN_RTS_CLEAR(buffer) memset(buffer, 0, 40)

#define OTWIN_RTS_UPDATE(owner_expr, control_id, desired_arg) \
    GetWindowTextA(GetDlgItem(owner_expr, control_id), current_text, 0x27); \
    if (strcmp(current_text, desired_arg) != 0) { \
        SetWindowTextA(GetDlgItem(owner_expr, control_id), desired_arg); \
    }

#define OTWIN_RTS_UPDATE_VIA(owner_expr, get_dlg_expr, control_id, desired_arg) \
    GetWindowTextA(get_dlg_expr(owner_expr, control_id), current_text, 0x27); \
    if (strcmp(current_text, desired_arg) != 0) { \
        SetWindowTextA(get_dlg_expr(owner_expr, control_id), desired_arg); \
    }

#define OTWIN_RTS_APPEND_ROUTE_TEXT() \
    OTWIN_RTS_CLEAR(desired_text); \
    strcpy(desired_text, g_trailStatusPrefix_0042d5d0_20260605); \
    LoadStringA( \
        g_appInstance_0042d5d0_20260605, \
        g_activeRouteDescriptor_0042d5d0_20260605->route_id * 0x10 + 0xdb, \
        desired_text + 3, \
        0x23); \
    strcat(desired_text, g_trailStatusSuffix_0042d5d0_20260605)

#define OTWIN_RTS_BUILD_MILES_TEXT() \
    OTWIN_RTS_CLEAR(desired_text); \
    miles = g_journeyState_0042d5d0_20260605->miles_to_next_landmark; \
    if (miles < 0) { \
        miles = 0; \
    } \
    _itoa(miles, desired_text, 10)

#define OTWIN_RTS_BUILD_MONTH_TEXT() \
    OTWIN_RTS_CLEAR(desired_text); \
    _itoa(g_journeyState_0042d5d0_20260605->month_count, desired_text, 10)

#define OTWIN_RTS_BUILD_SUPPLIES_TEXT() \
    OTWIN_RTS_CLEAR(desired_text); \
    _itoa( \
        g_journeyState_0042d5d0_20260605->oxen_count + \
            g_journeyState_0042d5d0_20260605->spare_parts_count, \
        desired_text, \
        10)

#define OTWIN_RTS_LOAD_WEATHER_TEXT() \
    OTWIN_RTS_CLEAR(desired_text); \
    LoadStringA( \
        g_resourceInstance_0042d5d0_20260605, \
        g_journeyState_0042d5d0_20260605->weather_index / 0x23 + 0xb0, \
        desired_text, \
        0x27)

#define OTWIN_RTS_LOAD_OCCUPATION_TEXT() \
    OTWIN_RTS_CLEAR(desired_text); \
    LoadStringA( \
        g_resourceInstance_0042d5d0_20260605, \
        g_journeyState_0042d5d0_20260605->occupation_id + 0x50, \
        desired_text, \
        0x27)

#define OTWIN_RTS_LOAD_CONDITION_TEXT() \
    OTWIN_RTS_CLEAR(desired_text); \
    LoadStringA( \
        g_resourceInstance_0042d5d0_20260605, \
        g_journeyState_0042d5d0_20260605->condition_id + 0x60, \
        desired_text, \
        0x27)

#define OTWIN_RTS_LOAD_HEALTH_TEXT() \
    OTWIN_RTS_CLEAR(desired_text); \
    LoadStringA( \
        g_resourceInstance_0042d5d0_20260605, \
        g_journeyState_0042d5d0_20260605-> \
            OtResolveTrailConditionStringIdDependency_20260605(), \
        desired_text, \
        0x27)

#define OTWIN_RTS_SELECT_MOTION_TEXT(text_var) \
    if (this->stopped == 1) { \
        text_var = g_trailMotionStopped_0042d5d0_20260605; \
    } else { \
        stop_flags = g_journeyState_0042d5d0_20260605->route_stop_flags; \
        if ((stop_flags & 0x10) != 0) { \
            text_var = g_trailMotionResting_0042d5d0_20260605; \
        } else if ((stop_flags & 0x20) != 0) { \
            text_var = g_trailMotionDelayed_0042d5d0_20260605; \
        } else if (this->travelled_distance >= this->total_distance) { \
            text_var = g_trailMotionCamping_0042d5d0_20260605; \
        } else if ((stop_flags & 0x40) != 0) { \
            text_var = g_trailMotionWaiting_0042d5d0_20260605; \
        } else if (this->river_crossing_mode == 0) { \
            text_var = g_trailMotionMoving_0042d5d0_20260605; \
        } else { \
            text_var = g_trailMotionRiverCrossing_0042d5d0_20260605; \
        } \
    }

inline void OtUpdateMotionTextInline_20260605(
    TrailStatusPanelState_0042d5d0_20260605* state,
    HWND_0042d5d0_20260605 owner)
{
    unsigned short stop_flags;

    if (state->stopped == 1) {
        SetWindowTextA(
            GetDlgItem(owner, 0x107b),
            g_trailMotionStopped_0042d5d0_20260605);
    } else {
        stop_flags = g_journeyState_0042d5d0_20260605->route_stop_flags;
        if ((stop_flags & 0x10) != 0) {
            SetWindowTextA(
                GetDlgItem(owner, 0x107b),
                g_trailMotionResting_0042d5d0_20260605);
        } else if ((stop_flags & 0x20) != 0) {
            SetWindowTextA(
                GetDlgItem(owner, 0x107b),
                g_trailMotionDelayed_0042d5d0_20260605);
        } else if (state->travelled_distance >= state->total_distance) {
            SetWindowTextA(
                GetDlgItem(owner, 0x107b),
                g_trailMotionCamping_0042d5d0_20260605);
        } else if ((stop_flags & 0x40) != 0) {
            SetWindowTextA(
                GetDlgItem(owner, 0x107b),
                g_trailMotionWaiting_0042d5d0_20260605);
        } else if (state->river_crossing_mode == 0) {
            SetWindowTextA(
                GetDlgItem(owner, 0x107b),
                g_trailMotionMoving_0042d5d0_20260605);
        } else {
            SetWindowTextA(
                GetDlgItem(owner, 0x107b),
                g_trailMotionRiverCrossing_0042d5d0_20260605);
        }
    }
}

void TrailStatusPanelState_0042d5d0_20260605::
    OtRefreshTrailStatusPanelReccmpA_20260605(HWND_0042d5d0_20260605 owner)
{
    char desired_text[40];
    char current_text[40];
    register HWND_0042d5d0_20260605 owner_window = owner;
    const char* motion_text;
    unsigned short stop_flags;
    int miles;
    HDC_0042d5d0_20260605 dc;

    strncpy(desired_text, g_journeyState_0042d5d0_20260605->location_name, 0x27);
    GetWindowTextA(GetDlgItem(owner_window, 0x1069), current_text, 0x27);
    if (strcmp(desired_text, current_text) != 0) {
        SetWindowTextA(
            GetDlgItem(owner_window, 0x1069),
            g_journeyState_0042d5d0_20260605->location_name);
    }

    dc = GetDC(owner_window);
    SelectPalette(dc, g_trailPalette_0042d5d0_20260605, 0);
    RealizePalette(dc);
    this->OtDrawTrailConditionGaugeDependency_20260605(dc);
    this->OtDrawTrailSuppliesGaugeDependency_20260605(dc);
    ReleaseDC(owner_window, dc);

    OTWIN_RTS_APPEND_ROUTE_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x106c, desired_text);

    OTWIN_RTS_BUILD_MILES_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x106d, desired_text);

    OTWIN_RTS_BUILD_MONTH_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x106f, desired_text);

    OTWIN_RTS_BUILD_SUPPLIES_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x1071, desired_text);

    OTWIN_RTS_LOAD_WEATHER_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x1073, desired_text);

    OTWIN_RTS_LOAD_OCCUPATION_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x1075, desired_text);

    OTWIN_RTS_LOAD_CONDITION_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x1077, desired_text);

    OTWIN_RTS_LOAD_HEALTH_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x1079, desired_text);

    OTWIN_RTS_CLEAR(desired_text);
    OTWIN_RTS_SELECT_MOTION_TEXT(motion_text);
    SetWindowTextA(GetDlgItem(owner_window, 0x107b), motion_text);

    if (IsWindow(g_trailStatusNotifyWindow_0042d5d0_20260605) != 0) {
        PostMessageA(g_trailStatusNotifyWindow_0042d5d0_20260605, 0x47e, 0, 0);
    }
}

void TrailStatusPanelState_0042d5d0_20260605::
    OtRefreshTrailStatusPanelReccmpC_20260605(HWND_0042d5d0_20260605 owner)
{
    char desired_text[40];
    char current_text[40];
    HWND_0042d5d0_20260605 owner_window = owner;
    const char* motion_text;
    unsigned short stop_flags;
    int miles;
    HDC_0042d5d0_20260605 dc;

    strncpy(desired_text, g_journeyState_0042d5d0_20260605->location_name, 0x27);
    GetWindowTextA(GetDlgItem(owner_window, 0x1069), current_text, 0x27);
    if (strcmp(desired_text, current_text) != 0) {
        SetWindowTextA(
            GetDlgItem(owner_window, 0x1069),
            g_journeyState_0042d5d0_20260605->location_name);
    }

    dc = GetDC(owner_window);
    SelectPalette(dc, g_trailPalette_0042d5d0_20260605, 0);
    RealizePalette(dc);
    this->OtDrawTrailConditionGaugeDependency_20260605(dc);
    this->OtDrawTrailSuppliesGaugeDependency_20260605(dc);
    ReleaseDC(owner_window, dc);

    OTWIN_RTS_APPEND_ROUTE_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x106c, desired_text);

    OTWIN_RTS_BUILD_MILES_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x106d, desired_text);

    OTWIN_RTS_BUILD_MONTH_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x106f, desired_text);

    OTWIN_RTS_BUILD_SUPPLIES_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x1071, desired_text);

    OTWIN_RTS_LOAD_WEATHER_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x1073, desired_text);

    OTWIN_RTS_LOAD_OCCUPATION_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x1075, desired_text);

    OTWIN_RTS_LOAD_CONDITION_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x1077, desired_text);

    OTWIN_RTS_LOAD_HEALTH_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x1079, desired_text);

    OTWIN_RTS_CLEAR(desired_text);
    OTWIN_RTS_SELECT_MOTION_TEXT(motion_text);
    SetWindowTextA(GetDlgItem(owner_window, 0x107b), motion_text);

    if (IsWindow(g_trailStatusNotifyWindow_0042d5d0_20260605) != 0) {
        PostMessageA(g_trailStatusNotifyWindow_0042d5d0_20260605, 0x47e, 0, 0);
    }
}

void TrailStatusPanelState_0042d5d0_20260605::
    OtRefreshTrailStatusPanelReccmpD_20260605(HWND_0042d5d0_20260605 owner)
{
    char desired_text[40];
    char current_text[40];
    HWND_0042d5d0_20260605 owner_window = owner;
    int miles;
    HDC_0042d5d0_20260605 dc;

    strncpy(desired_text, g_journeyState_0042d5d0_20260605->location_name, 0x27);
    GetWindowTextA(GetDlgItem(owner_window, 0x1069), current_text, 0x27);
    if (strcmp(desired_text, current_text) != 0) {
        SetWindowTextA(
            GetDlgItem(owner_window, 0x1069),
            g_journeyState_0042d5d0_20260605->location_name);
    }

    dc = GetDC(owner_window);
    SelectPalette(dc, g_trailPalette_0042d5d0_20260605, 0);
    RealizePalette(dc);
    this->OtDrawTrailConditionGaugeDependency_20260605(dc);
    this->OtDrawTrailSuppliesGaugeDependency_20260605(dc);
    ReleaseDC(owner_window, dc);

    OTWIN_RTS_APPEND_ROUTE_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x106c, desired_text);

    OTWIN_RTS_BUILD_MILES_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x106d, desired_text);

    OTWIN_RTS_BUILD_MONTH_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x106f, desired_text);

    OTWIN_RTS_BUILD_SUPPLIES_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x1071, desired_text);

    OTWIN_RTS_LOAD_WEATHER_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x1073, desired_text);

    OTWIN_RTS_LOAD_OCCUPATION_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x1075, desired_text);

    OTWIN_RTS_LOAD_CONDITION_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x1077, desired_text);

    OTWIN_RTS_LOAD_HEALTH_TEXT();
    OTWIN_RTS_UPDATE(owner_window, 0x1079, desired_text);

    OTWIN_RTS_CLEAR(desired_text);
    OtUpdateMotionTextInline_20260605(this, owner);

    if (IsWindow(g_trailStatusNotifyWindow_0042d5d0_20260605) != 0) {
        PostMessageA(g_trailStatusNotifyWindow_0042d5d0_20260605, 0x47e, 0, 0);
    }
}

void TrailStatusPanelState_0042d5d0_20260605::
    OtRefreshTrailStatusPanelReccmpB_20260605(HWND_0042d5d0_20260605 owner)
{
    char desired_text[40];
    char current_text[40];
    register HWND_0042d5d0_20260605 owner_window = owner;
    HWND_0042d5d0_20260605 (__stdcall *get_dlg_item)(
        HWND_0042d5d0_20260605,
        int);
    const char* motion_text;
    unsigned short stop_flags;
    int miles;
    HDC_0042d5d0_20260605 dc;

    get_dlg_item = GetDlgItem;

    strncpy(desired_text, g_journeyState_0042d5d0_20260605->location_name, 0x27);
    GetWindowTextA(get_dlg_item(owner_window, 0x1069), current_text, 0x27);
    if (strcmp(desired_text, current_text) != 0) {
        SetWindowTextA(
            get_dlg_item(owner_window, 0x1069),
            g_journeyState_0042d5d0_20260605->location_name);
    }

    dc = GetDC(owner_window);
    SelectPalette(dc, g_trailPalette_0042d5d0_20260605, 0);
    RealizePalette(dc);
    this->OtDrawTrailConditionGaugeDependency_20260605(dc);
    this->OtDrawTrailSuppliesGaugeDependency_20260605(dc);
    ReleaseDC(owner_window, dc);

    OTWIN_RTS_APPEND_ROUTE_TEXT();
    OTWIN_RTS_UPDATE_VIA(owner_window, get_dlg_item, 0x106c, desired_text);

    OTWIN_RTS_BUILD_MILES_TEXT();
    OTWIN_RTS_UPDATE_VIA(owner_window, get_dlg_item, 0x106d, desired_text);

    OTWIN_RTS_BUILD_MONTH_TEXT();
    OTWIN_RTS_UPDATE_VIA(owner_window, get_dlg_item, 0x106f, desired_text);

    OTWIN_RTS_BUILD_SUPPLIES_TEXT();
    OTWIN_RTS_UPDATE_VIA(owner_window, get_dlg_item, 0x1071, desired_text);

    OTWIN_RTS_LOAD_WEATHER_TEXT();
    OTWIN_RTS_UPDATE_VIA(owner_window, get_dlg_item, 0x1073, desired_text);

    OTWIN_RTS_LOAD_OCCUPATION_TEXT();
    OTWIN_RTS_UPDATE_VIA(owner_window, get_dlg_item, 0x1075, desired_text);

    OTWIN_RTS_LOAD_CONDITION_TEXT();
    OTWIN_RTS_UPDATE_VIA(owner_window, get_dlg_item, 0x1077, desired_text);

    OTWIN_RTS_LOAD_HEALTH_TEXT();
    OTWIN_RTS_UPDATE_VIA(owner_window, get_dlg_item, 0x1079, desired_text);

    OTWIN_RTS_CLEAR(desired_text);
    OTWIN_RTS_SELECT_MOTION_TEXT(motion_text);
    SetWindowTextA(get_dlg_item(owner_window, 0x107b), motion_text);

    if (IsWindow(g_trailStatusNotifyWindow_0042d5d0_20260605) != 0) {
        PostMessageA(g_trailStatusNotifyWindow_0042d5d0_20260605, 0x47e, 0, 0);
    }
}

#undef OTWIN_RTS_SELECT_MOTION_TEXT
#undef OTWIN_RTS_LOAD_HEALTH_TEXT
#undef OTWIN_RTS_LOAD_CONDITION_TEXT
#undef OTWIN_RTS_LOAD_OCCUPATION_TEXT
#undef OTWIN_RTS_LOAD_WEATHER_TEXT
#undef OTWIN_RTS_BUILD_SUPPLIES_TEXT
#undef OTWIN_RTS_BUILD_MONTH_TEXT
#undef OTWIN_RTS_BUILD_MILES_TEXT
#undef OTWIN_RTS_APPEND_ROUTE_TEXT
#undef OTWIN_RTS_UPDATE_VIA
#undef OTWIN_RTS_UPDATE
#undef OTWIN_RTS_CLEAR

#pragma optimize("", on)

#endif
