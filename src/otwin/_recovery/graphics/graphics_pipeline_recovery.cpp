// Semantic recovery trials for graphics/trail helpers that are still accepted
// through low-level exact wrappers in the VC4 manifest.
//
// These functions are intentionally isolated from the older semantic files so
// they can be promoted row-by-row once each VC4 byte match is verified.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_resourceModule_005f00_semantic = 0;
extern "C" void* g_gamePalette_406370_semantic = 0;

extern "C" int (__stdcall *PTR_LoadStringA_00405f00_semantic)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max) = 0;
extern "C" int (__stdcall *PTR_ShowWindow_00405f00_semantic)(void* window, int command_show) = 0;
extern "C" int (__stdcall *PTR_SetWindowTextA_00405f00_semantic)(void* window, const char* text) = 0;
extern "C" int (__stdcall *PTR_MoveToEx_00405fb0_semantic)(
    void* dc,
    int x,
    int y,
    void* previous_point) = 0;
extern "C" int (__stdcall *PTR_LineTo_00405fb0_semantic)(void* dc, int x, int y) = 0;
extern "C" void* (__stdcall *PTR_GetDC_00406370_semantic)(void* window) = 0;
extern "C" void* (__stdcall *PTR_SelectPalette_00406370_semantic)(
    void* dc,
    void* palette,
    int force_background) = 0;
extern "C" unsigned int (__stdcall *PTR_RealizePalette_00406370_semantic)(void* dc) = 0;
extern "C" void* (__stdcall *PTR_SelectObject_00406370_semantic)(void* dc, void* object) = 0;
extern "C" int (__stdcall *PTR_ReleaseDC_00406370_semantic)(void* window, void* dc) = 0;

extern "C" int (__stdcall *PTR_GlobalUnlock_0040b760_semantic)(unsigned long handle) = 0;
extern "C" int (__stdcall *PTR_GlobalFree_0040b760_semantic)(unsigned long handle) = 0;
extern "C" int (__stdcall *PTR_StretchDIBits_0040b7b0_semantic)(
    void* dc,
    int x_dest,
    int y_dest,
    int dest_width,
    int dest_height,
    int x_src,
    int y_src,
    int src_width,
    int src_height,
    const void* bits,
    const void* bitmap_info,
    unsigned int usage,
    unsigned long raster_op) = 0;

#pragma pack(push, 1)
struct PositionedBitmapLoader_00405f00_Semantic {
    void OtLoadIndexedBitmapFromResourceDependency_00405f00_Semantic(
        void* module,
        unsigned int bitmap_resource_id,
        int x,
        int y,
        int width,
        int height);
};

struct LabeledBitmapDisplay_00405f00_Semantic {
    PositionedBitmapLoader_00405f00_Semantic* bitmap;
    void* label_window;

    void OtUpdateLabeledBitmapDisplay_00405f00_Semantic(
        unsigned int bitmap_resource_id,
        unsigned int label_string_id,
        int preserve_label_visibility);
};

struct TrailMapPoint_00405fb0_Semantic {
    short x;
    short y;
};

struct TrailMapDisplay_00405fb0_Semantic {
    char reserved_00[0x28];
    TrailMapPoint_00405fb0_Semantic* progress_points;

    void OtDrawTrailMapProgressSegment_00405fb0_Semantic(
        void* dc,
        int previous_index,
        int current_index);
};

struct TrailMapProgressLine_00406370_Semantic {
    char reserved_00[0x14];
    int last_progress_segment;
    char reserved_18[0x24];
    void* progress_pen;

    void OtDrawTrailMapProgressSegmentDependency_00406370_Semantic(
        void* dc,
        int previous_index,
        int current_index);
    void OtAdvanceTrailMapProgressLine_00406370_Semantic(
        void* map_window,
        int travel_progress);
};

struct BitmapInfoHeader_0040b7b0_Semantic {
    unsigned long size;
    int width;
    int height;
    unsigned short planes;
    unsigned short bit_count;
    unsigned long compression;
    unsigned long size_image;
    int x_pels_per_meter;
    int y_pels_per_meter;
    unsigned long colors_used;
    unsigned long colors_important;
};

struct IndexedBitmapInfo256_0040b7b0_Semantic {
    BitmapInfoHeader_0040b7b0_Semantic bmiHeader;
    unsigned short palette_indexes[0x100];
};

struct IndexedBitmapWidth_0040b7b0_Semantic {
    unsigned long size;
    int width;
};

