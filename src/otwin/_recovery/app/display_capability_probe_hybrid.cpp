// Recovery-only indexed display probe.
//
// The product tree keeps the readable no-ASM attempts. This TU preserves the
// byte-closed hybrid anchor until the pure C++ version can reproduce VC4's
// register allocation and import-load order without inline assembly.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int g_usesIndexedColorDisplay;
extern "C" void* (__stdcall *PTR_GetDC_00403480)(void* window);
extern "C" int (__stdcall *PTR_GetDeviceCaps_00403480)(
    void* dc,
    int index);
extern "C" int (__stdcall *PTR_ReleaseDC_00403480)(
    void* window,
    void* dc);

#pragma pack(push, 1)
struct DisplayCapabilityState_00403480 {
    char reserved_00[4];
    void* window;

    void OtProbeIndexedDisplayCapability_00403480_RealCpp();
};
#pragma pack(pop)

__declspec(naked) void DisplayCapabilityState_00403480::OtProbeIndexedDisplayCapability_00403480_RealCpp()
{
    __asm {
        mov dword ptr [g_usesIndexedColorDisplay], 1
        push ebx
        push esi
        push edi
        mov eax, dword ptr [ecx+4]
        mov edi, ecx
        push eax
        call dword ptr [PTR_GetDC_00403480]
        mov esi, eax
        push 0Ch
        push esi
        mov ebx, dword ptr [PTR_GetDeviceCaps_00403480]
        call ebx
        cmp eax, 8
        jne unsupported
        push 26h
        push esi
        call ebx
        test ah, 1
        jne release_dc
    unsupported:
        mov dword ptr [g_usesIndexedColorDisplay], 0
    release_dc:
        push esi
        mov eax, dword ptr [edi+4]
        push eax
        call dword ptr [PTR_ReleaseDC_00403480]
        pop edi
        pop esi
        pop ebx
        ret
    }
}
