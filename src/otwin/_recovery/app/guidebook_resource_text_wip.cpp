// Source-shaping candidates for FUN_0040ad80.
//
// The helper loads a guidebook text resource, prefixes the dialog title with
// "Guide book: ", appends the route-specific string resource, and then fills
// the main guidebook text control from the locked RCDATA payload.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(memset, strcpy, strlen)

typedef void* HWND_0040ad80;
typedef void* HMODULE_0040ad80;
typedef void* HRSRC_0040ad80;
typedef void* HGLOBAL_0040ad80;

extern "C" __declspec(dllimport) HRSRC_0040ad80 __stdcall FindResourceA(
    HMODULE_0040ad80 module,
    const char* name,
    const char* type);
extern "C" __declspec(dllimport) HGLOBAL_0040ad80 __stdcall LoadResource(
    HMODULE_0040ad80 module,
    HRSRC_0040ad80 resource_info);
extern "C" __declspec(dllimport) const char* __stdcall LockResource(
    HGLOBAL_0040ad80 resource_data);
extern "C" __declspec(dllimport) int __stdcall FreeResource(
    HGLOBAL_0040ad80 resource_data);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    HMODULE_0040ad80 module,
    unsigned int resource_id,
    char* buffer,
    int buffer_count);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    HWND_0040ad80 window,
    const char* text);
extern "C" __declspec(dllimport) HWND_0040ad80 __stdcall GetDlgItem(
    HWND_0040ad80 parent,
    int control_id);

extern "C" HMODULE_0040ad80 g_appInstance;
extern "C" unsigned int g_guidebookResourceBase2_0040ad80 = 0;
extern "C" const char g_guidebookTitlePrefix_0040ad80[] = "Guide book: ";

#ifndef OTWIN_ENABLE_GUIDEBOOK_RESOURCE_TEXT_AD80_20260603_PROBES
#define OTWIN_ENABLE_GUIDEBOOK_RESOURCE_TEXT_AD80_20260603_PROBES 0
#endif

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtShowGuidebookResourceText_0000ad80_Wip(
    HWND_0040ad80 dialog)
{
    char title[52];
    HMODULE_0040ad80 instance = g_appInstance;
    HRSRC_0040ad80 guidebook_resource = FindResourceA(
        instance,
        (const char*)(g_guidebookResourceBase2_0040ad80 + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80 guidebook_data =
        LoadResource(instance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookTitlePrefix_0040ad80);
    LoadStringA(
        g_appInstance,
        g_guidebookResourceBase2_0040ad80 + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtShowGuidebookResourceTextAlt2_0000ad80_Wip(
    HWND_0040ad80 dialog)
{
    char title[52];
    HRSRC_0040ad80 guidebook_resource = FindResourceA(
        g_appInstance,
        (const char*)(g_guidebookResourceBase2_0040ad80 + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80 guidebook_data =
        LoadResource(g_appInstance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookTitlePrefix_0040ad80);
    {
        unsigned int route_title_id =
            g_guidebookResourceBase2_0040ad80 + 2000;
        HMODULE_0040ad80 instance = g_appInstance;
        char* suffix = title + strlen(title);
        LoadStringA(instance, route_title_id, suffix, 30);
    }
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtShowGuidebookResourceTextAlt3_0000ad80_Wip(
    HWND_0040ad80 dialog)
{
    char title[52];
    HMODULE_0040ad80 instance;
    HRSRC_0040ad80 guidebook_resource = FindResourceA(
        (instance = g_appInstance),
        (const char*)(g_guidebookResourceBase2_0040ad80 + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80 guidebook_data =
        LoadResource(instance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookTitlePrefix_0040ad80);
    {
        char* suffix = title + strlen(title);
        unsigned int route_title_id =
            g_guidebookResourceBase2_0040ad80 + 2000;
        instance = g_appInstance;
        LoadStringA(instance, route_title_id, suffix, 30);
    }
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

#if OTWIN_ENABLE_GUIDEBOOK_RESOURCE_TEXT_AD80_20260603_PROBES

extern "C" void __cdecl OtShowGuidebookResourceTextAlt4_0000ad80_Wip(
    HWND_0040ad80 dialog)
{
    char title[52];
    HMODULE_0040ad80 instance = g_appInstance;
    HRSRC_0040ad80 guidebook_resource = FindResourceA(
        instance,
        (const char*)(g_guidebookResourceBase2_0040ad80 + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80 guidebook_data =
        LoadResource(instance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookTitlePrefix_0040ad80);
    instance = g_appInstance;
    LoadStringA(
        instance,
        g_guidebookResourceBase2_0040ad80 + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtShowGuidebookResourceTextAlt5_0000ad80_Wip(
    HWND_0040ad80 dialog)
{
    char title[52];
    register HMODULE_0040ad80 instance;
    HRSRC_0040ad80 guidebook_resource = FindResourceA(
        (instance = g_appInstance),
        (const char*)(g_guidebookResourceBase2_0040ad80 + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80 guidebook_data =
        LoadResource(instance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookTitlePrefix_0040ad80);
    instance = g_appInstance;
    LoadStringA(
        instance,
        g_guidebookResourceBase2_0040ad80 + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtShowGuidebookResourceTextAlt6_0000ad80_Wip(
    HWND_0040ad80 dialog)
{
    char title[52];
    HMODULE_0040ad80 instance;
    HRSRC_0040ad80 guidebook_resource;
    HGLOBAL_0040ad80 guidebook_data;

    guidebook_resource = FindResourceA(
        (instance = *(volatile HMODULE_0040ad80*)&g_appInstance),
        (const char*)(g_guidebookResourceBase2_0040ad80 + 0x5654),
        (const char*)10);
    guidebook_data = LoadResource(instance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookTitlePrefix_0040ad80);
    LoadStringA(
        (instance = *(volatile HMODULE_0040ad80*)&g_appInstance),
        g_guidebookResourceBase2_0040ad80 + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

extern "C" void __cdecl OtShowGuidebookResourceTextAlt7_0000ad80_Wip(
    HWND_0040ad80 dialog)
{
    char title[52];
    unsigned int resource_base = g_guidebookResourceBase2_0040ad80;
    HMODULE_0040ad80 instance = g_appInstance;
    HRSRC_0040ad80 guidebook_resource = FindResourceA(
        instance,
        (const char*)(resource_base + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80 guidebook_data =
        LoadResource(instance, guidebook_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookTitlePrefix_0040ad80);
    resource_base = g_guidebookResourceBase2_0040ad80;
    instance = g_appInstance;
    LoadStringA(
        instance,
        resource_base + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(guidebook_data));
    FreeResource(guidebook_data);
}

#endif

#pragma optimize("", on)
