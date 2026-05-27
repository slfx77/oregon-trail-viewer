// Recovery-only guidebook text helper.
//
// The pure C++ guidebook variants in guidebook_resource_*_wip.cpp preserve the
// readable intent. This TU records a byte-closed hybrid anchor for the original
// 0x0040ad80 helper until VC4 source shaping can reproduce the same import-load
// and argument setup schedule without inline assembly.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_0040ad80_Hybrid;
typedef void* HMODULE_0040ad80_Hybrid;
typedef void* HRSRC_0040ad80_Hybrid;
typedef void* HGLOBAL_0040ad80_Hybrid;

typedef HRSRC_0040ad80_Hybrid (__stdcall *FindResourceA_0040ad80_Hybrid)(
    HMODULE_0040ad80_Hybrid module,
    const char* name,
    const char* type);
typedef HGLOBAL_0040ad80_Hybrid (__stdcall *LoadResource_0040ad80_Hybrid)(
    HMODULE_0040ad80_Hybrid module,
    HRSRC_0040ad80_Hybrid resource_info);
typedef const char* (__stdcall *LockResource_0040ad80_Hybrid)(
    HGLOBAL_0040ad80_Hybrid resource_data);
typedef int (__stdcall *FreeResource_0040ad80_Hybrid)(
    HGLOBAL_0040ad80_Hybrid resource_data);
typedef int (__stdcall *LoadStringA_0040ad80_Hybrid)(
    HMODULE_0040ad80_Hybrid module,
    unsigned int resource_id,
    char* buffer,
    int buffer_count);
typedef int (__stdcall *SetWindowTextA_0040ad80_Hybrid)(
    HWND_0040ad80_Hybrid window,
    const char* text);
typedef HWND_0040ad80_Hybrid (__stdcall *GetDlgItem_0040ad80_Hybrid)(
    HWND_0040ad80_Hybrid parent,
    int control_id);

extern "C" unsigned int g_guidebookHybridResourceBase_0040ad80 = 0;
extern "C" HMODULE_0040ad80_Hybrid g_guidebookHybridAppInstance_0040ad80 = 0;
extern "C" const char g_guidebookHybridTitlePrefix_0040ad80[] = "Guide book: ";

extern "C" FindResourceA_0040ad80_Hybrid PTR_FindResourceA_0040ad80_Hybrid = 0;
extern "C" LoadResource_0040ad80_Hybrid PTR_LoadResource_0040ad80_Hybrid = 0;
extern "C" LockResource_0040ad80_Hybrid PTR_LockResource_0040ad80_Hybrid = 0;
extern "C" FreeResource_0040ad80_Hybrid PTR_FreeResource_0040ad80_Hybrid = 0;
extern "C" LoadStringA_0040ad80_Hybrid PTR_LoadStringA_0040ad80_Hybrid = 0;
extern "C" SetWindowTextA_0040ad80_Hybrid PTR_SetWindowTextA_0040ad80_Hybrid = 0;
extern "C" GetDlgItem_0040ad80_Hybrid PTR_GetDlgItem_0040ad80_Hybrid = 0;

extern "C" __declspec(naked) void __cdecl
OtGuidebookDialogResourceText_0040ad80_Hybrid(HWND_0040ad80_Hybrid dialog)
{
    __asm {
        sub esp, 34h
        mov eax, dword ptr [g_guidebookHybridResourceBase_0040ad80]
        add eax, 5654h
        push ebx
        push esi
        push edi
        push 0Ah
        mov esi, dword ptr [g_guidebookHybridAppInstance_0040ad80]
        push eax
        push esi
        call dword ptr [PTR_FindResourceA_0040ad80_Hybrid]
        push eax
        push esi
        call dword ptr [PTR_LoadResource_0040ad80_Hybrid]
        mov ebx, eax
        lea edi, dword ptr [esp+0Ch]
        xor eax, eax
        mov ecx, 0Ch
        rep stosd
        stosw
        mov edi, offset g_guidebookHybridTitlePrefix_0040ad80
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
        mov eax, dword ptr [g_guidebookHybridResourceBase_0040ad80]
        mov esi, dword ptr [g_guidebookHybridAppInstance_0040ad80]
        not ecx
        add eax, 7D0h
        lea ecx, dword ptr [esp+ecx+0Fh]
        push ecx
        push eax
        push esi
        call dword ptr [PTR_LoadStringA_0040ad80_Hybrid]
        lea eax, dword ptr [esp+0Ch]
        mov edi, dword ptr [esp+44h]
        push eax
        mov esi, dword ptr [PTR_SetWindowTextA_0040ad80_Hybrid]
        push edi
        call esi
        push ebx
        call dword ptr [PTR_LockResource_0040ad80_Hybrid]
        push eax
        push 59D8h
        push edi
        call dword ptr [PTR_GetDlgItem_0040ad80_Hybrid]
        push eax
        call esi
        push ebx
        call dword ptr [PTR_FreeResource_0040ad80_Hybrid]
        pop edi
        pop esi
        pop ebx
        add esp, 34h
        ret
    }
}
