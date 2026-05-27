// Tail-scheduling WIP for OtBlitSpriteBuffer @ 0x004106e0.
//
// These isolated candidates keep the known-good bounds/header body and vary
// only the final StretchDIBits argument setup.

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
struct BitmapInfoHeader_004106e0_TailWip {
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

struct IndexedBitmapInfo256_004106e0_TailWip {
    BitmapInfoHeader_004106e0_TailWip bmiHeader;
    unsigned short palette_indexes[256];
};

struct RawIndexedBitmap_004106e0_TailWip {
    unsigned long indexed_pixels_handle;
    unsigned char* indexed_pixels;
    unsigned long bitmap_info_handle;
    IndexedBitmapInfo256_004106e0_TailWip* bitmap_info;
    int height;
    int width;
    int last_x;
    int last_y;
};

struct SpriteBlitter_004106e0_TailWip {
    void* source_resource_handle;
    unsigned long unused_flags;
    unsigned char* source_pixels;
    unsigned short source_frame;
    unsigned short source_columns_per_row;
    unsigned char transparent_index;
    unsigned char reserved_11;
    void* bitmap_info_handle;
    IndexedBitmapInfo256_004106e0_TailWip* bitmap_info;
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

    void OtBlitSpriteBufferTailA_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailB_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailC_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailD_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailE_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailF_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailG_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailH_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailI_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailJ_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailK_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailL_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailM_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailN_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailO_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailP_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailQ_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailR_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailS_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailT_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailU_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
    void OtBlitSpriteBufferTailV_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer);
};
#pragma pack(pop)

extern "C" void __fastcall OtBlitSpriteBufferFastA_004106e0_Wip(
    SpriteBlitter_004106e0_TailWip* sprite,
    void* unused_edx,
    void* dc,
    RawIndexedBitmap_004106e0_TailWip* base_bitmap,
    const void* sprite_buffer);
extern "C" void __fastcall OtBlitSpriteBufferFastB_004106e0_Wip(
    SpriteBlitter_004106e0_TailWip* sprite,
    void* unused_edx,
    void* dc,
    RawIndexedBitmap_004106e0_TailWip* base_bitmap,
    const void* sprite_buffer);

#define OTWIN_SPRITE_BLIT_BODY_PREFIX()                                             \
    if (sprite_buffer != 0 && bitmap_info != 0) {                                   \
        if (clip_x < base_bitmap->width &&                                          \
            clip_y < base_bitmap->height &&                                         \
            (clip_x + clip_width - 1) >= 0 &&                                       \
            (clip_y + clip_height - 1) >= 0) {                                      \
            previous_x = requested_x;                                               \
            previous_y = requested_y;                                               \
            bitmap_info->bmiHeader.width = clip_width;                              \
            bitmap_info->bmiHeader.height = clip_height;                            \
            bitmap_info->bmiHeader.size_image = clip_width * clip_height;

#define OTWIN_SPRITE_BLIT_BODY_SUFFIX()                                             \
        }                                                                           \
    }

