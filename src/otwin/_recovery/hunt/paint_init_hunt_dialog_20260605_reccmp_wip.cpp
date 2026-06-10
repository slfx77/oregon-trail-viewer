// 2026-06-05 reccmp-guided semantic recovery probes for
// OtPaintInitHuntDialog @ 0x004155b0.
//
// Default-disabled. Enable only for focused local diffs with:
//   /DOTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260605_RECCMP_WIP=1

#ifndef OTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260605_RECCMP_WIP
#define OTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_PAINT_INIT_HUNT_DIALOG_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) long __stdcall GetWindowLongA(
    void* window,
    int index);
extern "C" __declspec(dllimport) void* __stdcall BeginPaint(
    void* window,
    void* paint);
extern "C" __declspec(dllimport) int __stdcall EndPaint(
    void* window,
    const void* paint);
extern "C" __declspec(dllimport) void* __stdcall SelectPalette(
    void* dc,
    void* palette,
    int force_background);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(void* dc);

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

extern void* __cdecl operator new(unsigned int bytes);
extern void __cdecl operator delete(void* block);

extern "C" void* DAT_004390ac;
extern "C" void* DAT_004390bc;

extern "C" void* __cdecl OtAllocateObjectDependency_004155b0(unsigned int bytes);
extern "C" void __cdecl OtFreeObjectDependency_004155b0(void* object);

#pragma pack(push, 1)
struct PaintStruct_004155b0_20260605 {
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

struct RawIndexedBitmapGlobalNew_004155b0_20260605 {
    char bytes[0x20];

    RawIndexedBitmapGlobalNew_004155b0_20260605(
        void* module,
        int width,
        int height,
        const void* resource_id);

    void OtFreeRawIndexedBitmapDependency_004155b0();
    RawIndexedBitmapGlobalNew_004155b0_20260605*
    OtLoadRawIndexedBitmapDependency_004155b0(
        void* module,
        int width,
        int height,
        const void* resource_id);
    void OtBlitRawIndexedBitmapDependency_004155b0(void* dc, int x, int y);
};

struct RawIndexedBitmapLocalNew_004155b0_20260605 {
    char bytes[0x20];

    static void* __cdecl operator new(unsigned int bytes);
    static void __cdecl operator delete(void* object);

    RawIndexedBitmapLocalNew_004155b0_20260605(
        void* module,
        int width,
        int height,
        const void* resource_id);

