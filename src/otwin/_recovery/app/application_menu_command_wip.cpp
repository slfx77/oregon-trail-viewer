// Superseded historical partial recovery of the application menu-command
// dispatcher. The complete semantic owner and all dialog dependencies now
// live in the Product tree; this file remains only for explicit old-probe
// comparisons.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct ApplicationMenuCommandState_00404dd0 {
    char reserved_00[4];
    void* main_window;

    int OtHandleApplicationMenuCommandAlt1_00404dd0(
        unsigned int command_id,
        long notify_code);
};

struct ApplicationSecondaryOption_00405770 {
    char reserved_00[4];
    void* main_window;

    void OtToggleOtherApplicationOption_00405770_RealCpp();
};

struct ApplicationSoundOption_00405870 {
    char reserved_00[4];
    void* main_window;

    void OtToggleSoundEnabled_00405870_RealCpp();
};
#pragma pack(pop)

extern "C" void* g_resourceModule;
extern "C" void* g_activeScreenDialogWindow_00404dd0;

extern "C" __declspec(dllimport) int __stdcall DialogBoxParamA(
    void* instance,
    const void* template_name,
    void* parent_window,
    void* dialog_proc,
    long init_param);
extern "C" __declspec(dllimport) int __stdcall IsWindow(void* window);
extern "C" __declspec(dllimport) int __stdcall PostMessageA(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

#pragma comment(lib, "user32.lib")

extern "C" int __stdcall OtSimulationSpeedDialogProcA_00401f00(
    void* dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" int __stdcall OtHuntTimeDialogProcA_00402140(
    void* dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam);

#pragma optimize("s", off)
#pragma optimize("t", on)

// Superseded by the Product owner in application_menu_routers.cpp.  Keep the
// old probe available only for explicit historical comparisons so the normal
// exhaustive graph has one definition of the original member ABI.
#ifndef OTWIN_ENABLE_SUPERSEDED_APPLICATION_MENU_COMMAND_WIP
#define OTWIN_ENABLE_SUPERSEDED_APPLICATION_MENU_COMMAND_WIP 0
#endif

#if OTWIN_ENABLE_SUPERSEDED_APPLICATION_MENU_COMMAND_WIP

int ApplicationMenuCommandState_00404dd0::
    OtHandleApplicationMenuCommandAlt1_00404dd0(
    unsigned int command_id,
    long)
{
    switch (command_id & 0x0ffff) {
    case 0x78:
        // Deferred: dialog callback FUN_0040bb30 is still recovery WIP.
        return 0;

    case 0x79:
        reinterpret_cast<ApplicationSecondaryOption_00405770*>(this)->
            OtToggleOtherApplicationOption_00405770_RealCpp();
        return 0;

    case 0x7a:
        reinterpret_cast<ApplicationSoundOption_00405870*>(this)->
            OtToggleSoundEnabled_00405870_RealCpp();
        return 0;

    case 0x7b:
        // Deferred: dialog callback FUN_00430350 is still recovery WIP.
        return 0;

    case 0x7c:
        DialogBoxParamA(
            g_resourceModule,
            (const void*)0x00c9,
            main_window,
            OtSimulationSpeedDialogProcA_00401f00,
            0);
        if (IsWindow(g_activeScreenDialogWindow_00404dd0) != 0) {
            PostMessageA(
                g_activeScreenDialogWindow_00404dd0,
                0x046c,
                0,
                0);
            return 0;
        }
        break;

    case 0x7d:
        DialogBoxParamA(
            g_resourceModule,
            (const void*)0x00ca,
            main_window,
            OtHuntTimeDialogProcA_00402140,
            0);
    }

    return 0;
}

#endif

#pragma optimize("", on)
