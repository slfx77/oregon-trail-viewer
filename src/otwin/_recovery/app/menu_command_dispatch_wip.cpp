// Superseded historical partial recovery of the compact application menu
// dispatcher. The complete Product owner now includes the genuine About
// callback; this source remains only for explicit old-probe comparisons.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct MenuCommandDispatcher_00404ed0 {
    char reserved_00[4];
    void* owner_window;

    int OtDispatchMenuCommand_82_85_00404ed0_RealCpp(
        unsigned int command_id,
        long notify_code);
};
#pragma pack(pop)

extern "C" __declspec(dllimport) int __stdcall WinHelpA(
    void* window,
    const char* help_file,
    unsigned int command,
    unsigned long data);

#pragma comment(lib, "user32.lib")

struct SceneModeMessageState_00403320 {
    char reserved_00[4];
    void* window;
    int mode;

    long OtSendSceneModeMessage_00403320_RealCpp();
};

#pragma optimize("s", off)
#pragma optimize("t", on)

// Superseded by the Product owner in application_menu_routers.cpp.  The
// legacy probe remains opt-in for historical focused builds.
#ifndef OTWIN_ENABLE_SUPERSEDED_MENU_COMMAND_DISPATCH_WIP
#define OTWIN_ENABLE_SUPERSEDED_MENU_COMMAND_DISPATCH_WIP 0
#endif

#if OTWIN_ENABLE_SUPERSEDED_MENU_COMMAND_DISPATCH_WIP

extern "C" const char g_oregonHelpFile_00404ed0[] = "oregon.hlp";
extern "C" const char g_windowsHelpFile_00404ed0[] = "winhelp.hlp";

int MenuCommandDispatcher_00404ed0::
    OtDispatchMenuCommand_82_85_00404ed0_RealCpp(
    unsigned int command_id,
    long)
{
    switch (command_id & 0x0ffff) {
    case 0x82:
        WinHelpA(owner_window, g_oregonHelpFile_00404ed0, 3, 0);
        return 0;

    case 0x83:
        reinterpret_cast<SceneModeMessageState_00403320*>(this)->
            OtSendSceneModeMessage_00403320_RealCpp();
        return 0;

    case 0x84:
        WinHelpA(owner_window, g_windowsHelpFile_00404ed0, 4, 0);
        return 0;

    case 0x85:
        // Deferred: OtAboutDialogProc_0001afa0 is still recovery WIP.
        break;
    }

    return 0;
}

#endif

#pragma optimize("", on)
