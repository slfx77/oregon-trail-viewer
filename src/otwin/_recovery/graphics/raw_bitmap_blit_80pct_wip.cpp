// Opt-in semantic WIP for the raw bitmap and sprite-buffer blit primitives.
//
// Enabled in the scaffold-drain WIP baseline for the raw/sprite local
// candidates. The beveled fallback remains opt-in because the accepted
// semantic beveled-rect source already closes byte-perfect.
//
// Subagent dossier, 2026-05-20:
// - Baseline before edits: manifest SummaryOnly matched 856/856. Pre-existing
//   dirty files were .claude/settings.json and resolve_active_trail_overlay.asm.
// - Adding a new comment-only graphics TU shifted the layout-sensitive
//   write_char row, so these notes stay in this existing disabled WIP TU.
// - OtDrawBeveledRect_0000b4c0 (0x0000b4c0, size 0x1c2) already has accepted
//   semantic source in draw_beveled_rect.cpp. Raw diff is 40/450, all GDI
//   import operands: 0x20-0x23 0x2c-0x2f 0x3b-0x3e 0x4d-0x50 0x8b-0x8e
//   0x97-0x9a 0x10d-0x110 0x119-0x11c 0x199-0x19c 0x1a3-0x1a6. The current
//   manifest mask covers these relocation sites.
// - OtLoadIndexedBitmapFromResource_0000b870 (0x0000b870, size 0x1c7) remains
//   exact-backed. Semantics are documented in positioned_bitmap_notes.cpp:
//   optional geometry refresh, old buffer release, 0x228-byte DIB_PAL_COLORS
//   BITMAPINFO allocation, 0..255 WORD palette indexes, then RT_RCDATA copy.
//   No emitted isolated byte-close candidate was found for this row.
// - OtLoadRawIndexedBitmap_00010490 (0x00010490, size 0xbf) remains exact-
//   backed. Existing semantic candidate
//   ?OtLoadRawIndexedBitmap_00410490_Semantic@RawIndexedBitmapLoad_00410490@@QAEPAU1@PAXHHPBX@Z
//   diffs 113/191; drift starts after the initial field stores and is not a
//   mask-only candidate.
// - OtBlitRawIndexedBitmap (0x000105a0, size 0xbb) remains exact-backed.
//   Existing semantic/direct-import variants A/B/C and graphics_pipeline all
//   diff 40/187 at identical offsets: 0x83-0x9a 0x9c-0xa6 0xa8 0xab-0xae.
//   Header rebuild and palette loop match; final StretchDIBits setup drifts.
// - OtMoveControlToDialogCoords (0x00001480, size 0xaa) remains exact-backed.
//   _OtMoveControlToDialogCoords_00401480_Semantic diffs 103/170 because VC4
//   schedules import loads, ScreenToClient reuse, and cx/cy arithmetic
//   differently from the original.
// - Byte-closed candidate for main-agent review:
//   OtResetSpriteBlitterBitmapInfo, 0x000107b0, size 0x84, source symbol
//   ?OtResetSpriteBlitterBitmapInfo_004107b0_Semantic@SpriteBlitter_004107b0_Semantic@@QAEXXZ
//   in graphics_pipeline_recovery.cpp. Raw diff is 0/132; suggested mask empty.

#if 1

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) int __stdcall StretchDIBits(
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
    unsigned long raster_op);
extern "C" __declspec(dllimport) void* __stdcall CreatePen(
    int style,
    int width,
    unsigned long color);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* dc, void* object);
extern "C" __declspec(dllimport) int __stdcall MoveToEx(
    void* dc,
    int x,
    int y,
    void* point);
extern "C" __declspec(dllimport) int __stdcall LineTo(void* dc, int x, int y);
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void* object);

#pragma comment(lib, "gdi32.lib")

#pragma pack(push, 1)
struct BitmapInfoHeader_80pct {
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

struct IndexedBitmapInfo256_80pct {
    BitmapInfoHeader_80pct bmiHeader;
    unsigned short palette_indexes[256];
};

struct RawIndexedBitmap_004105a0_80pct {
    unsigned long indexed_pixels_handle;
    unsigned char* indexed_pixels;
    unsigned long bitmap_info_handle;
    IndexedBitmapInfo256_80pct* bitmap_info;
    int height;
    int width;
    int last_x;
    int last_y;

    void OtBlitRawIndexedBitmapDirectImportD_004105a0_80pct(
        void* dc,
        int x,
        int y);
};

struct RawIndexedBitmap_004106e0_80pct {
    unsigned long indexed_pixels_handle;
    unsigned char* indexed_pixels;
    unsigned long bitmap_info_handle;
    IndexedBitmapInfo256_80pct* bitmap_info;
    int height;
    int width;
    int last_x;
    int last_y;
};

struct SpriteBlitter_004106e0_80pct {
    void* source_resource_handle;
    unsigned long unused_flags;
    unsigned char* source_pixels;
    unsigned short source_frame;
    unsigned short source_columns_per_row;
    unsigned char transparent_index;
    unsigned char reserved_11;
    void* bitmap_info_handle;
    IndexedBitmapInfo256_80pct* bitmap_info;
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

