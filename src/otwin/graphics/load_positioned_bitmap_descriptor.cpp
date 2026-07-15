// Semantic candidate for OtLoadPositionedBitmapDescriptor (0x0040ba40).

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) void* __stdcall FindResourceA(
    void* module,
    const void* resource_name,
    const void* resource_type);
extern "C" __declspec(dllimport) void* __stdcall LoadResource(
    void* module,
    void* resource_info);
extern "C" __declspec(dllimport) void* __stdcall LockResource(
    void* resource_data);
extern "C" __declspec(dllimport) int __stdcall FreeResource(
    void* resource_data);
extern "C" __declspec(dllimport) unsigned int __stdcall SizeofResource(
    void* module,
    void* resource_info);
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(
    unsigned int flags,
    unsigned long bytes);
extern "C" __declspec(dllimport) void* __stdcall GlobalLock(void* memory);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* memory);
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void* memory);

extern "C" void* __cdecl memcpy(
    void* destination,
    const void* source,
    unsigned int count);

#pragma intrinsic(memcpy)
#pragma comment(lib, "kernel32.lib")

#pragma pack(push, 1)
struct PositionedBitmapDescriptorResource_0040ba40 {
    short left;
    short top;
    short width;
    short height;
    short bitmap_resource_id;
};

struct BitmapInfoHeader_0040b870_ProductWip {
    unsigned int size;
    int width;
    int height;
    unsigned short planes;
    unsigned short bit_count;
    unsigned int compression;
    unsigned int size_image;
    int x_pels_per_meter;
    int y_pels_per_meter;
    unsigned int colors_used;
    unsigned int colors_important;
};

struct PositionedBitmapDescriptorState_0040ba40 {
    char reserved_00[0x10];
    short left;
    short top;
    short width;
    short height;
    int left_int;
    int top_int;
    int right;
    int bottom;

    int OtLoadIndexedBitmapFromResourceDependency_0040ba40(
        void* module,
        short bitmap_resource_id,
        short left,
        short top,
        short width,
        short height);
    int OtLoadIndexedBitmapFromResource_0040b870_ProductWip(
        void* module,
        short bitmap_resource_id,
        short left,
        short top,
        short width,
        short height);
    int OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        void* module,
        short descriptor_id);
};

#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

#pragma code_seg(".otsem")

int PositionedBitmapDescriptorState_0040ba40::
    OtLoadIndexedBitmapFromResource_0040b870_ProductWip(
        void* module,
        short bitmap_resource_id,
        short left_value,
        short top_value,
        short width_value,
        short height_value)
{
    if (width_value != 0 && height_value != 0) {
        left = left_value;
        left_int = left_value;
        top = top_value;
        top_int = top_value;
        width = width_value;
        height = height_value;
        right = left_value + width_value;
        bottom = top_value + height_value;
    }

    if (*reinterpret_cast<void**>(this) != 0) {
        GlobalUnlock(*reinterpret_cast<void**>(this));
        GlobalFree(*reinterpret_cast<void**>(this));
        *reinterpret_cast<void**>(this) = 0;
    }

    if (*reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 4) != 0) {
        FreeResource(
            *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 4));
        *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 4) = 0;
    }

    void* bitmap_info_handle = GlobalAlloc(0, 0x228);
    *reinterpret_cast<void**>(this) = bitmap_info_handle;
    if (bitmap_info_handle == 0) {
        return 0;
    }

    BitmapInfoHeader_0040b870_ProductWip* bitmap_info =
        static_cast<BitmapInfoHeader_0040b870_ProductWip*>(
            GlobalLock(bitmap_info_handle));
    *reinterpret_cast<BitmapInfoHeader_0040b870_ProductWip**>(
        reinterpret_cast<char*>(this) + 8) = bitmap_info;
    bitmap_info->size = 0x28;
    bitmap_info->width = width;
    bitmap_info->height = height;
    bitmap_info->planes = 1;
    bitmap_info->bit_count = 8;
    bitmap_info->compression = 0;
    bitmap_info->size_image = 0;
    bitmap_info->x_pels_per_meter = 0;
    bitmap_info->y_pels_per_meter = 0;
    bitmap_info->colors_used = 0;
    bitmap_info->colors_important = 0;

    short* palette = reinterpret_cast<short*>(
        reinterpret_cast<char*>(bitmap_info) + bitmap_info->size);
    for (short palette_index = 0; palette_index < 0x100; ++palette_index) {
        *palette++ = palette_index;
    }

    if (bitmap_resource_id == 0) {
        return 0;
    }

    void* resource_info = FindResourceA(
        module,
        reinterpret_cast<const void*>(
            static_cast<unsigned short>(bitmap_resource_id)),
        reinterpret_cast<const void*>(0x0a));
    void* resource_handle = LoadResource(module, resource_info);
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 4) =
        resource_handle;
    if (resource_handle == 0) {
        return 0;
    }

    void* resource_pixels = LockResource(resource_handle);
    if (resource_pixels == 0) {
        return 0;
    }

    unsigned int resource_bytes = SizeofResource(module, resource_info);
    void* owned_pixels_handle = GlobalAlloc(0, resource_bytes);
    void* owned_pixels = GlobalLock(owned_pixels_handle);
    memcpy(owned_pixels, resource_pixels, resource_bytes);
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 12) =
        owned_pixels;
    FreeResource(resource_handle);
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 4) =
        owned_pixels_handle;
    return 1;
}

