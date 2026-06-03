// Semantic recovery WIP for OtPaintInitHuntDialog @ 0x004155b0.
//
// Dossier:
// - Original: Oregon32.exe RVA 0x000155b0, VA 0x004155b0, size 0xf1.
// - Accepted target today: _OtPaintInitHuntDialog_000155b0_Exact_RealCpp in
//   src/otwin/_exact/generated/coverage_bulk_scaffold.cpp.
// - Ghidra source: tools/ghidra/otwin32/output/
//   onehundredfiftysecond_hunt_dialog_decompile.c.
// - Neighbor notes: hunt_dialog_notes.cpp, hunt_sprite_management.cpp,
//   hunt_sprite_redraw.cpp.
//
// Behavior:
// - Reads HuntState from dialog window long +8.
// - Opens a paint DC, selects/realizes the global palette.
// - Frees the previous raw background at state +0x178.
// - Allocates a 0x20-byte RawIndexedBitmap and loads resource
//   state->scene_base_resource + state->scene_variant_offset at 580x306.
// - Blits the background at x=0x14, y=0x1e and marks paint_ready at +0xa8.
//
// Trial notes:
// - The original body has an FS:[0] EH-style prologue and a state slot set to
//   0 only around the raw bitmap load. Variant 4 deliberately explores that
//   source-shaped SEH lifetime while staying mostly readable.
// - Direct-call operands to the local dependency stubs and IAT/global operand
//   bytes are expected relocation/mask candidates only after instruction shape
//   closes.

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

extern "C" void* DAT_004390ac = 0;
extern "C" void* DAT_004390bc = 0;

extern "C" void* __cdecl OtAllocateObjectDependency_004155b0(unsigned int bytes);
extern "C" void __cdecl OtFreeObjectDependency_004155b0(void* object);

#pragma pack(push, 1)
struct PaintStruct_004155b0 {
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

struct RawIndexedBitmap_004155b0 {
    char bytes[0x20];

#if defined(OTWIN_ENABLE_HUNT_PAINT_CXX_NEW_PROBE)
    static void* __cdecl operator new(unsigned int bytes);
    static void __cdecl operator delete(void* object);

    RawIndexedBitmap_004155b0(
        void* module,
        int width,
        int height,
        const void* resource_id);
#endif

