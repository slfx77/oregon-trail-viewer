// Source-only semantic WIP for OtLoadRawIndexedBitmap @ 0x00410490.
//
// Define OTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_20260602_WIP for local candidate
// measurements. Kept opt-in so this file does not perturb the default match
// build or nearby recovery lanes.

#if defined(OTWIN_ENABLE_LOAD_RAW_INDEXED_BITMAP_20260602_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* (__stdcall *PTR_FindResourceA_00410490_WIP)(
    void* module,
    const void* resource_name,
    const void* resource_type) = 0;
extern "C" void* (__stdcall *PTR_LoadResource_00410490_WIP)(
    void* module,
    void* resource_info) = 0;
extern "C" void* (__stdcall *PTR_LockResource_00410490_WIP)(
    void* resource_data) = 0;
extern "C" unsigned long (__stdcall *PTR_SizeofResource_00410490_WIP)(
    void* module,
    void* resource_info) = 0;
extern "C" unsigned long (__stdcall *PTR_GlobalAlloc_00410490_WIP)(
    unsigned int flags,
    unsigned long bytes) = 0;
extern "C" void* (__stdcall *PTR_GlobalLock_00410490_WIP)(
    unsigned long handle) = 0;
extern "C" int (__stdcall *PTR_FreeResource_00410490_WIP)(
    void* resource_data) = 0;

extern "C" void* __cdecl memcpy(void* destination, const void* source, unsigned int bytes);
#pragma intrinsic(memcpy)

typedef unsigned long (__stdcall *SizeofResourceFn_00410490_WIP)(void*, void*);

#pragma pack(push, 1)
struct RawIndexedBitmapLoad_00410490_20260602Wip {
    unsigned long indexed_pixels_handle;
    unsigned char* indexed_pixels;
    unsigned long bitmap_info_handle;
    void* bitmap_info;
    int height;
    int width;
    int last_x;
    int last_y;

    RawIndexedBitmapLoad_00410490_20260602Wip*
        OtLoadRawIndexedBitmapCommaAlloc_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260602Wip*
        OtLoadRawIndexedBitmapSplitAlloc_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260602Wip*
        OtLoadRawIndexedBitmapAssignFn_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);

    RawIndexedBitmapLoad_00410490_20260602Wip*
        OtLoadRawIndexedBitmapVolatileStores_00410490_Wip(
            void* module,
            int width,
            int height,
            const void* bitmap_resource_id);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

RawIndexedBitmapLoad_00410490_20260602Wip*
RawIndexedBitmapLoad_00410490_20260602Wip::
    OtLoadRawIndexedBitmapCommaAlloc_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260602Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    SizeofResourceFn_00410490_WIP sizeof_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_WIP(
        (bitmap->indexed_pixels_handle = 0,
         bitmap->bitmap_info = 0,
         bitmap->indexed_pixels = 0,
         0),
        (bitmap->bitmap_info_handle = 0, 0x228));
    bitmap->bitmap_info = PTR_GlobalLock_00410490_WIP(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info = PTR_FindResourceA_00410490_WIP(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_WIP(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_WIP((void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_WIP;
        resource_bytes = sizeof_resource(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_WIP(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_WIP(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        PTR_FreeResource_00410490_WIP(
            (void*)(resource_handle = bitmap->indexed_pixels_handle,
                    bitmap->indexed_pixels = (unsigned char*)owned_pixels,
                    resource_handle));
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260602Wip*
RawIndexedBitmapLoad_00410490_20260602Wip::
    OtLoadRawIndexedBitmapSplitAlloc_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260602Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    SizeofResourceFn_00410490_WIP sizeof_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_WIP(
        (bitmap->indexed_pixels_handle = 0,
         bitmap->bitmap_info = 0,
         bitmap->indexed_pixels = 0,
         0),
        0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_WIP(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info = PTR_FindResourceA_00410490_WIP(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_WIP(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_WIP((void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_WIP;
        resource_bytes = sizeof_resource(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_WIP(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_WIP(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        PTR_FreeResource_00410490_WIP(
            (void*)(resource_handle = bitmap->indexed_pixels_handle,
                    bitmap->indexed_pixels = (unsigned char*)owned_pixels,
                    resource_handle));
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260602Wip*
RawIndexedBitmapLoad_00410490_20260602Wip::
    OtLoadRawIndexedBitmapAssignFn_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260602Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_WIP sizeof_resource;

    bitmap->height = height;
    bitmap->width = width;
    bitmap->last_x = 0;
    bitmap->last_y = 0;
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->bitmap_info = 0;
    bitmap->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_WIP(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_WIP(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info = PTR_FindResourceA_00410490_WIP(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_WIP(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_WIP((void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_WIP;
        resource_bytes = (*sizeof_resource)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_WIP(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_WIP(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        PTR_FreeResource_00410490_WIP(
            (void*)(resource_handle = bitmap->indexed_pixels_handle,
                    bitmap->indexed_pixels = (unsigned char*)owned_pixels,
                    resource_handle));
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

RawIndexedBitmapLoad_00410490_20260602Wip*
RawIndexedBitmapLoad_00410490_20260602Wip::
    OtLoadRawIndexedBitmapVolatileStores_00410490_Wip(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490_20260602Wip* bitmap = this;
    register void* resource_info;
    unsigned long owned_pixels_handle;
    unsigned long resource_handle;
    unsigned long resource_bytes;
    void* owned_pixels;
    register SizeofResourceFn_00410490_WIP sizeof_resource;

    bitmap->height = height;
    bitmap->width = width;
    ((volatile RawIndexedBitmapLoad_00410490_20260602Wip*)bitmap)->last_x = 0;
    ((volatile RawIndexedBitmapLoad_00410490_20260602Wip*)bitmap)->last_y = 0;
    ((volatile RawIndexedBitmapLoad_00410490_20260602Wip*)bitmap)->bitmap_info_handle = 0;
    ((volatile RawIndexedBitmapLoad_00410490_20260602Wip*)bitmap)->indexed_pixels_handle = 0;
    ((volatile RawIndexedBitmapLoad_00410490_20260602Wip*)bitmap)->bitmap_info = 0;
    ((volatile RawIndexedBitmapLoad_00410490_20260602Wip*)bitmap)->indexed_pixels = 0;

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490_WIP(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490_WIP(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info = PTR_FindResourceA_00410490_WIP(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle =
            (unsigned long)PTR_LoadResource_00410490_WIP(module, resource_info);
        bitmap->indexed_pixels =
            (unsigned char*)PTR_LockResource_00410490_WIP((void*)bitmap->indexed_pixels_handle);
        sizeof_resource = PTR_SizeofResource_00410490_WIP;
        resource_bytes = (*sizeof_resource)(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490_WIP(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490_WIP(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle =
            ((volatile RawIndexedBitmapLoad_00410490_20260602Wip*)bitmap)->indexed_pixels_handle;
        ((volatile RawIndexedBitmapLoad_00410490_20260602Wip*)bitmap)->indexed_pixels =
            (unsigned char*)owned_pixels;
        PTR_FreeResource_00410490_WIP((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

#pragma optimize("", on)

#endif
