// Source-only reccmp WIP for FUN_004035b0 @ 0x004035b0.
//
// The historical manifest symbol is _OtPaletteBrushRefresh_000035b0_Wip,
// but these bytes are the main application window creation helper. This file
// is default-disabled so normal match-candidate builds are not perturbed.
//
// Enable focused comparison with:
//   /DOTWIN_ENABLE_PALETTE_BRUSH_REFRESH_20260605_RECCMP_WIP=1

#ifndef OTWIN_ENABLE_PALETTE_BRUSH_REFRESH_20260605_RECCMP_WIP
#define OTWIN_ENABLE_PALETTE_BRUSH_REFRESH_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_PALETTE_BRUSH_REFRESH_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HINSTANCE_004035b0_20260605;
typedef void* HWND_004035b0_20260605;
typedef void* HMENU_004035b0_20260605;
typedef int (__stdcall *GetSystemMetricsFn_004035b0_20260605)(int index);

extern "C" __declspec(dllimport) int __stdcall GetSystemMetrics(int index);
extern "C" __declspec(dllimport) int __stdcall GetVersionExA(void* version_info);
extern "C" __declspec(dllimport) HWND_004035b0_20260605 __stdcall CreateWindowExA(
    unsigned long ex_style,
    const char* class_name,
    const char* window_name,
    unsigned long style,
    int x,
    int y,
    int width,
    int height,
    HWND_004035b0_20260605 parent,
    HMENU_004035b0_20260605 menu,
    HINSTANCE_004035b0_20260605 instance,
    void* parameter);
extern "C" __declspec(dllimport) void __stdcall FatalAppExitA(
    unsigned int action,
    const char* message);

#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "user32.lib")

extern "C" int g_mainWindowClassRegistered_004035b0_20260605 = 0;
extern "C" HINSTANCE_004035b0_20260605 g_previousApplicationInstance_004035b0_20260605 = 0;
extern "C" HINSTANCE_004035b0_20260605 g_applicationInstance_004035b0_20260605 = 0;

extern "C" void __cdecl OtRegisterMainWindowClass_00404f60_Isolated_RealCpp();

#pragma pack(push, 1)
struct OSVersionInfoA_004035b0_20260605 {
    unsigned long size;
    unsigned long major_version;
    unsigned long minor_version;
    unsigned long build_number;
    unsigned long platform_id;
    char service_pack[128];
};

struct SavedWindowRect_004035b0_20260605 {
    int x;
    int y;
    int width;
    int height;
};

struct MainWindowLocals_004035b0_20260605 {
    int total_chrome_height;
    SavedWindowRect_004035b0_20260605 rect;
    OSVersionInfoA_004035b0_20260605 version_info;
};

struct MainWindowCreator_004035b0_20260605_Reccmp {
    void* vtable;
    HWND_004035b0_20260605 window;

    void OtCreateMainWindowSplitHeight_004035b0_20260605_ReccmpWip();
};
#pragma pack(pop)

extern "C" int __cdecl FUN_00401110_00001110_Exact_RealCpp(
    const char* section_name,
    SavedWindowRect_004035b0_20260605* rect);

extern "C" const char g_mainWindowClassName_004035b0_20260605[] = "Oregon Trail";
extern "C" const char g_mainWindowTitle_004035b0_20260605[] = "The Oregon Trail";
extern "C" const char g_mainWindowIniSection_004035b0_20260605[] = "Oregon Trail Window";
extern "C" const char g_mainWindowCreateFailure_004035b0_20260605[] =
    "Could not create Oregon Trail window.";

#pragma optimize("s", off)
#pragma optimize("t", on)

void MainWindowCreator_004035b0_20260605_Reccmp::
    OtCreateMainWindowSplitHeight_004035b0_20260605_ReccmpWip()
{
    register MainWindowCreator_004035b0_20260605_Reccmp* state = this;
    MainWindowLocals_004035b0_20260605 locals;
    register int frame_height;
    register int frame_width;
    int window_height;

    if (g_mainWindowClassRegistered_004035b0_20260605 == 0 &&
        g_previousApplicationInstance_004035b0_20260605 == 0) {
        OtRegisterMainWindowClass_00404f60_Isolated_RealCpp();
        g_mainWindowClassRegistered_004035b0_20260605 = 1;
    }

    frame_width = ((GetSystemMetricsFn_004035b0_20260605)GetSystemMetrics)(5);
    GetSystemMetricsFn_004035b0_20260605 get_metric = GetSystemMetrics;
    frame_height = get_metric(6);
    locals.version_info.size = sizeof(locals.version_info);
    GetVersionExA(&locals.version_info);
    if (locals.version_info.major_version > 3) {
        frame_width += get_metric(45);
        frame_height += get_metric(46);
    }

    frame_width = frame_width * 2 + 0x280;
    locals.total_chrome_height = get_metric(15);
    locals.total_chrome_height += get_metric(4);
    locals.rect.width = frame_width;
    window_height = locals.total_chrome_height;
    window_height += frame_height * 2 + 0x1b8;
    locals.rect.x = 0;
    locals.rect.y = 0;

    FUN_00401110_00001110_Exact_RealCpp(
        (locals.rect.height = window_height,
         g_mainWindowIniSection_004035b0_20260605),
        &locals.rect);

    state->window = CreateWindowExA(
        0,
        g_mainWindowClassName_004035b0_20260605,
        g_mainWindowTitle_004035b0_20260605,
        0x00ca0000ul,
        locals.rect.x,
        locals.rect.y,
        frame_width,
        window_height,
        0,
        0,
        g_applicationInstance_004035b0_20260605,
        state);

    if (state->window == 0) {
        FatalAppExitA(0, g_mainWindowCreateFailure_004035b0_20260605);
    }
}

#pragma optimize("", on)

#endif
