// Direct-import semantic WIP for OtLoadRawIndexedBitmap @ 0x00410490.
//
// Define OTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_80PCT_WIP for local candidate
// measurements. Kept opt-in so adding this WIP file does not shift
// layout-sensitive manifest rows in the default match build.

#if defined(OTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_80PCT_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) void* __stdcall FindResourceA(
    void* module,
    const void* resource_name,
    const void* resource_type);
extern "C" __declspec(dllimport) void* __stdcall LoadResource(void* module, void* resource_info);
extern "C" __declspec(dllimport) void* __stdcall LockResource(void* resource_data);
extern "C" __declspec(dllimport) unsigned long __stdcall SizeofResource(
    void* module,
    void* resource_info);
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(
    unsigned int flags,
    unsigned long bytes);
extern "C" __declspec(dllimport) void* __stdcall GlobalLock(void* handle);
extern "C" __declspec(dllimport) int __stdcall FreeResource(void* resource_data);

#pragma comment(lib, "kernel32.lib")

extern "C" void* __cdecl memcpy(void* destination, const void* source, unsigned int bytes);
#pragma intrinsic(memcpy)

typedef unsigned long (__stdcall *SizeofResourceFn_00410490_80pct)(void*, void*);

#pragma pack(push, 1)
struct RawIndexedBitmapLoad_00410490_80pct {
    void* indexed_pixels_handle;
    unsigned char* indexed_pixels;
    void* bitmap_info_handle;
    void* bitmap_info;
    int height;
    int width;
    int last_x;
    int last_y;

    RawIndexedBitmapLoad_00410490_80pct*
        OtLoadRawIndexedBitmapDirectImportB_00410490_80pct(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

RawIndexedBitmapLoad_00410490_80pct*
RawIndexedBitmapLoad_00410490_80pct::
    OtLoadRawIndexedBitmapDirectImportB_00410490_80pct(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_80pct* bitmap = this;
    register void* resource_info;
    void* owned_pixels_handle;
    void* owned_pixels;
    unsigned long resource_bytes;
    void* resource_handle;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = GlobalAlloc(0, 0x228);
    bitmap->bitmap_info = GlobalLock(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info = FindResourceA(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle = LoadResource(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)LockResource(bitmap->indexed_pixels_handle);
        {
            register SizeofResourceFn_00410490_80pct sizeof_resource =
                SizeofResource;
            resource_bytes = sizeof_resource(module, resource_info);
        }
        owned_pixels_handle = GlobalAlloc(0, resource_bytes);
        owned_pixels = GlobalLock(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        FreeResource(resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

#pragma optimize("", on)

extern "C" void* (__stdcall *PTR_FindResourceA_00410490_80pctA)(
    void* module,
    const void* resource_name,
    const void* resource_type) = 0;
extern "C" void* (__stdcall *PTR_LoadResource_00410490_80pctA)(
    void* module,
    void* resource_info) = 0;
extern "C" void* (__stdcall *PTR_LockResource_00410490_80pctA)(
    void* resource_data) = 0;
extern "C" unsigned long (__stdcall *PTR_SizeofResource_00410490_80pctA)(
    void* module,
    void* resource_info) = 0;
extern "C" unsigned long (__stdcall *PTR_GlobalAlloc_00410490_80pctA)(
    unsigned int flags,
    unsigned long bytes) = 0;
extern "C" void* (__stdcall *PTR_GlobalLock_00410490_80pctA)(
    unsigned long handle) = 0;
extern "C" int (__stdcall *PTR_FreeResource_00410490_80pctA)(
    void* resource_data) = 0;

#pragma pack(push, 1)
struct RawIndexedBitmapLoad_00410490_80pctA {
    unsigned long indexed_pixels_handle;
    unsigned char* indexed_pixels;
    unsigned long bitmap_info_handle;
    void* bitmap_info;
    int height;
    int width;
    int last_x;
    int last_y;

    RawIndexedBitmapLoad_00410490_80pctA*
        OtLoadRawIndexedBitmapPointerAsm_00410490_80pct(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

// Schedule/mask reference only. This reproduces the original instruction stream
// with relocatable recovery pointer slots; keep the semantic C++ candidate as
// the manifest target until source-only codegen closes.
__declspec(naked) RawIndexedBitmapLoad_00410490_80pctA*
RawIndexedBitmapLoad_00410490_80pctA::
    OtLoadRawIndexedBitmapPointerAsm_00410490_80pct(
        void*,
        int,
        int,
        const void*)
{
    __asm {
        mov eax, dword ptr [esp+0Ch]
        sub esp, 4
        push ebx
        push esi
        mov dword ptr [ecx+10h], eax
        push edi
        push ebp
        mov ebx, ecx
        mov ecx, dword ptr [esp+1Ch]
        xor esi, esi
        mov dword ptr [ebx+14h], ecx
        mov dword ptr [ebx+18h], esi
        mov dword ptr [ebx+1Ch], esi
        mov dword ptr [ebx+8], esi
        push 228h
        mov dword ptr [ebx], esi
        push esi
        mov dword ptr [ebx+0Ch], esi
        mov dword ptr [ebx+4], esi
        call dword ptr [PTR_GlobalAlloc_00410490_80pctA]
        push eax
        mov dword ptr [ebx+8], eax
        call dword ptr [PTR_GlobalLock_00410490_80pctA]
        mov dword ptr [ebx+0Ch], eax
        mov eax, dword ptr [esp+24h]
        cmp eax, esi
        je load_done
        mov edi, dword ptr [esp+18h]
        push 0Ah
        push eax
        push edi
        call dword ptr [PTR_FindResourceA_00410490_80pctA]
        push eax
        mov ebp, eax
        push edi
        call dword ptr [PTR_LoadResource_00410490_80pctA]
        push eax
        mov dword ptr [ebx], eax
        call dword ptr [PTR_LockResource_00410490_80pctA]
        push ebp
        mov dword ptr [ebx+4], eax
        push edi
        mov ebp, dword ptr [PTR_SizeofResource_00410490_80pctA]
        call ebp
        push eax
        mov ebp, eax
        push esi
        call dword ptr [PTR_GlobalAlloc_00410490_80pctA]
        mov dword ptr [esp+10h], eax
        push eax
        call dword ptr [PTR_GlobalLock_00410490_80pctA]
        mov edi, eax
        mov esi, dword ptr [ebx+4]
        mov ecx, ebp
        shr ecx, 2
        rep movsd
        mov ecx, ebp
        and ecx, 3
        rep movsb
        mov ecx, dword ptr [ebx]
        mov dword ptr [ebx+4], eax
        push ecx
        call dword ptr [PTR_FreeResource_00410490_80pctA]
        mov ecx, dword ptr [esp+10h]
        mov dword ptr [ebx], ecx

    load_done:
        mov eax, ebx
        pop ebp
        pop edi
        pop esi
        pop ebx
        add esp, 4
        ret 10h
    }
}

#pragma optimize("", on)

#endif