    void OtFreeRawIndexedBitmapDependency_004155b0();
    RawIndexedBitmapLocalNew_004155b0_20260605*
    OtLoadRawIndexedBitmapDependency_004155b0(
        void* module,
        int width,
        int height,
        const void* resource_id);
    void OtBlitRawIndexedBitmapDependency_004155b0(void* dc, int x, int y);
};

struct HuntDialogStateGlobalNew_004155b0_20260605 {
    char reserved_000[0xa8];
    int paint_ready;
    char reserved_0ac[0xb4];
    int scene_variant_offset;
    int scene_base_resource;
    char reserved_168[0x10];
    RawIndexedBitmapGlobalNew_004155b0_20260605* background_bitmap;
};

struct HuntDialogStateLocalNew_004155b0_20260605 {
    char reserved_000[0xa8];
    int paint_ready;
    char reserved_0ac[0xb4];
    int scene_variant_offset;
    int scene_base_resource;
    char reserved_168[0x10];
    RawIndexedBitmapLocalNew_004155b0_20260605* background_bitmap;
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

RawIndexedBitmapGlobalNew_004155b0_20260605::
RawIndexedBitmapGlobalNew_004155b0_20260605(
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

void RawIndexedBitmapGlobalNew_004155b0_20260605::
OtFreeRawIndexedBitmapDependency_004155b0()
{
}

RawIndexedBitmapGlobalNew_004155b0_20260605*
RawIndexedBitmapGlobalNew_004155b0_20260605::
OtLoadRawIndexedBitmapDependency_004155b0(
    void*,
    int,
    int,
    const void*)
{
    return this;
}

void RawIndexedBitmapGlobalNew_004155b0_20260605::
OtBlitRawIndexedBitmapDependency_004155b0(
    void*,
    int,
    int)
{
}

void* __cdecl RawIndexedBitmapLocalNew_004155b0_20260605::operator new(
    unsigned int bytes)
{
    return OtAllocateObjectDependency_004155b0(bytes);
}

void __cdecl RawIndexedBitmapLocalNew_004155b0_20260605::operator delete(
    void* object)
{
    OtFreeObjectDependency_004155b0(object);
}

RawIndexedBitmapLocalNew_004155b0_20260605::
RawIndexedBitmapLocalNew_004155b0_20260605(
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

void RawIndexedBitmapLocalNew_004155b0_20260605::
OtFreeRawIndexedBitmapDependency_004155b0()
{
}

RawIndexedBitmapLocalNew_004155b0_20260605*
RawIndexedBitmapLocalNew_004155b0_20260605::
OtLoadRawIndexedBitmapDependency_004155b0(
    void*,
    int,
    int,
    const void*)
{
    return this;
}

void RawIndexedBitmapLocalNew_004155b0_20260605::
OtBlitRawIndexedBitmapDependency_004155b0(
    void*,
    int,
    int)
{
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt31_004155b0_20260605_GlobalNewFieldCall(
    void* dialog)
{
    PaintStruct_004155b0_20260605 paint;
    register HuntDialogStateGlobalNew_004155b0_20260605* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260605* old_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260605*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    state->background_bitmap =
        new RawIndexedBitmapGlobalNew_004155b0_20260605(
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

extern "C" void __cdecl OtPaintInitHuntDialogAlt32_004155b0_20260605_GlobalNewLocal(
    void* dialog)
{
    PaintStruct_004155b0_20260605 paint;
    register HuntDialogStateGlobalNew_004155b0_20260605* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260605* old_background;
    RawIndexedBitmapGlobalNew_004155b0_20260605* new_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260605*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    new_background =
        new RawIndexedBitmapGlobalNew_004155b0_20260605(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource));

    state->background_bitmap = new_background;
    new_background->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt33_004155b0_20260605_GlobalNewStoreExpr(
    void* dialog)
{
    PaintStruct_004155b0_20260605 paint;
    register HuntDialogStateGlobalNew_004155b0_20260605* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260605* old_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260605*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    (state->background_bitmap =
        new RawIndexedBitmapGlobalNew_004155b0_20260605(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource)))
        ->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);

    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt34_004155b0_20260605_GlobalNewInitLocal(
    void* dialog)
{
    PaintStruct_004155b0_20260605 paint;
    register HuntDialogStateGlobalNew_004155b0_20260605* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260605* old_background;
    RawIndexedBitmapGlobalNew_004155b0_20260605* new_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260605*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    new_background = 0;
    new_background =
        new RawIndexedBitmapGlobalNew_004155b0_20260605(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource));

    state->background_bitmap = new_background;
    new_background->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt35_004155b0_20260605_LocalNewFieldCall(
    void* dialog)
{
    PaintStruct_004155b0_20260605 paint;
    register HuntDialogStateLocalNew_004155b0_20260605* state;
    register void* dc;
    register RawIndexedBitmapLocalNew_004155b0_20260605* old_background;

    state = (HuntDialogStateLocalNew_004155b0_20260605*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    state->background_bitmap =
        new RawIndexedBitmapLocalNew_004155b0_20260605(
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

extern "C" void __cdecl OtPaintInitHuntDialogAlt36_004155b0_20260605_LocalNewLocal(
    void* dialog)
{
    PaintStruct_004155b0_20260605 paint;
    register HuntDialogStateLocalNew_004155b0_20260605* state;
    register void* dc;
    register RawIndexedBitmapLocalNew_004155b0_20260605* old_background;
    RawIndexedBitmapLocalNew_004155b0_20260605* new_background;

    state = (HuntDialogStateLocalNew_004155b0_20260605*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    new_background =
        new RawIndexedBitmapLocalNew_004155b0_20260605(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource));

    state->background_bitmap = new_background;
    new_background->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt37_004155b0_20260605_GlobalNewRegisterLocal(
    void* dialog)
{
    PaintStruct_004155b0_20260605 paint;
    register HuntDialogStateGlobalNew_004155b0_20260605* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260605* old_background;
    register RawIndexedBitmapGlobalNew_004155b0_20260605* new_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260605*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    new_background = 0;
    new_background =
        new RawIndexedBitmapGlobalNew_004155b0_20260605(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource));

    state->background_bitmap = new_background;
    new_background->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt38_004155b0_20260605_GlobalNewVolatileLocal(
    void* dialog)
{
    PaintStruct_004155b0_20260605 paint;
    register HuntDialogStateGlobalNew_004155b0_20260605* state;
    register void* dc;
    register RawIndexedBitmapGlobalNew_004155b0_20260605* old_background;
    RawIndexedBitmapGlobalNew_004155b0_20260605* new_background;
    volatile RawIndexedBitmapGlobalNew_004155b0_20260605* loaded_background;

    state = (HuntDialogStateGlobalNew_004155b0_20260605*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    new_background =
        new RawIndexedBitmapGlobalNew_004155b0_20260605(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset +
                          state->scene_base_resource));

    loaded_background = new_background;
    state->background_bitmap =
        (RawIndexedBitmapGlobalNew_004155b0_20260605*)loaded_background;
    ((RawIndexedBitmapGlobalNew_004155b0_20260605*)loaded_background)
        ->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

#pragma optimize("", on)

#endif
