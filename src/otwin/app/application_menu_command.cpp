// WIP semantic candidates for the application-level menu command dispatcher.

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
#pragma pack(pop)

extern "C" void* g_resourceModule_00404dd0 = 0;
extern "C" void* g_activeScreenDialogWindow_00404dd0 = 0;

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

extern "C" void __cdecl OtToggleOtherApplicationOption_00404dd0();
extern "C" void __cdecl OtToggleSoundEnabled_00404dd0();
extern "C" int __stdcall OtStartupOptionsDialogProc_00404dd0(
    void* dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" int __stdcall OtAboutDialogProc_00404dd0(
    void* dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" int __stdcall OtHelpTopicDialogProc_00404dd0(
    void* dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" int __stdcall OtRegistrationDialogProc_00404dd0(
    void* dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam);

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtToggleOtherApplicationOption_00404dd0()
{
}

extern "C" void __cdecl OtToggleSoundEnabled_00404dd0()
{
}

extern "C" int __stdcall OtStartupOptionsDialogProc_00404dd0(
    void*,
    unsigned int,
    unsigned int,
    long)
{
    return 0;
}

extern "C" int __stdcall OtAboutDialogProc_00404dd0(
    void*,
    unsigned int,
    unsigned int,
    long)
{
    return 0;
}

extern "C" int __stdcall OtHelpTopicDialogProc_00404dd0(
    void*,
    unsigned int,
    unsigned int,
    long)
{
    return 0;
}

extern "C" int __stdcall OtRegistrationDialogProc_00404dd0(
    void*,
    unsigned int,
    unsigned int,
    long)
{
    return 0;
}

int ApplicationMenuCommandState_00404dd0::OtHandleApplicationMenuCommandAlt1_00404dd0(
    unsigned int command_id,
    long)
{
    switch (command_id & 0x0ffff) {
    case 0x78:
        DialogBoxParamA(
            g_resourceModule_00404dd0,
            (const void*)0x00cb,
            main_window,
            OtStartupOptionsDialogProc_00404dd0,
            0);
        return 0;

    case 0x79:
        OtToggleOtherApplicationOption_00404dd0();
        return 0;

    case 0x7a:
        OtToggleSoundEnabled_00404dd0();
        return 0;

    case 0x7b:
        DialogBoxParamA(
            g_resourceModule_00404dd0,
            (const void*)0x00d2,
            main_window,
            OtAboutDialogProc_00404dd0,
            0);
        return 0;

    case 0x7c:
        DialogBoxParamA(
            g_resourceModule_00404dd0,
            (const void*)0x00c9,
            main_window,
            OtHelpTopicDialogProc_00404dd0,
            0);
        if (IsWindow(g_activeScreenDialogWindow_00404dd0) != 0) {
            PostMessageA(g_activeScreenDialogWindow_00404dd0, 0x046c, 0, 0);
            return 0;
        }
        break;

    case 0x7d:
        DialogBoxParamA(
            g_resourceModule_00404dd0,
            (const void*)0x00ca,
            main_window,
            OtRegistrationDialogProc_00404dd0,
            0);
    }

    return 0;
}

#pragma optimize("", on)
