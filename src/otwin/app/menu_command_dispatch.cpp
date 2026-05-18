// Focused semantic promotion for the small application menu-command dispatcher.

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

extern "C" const char* g_primaryHelpFile_00404ed0 = 0;
extern "C" const char g_secondaryHelpFile_00404ed0[1] = {0};
extern "C" void* g_resourceModule_00404ed0 = 0;

extern "C" int (__stdcall *PTR_WinHelpA_00404ed0)(
    void* window,
    const char* help_file,
    unsigned int command,
    unsigned long data) = 0;
extern "C" int (__stdcall *PTR_DialogBoxParamA_00404ed0)(
    void* instance,
    const void* template_name,
    void* parent_window,
    void* dialog_proc,
    long init_param) = 0;

extern "C" void __cdecl OtDispatchInternalMenuCommand_00404ed0();
extern "C" int __stdcall OtMenuDialogProc_00404ed0(
    void* dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam);

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtDispatchInternalMenuCommand_00404ed0()
{
}

extern "C" int __stdcall OtMenuDialogProc_00404ed0(
    void*,
    unsigned int,
    unsigned int,
    long)
{
    return 0;
}

int MenuCommandDispatcher_00404ed0::OtDispatchMenuCommand_82_85_00404ed0_RealCpp(
    unsigned int command_id,
    long)
{
    switch (command_id & 0x0ffff) {
    case 0x82:
        PTR_WinHelpA_00404ed0(owner_window, g_primaryHelpFile_00404ed0, 3, 0);
        return 0;

    case 0x83:
        OtDispatchInternalMenuCommand_00404ed0();
        return 0;

    case 0x84:
        PTR_WinHelpA_00404ed0(owner_window, g_secondaryHelpFile_00404ed0, 4, 0);
        return 0;

    case 0x85:
        PTR_DialogBoxParamA_00404ed0(
            g_resourceModule_00404ed0,
            (const void*)0x00c8,
            owner_window,
            OtMenuDialogProc_00404ed0,
            0);
        break;
    }

    return 0;
}

#pragma optimize("", on)
