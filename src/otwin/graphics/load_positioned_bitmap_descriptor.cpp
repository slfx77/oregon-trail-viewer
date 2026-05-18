// Semantic candidate for OtLoadPositionedBitmapDescriptor (0x0040ba40).

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* (__stdcall *PTR_FindResourceA_0040ba40)(
    void* module,
    const void* resource_name,
    const void* resource_type) = 0;
extern "C" void* (__stdcall *PTR_LoadResource_0040ba40)(
    void* module,
    void* resource_info) = 0;
extern "C" void* (__stdcall *PTR_LockResource_0040ba40)(void* resource_data) = 0;
extern "C" void* (__stdcall *PTR_FreeResource_0040ba40)(void* resource_data) = 0;

#pragma pack(push, 1)
struct PositionedBitmapDescriptorResource_0040ba40 {
    short left;
    short top;
    short width;
    short height;
    short bitmap_resource_id;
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
    int OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        void* module,
        short descriptor_id);
};

#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

int PositionedBitmapDescriptorState_0040ba40::
    OtLoadIndexedBitmapFromResourceDependency_0040ba40(
        void*,
        short,
        short,
        short,
        short,
        short)
{
    return 0;
}

int PositionedBitmapDescriptorState_0040ba40::
    OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        void* module,
        short descriptor_id)
{
    short local_frame[6];

    if (descriptor_id == 0) {
        return 0;
    }

    void* resource_info = PTR_FindResourceA_0040ba40(
        module,
        reinterpret_cast<const void*>(static_cast<int>(descriptor_id)),
        reinterpret_cast<const void*>(0x07d2));
    *reinterpret_cast<void**>(&local_frame[2]) =
        PTR_LoadResource_0040ba40(module, resource_info);
    if (*reinterpret_cast<void**>(&local_frame[2]) == 0) {
        return 0;
    }

    PositionedBitmapDescriptorResource_0040ba40* descriptor =
        reinterpret_cast<PositionedBitmapDescriptorResource_0040ba40*>(
            PTR_LockResource_0040ba40(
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

    PTR_FreeResource_0040ba40(*reinterpret_cast<void**>(&local_frame[2]));
    return 1;
}

#pragma optimize("", on)
