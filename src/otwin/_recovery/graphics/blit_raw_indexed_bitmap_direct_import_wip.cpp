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

#pragma optimize("", on)
