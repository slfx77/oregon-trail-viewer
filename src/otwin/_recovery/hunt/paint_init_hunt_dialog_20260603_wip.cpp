// 2026-06-03 isolated semantic recovery probes for
// OtPaintInitHuntDialog @ 0x004155b0.
//
// Default-disabled. Enable only for focused local diffs with:
//   /DOTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260603_WIP=1

#ifndef OTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260603_WIP
#define OTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260603_WIP 0
#endif

#if OTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) long __stdcall GetWindowLongA(void* window, int index);
extern "C" __declspec(dllimport) void* __stdcall BeginPaint(void* window, void* paint);
extern "C" __declspec(dllimport) int __stdcall EndPaint(void* window, const void* paint);
extern "C" __declspec(dllimport) void* __stdcall SelectPalette(
    void* dc,
    void* palette,
    int force_background);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(void* dc);

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

extern "C" void* DAT_004390ac;
extern "C" void* DAT_004390bc;

extern "C" void* __cdecl OtAllocateObjectDependency_004155b0(unsigned int bytes);
extern "C" void __cdecl OtFreeObjectDependency_004155b0(void* object);

#pragma pack(push, 1)
struct PaintStruct_004155b0_20260603 {
    void* hdc;
    int fErase;
    int rcPaintLeft;
    int rcPaintTop;
    int rcPaintRight;
    int rcPaintBottom;
    int fRestore;
    int fIncUpdate;
    unsigned char rgbReserved[32];
};

struct RawIndexedBitmap_004155b0_20260603 {
    char bytes[0x20];

    static void* __cdecl operator new(unsigned int bytes);
    static void __cdecl operator delete(void* object);

    RawIndexedBitmap_004155b0_20260603(
        void* module,
        int width,
        int height,
        const void* resource_id);

    void OtFreeRawIndexedBitmapDependency_004155b0();
    RawIndexedBitmap_004155b0_20260603* OtLoadRawIndexedBitmapDependency_004155b0(
        void* module,
        int width,
        int height,
        const void* resource_id);
    void OtBlitRawIndexedBitmapDependency_004155b0(void* dc, int x, int y);
};

struct HuntDialogState_004155b0_20260603 {
    char reserved_000[0xa8];
    int paint_ready;
    char reserved_0ac[0xb4];
    int scene_variant_offset;
    int scene_base_resource;
    char reserved_168[0x10];
    RawIndexedBitmap_004155b0_20260603* background_bitmap;
};

struct RawIndexedBitmapGlobalNew_004155b0_20260603 {
    char bytes[0x20];

    RawIndexedBitmapGlobalNew_004155b0_20260603(
        void* module,
        int width,
        int height,
        const void* resource_id);

    void OtFreeRawIndexedBitmapDependency_004155b0();
    RawIndexedBitmapGlobalNew_004155b0_20260603*
    OtLoadRawIndexedBitmapDependency_004155b0(
        void* module,
        int width,
        int height,
        const void* resource_id);
    void OtBlitRawIndexedBitmapDependency_004155b0(void* dc, int x, int y);
};