    void OtFreeRawIndexedBitmapDependency_004155b0();
    RawIndexedBitmap_004155b0* OtLoadRawIndexedBitmapDependency_004155b0(
        void* module,
        int width,
        int height,
        const void* resource_id);
    void OtBlitRawIndexedBitmapDependency_004155b0(void* dc, int x, int y);
};

struct HuntDialogState_004155b0 {
    char reserved_000[0xa8];
    int paint_ready;
    char reserved_0ac[0xb4];
    int scene_variant_offset;
    int scene_base_resource;
    char reserved_168[0x10];
    RawIndexedBitmap_004155b0* background_bitmap;
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

#if defined(OTWIN_ENABLE_HUNT_PAINT_CXX_NEW_PROBE)
void* __cdecl RawIndexedBitmap_004155b0::operator new(unsigned int bytes)
{
    return OtAllocateObjectDependency_004155b0(bytes);
}

void __cdecl RawIndexedBitmap_004155b0::operator delete(void* object)
{
    OtFreeObjectDependency_004155b0(object);
}

RawIndexedBitmap_004155b0::RawIndexedBitmap_004155b0(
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
#endif

void RawIndexedBitmap_004155b0::OtFreeRawIndexedBitmapDependency_004155b0()
{
}

RawIndexedBitmap_004155b0*
RawIndexedBitmap_004155b0::OtLoadRawIndexedBitmapDependency_004155b0(
    void*,
    int,
    int,
    const void*)
{
    return this;
}

void RawIndexedBitmap_004155b0::OtBlitRawIndexedBitmapDependency_004155b0(
    void*,
    int,
    int)
{
}

extern "C" void* __cdecl OtAllocateObjectDependency_004155b0(unsigned int bytes)
{
    (void)bytes;
    return 0;
}

extern "C" void __cdecl OtFreeObjectDependency_004155b0(void* object)
{
    (void)object;
}

extern "C" void __stdcall OtPaintInitHuntDialogAlt1_004155b0_80pct(void* dialog)
{
    PaintStruct_004155b0 paint;
    HuntDialogState_004155b0* state;
    RawIndexedBitmap_004155b0* old_background;
    RawIndexedBitmap_004155b0* new_background;
    void* dc;

    state = (HuntDialogState_004155b0*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        OtFreeObjectDependency_004155b0(old_background);
    }

    new_background = (RawIndexedBitmap_004155b0*)OtAllocateObjectDependency_004155b0(0x20);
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

extern "C" void __stdcall OtPaintInitHuntDialogAlt2_004155b0_80pct(void* dialog)
{
    PaintStruct_004155b0 paint;
    register HuntDialogState_004155b0* state;
    register void* dc;
    register RawIndexedBitmap_004155b0* background;

    state = (HuntDialogState_004155b0*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    background = state->background_bitmap;
    if (background != 0) {
        background->OtFreeRawIndexedBitmapDependency_004155b0();
        OtFreeObjectDependency_004155b0(background);
    }

    background = (RawIndexedBitmap_004155b0*)OtAllocateObjectDependency_004155b0(0x20);
    if (background != 0) {
        background = background->OtLoadRawIndexedBitmapDependency_004155b0(
            DAT_004390ac,
            0x244,
            0x132,
            (const void*)(state->scene_variant_offset + state->scene_base_resource));
    }

    state->background_bitmap = background;
    background->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __stdcall OtPaintInitHuntDialogAlt3_004155b0_80pct(void* dialog)
{
    PaintStruct_004155b0 paint;
    register HuntDialogState_004155b0* state;
    void* dc;
    int resource_id;
    RawIndexedBitmap_004155b0* allocated;

    state = (HuntDialogState_004155b0*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    allocated = state->background_bitmap;
    if (allocated != 0) {
        allocated->OtFreeRawIndexedBitmapDependency_004155b0();
        OtFreeObjectDependency_004155b0(allocated);
    }

    allocated = (RawIndexedBitmap_004155b0*)OtAllocateObjectDependency_004155b0(0x20);
    resource_id = state->scene_variant_offset + state->scene_base_resource;
    if (allocated != 0) {
        allocated = allocated->OtLoadRawIndexedBitmapDependency_004155b0(
            DAT_004390ac,
            580,
            306,
            (const void*)resource_id);
    }

    state->background_bitmap = allocated;
    allocated->OtBlitRawIndexedBitmapDependency_004155b0(dc, 20, 30);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __stdcall OtPaintInitHuntDialogAlt4_004155b0_80pct(void* dialog)
{
    PaintStruct_004155b0 paint;
    HuntDialogState_004155b0* state;
    RawIndexedBitmap_004155b0* old_background;
    RawIndexedBitmap_004155b0* new_background;
    void* dc;

    state = (HuntDialogState_004155b0*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        OtFreeObjectDependency_004155b0(old_background);
    }

    new_background = (RawIndexedBitmap_004155b0*)OtAllocateObjectDependency_004155b0(0x20);
    __try {
        if (new_background != 0) {
            new_background = new_background->OtLoadRawIndexedBitmapDependency_004155b0(
                DAT_004390ac,
                0x244,
                0x132,
                (const void*)(state->scene_variant_offset + state->scene_base_resource));
        }
    } __finally {
    }

    state->background_bitmap = new_background;
    new_background->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

#if defined(OTWIN_ENABLE_HUNT_PAINT_CXX_NEW_PROBE)
extern "C" void __cdecl OtPaintInitHuntDialogAlt5_004155b0_CxxNewDirectCdeclProbe(
    void* dialog)
{
    PaintStruct_004155b0 paint;
    register HuntDialogState_004155b0* state;
    register void* dc;
    register RawIndexedBitmap_004155b0* old_background;

    state = (HuntDialogState_004155b0*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    state->background_bitmap = new RawIndexedBitmap_004155b0(
        DAT_004390ac,
        0x244,
        0x132,
        (const void*)(state->scene_variant_offset + state->scene_base_resource));

    state->background_bitmap->OtBlitRawIndexedBitmapDependency_004155b0(
        dc,
        0x14,
        0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}

extern "C" void __cdecl OtPaintInitHuntDialogAlt6_004155b0_CxxNewLocalCdeclProbe(
    void* dialog)
{
    PaintStruct_004155b0 paint;
    register HuntDialogState_004155b0* state;
    register void* dc;
    register RawIndexedBitmap_004155b0* old_background;
    RawIndexedBitmap_004155b0* new_background;

    state = (HuntDialogState_004155b0*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    new_background = new RawIndexedBitmap_004155b0(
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

extern "C" void __cdecl OtPaintInitHuntDialogAlt7_004155b0_CxxNewRegisterLocalProbe(
    void* dialog)
{
    PaintStruct_004155b0 paint;
    register HuntDialogState_004155b0* state;
    register void* dc;
    register RawIndexedBitmap_004155b0* old_background;
    register RawIndexedBitmap_004155b0* new_background;

    state = (HuntDialogState_004155b0*)GetWindowLongA(dialog, 8);
    dc = BeginPaint(dialog, &paint);
    SelectPalette(dc, DAT_004390bc, 0);
    RealizePalette(dc);

    old_background = state->background_bitmap;
    if (old_background != 0) {
        old_background->OtFreeRawIndexedBitmapDependency_004155b0();
        delete old_background;
    }

    new_background = new RawIndexedBitmap_004155b0(
        DAT_004390ac,
        0x244,
        0x132,
        (const void*)(state->scene_variant_offset + state->scene_base_resource));

    state->background_bitmap = new_background;
    new_background->OtBlitRawIndexedBitmapDependency_004155b0(dc, 0x14, 0x1e);
    state->paint_ready = 1;
    EndPaint(dialog, &paint);
}
#endif

#pragma optimize("", on)
