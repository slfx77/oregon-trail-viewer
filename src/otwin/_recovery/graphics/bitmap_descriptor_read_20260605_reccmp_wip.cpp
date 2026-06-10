// Isolated reccmp probes for FUN_0040ad80_0000ad80.
//
// The historical WIP name calls this a bitmap descriptor read. Ghidra and the
// guidebook dialog callers show that it refreshes the guidebook page title and
// text from the current guidebook page index.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_BITMAP_DESCRIPTOR_READ_20260605_RECCMP_WIP
#define OTWIN_ENABLE_BITMAP_DESCRIPTOR_READ_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_BITMAP_DESCRIPTOR_READ_20260605_RECCMP_WIP

#include <string.h>

#pragma intrinsic(memset, strcpy, strlen)

typedef void* HWND_0040ad80_20260605_Reccmp;
typedef void* HMODULE_0040ad80_20260605_Reccmp;
typedef void* HRSRC_0040ad80_20260605_Reccmp;
typedef void* HGLOBAL_0040ad80_20260605_Reccmp;

extern "C" __declspec(dllimport) HRSRC_0040ad80_20260605_Reccmp __stdcall FindResourceA(
    HMODULE_0040ad80_20260605_Reccmp module,
    const char* name,
    const char* type);
extern "C" __declspec(dllimport) HGLOBAL_0040ad80_20260605_Reccmp __stdcall LoadResource(
    HMODULE_0040ad80_20260605_Reccmp module,
    HRSRC_0040ad80_20260605_Reccmp resource_info);
extern "C" __declspec(dllimport) const char* __stdcall LockResource(
    HGLOBAL_0040ad80_20260605_Reccmp resource_data);
extern "C" __declspec(dllimport) int __stdcall FreeResource(
    HGLOBAL_0040ad80_20260605_Reccmp resource_data);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    HMODULE_0040ad80_20260605_Reccmp module,
    unsigned int resource_id,
    char* buffer,
    int buffer_count);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    HWND_0040ad80_20260605_Reccmp window,
    const char* text);
extern "C" __declspec(dllimport) HWND_0040ad80_20260605_Reccmp __stdcall GetDlgItem(
    HWND_0040ad80_20260605_Reccmp parent,
    int control_id);

typedef HRSRC_0040ad80_20260605_Reccmp (__stdcall *FindResourceA_0040ad80_20260605_Reccmp)(
    HMODULE_0040ad80_20260605_Reccmp module,
    const char* name,
    const char* type);
typedef HGLOBAL_0040ad80_20260605_Reccmp (__stdcall *LoadResource_0040ad80_20260605_Reccmp)(
    HMODULE_0040ad80_20260605_Reccmp module,
    HRSRC_0040ad80_20260605_Reccmp resource_info);
typedef const char* (__stdcall *LockResource_0040ad80_20260605_Reccmp)(
    HGLOBAL_0040ad80_20260605_Reccmp resource_data);
typedef int (__stdcall *FreeResource_0040ad80_20260605_Reccmp)(
    HGLOBAL_0040ad80_20260605_Reccmp resource_data);
typedef int (__stdcall *LoadStringA_0040ad80_20260605_Reccmp)(
    HMODULE_0040ad80_20260605_Reccmp module,
    unsigned int resource_id,
    char* buffer,
    int buffer_count);
typedef int (__stdcall *SetWindowTextA_0040ad80_20260605_Reccmp)(
    HWND_0040ad80_20260605_Reccmp window,
    const char* text);
typedef HWND_0040ad80_20260605_Reccmp (__stdcall *GetDlgItem_0040ad80_20260605_Reccmp)(
    HWND_0040ad80_20260605_Reccmp parent,
    int control_id);

extern "C" HMODULE_0040ad80_20260605_Reccmp g_appInstance;
extern "C" unsigned int g_guidebookPageIndex_0040ad80_20260605_Reccmp = 0;
extern "C" const char g_guidebookTitlePrefix_0040ad80_20260605_Reccmp[] =
    "Guide book: ";

extern "C" FindResourceA_0040ad80_20260605_Reccmp
    PTR_FindResourceA_0040ad80_20260605_Reccmp = 0;
extern "C" LoadResource_0040ad80_20260605_Reccmp
    PTR_LoadResource_0040ad80_20260605_Reccmp = 0;
extern "C" LockResource_0040ad80_20260605_Reccmp
    PTR_LockResource_0040ad80_20260605_Reccmp = 0;
extern "C" FreeResource_0040ad80_20260605_Reccmp
    PTR_FreeResource_0040ad80_20260605_Reccmp = 0;