int PositionedBitmapDescriptorState_0040ba40::
    OtLoadIndexedBitmapFromResourceDependency_0040ba40(
        void* module,
        short bitmap_resource_id,
        short left_value,
        short top_value,
        short width_value,
        short height_value)
{
    return OtLoadIndexedBitmapFromResource_0040b870_ProductWip(
        module,
        bitmap_resource_id,
        left_value,
        top_value,
        width_value,
        height_value);
}

#pragma code_seg()

int PositionedBitmapDescriptorState_0040ba40::
    OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        void* module,
        short descriptor_id)
{
    short local_frame[6];

    if (descriptor_id == 0) {
        return 0;
    }

    void* resource_info = FindResourceA(
        module,
        reinterpret_cast<const void*>(static_cast<int>(descriptor_id)),
        reinterpret_cast<const void*>(0x07d2));
    *reinterpret_cast<void**>(&local_frame[2]) =
        LoadResource(module, resource_info);
    if (*reinterpret_cast<void**>(&local_frame[2]) == 0) {
        return 0;
    }

    PositionedBitmapDescriptorResource_0040ba40* descriptor =
        reinterpret_cast<PositionedBitmapDescriptorResource_0040ba40*>(
            LockResource(
                *reinterpret_cast<void**>(&local_frame[2])));
    if (descriptor == 0) {
        return 0;
    }

    short descriptor_left = descriptor->left;
    left = descriptor_left;
    left_int = descriptor_left;

    short descriptor_top = descriptor->top;
    top = descriptor_top;
    top_int = descriptor_top;

    short descriptor_width = descriptor->width;
    width = descriptor_width;

    local_frame[4] = descriptor->height;
    height = local_frame[4];

    right = static_cast<int>(descriptor->left) + static_cast<int>(descriptor->width);
    bottom = static_cast<int>(descriptor->top) + static_cast<int>(descriptor->height);

    short bitmap_resource_id = descriptor->bitmap_resource_id;
    if (bitmap_resource_id > 0) {
        OtLoadIndexedBitmapFromResourceDependency_0040ba40(
            module,
            bitmap_resource_id,
            descriptor_left,
            descriptor_top,
            descriptor_width,
            local_frame[4]);
    }

    FreeResource(*reinterpret_cast<void**>(&local_frame[2]));
    return 1;
}

#pragma optimize("", on)
