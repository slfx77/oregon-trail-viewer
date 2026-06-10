// Source-only probes for OtLoadRawIndexedBitmap @ 0x00410490.
//
// Define OTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_20260605_RECCMP_WIP for local
// measurements. This file is default-disabled so normal match builds are not
// perturbed.

#if defined(OTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_20260605_RECCMP_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* (__stdcall *PTR_FindResourceA_00410490_20260605)(
    void* module,
    const void* resource_name,
    const void* resource_type) = 0;
extern "C" void* (__stdcall *PTR_LoadResource_00410490_20260605)(
    void* module,
    void* resource_info) = 0;
extern "C" void* (__stdcall *PTR_LockResource_00410490_20260605)(
    void* resource_data) = 0;
extern "C" unsigned long (__stdcall *PTR_SizeofResource_00410490_20260605)(
    void* module,
    void* resource_info) = 0;
extern "C" unsigned long (__stdcall *PTR_GlobalAlloc_00410490_20260605)(
    unsigned int flags,
    unsigned long bytes) = 0;
extern "C" void* (__stdcall *PTR_GlobalLock_00410490_20260605)(
    unsigned long handle) = 0;
extern "C" int (__stdcall *PTR_FreeResource_00410490_20260605)(
    void* resource_data) = 0;

extern "C" __declspec(dllimport) void* __stdcall FindResourceA(
    void* module,
    const void* resource_name,
    const void* resource_type);
extern "C" __declspec(dllimport) void* __stdcall LoadResource(
    void* module,
    void* resource_info);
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

typedef unsigned long (__stdcall *SizeofResourceFn_00410490_20260605)(void*, void*);

#pragma pack(push, 1)
struct RawIndexedBitmapLoad_00410490_20260605Wip {
    unsigned long indexed_pixels_handle;
    unsigned char* indexed_pixels;
    unsigned long bitmap_info_handle;
    void* bitmap_info;
    int height;
    int width;
    int last_x;
    int last_y;