struct PositionedBitmap_0040b760_Semantic {
    unsigned long bitmap_info_handle;
    unsigned long indexed_pixels_handle;

    void OtFreePositionedBitmap_0040b760_Semantic();
};

struct PositionedBitmap_0040b7b0_Semantic {
    unsigned long bitmap_info_handle;
    unsigned long indexed_pixels_handle;
    IndexedBitmapWidth_0040b7b0_Semantic* bitmap_info;
    unsigned char* indexed_pixels;
    short x;
    short y;
    short width;
    short height;

    int x_mirror;
    int y_mirror;
    int right;
    int bottom;

    int OtBlitWrappedPositionedBitmap_0040b7b0_RetiredRecovery(
        void* dc,
        int source_x,
        int source_y);
};

struct RawIndexedBitmap_004105a0_Semantic {
    unsigned long indexed_pixels_handle;
    unsigned char* indexed_pixels;
    unsigned long bitmap_info_handle;
    IndexedBitmapInfo256_0040b7b0_Semantic* bitmap_info;
    int height;
    int width;
    int last_x;
    int last_y;

    void OtBlitRawIndexedBitmap_004105a0_Semantic(void* dc, int x, int y);
};

struct SpriteBlitter_004107b0_Semantic {
    char reserved_00[0x12];
    unsigned long bitmap_info_handle;
    IndexedBitmapInfo256_0040b7b0_Semantic* bitmap_info;
    short horizontal_flip;
    short mode_or_variant;
    short active_state;
    short clip_x;
    short clip_y;
    unsigned short clip_width;
    unsigned short clip_height;
    short requested_x;
    short requested_y;
    unsigned short source_width;
    unsigned short source_height;
    short previous_x;
    short previous_y;

