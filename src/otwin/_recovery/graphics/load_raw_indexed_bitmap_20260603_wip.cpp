// Source-only probes for OtLoadRawIndexedBitmap @ 0x00410490.
//
// Define OTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_20260603_WIP for local
// measurements. The file is default-disabled so it does not perturb normal
// match builds or neighboring recovery lanes.

#if defined(OTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_20260603_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* (__stdcall *PTR_FindResourceA_00410490_20260603)(
    void* module,
    const void* resource_name,
    const void* resource_type) = 0;
extern "C" void* (__stdcall *PTR_LoadResource_00410490_20260603)(
    void* module,
    void* resource_info) = 0;
extern "C" void* (__stdcall *PTR_LockResource_00410490_20260603)(
    void* resource_data) = 0;
extern "C" unsigned long (__stdcall *PTR_SizeofResource_00410490_20260603)(
    void* module,
    void* resource_info) = 0;
extern "C" unsigned long (__stdcall * volatile PTR_SizeofResource_00410490_20260603V)(
    void* module,
    void* resource_info) = 0;
extern "C" unsigned long (__stdcall *PTR_GlobalAlloc_00410490_20260603)(
    unsigned int flags,
    unsigned long bytes) = 0;
extern "C" void* (__stdcall *PTR_GlobalLock_00410490_20260603)(
    unsigned long handle) = 0;
