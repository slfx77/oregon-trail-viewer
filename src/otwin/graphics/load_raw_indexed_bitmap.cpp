// Isolated semantic recovery candidate for OtLoadRawIndexedBitmap @ 0x00410490.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* (__stdcall *PTR_FindResourceA_00410490)(
    void* module,
    const void* resource_name,
    const void* resource_type) = 0;
extern "C" void* (__stdcall *PTR_LoadResource_00410490)(void* module, void* resource_info) = 0;
extern "C" void* (__stdcall *PTR_LockResource_00410490)(void* resource_data) = 0;
extern "C" unsigned long (__stdcall *PTR_SizeofResource_00410490)(
    void* module,
    void* resource_info) = 0;
extern "C" unsigned long (__stdcall *PTR_GlobalAlloc_00410490)(unsigned int flags, unsigned long bytes) = 0;
extern "C" void* (__stdcall *PTR_GlobalLock_00410490)(unsigned long handle) = 0;
extern "C" int (__stdcall *PTR_FreeResource_00410490)(void* resource_data) = 0;

extern "C" void* __cdecl memcpy(void* destination, const void* source, unsigned int bytes);
#pragma intrinsic(memcpy)

typedef unsigned long (__stdcall *SizeofResourceFn_00410490)(void*, void*);

#pragma pack(push, 1)
struct RawIndexedBitmapLoad_00410490 {
    unsigned long indexed_pixels_handle;
    unsigned char* indexed_pixels;
    unsigned long bitmap_info_handle;
    void* bitmap_info;
    int height;
    int width;
    int last_x;
    int last_y;

    RawIndexedBitmapLoad_00410490* OtLoadRawIndexedBitmap_00410490_Semantic(
        void* module,
        int width,
        int height,
        const void* bitmap_resource_id);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

RawIndexedBitmapLoad_00410490*
RawIndexedBitmapLoad_00410490::OtLoadRawIndexedBitmap_00410490_Semantic(
    void* module,
    int width,
    int height,
    const void* bitmap_resource_id)
{
    register RawIndexedBitmapLoad_00410490* bitmap = this;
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

    bitmap->bitmap_info_handle = PTR_GlobalAlloc_00410490(0, 0x228);
    bitmap->bitmap_info = PTR_GlobalLock_00410490(bitmap->bitmap_info_handle);

    if (bitmap_resource_id != 0) {
        resource_info = PTR_FindResourceA_00410490(module, bitmap_resource_id, (const void*)0x0a);
        bitmap->indexed_pixels_handle = (unsigned long)PTR_LoadResource_00410490(module, resource_info);
        bitmap->indexed_pixels = (unsigned char*)PTR_LockResource_00410490(
            (void*)bitmap->indexed_pixels_handle);
        register SizeofResourceFn_00410490 sizeof_resource = PTR_SizeofResource_00410490;
        resource_bytes = sizeof_resource(module, resource_info);
        owned_pixels_handle = PTR_GlobalAlloc_00410490(0, resource_bytes);
        owned_pixels = PTR_GlobalLock_00410490(owned_pixels_handle);
        memcpy(owned_pixels, bitmap->indexed_pixels, resource_bytes);
        resource_handle = bitmap->indexed_pixels_handle;
        bitmap->indexed_pixels = (unsigned char*)owned_pixels;
        PTR_FreeResource_00410490((void*)resource_handle);
        bitmap->indexed_pixels_handle = owned_pixels_handle;
    }

    return bitmap;
}

#pragma optimize("", on)
