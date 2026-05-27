// Tail-scheduling WIP for OtBlitRawIndexedBitmap @ 0x004105a0.
//
// Goal: keep the byte-closed header rebuild and palette loop from the
// direct-import variants while coaxing VC4 to load y into EBX and x into EDI
// before setting up the StretchDIBits raster-op argument.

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
struct BitmapInfoHeader_004105a0_TailWip {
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

struct IndexedBitmapInfo256_004105a0_TailWip {
    BitmapInfoHeader_004105a0_TailWip bmiHeader;
    unsigned short palette_indexes[256];
};

struct RawIndexedBitmap_004105a0_TailWip {
    unsigned long indexed_pixels_handle;
    unsigned char* indexed_pixels;
    unsigned long bitmap_info_handle;
    IndexedBitmapInfo256_004105a0_TailWip* bitmap_info;
    int height;
    int width;
    int last_x;
    int last_y;

    void OtBlitRawIndexedBitmapTailA_004105a0_Wip(void* dc, int x, int y);
    void OtBlitRawIndexedBitmapTailB_004105a0_Wip(void* dc, int x, int y);
    void OtBlitRawIndexedBitmapTailC_004105a0_Wip(void* dc, int x, int y);
    void OtBlitRawIndexedBitmapTailD_004105a0_Wip(void* dc, int x, int y);
    void OtBlitRawIndexedBitmapTailE_004105a0_Wip(void* dc, int x, int y);
    void OtBlitRawIndexedBitmapTailF_004105a0_Wip(void* dc, int x, int y);
    void OtBlitRawIndexedBitmapTailI_004105a0_Wip(void* dc, int x, int y);
    void OtBlitRawIndexedBitmapTailJ_004105a0_Wip(void* dc, int x, int y);
    void OtBlitRawIndexedBitmapTailK_004105a0_Wip(void* dc, int x, int y);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

#define OTWIN_RAW_INDEXED_HEADER_AND_PALETTE()                                      \
    unsigned short* palette_index;                                                  \
    int palette_slot;                                                               \
                                                                                    \
    palette_slot = 0;                                                               \
    if (indexed_pixels != 0 && bitmap_info != 0) {                                  \
        bitmap_info->bmiHeader.size = 0x28;                                         \
        bitmap_info->bmiHeader.planes = 1;                                          \
        bitmap_info->bmiHeader.bit_count = 8;                                       \
        bitmap_info->bmiHeader.width = width;                                       \
        bitmap_info->bmiHeader.height = height;                                     \
        bitmap_info->bmiHeader.compression = 0;                                     \
        bitmap_info->bmiHeader.size_image = 0;                                      \
        bitmap_info->bmiHeader.x_pels_per_meter = 0;                                \
        bitmap_info->bmiHeader.y_pels_per_meter = 0;                                \
        bitmap_info->bmiHeader.colors_important = 0;                                \
        bitmap_info->bmiHeader.colors_used = 0;                                     \
        palette_index =                                                             \
            (unsigned short*)((char*)bitmap_info + bitmap_info->bmiHeader.size);    \
        do {                                                                        \
            *palette_index = (short)palette_slot;                                   \
            ++palette_index;                                                        \
            ++palette_slot;                                                         \
        } while (palette_slot < 0x100);

void RawIndexedBitmap_004105a0_TailWip::
    OtBlitRawIndexedBitmapTailA_004105a0_Wip(void* dc, int x, int y)
{
    OTWIN_RAW_INDEXED_HEADER_AND_PALETTE()

        {
            register int draw_y = y;
            register int draw_x = x;
            int draw_height = height;
            int draw_width = width;
            unsigned char* bits = indexed_pixels;
            IndexedBitmapInfo256_004105a0_TailWip* info = bitmap_info;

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
                bits,
                info,
                1,
                0x00cc0020ul);
            last_x = draw_x;
            last_y = draw_y;
        }
    }
}

void RawIndexedBitmap_004105a0_TailWip::
    OtBlitRawIndexedBitmapTailB_004105a0_Wip(void* dc, int x, int y)
{
    OTWIN_RAW_INDEXED_HEADER_AND_PALETTE()

        {
            register int draw_y;
            register int draw_x;
            int draw_height;
            int draw_width;

            draw_height = height;
            draw_width = width;
            draw_y = y;
            draw_x = x;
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

void RawIndexedBitmap_004105a0_TailWip::
    OtBlitRawIndexedBitmapTailC_004105a0_Wip(void* dc, int x, int y)
{
    OTWIN_RAW_INDEXED_HEADER_AND_PALETTE()

        {
            register int draw_y = y;
            register int draw_x = x;
            register int draw_height = height;
            register int draw_width = width;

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

void RawIndexedBitmap_004105a0_TailWip::
    OtBlitRawIndexedBitmapTailD_004105a0_Wip(void* dc, int x, int y)
{
    OTWIN_RAW_INDEXED_HEADER_AND_PALETTE()

        {
            register int draw_y = y;
            register int draw_x = x;
            unsigned long raster_op = 0x00cc0020ul;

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
                raster_op);
            last_x = draw_x;
            last_y = draw_y;
        }
    }
}

void RawIndexedBitmap_004105a0_TailWip::
    OtBlitRawIndexedBitmapTailE_004105a0_Wip(void* dc, int x, int y)
{
    register int draw_y = y;
    register int draw_x = x;

    OTWIN_RAW_INDEXED_HEADER_AND_PALETTE()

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

void RawIndexedBitmap_004105a0_TailWip::
    OtBlitRawIndexedBitmapTailF_004105a0_Wip(void* dc, int x, int y)
{
    register int draw_y;
    register int draw_x;

    draw_y = y;
    draw_x = x;
    OTWIN_RAW_INDEXED_HEADER_AND_PALETTE()

        {
            unsigned long raster_op;

            raster_op = 0x00cc0020ul;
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
                raster_op);
            last_x = draw_x;
            last_y = draw_y;
        }
    }
}

void RawIndexedBitmap_004105a0_TailWip::
    OtBlitRawIndexedBitmapTailI_004105a0_Wip(void* dc, int x, int y)
{
    OTWIN_RAW_INDEXED_HEADER_AND_PALETTE()

        {
            register int draw_x;
            register int draw_y;

            draw_y = *(volatile int*)&y;
            draw_x = *(volatile int*)&x;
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

void RawIndexedBitmap_004105a0_TailWip::
    OtBlitRawIndexedBitmapTailJ_004105a0_Wip(void* dc, int x, int y)
{
    OTWIN_RAW_INDEXED_HEADER_AND_PALETTE()

        {
            register int draw_height;
            register int draw_width;
            register int draw_y;
            register int draw_x;

            draw_height = height;
            draw_width = width;
            draw_y = *(volatile int*)&y;
            draw_x = *(volatile int*)&x;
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

void RawIndexedBitmap_004105a0_TailWip::
    OtBlitRawIndexedBitmapTailK_004105a0_Wip(void* dc, int x, int y)
{
    OTWIN_RAW_INDEXED_HEADER_AND_PALETTE()

        {
            register int draw_height = height;
            register int draw_width = width;
            register int draw_y = y;
            register int draw_x = x;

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

#undef OTWIN_RAW_INDEXED_HEADER_AND_PALETTE

#pragma optimize("", on)