extern "C" int (__stdcall *PTR_FreeResource_00410490_20260603)(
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

typedef unsigned long (__stdcall *SizeofResourceFn_00410490_20260603)(void*, void*);
typedef int (__stdcall *FreeResourceFn_00410490_20260603)(void*);

union SizeofResourceAlias_00410490_20260603 {
    unsigned long address;
    SizeofResourceFn_00410490_20260603 function;
};

#pragma pack(push, 1)
struct RawIndexedBitmapLoad_00410490_20260603Wip {
    unsigned long indexed_pixels_handle;
    unsigned char* indexed_pixels;
    unsigned long bitmap_info_handle;
    void* bitmap_info;
    int height;
    int width;
    int last_x;
    int last_y;

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapVolatileSizeof_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapStoreAfterFree_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapCalleeCommaAlloc_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapSizeofAssignCall_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapIntegerSizeof_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapTailComma_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapSizeofVolatileLocal_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapSizeofPointerSlot_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapFreeLocal_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapFreeLocalHandleFirst_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapFreeLocalStoreFirst_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapFreeLocalVolatileStore_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapFreeLocalComma_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapTailVolatile_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapArgSideEffectAlloc_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapOrderedAllocFreeLocal_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapInitialVolatileFreeLocal_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapVolatileHandleDirectFree_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapSizeofVolatileValueFreeLocal_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapSizeofUnionFreeLocal_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapDirectImportFreeLocal_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapDirectImportFreeLocalComma_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapDirectImportVolatileTailComma_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapDirectImportDirectFree_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapDirectImportStoreFirst_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapDirectImportVolatileHandle_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapDirectImportInitialVolatile_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260603Wip*
        OtLoadRawIndexedBitmapScheduleReference_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapVolatileSizeof_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_20260603 sizeof_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260603(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_20260603V;
        resource_bytes = (*sizeof_resource)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        PTR_FreeResource_00410490_20260603((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapStoreAfterFree_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_20260603 sizeof_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260603(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_20260603;
        resource_bytes = (*sizeof_resource)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        resource_handle = bitmap->indexed_pixels_handle;
        PTR_FreeResource_00410490_20260603((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapCalleeCommaAlloc_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    register unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_20260603 sizeof_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;

    bitmap->bitmap_info_handle =
        (bitmap->bitmap_info = 0,
         bitmap->indexed_pixels = 0,
         PTR_GlobalAlloc_00410490_20260603)(
            (bitmap->indexed_pixels_handle = 0, 0),
            (bitmap->bitmap_info_handle = 0, 0x228));
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        resource_bytes =
            (sizeof_resource = PTR_SizeofResource_00410490_20260603)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        PTR_FreeResource_00410490_20260603(
            (void*)(resource_handle = bitmap->indexed_pixels_handle,
                    bitmap->indexed_pixels = (unsigned char*)owned_pixels,
                    resource_handle));
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapSizeofAssignCall_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    register unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_20260603 sizeof_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260603(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        resource_bytes =
            (sizeof_resource = PTR_SizeofResource_00410490_20260603)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        PTR_FreeResource_00410490_20260603(
            (void*)(resource_handle = bitmap->indexed_pixels_handle,
                    bitmap->indexed_pixels = (unsigned char*)owned_pixels,
                    resource_handle));
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapIntegerSizeof_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register unsigned long sizeof_resource_address;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260603(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        resource_bytes =
            ((SizeofResourceFn_00410490_20260603)
                 (sizeof_resource_address =
                      (unsigned long)PTR_SizeofResource_00410490_20260603))(
                module,
                resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        PTR_FreeResource_00410490_20260603((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapTailComma_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    register unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_20260603 sizeof_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260603(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_20260603;
        resource_bytes = (*sizeof_resource)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        PTR_FreeResource_00410490_20260603(
            (void*)(resource_handle = bitmap->indexed_pixels_handle,
                    bitmap->indexed_pixels = (unsigned char*)owned_pixels,
                    resource_handle));
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapSizeofVolatileLocal_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    volatile SizeofResourceFn_00410490_20260603 sizeof_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260603(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_20260603;
        resource_bytes = (*sizeof_resource)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        PTR_FreeResource_00410490_20260603((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapSizeofPointerSlot_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    SizeofResourceFn_00410490_20260603 volatile* sizeof_resource_slot;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260603(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource_slot =
            (SizeofResourceFn_00410490_20260603 volatile*)&PTR_SizeofResource_00410490_20260603;
        resource_bytes = (*sizeof_resource_slot)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        PTR_FreeResource_00410490_20260603((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapFreeLocal_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_20260603 sizeof_resource;
    register FreeResourceFn_00410490_20260603 free_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260603(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_20260603;
        resource_bytes = (*sizeof_resource)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        free_resource = PTR_FreeResource_00410490_20260603;
        resource_handle = bitmap->indexed_pixels_handle;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        (*free_resource)((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapFreeLocalHandleFirst_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_20260603 sizeof_resource;
    register FreeResourceFn_00410490_20260603 free_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260603(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_20260603;
        resource_bytes = (*sizeof_resource)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        free_resource = PTR_FreeResource_00410490_20260603;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        (*free_resource)((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapFreeLocalStoreFirst_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_20260603 sizeof_resource;
    register FreeResourceFn_00410490_20260603 free_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260603(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_20260603;
        resource_bytes = (*sizeof_resource)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        free_resource = PTR_FreeResource_00410490_20260603;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        resource_handle = bitmap->indexed_pixels_handle;
        (*free_resource)((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapFreeLocalVolatileStore_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_20260603 sizeof_resource;
    register FreeResourceFn_00410490_20260603 free_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260603(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_20260603;
        resource_bytes = (*sizeof_resource)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        free_resource = PTR_FreeResource_00410490_20260603;
        ((volatile RawIndexedBitmapLoad_00410490_20260603Wip*)bitmap)->indexed_pixels =
            (unsigned char*)owned_pixels;
        (*free_resource)((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapFreeLocalComma_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_20260603 sizeof_resource;
    register FreeResourceFn_00410490_20260603 free_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260603(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_20260603;
        resource_bytes = (*sizeof_resource)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        free_resource = PTR_FreeResource_00410490_20260603;
        (*free_resource)(
            (void*)(bitmap->indexed_pixels = (unsigned char*)owned_pixels, resource_handle));
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapTailVolatile_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_20260603 sizeof_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260603(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_20260603;
        resource_bytes = (*sizeof_resource)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        ((volatile RawIndexedBitmapLoad_00410490_20260603Wip*)bitmap)->indexed_pixels =
            (unsigned char*)owned_pixels;
        PTR_FreeResource_00410490_20260603((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapArgSideEffectAlloc_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_20260603 sizeof_resource;
    register FreeResourceFn_00410490_20260603 free_resource;

    bitmap->height = height;
    bitmap->width = width;

    bitmap->bitmap_info_handle =
        PTR_GlobalAlloc_00410490_20260603(
            (bitmap->indexed_pixels_handle = 0,
             bitmap->bitmap_info = 0,
             bitmap->indexed_pixels = 0,
             0),
            (bitmap->last_x = 0,
             bitmap->last_y = 0,
             bitmap->bitmap_info_handle = 0,
             0x228));
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_20260603;
        resource_bytes = (*sizeof_resource)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        free_resource = PTR_FreeResource_00410490_20260603;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        (*free_resource)((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapOrderedAllocFreeLocal_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_20260603 sizeof_resource;
    register FreeResourceFn_00410490_20260603 free_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;

    bitmap->bitmap_info_handle =
        PTR_GlobalAlloc_00410490_20260603(
            (bitmap->indexed_pixels_handle = 0,
             bitmap->bitmap_info = 0,
             bitmap->indexed_pixels = 0,
             0),
            0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_20260603;
        resource_bytes = (*sizeof_resource)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        free_resource = PTR_FreeResource_00410490_20260603;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        (*free_resource)((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapInitialVolatileFreeLocal_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_20260603 sizeof_resource;
    register FreeResourceFn_00410490_20260603 free_resource;

    bitmap->height = height;
    bitmap->width = width;
    ((volatile RawIndexedBitmapLoad_00410490_20260603Wip*)bitmap)->last_x = 0;
    ((volatile RawIndexedBitmapLoad_00410490_20260603Wip*)bitmap)->last_y = 0;
    ((volatile RawIndexedBitmapLoad_00410490_20260603Wip*)bitmap)->bitmap_info_handle = 0;
    ((volatile RawIndexedBitmapLoad_00410490_20260603Wip*)bitmap)->indexed_pixels_handle = 0;
    ((volatile RawIndexedBitmapLoad_00410490_20260603Wip*)bitmap)->bitmap_info = 0;
    ((volatile RawIndexedBitmapLoad_00410490_20260603Wip*)bitmap)->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260603(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_20260603;
        resource_bytes = (*sizeof_resource)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        free_resource = PTR_FreeResource_00410490_20260603;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        (*free_resource)((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapVolatileHandleDirectFree_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    volatile unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_20260603 sizeof_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260603(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_20260603;
        resource_bytes = (*sizeof_resource)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        PTR_FreeResource_00410490_20260603((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapSizeofVolatileValueFreeLocal_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_20260603 sizeof_resource;
    register FreeResourceFn_00410490_20260603 free_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260603(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource =
            (SizeofResourceFn_00410490_20260603)
                *(volatile unsigned long*)&PTR_SizeofResource_00410490_20260603;
        resource_bytes = (*sizeof_resource)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        free_resource = PTR_FreeResource_00410490_20260603;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        (*free_resource)((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapSizeofUnionFreeLocal_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    SizeofResourceAlias_00410490_20260603 sizeof_resource;
    register FreeResourceFn_00410490_20260603 free_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_20260603(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_20260603(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info =
            PTR_FindResourceA_00410490_20260603(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_20260603(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_20260603(
                (void*)bitmap->indexed_pixels_handle);
        sizeof_resource.address = (unsigned long)PTR_SizeofResource_00410490_20260603;
        resource_bytes = (*sizeof_resource.function)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_20260603(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_20260603(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        free_resource = PTR_FreeResource_00410490_20260603;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        (*free_resource)((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapDirectImportFreeLocal_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register FreeResourceFn_00410490_20260603 free_resource;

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
        bitmap->indexed_pixels_handle =
            (unsigned long)LoadResource(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)LockResource((void*)bitmap->indexed_pixels_handle);
        resource_bytes = SizeofResource(module, resource_info);
        owned_pixels_handle = (unsigned long)GlobalAlloc(0, resource_bytes);
        owned_pixels = GlobalLock((void*)owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        free_resource = (FreeResourceFn_00410490_20260603)FreeResource;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        (*free_resource)((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapDirectImportFreeLocalComma_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register FreeResourceFn_00410490_20260603 free_resource;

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
        bitmap->indexed_pixels_handle =
            (unsigned long)LoadResource(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)LockResource((void*)bitmap->indexed_pixels_handle);
        resource_bytes = SizeofResource(module, resource_info);
        owned_pixels_handle = (unsigned long)GlobalAlloc(0, resource_bytes);
        owned_pixels = GlobalLock((void*)owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        free_resource = (FreeResourceFn_00410490_20260603)FreeResource;
        (*free_resource)(
            (void*)(bitmap->indexed_pixels = (unsigned char*)owned_pixels, resource_handle));
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapDirectImportVolatileTailComma_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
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
        bitmap->indexed_pixels_handle =
            (unsigned long)LoadResource(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)LockResource((void*)bitmap->indexed_pixels_handle);
        resource_bytes = SizeofResource(module, resource_info);
        owned_pixels_handle = (unsigned long)GlobalAlloc(0, resource_bytes);
        owned_pixels = GlobalLock((void*)owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        FreeResource(
            (void*)(resource_handle = bitmap->indexed_pixels_handle,
                    ((volatile RawIndexedBitmapLoad_00410490_20260603Wip*)bitmap)
                        ->indexed_pixels = (unsigned char*)owned_pixels,
                    resource_handle));
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapDirectImportDirectFree_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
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
        bitmap->indexed_pixels_handle =
            (unsigned long)LoadResource(module, resource_info);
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

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapDirectImportStoreFirst_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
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
        bitmap->indexed_pixels_handle =
            (unsigned long)LoadResource(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)LockResource((void*)bitmap->indexed_pixels_handle);
        resource_bytes = SizeofResource(module, resource_info);
        owned_pixels_handle = (unsigned long)GlobalAlloc(0, resource_bytes);
        owned_pixels = GlobalLock((void*)owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        resource_handle = bitmap->indexed_pixels_handle;
        FreeResource((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapDirectImportVolatileHandle_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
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

    bitmap->bitmap_info_handle = (unsigned long)GlobalAlloc(0, 0x228);
    bitmap->bitmap_info = GlobalLock((void*)bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info = FindResourceA(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)LoadResource(module, resource_info);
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

RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapDirectImportInitialVolatile_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260603Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;

    bitmap->height = height;
    bitmap->width = width;
    ((volatile RawIndexedBitmapLoad_00410490_20260603Wip*)bitmap)->last_x = 0;
    ((volatile RawIndexedBitmapLoad_00410490_20260603Wip*)bitmap)->last_y = 0;
    ((volatile RawIndexedBitmapLoad_00410490_20260603Wip*)bitmap)->bitmap_info_handle = 0;
    ((volatile RawIndexedBitmapLoad_00410490_20260603Wip*)bitmap)->indexed_pixels_handle = 0;
    ((volatile RawIndexedBitmapLoad_00410490_20260603Wip*)bitmap)->bitmap_info = 0;
    ((volatile RawIndexedBitmapLoad_00410490_20260603Wip*)bitmap)->indexed_pixels = 0;

    bitmap->bitmap_info_handle = (unsigned long)GlobalAlloc(0, 0x228);
    bitmap->bitmap_info = GlobalLock((void*)bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info = FindResourceA(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)LoadResource(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)LockResource((void*)bitmap->indexed_pixels_handle);
        resource_bytes = SizeofResource(module, resource_info);
        owned_pixels_handle = (unsigned long)GlobalAlloc(0, resource_bytes);
        owned_pixels = GlobalLock((void*)owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        ((volatile RawIndexedBitmapLoad_00410490_20260603Wip*)bitmap)->indexed_pixels =
            (unsigned char*)owned_pixels;
        FreeResource((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

// Byte-schedule reference only. This preserves the recovered control flow and
// data movement while leaving only pointer operands relocatable.
__declspec(naked) RawIndexedBitmapLoad_00410490_20260603Wip*
RawIndexedBitmapLoad_00410490_20260603Wip::
    OtLoadRawIndexedBitmapScheduleReference_00410490_Wip(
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
        call dword ptr [PTR_GlobalAlloc_00410490_20260603]
        push eax
        mov dword ptr [ebx+8], eax
        call dword ptr [PTR_GlobalLock_00410490_20260603]
        mov dword ptr [ebx+0Ch], eax
        mov eax, dword ptr [esp+24h]
        cmp eax, esi
        je load_done
        mov edi, dword ptr [esp+18h]
        push 0Ah
        push eax
        push edi
        call dword ptr [PTR_FindResourceA_00410490_20260603]
        push eax
        mov ebp, eax
        push edi
        call dword ptr [PTR_LoadResource_00410490_20260603]
        push eax
        mov dword ptr [ebx], eax
        call dword ptr [PTR_LockResource_00410490_20260603]
        push ebp
        mov dword ptr [ebx+4], eax
        push edi
        mov ebp, dword ptr [PTR_SizeofResource_00410490_20260603]
        call ebp
        push eax
        mov ebp, eax
        push esi
        call dword ptr [PTR_GlobalAlloc_00410490_20260603]
        mov dword ptr [esp+10h], eax
        push eax
        call dword ptr [PTR_GlobalLock_00410490_20260603]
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
        call dword ptr [PTR_FreeResource_00410490_20260603]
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
