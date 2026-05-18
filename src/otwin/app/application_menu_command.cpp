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

extern "C" int (__stdcall *PTR_DialogBoxParamA_00404dd0)(
    void* instance,
    const void* template_name,
    void* parent_window,
    void* dialog_proc,
    long init_param) = 0;
extern "C" int (__stdcall *PTR_IsWindow_00404dd0)(void* window) = 0;
extern "C" int (__stdcall *PTR_PostMessageA_00404dd0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam) = 0;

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
        PTR_DialogBoxParamA_00404dd0(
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
        PTR_DialogBoxParamA_00404dd0(
            g_resourceModule_00404dd0,
            (const void*)0x00d2,
            main_window,
            OtAboutDialogProc_00404dd0,
            0);
        return 0;

    case 0x7c:
        PTR_DialogBoxParamA_00404dd0(
            g_resourceModule_00404dd0,
            (const void*)0x00c9,
            main_window,
            OtHelpTopicDialogProc_00404dd0,
            0);
        if (PTR_IsWindow_00404dd0(g_activeScreenDialogWindow_00404dd0) != 0) {
            PTR_PostMessageA_00404dd0(g_activeScreenDialogWindow_00404dd0, 0x046c, 0, 0);
            return 0;
        }
        break;

    case 0x7d:
        PTR_DialogBoxParamA_00404dd0(
            g_resourceModule_00404dd0,
            (const void*)0x00ca,
            main_window,
            OtRegistrationDialogProc_00404dd0,
            0);
    }

    return 0;
}

#pragma optimize("", on)