#pragma optimize("s", off)
#pragma optimize("t", on)

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailA_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailB_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            {
                register int draw_width;
                register int draw_height;

                draw_width = clip_width;
                draw_height = clip_height;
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailC_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            {
                int draw_width;
                int draw_height;

                draw_width = clip_width;
                draw_height = clip_height;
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailD_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            {
                int dest_x;
                int dest_y;

                dest_y = base_bitmap->last_y + clip_y;
                dest_x = base_bitmap->last_x + clip_x;
                StretchDIBits(
                    dc,
                    dest_x,
                    dest_y,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

#pragma optimize("a", on)
void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailE_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}
#pragma optimize("a", off)

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailF_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            StretchDIBits(
                dc,
                clip_x + base_bitmap->last_x,
                clip_y + base_bitmap->last_y,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailG_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            StretchDIBits(
                dc,
                base_bitmap->last_x + clip_x,
                clip_y + base_bitmap->last_y,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailH_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            StretchDIBits(
                dc,
                clip_x + base_bitmap->last_x,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailI_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            StretchDIBits(
                dc,
                ((int)clip_x) + base_bitmap->last_x,
                ((int)clip_y) + base_bitmap->last_y,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailJ_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            StretchDIBits(
                dc,
                base_bitmap->last_x + ((int)clip_x),
                ((int)clip_y) + base_bitmap->last_y,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailK_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            StretchDIBits(
                dc,
                ((int)clip_x) + base_bitmap->last_x,
                ((int)clip_y) + base_bitmap->last_y,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailL_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            StretchDIBits(
                dc,
                ((int)clip_x) + base_bitmap->last_x,
                ((int)clip_y) + base_bitmap->last_y,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailM_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            StretchDIBits(
                dc,
                ((int)clip_x) + base_bitmap->last_x,
                ((int)clip_y) + base_bitmap->last_y,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailN_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            StretchDIBits(
                dc,
                ((int)clip_x) + base_bitmap->last_x,
                ((int)clip_y) + base_bitmap->last_y,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailO_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            StretchDIBits(
                dc,
                base_bitmap->last_x + ((int)clip_x),
                ((int)clip_y) + base_bitmap->last_y,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailP_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            StretchDIBits(
                dc,
                ((int)clip_x) + base_bitmap->last_x,
                ((int)clip_y) + base_bitmap->last_y,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailQ_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            StretchDIBits(
                dc,
                base_bitmap->last_x + ((int)clip_x),
                ((int)clip_y) + base_bitmap->last_y,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailR_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            StretchDIBits(
                dc,
                ((int)clip_x) + base_bitmap->last_x,
                ((int)clip_y) + base_bitmap->last_y,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailS_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            StretchDIBits(
                dc,
                base_bitmap->last_x + ((int)clip_x),
                ((int)clip_y) + base_bitmap->last_y,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailT_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            StretchDIBits(
                dc,
                ((int)clip_x) + base_bitmap->last_x,
                ((int)clip_y) + base_bitmap->last_y,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailU_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            StretchDIBits(
                dc,
                base_bitmap->last_x + ((int)clip_x),
                ((int)clip_y) + base_bitmap->last_y,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

void SpriteBlitter_004106e0_TailWip::
    OtBlitSpriteBufferTailV_004106e0_Wip(
        void* dc,
        RawIndexedBitmap_004106e0_TailWip* base_bitmap,
        const void* sprite_buffer)
{
    OTWIN_SPRITE_BLIT_BODY_PREFIX()

            StretchDIBits(
                dc,
                ((int)clip_x) + base_bitmap->last_x,
                ((int)clip_y) + base_bitmap->last_y,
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

    OTWIN_SPRITE_BLIT_BODY_SUFFIX()
}

extern "C" void __fastcall OtBlitSpriteBufferFastA_004106e0_Wip(
    SpriteBlitter_004106e0_TailWip* sprite,
    void*,
    void* dc,
    RawIndexedBitmap_004106e0_TailWip* base_bitmap,
    const void* sprite_buffer)
{
    if (sprite_buffer != 0 && sprite->bitmap_info != 0) {
        if (sprite->clip_x < base_bitmap->width &&
            sprite->clip_y < base_bitmap->height &&
            (sprite->clip_x + sprite->clip_width - 1) >= 0 &&
            (sprite->clip_y + sprite->clip_height - 1) >= 0) {
            sprite->previous_x = sprite->requested_x;
            sprite->previous_y = sprite->requested_y;
            sprite->bitmap_info->bmiHeader.width = sprite->clip_width;
            sprite->bitmap_info->bmiHeader.height = sprite->clip_height;
            sprite->bitmap_info->bmiHeader.size_image =
                sprite->clip_width * sprite->clip_height;

            StretchDIBits(
                dc,
                base_bitmap->last_x + sprite->clip_x,
                base_bitmap->last_y + sprite->clip_y,
                sprite->clip_width,
                sprite->clip_height,
                0,
                0,
                sprite->clip_width,
                sprite->clip_height,
                sprite_buffer,
                sprite->bitmap_info,
                1,
                0x00cc0020ul);
        }
    }
}

extern "C" void __fastcall OtBlitSpriteBufferFastB_004106e0_Wip(
    SpriteBlitter_004106e0_TailWip* sprite,
    void*,
    void* dc,
    RawIndexedBitmap_004106e0_TailWip* base_bitmap,
    const void* sprite_buffer)
{
    register SpriteBlitter_004106e0_TailWip* blitter = sprite;

    if (sprite_buffer != 0 && blitter->bitmap_info != 0) {
        if (blitter->clip_x < base_bitmap->width &&
            blitter->clip_y < base_bitmap->height &&
            (blitter->clip_x + blitter->clip_width - 1) >= 0 &&
            (blitter->clip_y + blitter->clip_height - 1) >= 0) {
            blitter->previous_x = blitter->requested_x;
            blitter->previous_y = blitter->requested_y;
            blitter->bitmap_info->bmiHeader.width = blitter->clip_width;
            blitter->bitmap_info->bmiHeader.height = blitter->clip_height;
            blitter->bitmap_info->bmiHeader.size_image =
                blitter->clip_width * blitter->clip_height;

            StretchDIBits(
                dc,
                base_bitmap->last_x + blitter->clip_x,
                base_bitmap->last_y + blitter->clip_y,
                blitter->clip_width,
                blitter->clip_height,
                0,
                0,
                blitter->clip_width,
                blitter->clip_height,
                sprite_buffer,
                blitter->bitmap_info,
                1,
                0x00cc0020ul);
        }
    }
}

#pragma optimize("", on)

#undef OTWIN_SPRITE_BLIT_BODY_PREFIX
#undef OTWIN_SPRITE_BLIT_BODY_SUFFIX
