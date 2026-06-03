// Direct-import WIP for OtBlitRawIndexedBitmap @ 0x004105a0.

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
struct BitmapInfoHeader_004105a0_DirectImport {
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

struct IndexedBitmapInfo256_004105a0_DirectImport {
    BitmapInfoHeader_004105a0_DirectImport bmiHeader;
    unsigned short palette_indexes[256];
};

struct RawIndexedBitmap_004105a0_DirectImport {
    unsigned long indexed_pixels_handle;
    unsigned char* indexed_pixels;
    unsigned long bitmap_info_handle;
    IndexedBitmapInfo256_004105a0_DirectImport* bitmap_info;
    int height;
    int width;
    int last_x;
    int last_y;

    void OtBlitRawIndexedBitmapDirectImportA_004105a0_RealCpp(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapDirectImportB_004105a0_RealCpp(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapDirectImportC_004105a0_RealCpp(
        void* dc,
        int x,
        int y);
#if defined(OTWIN_ENABLE_BLIT_RAW_INDEXED_BITMAP_20260602_PROBES)
    void OtBlitRawIndexedBitmapProbeL_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeM_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeN_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeO_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeP_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeQ_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeR_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeS_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeT_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeU_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeV_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeW_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeX_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeY_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeZ_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeAA_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeAB_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeAC_004105a0_20260602(
        void* dc,
        int x,
        int y);
    void OtBlitRawIndexedBitmapProbeAD_004105a0_20260602(
        void* dc,
        int x,
        int y);
#endif
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapDirectImportA_004105a0_RealCpp(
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

        StretchDIBits(
            dc,
            x,
            y,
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
        last_x = x;
        last_y = y;
    }
}

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapDirectImportB_004105a0_RealCpp(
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
            int draw_x = x;
            int draw_y = y;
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

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapDirectImportC_004105a0_RealCpp(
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
            register int draw_y = y;
            register int draw_x = x;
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

#if defined(OTWIN_ENABLE_BLIT_RAW_INDEXED_BITMAP_20260602_PROBES)

#define OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()                                \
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

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeL_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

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

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeM_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

        {
            register int draw_x;
            register int draw_y;

            StretchDIBits(
                dc,
                (draw_x = *(volatile int*)&x),
                (draw_y = *(volatile int*)&y),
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

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeN_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

        {
            register int draw_height;
            register int draw_width;
            register int draw_x;
            register int draw_y;

            draw_height = *(volatile int*)&height;
            draw_width = *(volatile int*)&width;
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

#pragma optimize("a", on)

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeO_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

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

#pragma optimize("a", off)

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeP_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

        {
            register int draw_x;
            register int draw_y;

            draw_x = *(volatile int*)&x;
            draw_y = *(volatile int*)&y;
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

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeQ_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

        {
            register int draw_x;
            register int draw_y;
            unsigned long raster_op;

            draw_y = *(volatile int*)&y;
            draw_x = *(volatile int*)&x;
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

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeR_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

        {
            register int draw_x;
            register int draw_y;
            unsigned long raster_op;

            raster_op = 0x00cc0020ul;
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
                raster_op);
            last_x = draw_x;
            last_y = draw_y;
        }
    }
}

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeS_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

        StretchDIBits(
            dc,
            *(volatile int*)&x,
            *(volatile int*)&y,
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
        last_x = x;
        last_y = y;
    }
}

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeT_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

        {
            int* x_pointer;
            int* y_pointer;
            register int draw_x;
            register int draw_y;

            y_pointer = &y;
            x_pointer = &x;
            draw_y = *y_pointer;
            draw_x = *x_pointer;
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

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeU_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

        {
            volatile int* x_pointer;
            volatile int* y_pointer;
            register int draw_x;
            register int draw_y;

            y_pointer = &y;
            x_pointer = &x;
            draw_y = *y_pointer;
            draw_x = *x_pointer;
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

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeV_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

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

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeW_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

        {
            register int draw_y;
            register int draw_x;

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

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeX_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

        {
            register int draw_y;
            register int draw_x;

            draw_x = *(volatile int*)&x;
            draw_y = *(volatile int*)&y;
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

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeY_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

        {
            register int draw_y;
            register int draw_x;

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
            last_x = x;
            last_y = y;
        }
    }
}

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeZ_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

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
            last_x = x;
            last_y = y;
        }
    }
}

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeAA_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

        {
            register int draw_width;
            register int draw_height;
            register int draw_y;
            register int draw_x;

            draw_width = width;
            draw_height = height;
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

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeAB_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

        {
            register int draw_height;
            register int draw_width;
            register int draw_x;
            register int draw_y;

            draw_height = height;
            draw_width = width;
            draw_x = *(volatile int*)&x;
            draw_y = *(volatile int*)&y;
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

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeAC_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

        {
            register int draw_width;
            register int draw_height;
            register int draw_x;
            register int draw_y;

            draw_width = width;
            draw_height = height;
            draw_x = *(volatile int*)&x;
            draw_y = *(volatile int*)&y;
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

void RawIndexedBitmap_004105a0_DirectImport::
    OtBlitRawIndexedBitmapProbeAD_004105a0_20260602(
        void* dc,
        int x,
        int y)
{
    OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE()

        {
            register int draw_height;
            register int draw_width;
            register int draw_y;
            register int draw_x;

            draw_y = *(volatile int*)&y;
            draw_x = *(volatile int*)&x;
            draw_height = height;
            draw_width = width;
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

#undef OTWIN_RAW_INDEXED_PROBE_HEADER_AND_PALETTE

#endif

#pragma optimize("", on)