struct HuntDialogStateGlobalNew_004155b0_20260603 {
    char reserved_000[0xa8];
    int paint_ready;
    char reserved_0ac[0xb4];
    int scene_variant_offset;
    int scene_base_resource;
    char reserved_168[0x10];
    RawIndexedBitmapGlobalNew_004155b0_20260603* background_bitmap;
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void* __cdecl RawIndexedBitmap_004155b0_20260603::operator new(unsigned int bytes)
{
    return OtAllocateObjectDependency_004155b0(bytes);
}

void __cdecl RawIndexedBitmap_004155b0_20260603::operator delete(void* object)
{
    OtFreeObjectDependency_004155b0(object);
}

RawIndexedBitmap_004155b0_20260603::RawIndexedBitmap_004155b0_20260603(
    void* module,
    int width,
    int height,
    const void* resource_id)
{
    OtLoadRawIndexedBitmapDependency_004155b0(
        module,
        width,
        height,
        resource_id);
}

void RawIndexedBitmap_004155b0_20260603::OtFreeRawIndexedBitmapDependency_004155b0()
{
}

RawIndexedBitmap_004155b0_20260603*
RawIndexedBitmap_004155b0_20260603::OtLoadRawIndexedBitmapDependency_004155b0(
    void*,
    int,
    int,
    const void*)
{
    return this;
}

void RawIndexedBitmap_004155b0_20260603::OtBlitRawIndexedBitmapDependency_004155b0(
    void*,
    int,
    int)
{
}

RawIndexedBitmapGlobalNew_004155b0_20260603::
RawIndexedBitmapGlobalNew_004155b0_20260603(
    void* module,
    int width,
    int height,
    const void* resource_id)
{
    OtLoadRawIndexedBitmapDependency_004155b0(
        module,
        width,
        height,
        resource_id);
}

void RawIndexedBitmapGlobalNew_004155b0_20260603::
OtFreeRawIndexedBitmapDependency_004155b0()
{
}

RawIndexedBitmapGlobalNew_004155b0_20260603*
RawIndexedBitmapGlobalNew_004155b0_20260603::
OtLoadRawIndexedBitmapDependency_004155b0(
    void*,
    int,
    int,
    const void*)
{
    return this;
}

void RawIndexedBitmapGlobalNew_004155b0_20260603::
OtBlitRawIndexedBitmapDependency_004155b0(
    void*,
    int,
    int)
{
}

void* __cdecl operator new(unsigned int, void* object)
{
    return object;
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt8_004155b0_20260603_ZeroLocal(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogState_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmap_004155b0_20260603* old_background;
    RawIndexedBitmap_004155b0_20260603* new_background;

    state = (HuntDialogState_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    new_background = 0;
    new_background = new RawIndexedBitmap_004155b0_20260603(
        DAT_004390ac,
        0x244,
        0x132,
        (const void*)(state->scene_variant_offset + state->scene_base_resource));

    state->background_bitmap = new_background;
    new_background->OtBlitRawIndexedBitmapDependency_004155b0(
        dc,
        0x14,
        0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt9_004155b0_20260603_StoreExpr(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogState_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmap_004155b0_20260603* old_background;

    state = (HuntDialogState_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    (state->background_bitmap = new RawIndexedBitmap_004155b0_20260603(
        DAT_004390ac,
        0x244,
        0x132,
        (const void*)(state->scene_variant_offset + state->scene_base_resource)))
        ->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);

    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt10_004155b0_20260603_BlitAlias(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogState_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmap_004155b0_20260603* old_background;
    RawIndexedBitmap_004155b0_20260603* new_background;
    RawIndexedBitmap_004155b0_20260603* blit_background;

    state = (HuntDialogState_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    new_background = new RawIndexedBitmap_004155b0_20260603(
        DAT_004390ac,
        0x244,
        0x132,
        (const void*)(state->scene_variant_offset + state->scene_base_resource));

    blit_background = new_background;
    state->background_bitmap = blit_background;
    blit_background->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt11_004155b0_20260603_DirectLoaded(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogState_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmap_004155b0_20260603* old_background;
    RawIndexedBitmap_004155b0_20260603* new_background;

    state = (HuntDialogState_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    new_background = (RawIndexedBitmap_004155b0_20260603*)
        OtAllocateObjectDependency_004155b0(0x20);
    if (new_background != 0) {
        new_background = new_background->OtLoadRawIndexedBitmapDependency_004155b0(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset + state->scene_base_resource));
    }

    state->background_bitmap = new_background;
    new_background->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt12_004155b0_20260603_NewFirst(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogState_004155b0_20260603* state;
    register void* dc;
    RawIndexedBitmap_004155b0_20260603* new_background;
    register RawIndexedBitmap_004155b0_20260603* old_background;

    state = (HuntDialogState_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    new_background = new RawIndexedBitmap_004155b0_20260603(
        DAT_004390ac,
        0x244,
        0x132,
        (const void*)(state->scene_variant_offset + state->scene_base_resource));

    state->background_bitmap = new_background;
    new_background->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt13_004155b0_20260603_RegisterResult(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogState_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmap_004155b0_20260603* new_background;
    RawIndexedBitmap_004155b0_20260603* old_background;

    state = (HuntDialogState_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    new_background = new RawIndexedBitmap_004155b0_20260603(
        DAT_004390ac,
        0x244,
        0x132,
        (const void*)(state->scene_variant_offset + state->scene_base_resource));

    state->background_bitmap = new_background;
    new_background->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt14_004155b0_20260603_VolatileAlias(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogState_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmap_004155b0_20260603* old_background;
    RawIndexedBitmap_004155b0_20260603* new_background;
    volatile RawIndexedBitmap_004155b0_20260603* loaded_background;

    state = (HuntDialogState_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    new_background = new RawIndexedBitmap_004155b0_20260603(
        DAT_004390ac,
        0x244,
        0x132,
        (const void*)(state->scene_variant_offset + state->scene_base_resource));

    loaded_background = new_background;
    state->background_bitmap = (RawIndexedBitmap_004155b0_20260603*)loaded_background;
    ((RawIndexedBitmap_004155b0_20260603*)loaded_background)
        ->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt15_004155b0_20260603_GlobalNewLocal(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;
    RawIndexedBitmapGlobalNew_004155b0_20260603* new_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    new_background = new RawIndexedBitmapGlobalNew_004155b0_20260603(
        DAT_004390ac,
        0x244,
        0x132,
        (const void*)(state->scene_variant_offset + state->scene_base_resource));

    state->background_bitmap = new_background;
    new_background->OtBlitRawIndexedBitmapDependency_004155b0(
        dc,
        0x14,
        0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt16_004155b0_20260603_GlobalNewStoreExpr(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    (state->background_bitmap =
        new RawIndexedBitmapGlobalNew_004155b0_20260603(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource)))
        ->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);

    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt17_004155b0_20260603_GlobalNewRegister(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* new_background;
    RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    new_background = new RawIndexedBitmapGlobalNew_004155b0_20260603(
        DAT_004390ac,
        0x244,
        0x132,
        (const void*)(state->scene_variant_offset + state->scene_base_resource));

    state->background_bitmap = new_background;
    new_background->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt18_004155b0_20260603_GlobalNewFieldCall(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    state->background_bitmap =
        new RawIndexedBitmapGlobalNew_004155b0_20260603(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource));

    state->background_bitmap->OtBlitRawIndexedBitmapDependency_004155b0(
        dc,
        0x14,
        0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt19_004155b0_20260603_GlobalNewSlot(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;
    RawIndexedBitmapGlobalNew_004155b0_20260603** background_slot;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    background_slot = &state->background_bitmap;
    old_background = *background_slot;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    (*background_slot =
        new RawIndexedBitmapGlobalNew_004155b0_20260603(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource)))
        ->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);

    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt20_004155b0_20260603_InitRegisterLocal(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogState_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmap_004155b0_20260603* new_background;
    RawIndexedBitmap_004155b0_20260603* old_background;

    state = (HuntDialogState_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    new_background = 0;
    new_background = new RawIndexedBitmap_004155b0_20260603(
        DAT_004390ac,
        0x244,
        0x132,
        (const void*)(state->scene_variant_offset + state->scene_base_resource));

    state->background_bitmap = new_background;
    new_background->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt21_004155b0_20260604_DirectTryCatch(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;
    RawIndexedBitmapGlobalNew_004155b0_20260603* allocated_background;
    RawIndexedBitmapGlobalNew_004155b0_20260603* loaded_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    allocated_background =
        (RawIndexedBitmapGlobalNew_004155b0_20260603*)::operator new(0x20);
    loaded_background = 0;
    try {
        if (allocated_background != 0) {
            loaded_background =
                allocated_background->OtLoadRawIndexedBitmapDependency_004155b0(
                    DAT_004390ac,
                    0x244,
                    0x132,
                    (const void*)(state->scene_variant_offset +
                                  state->scene_base_resource));
        }
    } catch (...) {
        ::operator delete(allocated_background);
        throw;
    }

    state->background_bitmap = loaded_background;
    loaded_background->OtBlitRawIndexedBitmapDependency_004155b0(
        dc,
        0x14,
        0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt22_004155b0_20260604_GlobalNewInitLocal(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;
    RawIndexedBitmapGlobalNew_004155b0_20260603* loaded_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    loaded_background = 0;
    loaded_background =
        new RawIndexedBitmapGlobalNew_004155b0_20260603(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource));

    state->background_bitmap = loaded_background;
    loaded_background->OtBlitRawIndexedBitmapDependency_004155b0(
        dc,
        0x14,
        0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt23_004155b0_20260604_GlobalNewInitRegister(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* loaded_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    loaded_background = 0;
    loaded_background =
        new RawIndexedBitmapGlobalNew_004155b0_20260603(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource));

    state->background_bitmap = loaded_background;
    loaded_background->OtBlitRawIndexedBitmapDependency_004155b0(
        dc,
        0x14,
        0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt24_004155b0_20260604_GlobalNewAssignComma(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;
    RawIndexedBitmapGlobalNew_004155b0_20260603* loaded_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    state->background_bitmap =
        loaded_background =
            new RawIndexedBitmapGlobalNew_004155b0_20260603(
                DAT_004390ac,
                0x244,
                0x132,
                (const void*)(state->scene_variant_offset +
                              state->scene_base_resource));
    loaded_background->OtBlitRawIndexedBitmapDependency_004155b0(
        dc,
        0x14,
        0x1e);

    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

#pragma optimize("t", off)
#pragma optimize("s", on)

extern "C" void __cdecl OtPaintInitHuntDialogAlt25_004155b0_20260604_SizeStoreExpr(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    (state->background_bitmap =
        new RawIndexedBitmapGlobalNew_004155b0_20260603(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource)))
        ->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);

    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt26_004155b0_20260604_SizeInitLocal(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;
    RawIndexedBitmapGlobalNew_004155b0_20260603* loaded_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    loaded_background = 0;
    loaded_background =
        new RawIndexedBitmapGlobalNew_004155b0_20260603(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource));

    state->background_bitmap = loaded_background;
    loaded_background->OtBlitRawIndexedBitmapDependency_004155b0(
        dc,
        0x14,
        0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtPaintInitHuntDialogAlt27_004155b0_20260604_VolatileFieldStore(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;
    RawIndexedBitmapGlobalNew_004155b0_20260603* loaded_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    loaded_background =
        new RawIndexedBitmapGlobalNew_004155b0_20260603(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource));

    ((volatile HuntDialogStateGlobalNew_004155b0_20260603*)state)->
        background_bitmap = loaded_background;
    loaded_background->OtBlitRawIndexedBitmapDependency_004155b0(
        dc,
        0x14,
        0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt28_004155b0_20260604_ReferenceSlot(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    RawIndexedBitmapGlobalNew_004155b0_20260603*& background_slot =
        state->background_bitmap;
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = background_slot;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    background_slot =
        new RawIndexedBitmapGlobalNew_004155b0_20260603(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource));

    background_slot->OtBlitRawIndexedBitmapDependency_004155b0(
        dc,
        0x14,
        0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt29_004155b0_20260604_LoadedStoreExpr(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;
    RawIndexedBitmapGlobalNew_004155b0_20260603* loaded_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    (state->background_bitmap =
        (loaded_background =
            new RawIndexedBitmapGlobalNew_004155b0_20260603(
                DAT_004390ac,
                0x244,
                0x132,
                (const void*)(state->scene_variant_offset +
                              state->scene_base_resource))))
        ->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt30_004155b0_20260604_FieldReloadAfterStore(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;
    RawIndexedBitmapGlobalNew_004155b0_20260603* loaded_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    state->background_bitmap =
        new RawIndexedBitmapGlobalNew_004155b0_20260603(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource));
    loaded_background = state->background_bitmap;

    loaded_background->OtBlitRawIndexedBitmapDependency_004155b0(
        dc,
        0x14,
        0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt31_004155b0_20260604_BarrierFieldCall(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    state->background_bitmap =
        new RawIndexedBitmapGlobalNew_004155b0_20260603(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource));
    __asm {
    }
    state->background_bitmap->OtBlitRawIndexedBitmapDependency_004155b0(
        dc,
        0x14,
        0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt32_004155b0_20260604_BarrierLocalCall(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;
    RawIndexedBitmapGlobalNew_004155b0_20260603* loaded_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    loaded_background =
        new RawIndexedBitmapGlobalNew_004155b0_20260603(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource));
    state->background_bitmap = loaded_background;
    __asm {
    }
    loaded_background->OtBlitRawIndexedBitmapDependency_004155b0(
        dc,
        0x14,
        0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt33_004155b0_20260604_PlacementNew(
    void* dialog)
{
    PaintStruct_004155b0_20260603 paint;
    register HuntDialogStateGlobalNew_004155b0_20260603* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260603* old_background;
    RawIndexedBitmapGlobalNew_004155b0_20260603* allocated_background;
    RawIndexedBitmapGlobalNew_004155b0_20260603* loaded_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260603*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    allocated_background =
        (RawIndexedBitmapGlobalNew_004155b0_20260603*)::operator new(0x20);
    loaded_background = 0;
    if (allocated_background != 0) {
        loaded_background =
            new (allocated_background) RawIndexedBitmapGlobalNew_004155b0_20260603(
                DAT_004390ac,
                0x244,
                0x132,
                (const void*)(state->scene_variant_offset +
                              state->scene_base_resource));
    }

    state->background_bitmap = loaded_background;
    loaded_background->OtBlitRawIndexedBitmapDependency_004155b0(
        dc,
        0x14,
        0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

#pragma optimize("", on)

#endif
