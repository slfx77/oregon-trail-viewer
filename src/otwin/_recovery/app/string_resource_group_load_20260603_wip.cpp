// Isolated semantic recovery WIP for FUN_004038d0 / 0x000038d0.
//
// Default-disabled so the accepted manifest row remains owned by
// src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp until this closes.

#ifndef OTWIN_ENABLE_STRING_RESOURCE_GROUP_LOAD_20260603_WIP
#define OTWIN_ENABLE_STRING_RESOURCE_GROUP_LOAD_20260603_WIP 0
#endif

#if OTWIN_ENABLE_STRING_RESOURCE_GROUP_LOAD_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct Rect_004038d0 {
    long left;
    long top;
    long right;
    long bottom;
};

struct PositionedBitmap_004038d0 {
    unsigned long bitmap_info_handle;
    unsigned long indexed_pixels_handle;
    unsigned long bitmap_info;
    unsigned long indexed_pixels;
    short x;
    short y;
    short width;
    short height;
    int left;
    int top;
    int right;
    int bottom;

    static void* __cdecl operator new(unsigned int bytes);
    static void __cdecl operator delete(void* object);

    PositionedBitmap_004038d0(void* module, unsigned int descriptor_id);
    int OtLoadPositionedBitmapDescriptorDependency_004038d0(
        void* module,
        unsigned int descriptor_id);
};

struct StringResourceGroupOwner_004038d0 {
    char reserved_000[4];
    void* window;
    char reserved_008[0xac];
    PositionedBitmap_004038d0* owned_bitmap;

    void OtStringResourceGroupLoad_000038d0_Wip();
};
#pragma pack(pop)

extern "C" void* g_resourceModule_004038d0 = 0;
extern "C" int (__stdcall *PTR_GetClientRect_004038d0)(
    void* window,
    Rect_004038d0* rect) = 0;

extern "C" void* __cdecl OtAllocateNewBlock_004038d0_Wip(unsigned int bytes);
extern "C" void __cdecl OtFreeNewBlock_004038d0_Wip(void* object);

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void* __cdecl OtAllocateNewBlock_004038d0_Wip(unsigned int bytes)
{
    return (void*)bytes;
}

extern "C" void __cdecl OtFreeNewBlock_004038d0_Wip(void*)
{
}

void* __cdecl PositionedBitmap_004038d0::operator new(unsigned int bytes)
{
    return OtAllocateNewBlock_004038d0_Wip(bytes);
}

void __cdecl PositionedBitmap_004038d0::operator delete(void* object)
{
    OtFreeNewBlock_004038d0_Wip(object);
}

int PositionedBitmap_004038d0::
    OtLoadPositionedBitmapDescriptorDependency_004038d0(
        void*,
        unsigned int)
{
    return 1;
}

PositionedBitmap_004038d0::PositionedBitmap_004038d0(
    void* module,
    unsigned int descriptor_id)
{
    bitmap_info_handle = 0;
    indexed_pixels_handle = 0;
    indexed_pixels = 0;
    bitmap_info = 0;
    OtLoadPositionedBitmapDescriptorDependency_004038d0(module, descriptor_id);
}

void StringResourceGroupOwner_004038d0::
    OtStringResourceGroupLoad_000038d0_Wip()
{
    Rect_004038d0 client_rect;
    register StringResourceGroupOwner_004038d0* owner = this;

    PTR_GetClientRect_004038d0(owner->window, &client_rect);

    register PositionedBitmap_004038d0* bitmap =
        new PositionedBitmap_004038d0(g_resourceModule_004038d0, 0x0bbc);

    int client_bottom = client_rect.bottom;
    owner->owned_bitmap = bitmap;

    if (client_bottom - client_rect.top - 0x14 < bitmap->height) {
        bitmap->height =
            (short)client_rect.bottom - (short)client_rect.top - 0x14;
        bitmap = owner->owned_bitmap;
        bitmap->bottom = bitmap->height + bitmap->top;
    }

    if (client_rect.right - client_rect.left - 0x14 <
        owner->owned_bitmap->width) {
        owner->owned_bitmap->width =
            (short)client_rect.right - (short)client_rect.left - 0x14;
        owner->owned_bitmap->right =
            owner->owned_bitmap->width + owner->owned_bitmap->left;
    }
}

#pragma optimize("", on)

#endif