    void OtResetSpriteBlitterBitmapInfo_004107b0_Semantic();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void PositionedBitmapLoader_00405f00_Semantic::OtLoadIndexedBitmapFromResourceDependency_00405f00_Semantic(
    void*,
    unsigned int,
    int,
    int,
    int,
    int)
{
}

void TrailMapProgressLine_00406370_Semantic::OtDrawTrailMapProgressSegmentDependency_00406370_Semantic(
    void*,
    int,
    int)
{
}

// 00405f00
//
// Loads a label string, optionally refreshes the hidden label control text,
// then reloads the already-positioned bitmap payload with a new resource id.
//
// Current state under VC4 /O1: 28/99 byte residual. 24 of 28 are legitimate
// relocations (12 IAT bytes across 3 imports, 8 data-global bytes across two
// references, 4 internal-call rel32 to OtLoadIndexedBitmapFromResource). The
// other 4 (offsets 0x33, 0x37, 0x39, 0x3a) are register-allocator choice
// around the SetWindowTextA argument setup ? VC4 picks {eax, ecx} where
// original picked {ecx, edx}. /O1, /O2, /Ox produce the same residual.
// Manifest still points at the _Exact_RealCpp scaffold.
void LabeledBitmapDisplay_00405f00_Semantic::OtUpdateLabeledBitmapDisplay_00405f00_Semantic(
    unsigned int bitmap_resource_id,
    unsigned int label_string_id,
    int preserve_label_visibility)
{
    char label_text[100];

    PTR_LoadStringA_00405f00_semantic(g_resourceModule_005f00_semantic, label_string_id, label_text, 99);
    if (preserve_label_visibility == 0) {
        PTR_ShowWindow_00405f00_semantic(label_window, 0);
        PTR_SetWindowTextA_00405f00_semantic(label_window, label_text);
    }

    bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_Semantic(
        g_resourceModule_005f00_semantic,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

// 00405fb0
//
// Draws a single visible trail-map segment. Zeroed destination points suppress
// the segment entirely.
//
// Source structure intentionally mirrors the Ghidra decomp: the LineTo call
// recomputes (progress_points + current_index * 4) from the struct field
// rather than reusing the earlier current_point local. VC4 reads this as
// "keep `this` and `current_index` live across the MoveToEx call" instead of
// "save current_point in a callee-saved register," which is what the original
// Oregon32 build does.
//
// Current state under VC4 (CL 10.00.5270) /O1: 15/86 byte residual after the
// MoveToEx call. 8 of 15 are legitimate IAT-slot relocation bytes; the other
// 7 are the post-call register-allocator choice (VC4 reloads progress_points
// into ECX where the original picked EAX, causing ripple differences in the
// SIB base byte and the push-order regs around the LineTo call setup). /O1,
// /O2, and /Ox all produce the same 15-byte residual; flag changes do not
// move the register choice. Source style changes (array-index vs explicit
// byte-offset arithmetic) also do not move it. Manifest still points at the
// _Exact_RealCpp scaffold; revisit after broader reconstruction shifts the
// surrounding register-pressure context.
void TrailMapDisplay_00405fb0_Semantic::OtDrawTrailMapProgressSegment_00405fb0_Semantic(
    void* dc,
    int previous_index,
    int current_index)
{
    if (progress_points[current_index].x != 0 && progress_points[current_index].y != 0) {
        PTR_MoveToEx_00405fb0_semantic(
            dc,
            progress_points[previous_index].x,
            progress_points[previous_index].y,
            0);
        PTR_LineTo_00405fb0_semantic(
            dc,
            *(const short*)((const char*)progress_points + current_index * 4),
            *(const short*)((const char*)progress_points + 2 + current_index * 4));
    }
}

// 0040b760
//
// Releases the two global-memory allocations owned by a positioned bitmap.
void PositionedBitmap_0040b760_Semantic::OtFreePositionedBitmap_0040b760_Semantic()
{
    // Purpose: release the bitmap-info and indexed-pixel global blocks owned by this positioned bitmap.
    // Parameters:
    // - this->bitmap_info_handle: optional global block containing the bitmap's BITMAPINFO data.
    // - this->indexed_pixels_handle: optional global block containing the bitmap's indexed pixel payload.
    int (__stdcall *unlock_handle)(unsigned long);
    int (__stdcall *free_handle)(unsigned long);
    unsigned long handle = bitmap_info_handle;

    if (handle != 0) {
        unlock_handle = PTR_GlobalUnlock_0040b760_semantic;
        unlock_handle(handle);
        free_handle = PTR_GlobalFree_0040b760_semantic;
        free_handle(bitmap_info_handle);
    } else {
        unlock_handle = PTR_GlobalUnlock_0040b760_semantic;
        free_handle = PTR_GlobalFree_0040b760_semantic;
    }

    handle = indexed_pixels_handle;
    if (handle != 0) {
        unlock_handle(handle);
        free_handle(indexed_pixels_handle);
    }
}

// 0040b7b0
//
// Blits a positioned indexed bitmap. If the source span crosses the bitmap's
// right edge, the draw wraps and is emitted as two StretchDIBits calls.
//
// Byte-identical under VC4 /O1 once the two StretchDIBits IAT slots are masked.
// `bitmap_info_local` is kept only for the source-width calculation; the
// StretchDIBits call sites intentionally reread `bitmap_info` from the object.
int PositionedBitmap_0040b7b0_Semantic::OtBlitWrappedPositionedBitmap_0040b7b0_RetiredRecovery(
    void* dc,
    int source_x,
    int source_y)
{
    void* indexed_pixels_local;
    IndexedBitmapWidth_0040b7b0_Semantic* bitmap_info_local;
    int draw_width;
    int source_width_remaining;

    indexed_pixels_local = indexed_pixels;
    if (indexed_pixels_local == 0) {
        return 0;
    }

    bitmap_info_local = bitmap_info;
    draw_width = width;
    source_width_remaining = bitmap_info_local->width - source_x;
    if (source_width_remaining < draw_width) {
        draw_width = draw_width - source_width_remaining;
        PTR_StretchDIBits_0040b7b0_semantic(
            dc,
            x,
            y,
            source_width_remaining,
            height,
            source_x,
            source_y,
            source_width_remaining,
            height,
            indexed_pixels_local,
            bitmap_info,
            1,
            0x00cc0020ul);
        PTR_StretchDIBits_0040b7b0_semantic(
            dc,
            x + source_width_remaining,
            y,
            draw_width,
            height,
            0,
            source_y,
            draw_width,
            height,
            indexed_pixels,
            bitmap_info,
            1,
            0x00cc0020ul);
    } else {
        PTR_StretchDIBits_0040b7b0_semantic(
            dc,
            x,
            y,
            draw_width,
            height,
            source_x,
            source_y,
            draw_width,
            height,
            indexed_pixels_local,
            bitmap_info,
            1,
            0x00cc0020ul);
    }

    return 1;
}

// 004105a0
//
// Rebuilds the raw-bitmap 8-bit BITMAPINFO header and palette-index table, then
// blits the full image and records the last draw coordinates.
//
// Byte-identical under VC4 /O1 except for the final StretchDIBits IAT operand.
// The local pointer reloads below preserve the original height/width/y/x preload
// order before the raster-op push.
void RawIndexedBitmap_004105a0_Semantic::OtBlitRawIndexedBitmap_004105a0_Semantic(
    void* dc,
    int x,
    int y)
{
    unsigned short* palette_index;
    int palette_slot;

    palette_slot = 0;
    if (indexed_pixels != 0 && bitmap_info != 0) {
        bitmap_info->bmiHeader.size = 0x28;
        bitmap_info->bmiHeader.planes = 1;
        bitmap_info->bmiHeader.bit_count = 8;
        bitmap_info->bmiHeader.width = width;
        bitmap_info->bmiHeader.height = height;
        bitmap_info->bmiHeader.compression = 0;
        bitmap_info->bmiHeader.size_image = 0;
        bitmap_info->bmiHeader.x_pels_per_meter = 0;
        bitmap_info->bmiHeader.y_pels_per_meter = 0;
        bitmap_info->bmiHeader.colors_important = 0;
        bitmap_info->bmiHeader.colors_used = 0;
        palette_index =
            reinterpret_cast<unsigned short*>(
                reinterpret_cast<char*>(bitmap_info) + bitmap_info->bmiHeader.size);
        do {
            *palette_index = static_cast<short>(palette_slot);
            ++palette_index;
            ++palette_slot;
        } while (palette_slot < 0x100);

        {
            int draw_width;
            int draw_height;
            int* y_pointer;
            int* x_pointer;
            register int draw_x;
            register int draw_y;

            draw_height = height;
            draw_width = width;
            y_pointer = &y;
            x_pointer = &x;
            draw_y = *y_pointer;
            draw_x = *x_pointer;
            PTR_StretchDIBits_0040b7b0_semantic(
                dc,
                draw_x,
                draw_y,
                draw_width,
                draw_height,
                0,
                0,
                draw_width,
                draw_height,
                indexed_pixels,
                bitmap_info,
                1,
                0x00cc0020ul);
            last_x = draw_x;
            last_y = draw_y;
        }
    }
}

// 004107b0
//
// Copies the sprite's requested position into the previous-position fields,
// rebuilds the 8-bit BITMAPINFO header from the current sprite dimensions, and
// repopulates the DIB_PAL_COLORS table with palette indexes 0..255.
//
// Byte-identical under VC4 /O1: 0/132 byte residual.
void SpriteBlitter_004107b0_Semantic::OtResetSpriteBlitterBitmapInfo_004107b0_Semantic()
{
    unsigned short* palette_index;
    int palette_slot;

    palette_slot = 0;
    if (bitmap_info != 0) {
        previous_x = requested_x;
        previous_y = requested_y;
        bitmap_info->bmiHeader.size = 0x28;
        bitmap_info->bmiHeader.planes = 1;
        bitmap_info->bmiHeader.bit_count = 8;
        bitmap_info->bmiHeader.width = source_width;
        bitmap_info->bmiHeader.height = source_height;
        bitmap_info->bmiHeader.compression = 0;
        bitmap_info->bmiHeader.size_image = 0;
        bitmap_info->bmiHeader.x_pels_per_meter = 0;
        bitmap_info->bmiHeader.y_pels_per_meter = 0;
        bitmap_info->bmiHeader.colors_important = 0;
        bitmap_info->bmiHeader.colors_used = 0;
        palette_index =
            reinterpret_cast<unsigned short*>(
                reinterpret_cast<char*>(bitmap_info) + bitmap_info->bmiHeader.size);
        do {
            *palette_index = static_cast<short>(palette_slot);
            ++palette_index;
            ++palette_slot;
        } while (palette_slot < 0x100);
    }
}

extern "C" void* g_paletteBackgroundBrush_403530_semantic = 0;
extern "C" void* g_paletteWhiteBrush_403530_semantic = 0;
extern "C" int   g_usesIndexedColorDisplay_403530_semantic = 0;
extern "C" int (__stdcall *PTR_UnrealizeObject_00403530_semantic)(void* object) = 0;
extern "C" unsigned long (__stdcall *PTR_GetNearestColor_00403530_semantic)(
    void* dc,
    unsigned long color) = 0;
extern "C" void* (__stdcall *PTR_CreateSolidBrush_00403530_semantic)(unsigned long color) = 0;

#pragma pack(push, 1)
struct PaletteBrushOwner_00403530_Semantic {
    char reserved_00[4];
    void* owner_window;  // +0x04 - HWND used as the DC owner for palette realization

    void OtInitPaletteBrushes_00403530_Semantic();
};
#pragma pack(pop)

// 00403530
//
// Realizes the global indexed palette into the owner window's DC, picks the
// closest device color for the trail-map background (or uses a precomputed
// indexed value when the global "use direct match" flag is set), then caches
// two solid brushes (background + white) into the global brush slots.
//
// Source structure mirrors the original by hoisting CreateSolidBrush into a
// local function pointer used twice ? VC4 lifts that into a callee-saved
// register (ebx) so the same call instruction encoding survives across the
// two CreateSolidBrush invocations.
//
// Current state under VC4 /O1: 98/121 byte residual. Calling create_brush()
// inside the if/else restores the original `je; push direct-color; jmp;
// push nearest-color` branch-arm shape, but VC4 still hoists the
// CreateSolidBrush pointer load before the branch where the original loads it
// after both arms have pushed the color argument. The DAT load at offset 0x20
// also differs (original uses `mov ecx, [DAT]; push ecx`; VC4 uses the
// shorter EAX-special encoding `mov eax, [DAT]; push eax`). /O2 produces the
// same residual. Manifest still points at the _Exact_RealCpp scaffold.
void PaletteBrushOwner_00403530_Semantic::OtInitPaletteBrushes_00403530_Semantic()
{
    void* hdc = PTR_GetDC_00406370_semantic(owner_window);
    PTR_SelectPalette_00406370_semantic(hdc, g_gamePalette_406370_semantic, 0);
    PTR_UnrealizeObject_00403530_semantic(g_gamePalette_406370_semantic);
    PTR_RealizePalette_00406370_semantic(hdc);

    void* (__stdcall *create_brush)(unsigned long) = PTR_CreateSolidBrush_00403530_semantic;
    if (g_usesIndexedColorDisplay_403530_semantic != 0) {
        g_paletteBackgroundBrush_403530_semantic = create_brush(0x0288F4FCul);
    } else {
        g_paletteBackgroundBrush_403530_semantic =
            create_brush(PTR_GetNearestColor_00403530_semantic(hdc, 0x0088F4FCul));
    }
    g_paletteWhiteBrush_403530_semantic = create_brush(0x00FFFFFFul);

    PTR_ReleaseDC_00406370_semantic(owner_window, hdc);
}

extern "C" int (__stdcall *PTR_IsWindow_00401480_semantic)(void* window) = 0;
extern "C" void* (__stdcall *PTR_GetDlgItem_00401480_semantic)(void* dialog, int item_id) = 0;
extern "C" int (__stdcall *PTR_GetWindowRect_00401480_semantic)(void* window, void* rect) = 0;
extern "C" int (__stdcall *PTR_ScreenToClient_00401480_semantic)(void* window, void* point) = 0;
extern "C" int (__stdcall *PTR_SetWindowPos_00401480_semantic)(
    void* window,
    void* insert_after,
    int x,
    int y,
    int cx,
    int cy,
    unsigned int flags) = 0;

// 00401480
//
// Repositions a dialog child control to a new client-area point while
// preserving its current width and height. The function is a no-op when the
// dialog handle or the resolved child is no longer a valid window. It calls
// GetDlgItem three times rather than caching the child handle, matching the
// shape of the original Ghidra decomp; both IsWindow and GetDlgItem are
// hoisted into local function-pointer variables so VC4 lifts their IAT
// loads into callee-saved registers (ebp / ebx in the original build).
//
// Current state under VC4 /O1: 103/170 byte residual. Original carefully
// reuses ebp across the function ? first holding PTR_IsWindow (used three
// times), then later overwritten with PTR_ScreenToClient (used twice). VC4
// instead reloads ebp before each ScreenToClient call (5 extra `mov ebp,
// [imp]` bytes) and schedules `mov ebx, [imp_GetDlgItem]` differently from
// the original's instruction order. The arithmetic for cx/cy also gets a
// different intermediate-register choice (`mov eax, ecx; sub eax, ...` vs
// original's `sub ecx, ...; add ecx, ...`). The two structural diffs cascade
// into ~half the function's bytes. Manifest still points at the
// _Exact_RealCpp scaffold.
extern "C" void OtMoveControlToDialogCoords_00401480_Semantic(
    void* dialog,
    int control_id,
    int new_x,
    int new_y)
{
    int (__stdcall *is_window)(void*) = PTR_IsWindow_00401480_semantic;
    if (is_window(dialog) == 0) {
        return;
    }

    void* (__stdcall *get_dlg_item)(void*, int) = PTR_GetDlgItem_00401480_semantic;
    if (is_window(get_dlg_item(dialog, control_id)) == 0) {
        return;
    }

    long rect[4];
    PTR_GetWindowRect_00401480_semantic(get_dlg_item(dialog, control_id), rect);
    PTR_ScreenToClient_00401480_semantic(dialog, rect);
    PTR_ScreenToClient_00401480_semantic(dialog, rect + 2);

    rect[2] = (rect[2] - rect[0]) + new_x;
    rect[3] = (rect[3] - rect[1]) + new_y;
    rect[0] = new_x;
    rect[1] = new_y;
    int cy = rect[3] - new_y;
    int cx = rect[2] - new_x;

    PTR_SetWindowPos_00401480_semantic(
        get_dlg_item(dialog, control_id),
        (void*)0,
        new_x,
        new_y,
        cx,
        cy,
        4u);
}

#pragma pack(push, 1)
struct PartyHealthState_00419560_Semantic {
    char reserved_00[0x9a];
    short field_9a;     // +0x9a
    short field_9c;     // +0x9c
    short field_9e;     // +0x9e
    short field_a0;     // +0xa0
    short field_a2;     // +0xa2
    short field_a4;     // +0xa4
    short field_a6;     // +0xa6

    short OtComputePartyHealthScore_00419560_Semantic() const;
};
#pragma pack(pop)

// 00419560
//
// Computes the party-health score from seven short fields on the global party
// state. Pure 16-bit struct-field arithmetic with no API calls and no global
// data ? the cleanest test case for whether VC4 can produce a byte-identical
// match on a leaf math helper.
//
// Current state under VC4 /O1: 76/93 byte residual. Even on a pure-math leaf
// with zero API calls, VC4 reorders independent field reads and saves both ESI
// and EDI where the original saves only ESI. The tested scale/term and
// one-accumulator source shapes did not produce a durable improvement in the
// final file layout. Manifest still points at the _Exact_RealCpp scaffold.
short PartyHealthState_00419560_Semantic::OtComputePartyHealthScore_00419560_Semantic() const
{
    short subtotal = field_9c / 20;
    subtotal += field_9e * 20;
    subtotal += (field_a2 + 10) * 25;
    subtotal += field_a0 * 35;
    short result = field_9a * 3 + subtotal * 2;
    result += field_a4;
    result += field_a6;
    return result;
}

static __inline int OtProgressSegmentReached_00406370_Semantic(
    int target_segment,
    int current_segment)
{
    return target_segment <= current_segment;
}

// 00406370
//
// Converts travel progress into a clamped segment index, then draws only the
// missing segments between the previously drawn endpoint and the new target.
//
// Byte-identical under VC4 /O1 with /Oa scoped to this function. The local
// predicate keeps VC4's signed compare orientation aligned with the original;
// the manifest mask covers only import/data addresses and the internal draw-call
// relocation. Kept at the end of this translation unit so the /Oa pragma cannot
// perturb the still-unpromoted graphics-recovery candidates above.
#pragma optimize("a", on)
void TrailMapProgressLine_00406370_Semantic::OtAdvanceTrailMapProgressLine_00406370_Semantic(
    void* map_window,
    int travel_progress)
{
    int next_segment;
    int last_segment;
    void* dc = PTR_GetDC_00406370_semantic(map_window);

    PTR_SelectPalette_00406370_semantic(dc, g_gamePalette_406370_semantic, 0);
    PTR_RealizePalette_00406370_semantic(dc);
    PTR_SelectObject_00406370_semantic(dc, progress_pen);

    int target_segment = travel_progress / 10;
    if (target_segment > 0xcf) {
        target_segment = 0xcf;
    }

    last_segment = last_progress_segment;
    if (!OtProgressSegmentReached_00406370_Semantic(target_segment, last_segment)) {
        while (!OtProgressSegmentReached_00406370_Semantic(target_segment, ++last_segment)) {
            next_segment = last_segment;
            OtDrawTrailMapProgressSegmentDependency_00406370_Semantic(
                dc,
                next_segment - 1,
                next_segment);
        }

        last_progress_segment = target_segment - 1;
    }

    PTR_ReleaseDC_00406370_semantic(map_window, dc);
}
#pragma optimize("", on)
