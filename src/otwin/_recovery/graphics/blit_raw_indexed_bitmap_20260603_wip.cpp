// Default-disabled source-shape probe for OtBlitRawIndexedBitmap @ 0x004105a0.
//
// Enable with /DOTWIN_ENABLE_BLIT_RAW_INDEXED_BITMAP_20260603_PROBE.

#if defined(OTWIN_ENABLE_BLIT_RAW_INDEXED_BITMAP_20260603_PROBE)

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

#pragma comment(lib, "gdi32.lib")

#pragma pack(push, 1)
struct BitmapInfoHeader_004105a0_20260603 {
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

struct IndexedBitmapInfo256_004105a0_20260603 {
    BitmapInfoHeader_004105a0_20260603 bmiHeader;
    unsigned short palette_indexes[256];
};

struct RawIndexedBitmap_004105a0_20260603 {
    unsigned long indexed_pixels_handle;
    unsigned char* indexed_pixels;
    unsigned long bitmap_info_handle;
    IndexedBitmapInfo256_004105a0_20260603* bitmap_info;
    int height;
    int width;
    int last_x;
    int last_y;

    void OtBlitRawIndexedBitmapProbeX_004105a0_20260603(
        void* dc,
        int x,
        int y);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void RawIndexedBitmap_004105a0_20260603::
    OtBlitRawIndexedBitmapProbeX_004105a0_20260603(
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
            StretchDIBits(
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

#pragma optimize("", on)

#endif
