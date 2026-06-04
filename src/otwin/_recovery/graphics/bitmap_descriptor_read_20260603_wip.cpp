// Isolated recovery candidates for FUN_0040ad80_0000ad80.
//
// The manifest WIP name calls this a bitmap descriptor read, but Ghidra and the
// surrounding guidebook dialog code show that it refreshes the guidebook text
// and title for the current page/resource index.
//
// 2026-06-04 checkpoint: keep this TU gated unless explicitly probing with
// /DOTWIN_ENABLE_BITMAP_DESCRIPTOR_READ_20260603_WIP=1. BdrWipA remains the
// closest readable source shape at 70/196; the BdrHybrid naked oracle is
// mask-only at 48/196 but is not a readable semantic candidate.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_BITMAP_DESCRIPTOR_READ_20260603_WIP
#define OTWIN_ENABLE_BITMAP_DESCRIPTOR_READ_20260603_WIP 0
#endif

#if OTWIN_ENABLE_BITMAP_DESCRIPTOR_READ_20260603_WIP

#include <string.h>

#pragma intrinsic(memset, strcpy, strlen)

typedef void* HWND_0040ad80_BdrWip;
typedef void* HMODULE_0040ad80_BdrWip;
typedef void* HRSRC_0040ad80_BdrWip;
typedef void* HGLOBAL_0040ad80_BdrWip;

extern "C" __declspec(dllimport) HRSRC_0040ad80_BdrWip __stdcall FindResourceA(
    HMODULE_0040ad80_BdrWip module,
    const char* name,
    const char* type);
extern "C" __declspec(dllimport) HGLOBAL_0040ad80_BdrWip __stdcall LoadResource(
    HMODULE_0040ad80_BdrWip module,
    HRSRC_0040ad80_BdrWip resource_info);
extern "C" __declspec(dllimport) const char* __stdcall LockResource(
    HGLOBAL_0040ad80_BdrWip resource_data);
extern "C" __declspec(dllimport) int __stdcall FreeResource(
    HGLOBAL_0040ad80_BdrWip resource_data);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    HMODULE_0040ad80_BdrWip module,
    unsigned int resource_id,
    char* buffer,
    int buffer_count);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    HWND_0040ad80_BdrWip window,
    const char* text);
extern "C" __declspec(dllimport) HWND_0040ad80_BdrWip __stdcall GetDlgItem(
    HWND_0040ad80_BdrWip parent,
    int control_id);

extern "C" HMODULE_0040ad80_BdrWip g_appInstance;
extern "C" unsigned int g_guidebookPageIndex_0040ad80_BdrWip = 0;
extern "C" const char g_guidebookTitlePrefix_0040ad80_BdrWip[] = "Guide book: ";

typedef HRSRC_0040ad80_BdrWip (__stdcall *FindResourceA_0040ad80_BdrWip)(
    HMODULE_0040ad80_BdrWip module,
    const char* name,
    const char* type);
typedef HGLOBAL_0040ad80_BdrWip (__stdcall *LoadResource_0040ad80_BdrWip)(
    HMODULE_0040ad80_BdrWip module,
    HRSRC_0040ad80_BdrWip resource_info);
typedef const char* (__stdcall *LockResource_0040ad80_BdrWip)(
    HGLOBAL_0040ad80_BdrWip resource_data);
typedef int (__stdcall *FreeResource_0040ad80_BdrWip)(
    HGLOBAL_0040ad80_BdrWip resource_data);
typedef int (__stdcall *LoadStringA_0040ad80_BdrWip)(
    HMODULE_0040ad80_BdrWip module,
    unsigned int resource_id,
    char* buffer,
    int buffer_count);
typedef int (__stdcall *SetWindowTextA_0040ad80_BdrWip)(
    HWND_0040ad80_BdrWip window,
    const char* text);
typedef HWND_0040ad80_BdrWip (__stdcall *GetDlgItem_0040ad80_BdrWip)(
    HWND_0040ad80_BdrWip parent,
    int control_id);

extern "C" HMODULE_0040ad80_BdrWip g_guidebookAppInstance_0040ad80_BdrHybrid = 0;
extern "C" unsigned int g_guidebookPageIndex_0040ad80_BdrHybrid = 0;
extern "C" const char g_guidebookTitlePrefix_0040ad80_BdrHybrid[] = "Guide book: ";

extern "C" FindResourceA_0040ad80_BdrWip PTR_FindResourceA_0040ad80_BdrHybrid = 0;
extern "C" LoadResource_0040ad80_BdrWip PTR_LoadResource_0040ad80_BdrHybrid = 0;
extern "C" LockResource_0040ad80_BdrWip PTR_LockResource_0040ad80_BdrHybrid = 0;
extern "C" FreeResource_0040ad80_BdrWip PTR_FreeResource_0040ad80_BdrHybrid = 0;
extern "C" LoadStringA_0040ad80_BdrWip PTR_LoadStringA_0040ad80_BdrHybrid = 0;
extern "C" SetWindowTextA_0040ad80_BdrWip PTR_SetWindowTextA_0040ad80_BdrHybrid = 0;
extern "C" GetDlgItem_0040ad80_BdrWip PTR_GetDlgItem_0040ad80_BdrHybrid = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtGuidebookDialogTextRefresh_0040ad80_BdrWipA(
    HWND_0040ad80_BdrWip dialog)
{
    char title[52];
    HMODULE_0040ad80_BdrWip instance = g_appInstance;
    HRSRC_0040ad80_BdrWip text_resource = FindResourceA(
        instance,
        (const char*)(g_guidebookPageIndex_0040ad80_BdrWip + 0x5654),
        (const char*)10);
    HGLOBAL_0040ad80_BdrWip text_handle =
        LoadResource(instance, text_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookTitlePrefix_0040ad80_BdrWip);
    LoadStringA(
        g_appInstance,
        g_guidebookPageIndex_0040ad80_BdrWip + 2000,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(text_handle));
    FreeResource(text_handle);
}