    void OtBlitSpriteBufferDirectImportA_004106e0_80pct(
        void* dc,
        RawIndexedBitmap_004106e0_80pct* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferDirectImportB_004106e0_80pct(
        void* dc,
        RawIndexedBitmap_004106e0_80pct* base_bitmap,
        const void* sprite_buffer);
};

#if defined(OTWIN_ENABLE_BEVELED_RECT_80PCT_WIP)
struct BeveledRect_0040b4c0_80pct {
    int left;
    int top;
    int right;
    int bottom;

    void OtDrawBeveledRectDirectImportA_0040b4c0_80pct(void* dc);
};
#endif
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void RawIndexedBitmap_004105a0_80pct::
    OtBlitRawIndexedBitmapDirectImportD_004105a0_80pct(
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
            (unsigned short*)((char*)bitmap_info + bitmap_info->bmiHeader.size);
        do {
            *palette_index = (short)palette_slot;
            ++palette_index;
            ++palette_slot;
        } while (palette_slot < 0x100);

        {
            register int draw_y;
            register int draw_x;
            draw_y = y;
            draw_x = x;
            StretchDIBits(
                dc,
                draw_x,
                draw_y,
                width,
                height,
                0,
                0,
                width,
                height,
                indexed_pixels,
                bitmap_info,
                1,
                0x00cc0020ul);
            last_x = draw_x;
            last_y = draw_y;
        }
    }
}

void SpriteBlitter_004106e0_80pct::
    OtBlitSpriteBufferDirectImportA_004106e0_80pct(
        void* dc,
        RawIndexedBitmap_004106e0_80pct* base_bitmap,
        const void* sprite_buffer)
{
    if (sprite_buffer != 0 && bitmap_info != 0) {
        if (clip_x < base_bitmap->width &&
            clip_y < base_bitmap->height &&
            (clip_x + clip_width - 1) >= 0 &&
            (clip_y + clip_height - 1) >= 0) {
            previous_x = requested_x;
            previous_y = requested_y;
            bitmap_info->bmiHeader.width = clip_width;
            bitmap_info->bmiHeader.height = clip_height;
            bitmap_info->bmiHeader.size_image = clip_width * clip_height;

            StretchDIBits(
                dc,
                base_bitmap->last_x + clip_x,
                base_bitmap->last_y + clip_y,
                clip_width,
                clip_height,
                0,
                0,
                clip_width,
                clip_height,
                sprite_buffer,
                bitmap_info,
                1,
                0x00cc0020ul);
        }
    }
}

void SpriteBlitter_004106e0_80pct::
    OtBlitSpriteBufferDirectImportB_004106e0_80pct(
        void* dc,
        RawIndexedBitmap_004106e0_80pct* base_bitmap,
        const void* sprite_buffer)
{
    if (sprite_buffer != 0 && bitmap_info != 0) {
        if (clip_x < base_bitmap->width &&
            clip_y < base_bitmap->height &&
            (clip_x + clip_width - 1) >= 0 &&
            (clip_y + clip_height - 1) >= 0) {
            int draw_width;
            int draw_height;

            previous_x = requested_x;
            previous_y = requested_y;
            draw_width = clip_width;
            draw_height = clip_height;
            bitmap_info->bmiHeader.width = draw_width;
            bitmap_info->bmiHeader.height = draw_height;
            bitmap_info->bmiHeader.size_image = draw_width * draw_height;

            StretchDIBits(
                dc,
                base_bitmap->last_x + clip_x,
                base_bitmap->last_y + clip_y,
                draw_width,
                draw_height,
                0,
                0,
                draw_width,
                draw_height,
                sprite_buffer,
                bitmap_info,
                1,
                0x00cc0020ul);
        }
    }
}

#if defined(OTWIN_ENABLE_BEVELED_RECT_80PCT_WIP)
void BeveledRect_0040b4c0_80pct::
    OtDrawBeveledRectDirectImportA_0040b4c0_80pct(void* dc)
{
    void* first_pen;
    void* second_pen;
    void* third_pen;
    void* old_pen;

    if (dc != 0) {
        first_pen = CreatePen(0, 2, 0x01000057ul);
        old_pen = SelectObject(dc, first_pen);

        MoveToEx(dc, left + 1, top + 1, 0);
        LineTo(dc, right - 1, top + 1);
        LineTo(dc, right - 1, bottom - 1);
        LineTo(dc, left + 1, bottom - 1);
        LineTo(dc, left + 1, top + 1);

        second_pen = CreatePen(0, 1, 0x01000088ul);
        SelectObject(dc, second_pen);

        MoveToEx(dc, left + 2, top + 2, 0);
        LineTo(dc, right - 2, top + 2);
        MoveToEx(dc, right, top, 0);
        LineTo(dc, right, bottom);
        LineTo(dc, left, bottom);
        MoveToEx(dc, left + 2, top + 2, 0);
        LineTo(dc, left + 2, bottom - 2);

        third_pen = CreatePen(0, 1, 0x01000083ul);
        SelectObject(dc, third_pen);

        MoveToEx(dc, left, top, 0);
        LineTo(dc, right, top);
        MoveToEx(dc, right - 2, top + 2, 0);
        LineTo(dc, right - 2, bottom - 2);
        MoveToEx(dc, left + 2, bottom - 2, 0);
        LineTo(dc, right - 2, bottom - 2);
        MoveToEx(dc, left, top, 0);
        LineTo(dc, left, bottom);

        SelectObject(dc, old_pen);
        DeleteObject(first_pen);
        DeleteObject(second_pen);
        DeleteObject(third_pen);
    }
}
#endif

#pragma optimize("", on)

#endif
