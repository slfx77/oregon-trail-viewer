// Isolated semantic recovery WIP for FUN_00405a40 / 0x00005a40.
//
// Default-disabled so the accepted manifest row remains owned by
// src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp until this closes.

#ifndef OTWIN_ENABLE_WINDOW_OBJECT_ATTACH_DISPATCH_20260603_WIP
#define OTWIN_ENABLE_WINDOW_OBJECT_ATTACH_DISPATCH_20260603_WIP 0
#endif

#if OTWIN_ENABLE_WINDOW_OBJECT_ATTACH_DISPATCH_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(strlen, strcpy, strcat)

typedef void* HMODULE_00405a40_20260603;
typedef void* HWND_00405a40_20260603;
typedef int (__stdcall *EnumWindowsProc_00405a40_20260603)(
    HWND_00405a40_20260603 window,
    long param);

extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(
    HMODULE_00405a40_20260603 module,
    char* filename,
    unsigned long size);
extern "C" __declspec(dllimport) int __stdcall EnumWindows(
    EnumWindowsProc_00405a40_20260603 callback,
    long param);
extern "C" __declspec(dllimport) HWND_00405a40_20260603 __stdcall
    GetLastActivePopup(HWND_00405a40_20260603 window);
extern "C" __declspec(dllimport) int __stdcall ShowWindow(
    HWND_00405a40_20260603 window,
    int command_show);
extern "C" __declspec(dllimport) HWND_00405a40_20260603 __stdcall
    SetActiveWindow(HWND_00405a40_20260603 window);

extern "C" int __stdcall OtFindPreviousInstanceWindow_00405a00_20260603(
    HWND_00405a40_20260603 window,
    long previous_instance);
extern int __cdecl OtRunApplicationMessagePump_00402ed0_20260603();
extern void* __cdecl operator new(unsigned int bytes);

#pragma pack(push, 1)
struct MainWindowRuntimeObject_00405a40_20260603 {
    char reserved_000[0xc0];

    MainWindowRuntimeObject_00405a40_20260603();
    ~MainWindowRuntimeObject_00405a40_20260603();
};
#pragma pack(pop)

extern "C" HMODULE_00405a40_20260603 g_applicationModule_00405a40_20260603 = 0;
extern "C" void* g_previousInstance_00405a40_20260603 = 0;
extern "C" int g_initialShowCommand_00405a40_20260603 = 0;
extern "C" char g_applicationDirectory_00405a40_20260603[0x50] = { 0 };
extern "C" char* g_helpFilePath_00405a40_20260603 = 0;
extern "C" const char g_helpFileName_00405a40_20260603[] = "oregon.hlp";
extern "C" EnumWindowsProc_00405a40_20260603
    g_previousInstanceEnumProc_00405a40_20260603 = 0;
extern "C" HWND_00405a40_20260603 g_previousInstanceWindow_00405a40_20260603 = 0;

extern "C" void __fastcall
    OtInitializeApplicationRuntimeDependency_00405a40_20260603(
        MainWindowRuntimeObject_00405a40_20260603* runtime);
extern "C" void __fastcall
    OtDestroyApplicationRuntimeDependency_00405a40_20260603(
        MainWindowRuntimeObject_00405a40_20260603* runtime);

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" int __stdcall OtWindowObjectAttachDispatch_00005a40_20260603_Wip(
    HMODULE_00405a40_20260603 module,
    void* previous_instance,
    char* command_line,
    int command_show)
{
    if (previous_instance != 0) {
        g_previousInstanceEnumProc_00405a40_20260603 =
            OtFindPreviousInstanceWindow_00405a00_20260603;
        EnumWindows(
            OtFindPreviousInstanceWindow_00405a00_20260603,
            (long)previous_instance);

        if (g_previousInstanceWindow_00405a40_20260603 == 0) {
            return 0;
        }

        g_previousInstanceWindow_00405a40_20260603 =
            GetLastActivePopup(g_previousInstanceWindow_00405a40_20260603);
        ShowWindow(g_previousInstanceWindow_00405a40_20260603, 1);
        SetActiveWindow(g_previousInstanceWindow_00405a40_20260603);
        return 0;
    }

    g_applicationModule_00405a40_20260603 = module;
    g_previousInstance_00405a40_20260603 = previous_instance;
    g_initialShowCommand_00405a40_20260603 = command_show;

    GetModuleFileNameA(module, g_applicationDirectory_00405a40_20260603, 0x50);

    int directory_length = strlen(g_applicationDirectory_00405a40_20260603);
    if (directory_length > 0) {
        do {
            if (g_applicationDirectory_00405a40_20260603[directory_length] == '\\') {
                g_applicationDirectory_00405a40_20260603[directory_length + 1] = 0;
                break;
            }
            --directory_length;
        } while (directory_length > 0);
    }

    char* help_path =
        (char*)operator new(strlen(g_applicationDirectory_00405a40_20260603) + 11);
    g_helpFilePath_00405a40_20260603 = help_path;
    strcpy(help_path, g_applicationDirectory_00405a40_20260603);
    strcat(help_path, g_helpFileName_00405a40_20260603);

    MainWindowRuntimeObject_00405a40_20260603 runtime;
    int result = OtRunApplicationMessagePump_00402ed0_20260603();
    return result;
}

MainWindowRuntimeObject_00405a40_20260603::
    MainWindowRuntimeObject_00405a40_20260603()
{
    OtInitializeApplicationRuntimeDependency_00405a40_20260603(this);
}

MainWindowRuntimeObject_00405a40_20260603::
    ~MainWindowRuntimeObject_00405a40_20260603()
{
    OtDestroyApplicationRuntimeDependency_00405a40_20260603(this);
}

extern "C" void __fastcall
OtInitializeApplicationRuntimeDependency_00405a40_20260603(
    MainWindowRuntimeObject_00405a40_20260603*)
{
}

extern "C" void __fastcall
OtDestroyApplicationRuntimeDependency_00405a40_20260603(
    MainWindowRuntimeObject_00405a40_20260603*)
{
}

extern "C" int __stdcall OtFindPreviousInstanceWindow_00405a00_20260603(
    HWND_00405a40_20260603,
    long)
{
    return 1;
}

int __cdecl OtRunApplicationMessagePump_00402ed0_20260603()
{
    return 0;
}

#pragma optimize("", on)

#endif