extern "C" LoadStringA_0040ad80_20260605_Reccmp
    PTR_LoadStringA_0040ad80_20260605_Reccmp = 0;
extern "C" SetWindowTextA_0040ad80_20260605_Reccmp
    PTR_SetWindowTextA_0040ad80_20260605_Reccmp = 0;
extern "C" GetDlgItem_0040ad80_20260605_Reccmp
    PTR_GetDlgItem_0040ad80_20260605_Reccmp = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpA(
    HWND_0040ad80_20260605_Reccmp dialog)
{
    char title[52];
    HMODULE_0040ad80_20260605_Reccmp instance = g_appInstance;
    HRSRC_0040ad80_20260605_Reccmp text_resource = FindResourceA(
        instance,
        (const char*)(g_guidebookPageIndex_0040ad80_20260605_Reccmp + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80_20260605_Reccmp text_handle =
        LoadResource(instance, text_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookTitlePrefix_0040ad80_20260605_Reccmp);
    LoadStringA(
        g_appInstance,
        g_guidebookPageIndex_0040ad80_20260605_Reccmp + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(text_handle));
    FreeResource(text_handle);
}

extern "C" void __cdecl OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpB(
    HWND_0040ad80_20260605_Reccmp dialog)
{
    char title[52];
    register HMODULE_0040ad80_20260605_Reccmp instance = g_appInstance;
    HRSRC_0040ad80_20260605_Reccmp text_resource =
        PTR_FindResourceA_0040ad80_20260605_Reccmp(
            instance,
            (const char*)(g_guidebookPageIndex_0040ad80_20260605_Reccmp + 0x5654),
            (const char*)10);
    HGLOBAL_0040ad80_20260605_Reccmp text_handle =
        PTR_LoadResource_0040ad80_20260605_Reccmp(instance, text_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookTitlePrefix_0040ad80_20260605_Reccmp);
    PTR_LoadStringA_0040ad80_20260605_Reccmp(
        g_appInstance,
        g_guidebookPageIndex_0040ad80_20260605_Reccmp + 2000,
        title + strlen(title),
        30);
    PTR_SetWindowTextA_0040ad80_20260605_Reccmp(dialog, title);
    PTR_SetWindowTextA_0040ad80_20260605_Reccmp(
        PTR_GetDlgItem_0040ad80_20260605_Reccmp(dialog, 23000),
        PTR_LockResource_0040ad80_20260605_Reccmp(text_handle));
    PTR_FreeResource_0040ad80_20260605_Reccmp(text_handle);
}

extern "C" void __cdecl OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpC(
    HWND_0040ad80_20260605_Reccmp dialog)
{
    char title[52];
    SetWindowTextA_0040ad80_20260605_Reccmp set_window_text;
    register HMODULE_0040ad80_20260605_Reccmp instance = g_appInstance;
    HRSRC_0040ad80_20260605_Reccmp text_resource =
        PTR_FindResourceA_0040ad80_20260605_Reccmp(
            instance,
            (const char*)(g_guidebookPageIndex_0040ad80_20260605_Reccmp + 0x5654),
            (const char*)10);
    HGLOBAL_0040ad80_20260605_Reccmp text_handle =
        PTR_LoadResource_0040ad80_20260605_Reccmp(instance, text_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookTitlePrefix_0040ad80_20260605_Reccmp);
    PTR_LoadStringA_0040ad80_20260605_Reccmp(
        g_appInstance,
        g_guidebookPageIndex_0040ad80_20260605_Reccmp + 2000,
        title + strlen(title),
        30);
    set_window_text = PTR_SetWindowTextA_0040ad80_20260605_Reccmp;
    set_window_text(dialog, title);
    set_window_text(
        PTR_GetDlgItem_0040ad80_20260605_Reccmp(dialog, 23000),
        PTR_LockResource_0040ad80_20260605_Reccmp(text_handle));
    PTR_FreeResource_0040ad80_20260605_Reccmp(text_handle);
}

extern "C" void __cdecl OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpD(
    HWND_0040ad80_20260605_Reccmp dialog)
{
    char title[52];
    char* suffix;
    unsigned int title_id;
    register HMODULE_0040ad80_20260605_Reccmp instance = g_appInstance;
    HRSRC_0040ad80_20260605_Reccmp text_resource =
        PTR_FindResourceA_0040ad80_20260605_Reccmp(
            instance,
            (const char*)(g_guidebookPageIndex_0040ad80_20260605_Reccmp + 0x5654),
            (const char*)10);
    HGLOBAL_0040ad80_20260605_Reccmp text_handle =
        PTR_LoadResource_0040ad80_20260605_Reccmp(instance, text_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookTitlePrefix_0040ad80_20260605_Reccmp);
    suffix = title + strlen(title);
    title_id = g_guidebookPageIndex_0040ad80_20260605_Reccmp + 2000;
    instance = g_appInstance;
    PTR_LoadStringA_0040ad80_20260605_Reccmp(instance, title_id, suffix, 30);
    PTR_SetWindowTextA_0040ad80_20260605_Reccmp(dialog, title);
    PTR_SetWindowTextA_0040ad80_20260605_Reccmp(
        PTR_GetDlgItem_0040ad80_20260605_Reccmp(dialog, 23000),
        PTR_LockResource_0040ad80_20260605_Reccmp(text_handle));
    PTR_FreeResource_0040ad80_20260605_Reccmp(text_handle);
}

extern "C" void __cdecl OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpE(
    HWND_0040ad80_20260605_Reccmp dialog)
{
    char title[52];
    HMODULE_0040ad80_20260605_Reccmp instance;
    unsigned int title_id;
    HRSRC_0040ad80_20260605_Reccmp text_resource = FindResourceA(
        (instance = g_appInstance),
        (const char*)(g_guidebookPageIndex_0040ad80_20260605_Reccmp + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80_20260605_Reccmp text_handle =
        LoadResource(instance, text_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookTitlePrefix_0040ad80_20260605_Reccmp);
    title_id = g_guidebookPageIndex_0040ad80_20260605_Reccmp + 2000;
    instance = g_appInstance;
    LoadStringA(instance, title_id, title + strlen(title), 30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(text_handle));
    FreeResource(text_handle);
}

extern "C" void __cdecl OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpF(
    HWND_0040ad80_20260605_Reccmp dialog)
{
    char title[52];
    register HMODULE_0040ad80_20260605_Reccmp instance;
    unsigned int title_id;
    HRSRC_0040ad80_20260605_Reccmp text_resource =
        PTR_FindResourceA_0040ad80_20260605_Reccmp(
            (instance = g_appInstance),
            (const char*)(g_guidebookPageIndex_0040ad80_20260605_Reccmp + 0x5654),
            (const char*)10);
    HGLOBAL_0040ad80_20260605_Reccmp text_handle =
        PTR_LoadResource_0040ad80_20260605_Reccmp(instance, text_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookTitlePrefix_0040ad80_20260605_Reccmp);
    title_id = g_guidebookPageIndex_0040ad80_20260605_Reccmp + 2000;
    instance = g_appInstance;
    PTR_LoadStringA_0040ad80_20260605_Reccmp(
        instance,
        title_id,
        title + strlen(title),
        30);
    PTR_SetWindowTextA_0040ad80_20260605_Reccmp(dialog, title);
    PTR_SetWindowTextA_0040ad80_20260605_Reccmp(
        PTR_GetDlgItem_0040ad80_20260605_Reccmp(dialog, 23000),
        PTR_LockResource_0040ad80_20260605_Reccmp(text_handle));
    PTR_FreeResource_0040ad80_20260605_Reccmp(text_handle);
}

extern "C" void __cdecl OtGuidebookDialogTextRefresh_0040ad80_20260605_ReccmpG(
    HWND_0040ad80_20260605_Reccmp dialog)
{
    char title[52];
    SetWindowTextA_0040ad80_20260605_Reccmp set_window_text;
    register HMODULE_0040ad80_20260605_Reccmp instance;
    unsigned int title_id;
    HRSRC_0040ad80_20260605_Reccmp text_resource =
        PTR_FindResourceA_0040ad80_20260605_Reccmp(
            (instance = g_appInstance),
            (const char*)(g_guidebookPageIndex_0040ad80_20260605_Reccmp + 0x5654),
            (const char*)10);
    HGLOBAL_0040ad80_20260605_Reccmp text_handle =
        PTR_LoadResource_0040ad80_20260605_Reccmp(instance, text_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookTitlePrefix_0040ad80_20260605_Reccmp);
    title_id = g_guidebookPageIndex_0040ad80_20260605_Reccmp + 2000;
    instance = g_appInstance;
    PTR_LoadStringA_0040ad80_20260605_Reccmp(
        instance,
        title_id,
        title + strlen(title),
        30);
    set_window_text = PTR_SetWindowTextA_0040ad80_20260605_Reccmp;
    set_window_text(dialog, title);
    set_window_text(
        PTR_GetDlgItem_0040ad80_20260605_Reccmp(dialog, 23000),
        PTR_LockResource_0040ad80_20260605_Reccmp(text_handle));
    PTR_FreeResource_0040ad80_20260605_Reccmp(text_handle);
}

#pragma optimize("", on)

#endif