extern "C" void __cdecl OtGuidebookDialogTextRefresh_0040ad80_BdrWipB(
    HWND_0040ad80_BdrWip dialog)
{
    char title[52];
    HRSRC_0040ad80_BdrWip text_resource = FindResourceA(
        g_appInstance,
        (const char*)(g_guidebookPageIndex_0040ad80_BdrWip + 0x5654),
        (const char*)10);
    HMODULE_0040ad80_BdrWip instance = g_appInstance;
    HGLOBAL_0040ad80_BdrWip text_handle =
        LoadResource(instance, text_resource);
    char* suffix;

    memset(title, 0, 50);
    strcpy(title, g_guidebookTitlePrefix_0040ad80_BdrWip);
    suffix = title + strlen(title);
    LoadStringA(
        g_appInstance,
        g_guidebookPageIndex_0040ad80_BdrWip + 2000,
        suffix,
        30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(text_handle));
    FreeResource(text_handle);
}

extern "C" void __cdecl OtGuidebookDialogTextRefresh_0040ad80_BdrWipC(
    HWND_0040ad80_BdrWip dialog)
{
    char title[52];
    HRSRC_0040ad80_BdrWip text_resource;
    HGLOBAL_0040ad80_BdrWip text_handle;
    HMODULE_0040ad80_BdrWip instance;
    unsigned int page_index;

    page_index = g_guidebookPageIndex_0040ad80_BdrWip;
    text_resource = FindResourceA(
        (instance = g_appInstance),
        (const char*)(page_index + 0x5654),
        (const char*)10);
    text_handle = LoadResource(instance, text_resource);

    memset(title, 0, 50);
    strcpy(title, g_guidebookTitlePrefix_0040ad80_BdrWip);
    page_index = g_guidebookPageIndex_0040ad80_BdrWip;
    instance = g_appInstance;
    LoadStringA(instance, page_index + 2000, title + strlen(title), 30);
    SetWindowTextA(dialog, title);
    SetWindowTextA(GetDlgItem(dialog, 23000), LockResource(text_handle));
    FreeResource(text_handle);
}

extern "C" __declspec(naked) void __cdecl
OtGuidebookDialogTextRefresh_0040ad80_BdrHybrid(HWND_0040ad80_BdrWip)
{
    __asm {
        sub esp, 34h
        mov eax, dword ptr [g_guidebookPageIndex_0040ad80_BdrHybrid]
        add eax, 5654h
        push ebx
        push esi
        push edi
        push 0Ah
        mov esi, dword ptr [g_guidebookAppInstance_0040ad80_BdrHybrid]
        push eax
        push esi
        call dword ptr [PTR_FindResourceA_0040ad80_BdrHybrid]
        push eax
        push esi
        call dword ptr [PTR_LoadResource_0040ad80_BdrHybrid]
        mov ebx, eax
        lea edi, dword ptr [esp+0Ch]
        xor eax, eax
        mov ecx, 0Ch
        rep stosd
        stosw
        mov edi, offset g_guidebookTitlePrefix_0040ad80_BdrHybrid
        mov ecx, 0FFFFFFFFh
        sub eax, eax
        repne scasb
        not ecx
        sub edi, ecx
        mov eax, ecx
        shr ecx, 2
        mov esi, edi
        lea edi, dword ptr [esp+0Ch]
        rep movsd
        mov ecx, eax
        push 1Eh
        and ecx, 3
        rep movsb
        lea edi, dword ptr [esp+10h]
        mov ecx, 0FFFFFFFFh
        sub eax, eax
        repne scasb
        mov eax, dword ptr [g_guidebookPageIndex_0040ad80_BdrHybrid]
        mov esi, dword ptr [g_guidebookAppInstance_0040ad80_BdrHybrid]
        not ecx
        add eax, 7D0h
        lea ecx, dword ptr [esp+ecx+0Fh]
        push ecx
        push eax
        push esi
        call dword ptr [PTR_LoadStringA_0040ad80_BdrHybrid]
        lea eax, dword ptr [esp+0Ch]
        mov edi, dword ptr [esp+44h]
        push eax
        mov esi, dword ptr [PTR_SetWindowTextA_0040ad80_BdrHybrid]
        push edi
        call esi
        push ebx
        call dword ptr [PTR_LockResource_0040ad80_BdrHybrid]
        push eax
        push 59D8h
        push edi
        call dword ptr [PTR_GetDlgItem_0040ad80_BdrHybrid]
        push eax
        call esi
        push ebx
        call dword ptr [PTR_FreeResource_0040ad80_BdrHybrid]
        pop edi
        pop esi
        pop ebx
        add esp, 34h
        ret
    }
}

#pragma optimize("", on)

#endif
