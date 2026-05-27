// Isolated semantic variants for FUN_0040ad80_0000ad80.
//
// These are recovery-only candidates. The manifest continues to point at the
// existing WIP row until a separate promotion explicitly changes it.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(memset, strcpy, strlen)

typedef void* HWND_0040ad80_TitleWip;
typedef void* HMODULE_0040ad80_TitleWip;
typedef void* HRSRC_0040ad80_TitleWip;
typedef void* HGLOBAL_0040ad80_TitleWip;

extern "C" __declspec(dllimport) HRSRC_0040ad80_TitleWip __stdcall FindResourceA(
    HMODULE_0040ad80_TitleWip module,
    const char* name,
    const char* type);
extern "C" __declspec(dllimport) HGLOBAL_0040ad80_TitleWip __stdcall LoadResource(
    HMODULE_0040ad80_TitleWip module,
    HRSRC_0040ad80_TitleWip resource_info);
extern "C" __declspec(dllimport) const char* __stdcall LockResource(
    HGLOBAL_0040ad80_TitleWip resource_data);
extern "C" __declspec(dllimport) int __stdcall FreeResource(
    HGLOBAL_0040ad80_TitleWip resource_data);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    HMODULE_0040ad80_TitleWip module,
    unsigned int resource_id,
    char* buffer,
    int buffer_count);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    HWND_0040ad80_TitleWip window,
    const char* text);
extern "C" __declspec(dllimport) HWND_0040ad80_TitleWip __stdcall GetDlgItem(
    HWND_0040ad80_TitleWip parent,
    int control_id);