    RawIndexedBitmapLoad_00410490_20260605Wip*
        OtLoadRawIndexedBitmapControl_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260605Wip*
        OtLoadRawIndexedBitmapArgumentZeroStores_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260605Wip*
        OtLoadRawIndexedBitmapVolatilePixelStoreTail_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260605Wip*
        OtLoadRawIndexedBitmapVolatileHandleTail_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260605Wip*
        OtLoadRawIndexedBitmapSizeofRegisterWithTailBarrier_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260605Wip*
        OtLoadRawIndexedBitmapDirectImportControl_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260605Wip*
        OtLoadRawIndexedBitmapDirectImportVolatileTail_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260605Wip*
        OtLoadRawIndexedBitmapDirectImportArgumentZeroStores_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260605Wip*
        OtLoadRawIndexedBitmapDirectImportTailFieldReload_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

RawIndexedBitmapLoad_00410490_20260605Wip*
RawIndexedBitmapLoad_00410490_20260605Wip::
    OtLoadRawIndexedBitmapControl_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260605Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260605(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260605(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260605(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260605(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260605(
                (void*)bitmap->indexed_pixels_handle);
        resource_bytes = PTR_SizeofResource_00410490_20260605(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260605(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260605(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        PTR_FreeResource_00410490_20260605((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260605Wip*
RawIndexedBitmapLoad_00410490_20260605Wip::
    OtLoadRawIndexedBitmapArgumentZeroStores_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260605Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;

    bitmap->bitmap_info_handle =
        PTR_GlobalAlloc_00410490_20260605(
            (bitmap->indexed_pixels_handle = 0,
             bitmap->bitmap_info = 0,
             bitmap->indexed_pixels = 0,
             0),
            (bitmap->bitmap_info_handle = 0, 0x228));
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260605(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260605(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260605(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260605(
                (void*)bitmap->indexed_pixels_handle);
        resource_bytes = PTR_SizeofResource_00410490_20260605(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260605(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260605(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        PTR_FreeResource_00410490_20260605((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260605Wip*
RawIndexedBitmapLoad_00410490_20260605Wip::
    OtLoadRawIndexedBitmapVolatilePixelStoreTail_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260605Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260605(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260605(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260605(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260605(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260605(
                (void*)bitmap->indexed_pixels_handle);
        resource_bytes = PTR_SizeofResource_00410490_20260605(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260605(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260605(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        ((volatile RawIndexedBitmapLoad_00410490_20260605Wip*)bitmap)->indexed_pixels =
            (unsigned char*)owned_pixels;
        PTR_FreeResource_00410490_20260605((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260605Wip*
RawIndexedBitmapLoad_00410490_20260605Wip::
    OtLoadRawIndexedBitmapVolatileHandleTail_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260605Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    volatile unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260605(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260605(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260605(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260605(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260605(
                (void*)bitmap->indexed_pixels_handle);
        resource_bytes = PTR_SizeofResource_00410490_20260605(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260605(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260605(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        PTR_FreeResource_00410490_20260605((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260605Wip*
RawIndexedBitmapLoad_00410490_20260605Wip::
    OtLoadRawIndexedBitmapSizeofRegisterWithTailBarrier_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260605Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_20260605 sizeof_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260605(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260605(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260605(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260605(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260605(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_20260605;
        resource_bytes = sizeof_resource(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260605(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260605(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        ((volatile RawIndexedBitmapLoad_00410490_20260605Wip*)bitmap)->indexed_pixels =
            (unsigned char*)owned_pixels;
        PTR_FreeResource_00410490_20260605((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260605Wip*
RawIndexedBitmapLoad_00410490_20260605Wip::
    OtLoadRawIndexedBitmapDirectImportControl_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260605Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = (unsigned long)GlobalAlloc(0, 0x228);
    bitmap->bitmap_info = GlobalLock((void*)bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info = FindResourceA(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle = (unsigned long)LoadResource(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)LockResource((void*)bitmap->indexed_pixels_handle);
        resource_bytes = SizeofResource(module, resource_info);
        owned_pixels_handle = (unsigned long)GlobalAlloc(0, resource_bytes);
        owned_pixels = GlobalLock((void*)owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        FreeResource((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260605Wip*
RawIndexedBitmapLoad_00410490_20260605Wip::
    OtLoadRawIndexedBitmapDirectImportVolatileTail_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260605Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = (unsigned long)GlobalAlloc(0, 0x228);
    bitmap->bitmap_info = GlobalLock((void*)bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info = FindResourceA(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle = (unsigned long)LoadResource(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)LockResource((void*)bitmap->indexed_pixels_handle);
        resource_bytes = SizeofResource(module, resource_info);
        owned_pixels_handle = (unsigned long)GlobalAlloc(0, resource_bytes);
        owned_pixels = GlobalLock((void*)owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        ((volatile RawIndexedBitmapLoad_00410490_20260605Wip*)bitmap)->indexed_pixels =
            (unsigned char*)owned_pixels;
        FreeResource((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260605Wip*
RawIndexedBitmapLoad_00410490_20260605Wip::
    OtLoadRawIndexedBitmapDirectImportArgumentZeroStores_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260605Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;

    bitmap->bitmap_info_handle =
        (unsigned long)GlobalAlloc(
            (bitmap->indexed_pixels_handle = 0,
             bitmap->bitmap_info = 0,
             bitmap->indexed_pixels = 0,
             0),
            (bitmap->bitmap_info_handle = 0, 0x228));
    bitmap->bitmap_info = GlobalLock((void*)bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info = FindResourceA(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle = (unsigned long)LoadResource(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)LockResource((void*)bitmap->indexed_pixels_handle);
        resource_bytes = SizeofResource(module, resource_info);
        owned_pixels_handle = (unsigned long)GlobalAlloc(0, resource_bytes);
        owned_pixels = GlobalLock((void*)owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        FreeResource((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260605Wip*
RawIndexedBitmapLoad_00410490_20260605Wip::
    OtLoadRawIndexedBitmapDirectImportTailFieldReload_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260605Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_bytes;
    void* owned_pixels;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = (unsigned long)GlobalAlloc(0, 0x228);
    bitmap->bitmap_info = GlobalLock((void*)bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info = FindResourceA(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle = (unsigned long)LoadResource(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)LockResource((void*)bitmap->indexed_pixels_handle);
        resource_bytes = SizeofResource(module, resource_info);
        owned_pixels_handle = (unsigned long)GlobalAlloc(0, resource_bytes);
        owned_pixels = GlobalLock((void*)owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        FreeResource((void*)bitmap->indexed_pixels_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

#pragma optimize("", on)

#endif