extern "C" HMODULE_0040ad80_TitleWip g_appInstance;
extern "C" unsigned int g_guidebookTitleResourceBase_0040ad80 = 0;
extern "C" const char g_guidebookCandidateTitlePrefix_0040ad80[] = "Guide book: ";

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtGuidebookDialogResourceTitle_0040ad80_CandidateA(
    HWND_0040ad80_TitleWip dialog)
{
    char title[52];
    HMODULE_0040ad80_TitleWip instance = g_appInstance;
    HRSRC_0040ad80_TitleWip guidebook_resource = FindResourceA(
        instance,
        (const char*)(g_guidebookTitleResourceBase_0040ad80 + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80_TitleWip guidebook_data =
        LoadResource(instance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookCandidateTitlePrefix_0040ad80);
    LoadStringA(
        g_appInstance,
        g_guidebookTitleResourceBase_0040ad80 + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtGuidebookDialogResourceTitle_0040ad80_CandidateB(
    HWND_0040ad80_TitleWip dialog)
{
    char title[52];
    unsigned int resource_base = g_guidebookTitleResourceBase_0040ad80;
    HMODULE_0040ad80_TitleWip instance = g_appInstance;
    HRSRC_0040ad80_TitleWip guidebook_resource = FindResourceA(
        instance,
        (const char*)(resource_base + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80_TitleWip guidebook_data =
        LoadResource(instance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookCandidateTitlePrefix_0040ad80);
    LoadStringA(
        g_appInstance,
        resource_base + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtGuidebookDialogResourceTitle_0040ad80_CandidateC(
    HWND_0040ad80_TitleWip dialog)
{
    char title[52];
    HMODULE_0040ad80_TitleWip instance = g_appInstance;
    unsigned int resource_name = g_guidebookTitleResourceBase_0040ad80 + 0x5654;
    HRSRC_0040ad80_TitleWip guidebook_resource = FindResourceA(
        instance,
        (const char*)resource_name,
        (const char*)10);
    HGLOBAL_0040ad80_TitleWip guidebook_data =
        LoadResource(instance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookCandidateTitlePrefix_0040ad80);
    LoadStringA(
        g_appInstance,
        g_guidebookTitleResourceBase_0040ad80 + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtGuidebookDialogResourceTitle_0040ad80_CandidateD(
    HWND_0040ad80_TitleWip dialog)
{
    char title[52];
    HMODULE_0040ad80_TitleWip instance = g_appInstance;
    HRSRC_0040ad80_TitleWip guidebook_resource;
    HGLOBAL_0040ad80_TitleWip guidebook_data;

    guidebook_resource = FindResourceA(
        instance,
        (const char*)(g_guidebookTitleResourceBase_0040ad80 + 0x5654),
        (const char*)10);
    guidebook_data = LoadResource(instance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookCandidateTitlePrefix_0040ad80);
    LoadStringA(
        g_appInstance,
        g_guidebookTitleResourceBase_0040ad80 + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtGuidebookDialogResourceTitle_0040ad80_CandidateE(
    HWND_0040ad80_TitleWip dialog)
{
    char title[52];
    HMODULE_0040ad80_TitleWip instance = g_appInstance;
    HRSRC_0040ad80_TitleWip guidebook_resource = FindResourceA(
        instance,
        (const char*)(g_guidebookTitleResourceBase_0040ad80 + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80_TitleWip guidebook_data =
        LoadResource(instance, guidebook_resource);
    char* title_suffix;

    memset(title, 0, 50);
    strcpy(title, g_guidebookCandidateTitlePrefix_0040ad80);
    title_suffix = title + strlen(title);
    LoadStringA(
        g_appInstance,
        g_guidebookTitleResourceBase_0040ad80 + 2000,
        title_suffix,
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtGuidebookDialogResourceTitle_0040ad80_CandidateF(
    HWND_0040ad80_TitleWip dialog)
{
    char title[52];
    HMODULE_0040ad80_TitleWip instance;
    HRSRC_0040ad80_TitleWip guidebook_resource = FindResourceA(
        (instance = g_appInstance),
        (const char*)(g_guidebookTitleResourceBase_0040ad80 + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80_TitleWip guidebook_data =
        LoadResource(instance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookCandidateTitlePrefix_0040ad80);
    LoadStringA(
        (instance = g_appInstance),
        g_guidebookTitleResourceBase_0040ad80 + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtGuidebookDialogResourceTitle_0040ad80_CandidateG(
    HWND_0040ad80_TitleWip dialog)
{
    char title[52];
    HRSRC_0040ad80_TitleWip guidebook_resource = FindResourceA(
        g_appInstance,
        (const char*)(g_guidebookTitleResourceBase_0040ad80 + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80_TitleWip guidebook_data =
        LoadResource(g_appInstance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookCandidateTitlePrefix_0040ad80);
    LoadStringA(
        g_appInstance,
        g_guidebookTitleResourceBase_0040ad80 + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtGuidebookDialogResourceTitle_0040ad80_CandidateH(
    HWND_0040ad80_TitleWip dialog)
{
    char title[52];
    HMODULE_0040ad80_TitleWip instance;
    HRSRC_0040ad80_TitleWip guidebook_resource = FindResourceA(
        (instance = g_appInstance),
        (const char*)(g_guidebookTitleResourceBase_0040ad80 + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80_TitleWip guidebook_data =
        LoadResource(instance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookCandidateTitlePrefix_0040ad80);
    instance = g_appInstance;
    LoadStringA(
        instance,
        g_guidebookTitleResourceBase_0040ad80 + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtGuidebookDialogResourceTitle_0040ad80_CandidateI(
    HWND_0040ad80_TitleWip dialog)
{
    char title[52];
    HMODULE_0040ad80_TitleWip instance;
    HRSRC_0040ad80_TitleWip guidebook_resource = FindResourceA(
        (instance = g_appInstance),
        (const char*)(g_guidebookTitleResourceBase_0040ad80 + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80_TitleWip guidebook_data =
        LoadResource(instance, guidebook_resource);
    unsigned int string_resource;

    memset(title, 0, 50);
    strcpy(title, g_guidebookCandidateTitlePrefix_0040ad80);
    string_resource = g_guidebookTitleResourceBase_0040ad80 + 2000;
    instance = g_appInstance;
    LoadStringA(
        instance,
        string_resource,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtGuidebookDialogResourceTitle_0040ad80_CandidateJ(
    HWND_0040ad80_TitleWip dialog)
{
    char title[52];
    HRSRC_0040ad80_TitleWip guidebook_resource = FindResourceA(
        g_appInstance,
        (const char*)(g_guidebookTitleResourceBase_0040ad80 + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80_TitleWip guidebook_data =
        LoadResource(g_appInstance, guidebook_resource);
    register HMODULE_0040ad80_TitleWip instance;
    register unsigned int string_resource;

    memset(title, 0, 50);
    strcpy(title, g_guidebookCandidateTitlePrefix_0040ad80);
    string_resource = g_guidebookTitleResourceBase_0040ad80 + 2000;
    instance = g_appInstance;
    LoadStringA(
        instance,
        string_resource,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtGuidebookDialogResourceTitle_0040ad80_CandidateK(
    HWND_0040ad80_TitleWip dialog)
{
    char title[52];
    HMODULE_0040ad80_TitleWip instance;
    volatile HMODULE_0040ad80_TitleWip* app_instance =
        (volatile HMODULE_0040ad80_TitleWip*)&g_appInstance;
    HRSRC_0040ad80_TitleWip guidebook_resource = FindResourceA(
        (instance = *app_instance),
        (const char*)(g_guidebookTitleResourceBase_0040ad80 + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80_TitleWip guidebook_data =
        LoadResource(instance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookCandidateTitlePrefix_0040ad80);
    LoadStringA(
        (instance = *app_instance),
        g_guidebookTitleResourceBase_0040ad80 + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtGuidebookDialogResourceTitle_0040ad80_CandidateL(
    HWND_0040ad80_TitleWip dialog)
{
    char title[52];
    HMODULE_0040ad80_TitleWip instance;
    HRSRC_0040ad80_TitleWip guidebook_resource = FindResourceA(
        (instance = *(volatile HMODULE_0040ad80_TitleWip*)&g_appInstance),
        (const char*)(g_guidebookTitleResourceBase_0040ad80 + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80_TitleWip guidebook_data =
        LoadResource(instance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookCandidateTitlePrefix_0040ad80);
    LoadStringA(
        (instance = *(volatile HMODULE_0040ad80_TitleWip*)&g_appInstance),
        g_guidebookTitleResourceBase_0040ad80 + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtGuidebookDialogResourceTitle_0040ad80_CandidateM(
    HWND_0040ad80_TitleWip dialog)
{
    char title[52];
    HMODULE_0040ad80_TitleWip instance =
        *(volatile HMODULE_0040ad80_TitleWip*)&g_appInstance;
    HRSRC_0040ad80_TitleWip guidebook_resource = FindResourceA(
        instance,
        (const char*)(g_guidebookTitleResourceBase_0040ad80 + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80_TitleWip guidebook_data =
        LoadResource(instance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookCandidateTitlePrefix_0040ad80);
    {
        unsigned int string_resource =
            g_guidebookTitleResourceBase_0040ad80 + 2000;
        instance = *(volatile HMODULE_0040ad80_TitleWip*)&g_appInstance;
        LoadStringA(
            instance,
            string_resource,
            title + strlen(title),
            30);
    }
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtGuidebookDialogResourceTitle_0040ad80_CandidateN(
    HWND_0040ad80_TitleWip dialog)
{
    char title[52];
    HRSRC_0040ad80_TitleWip guidebook_resource = FindResourceA(
        g_appInstance,
        (const char*)(g_guidebookTitleResourceBase_0040ad80 + 0x5654),
        (const char*)10);
    HMODULE_0040ad80_TitleWip instance = g_appInstance;
    HGLOBAL_0040ad80_TitleWip guidebook_data =
        LoadResource(instance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookCandidateTitlePrefix_0040ad80);
    LoadStringA(
        g_appInstance,
        g_guidebookTitleResourceBase_0040ad80 + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtGuidebookDialogResourceTitle_0040ad80_CandidateO(
    HWND_0040ad80_TitleWip dialog)
{
    char title[52];
    HMODULE_0040ad80_TitleWip instance;
    HRSRC_0040ad80_TitleWip guidebook_resource;
    HGLOBAL_0040ad80_TitleWip guidebook_data;

    guidebook_resource = FindResourceA(
        g_appInstance,
        (const char*)(g_guidebookTitleResourceBase_0040ad80 + 0x5654),
        (const char*)10);
    instance = g_appInstance;
    guidebook_data = LoadResource(instance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookCandidateTitlePrefix_0040ad80);
    LoadStringA(
        g_appInstance,
        g_guidebookTitleResourceBase_0040ad80 + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

#pragma optimize("", on)
