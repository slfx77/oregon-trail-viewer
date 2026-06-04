// Default-disabled source-shape probe for OtCompositeSpriteIntoBuffer
// @ 0x00410a30.
//
// Enable with /DOTWIN_ENABLE_COMPOSITE_SPRITE_INTO_BUFFER_20260603_WIP.

#if defined(OTWIN_ENABLE_COMPOSITE_SPRITE_INTO_BUFFER_20260603_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct RawIndexedBitmap_00410a30_20260603 {
    unsigned long indexed_pixels_handle;
    unsigned char* indexed_pixels;
    unsigned long bitmap_info_handle;
    void* bitmap_info;
    int height;
    int width;
    int last_x;
    int last_y;
};

struct SpriteBlitter_00410a30_20260603 {
    unsigned long source_resource_handle;
    unsigned int unused_flags;
    unsigned char* volatile source_pixels;
    unsigned short source_frame;
    unsigned short source_columns_per_row;
    unsigned char transparent_index;
    unsigned char reserved_11;
    unsigned long bitmap_info_handle;
    void* bitmap_info;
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

    void OtCompositeSpriteIntoBuffer_00410a30_SourceWip(
        SpriteBlitter_00410a30_20260603* destination_region,
        unsigned char* destination_buffer,
        RawIndexedBitmap_00410a30_20260603* base_bitmap);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("y", off)

void SpriteBlitter_00410a30_20260603::
    OtCompositeSpriteIntoBuffer_00410a30_SourceWip(
        SpriteBlitter_00410a30_20260603* destination_region,
        unsigned char* destination_buffer,
        RawIndexedBitmap_00410a30_20260603* base_bitmap)
{
    int destination_left;
    int destination_top;
    int sprite_left;
    int sprite_top;
    unsigned int destination_width;
    unsigned short destination_height_word;
    unsigned int destination_height;
    unsigned int sprite_width;
    unsigned int sprite_height;
    int destination_stride;
    int destination_x_skip;
    int destination_y_skip;
    unsigned int copy_width;
    unsigned int copy_height;
    int source_stride;
    int destination_start_offset;
    unsigned char* destination_limit;
    int source_start_offset;
    int frame_offset;
    int row_offset;
    unsigned char transparent;
    unsigned char* source_cursor;
    unsigned char* destination_cursor;
    unsigned int column;

    if (source_pixels == 0) {
        goto composite_done;
    }
    if (destination_buffer == 0) {
        goto composite_done;
    }

    destination_left = destination_region->clip_x;
    if (base_bitmap->width <= destination_left) {
        goto composite_done;
    }

    destination_top = destination_region->clip_y;
    if (base_bitmap->height <= destination_top) {
        goto composite_done;
    }

    destination_width = destination_region->clip_width;
    if ((int)(destination_left + destination_width - 1) < 0) {
        goto composite_done;
    }

    destination_height_word = destination_region->clip_height;
    destination_height = destination_height_word;
    if ((int)(destination_top + destination_height - 1) < 0) {
        goto composite_done;
    }

    sprite_left = requested_x;
    sprite_width = source_width;
    if ((int)(sprite_left + sprite_width - 1) < destination_left) {
        goto composite_done;
    }
    if ((int)(destination_left + destination_width - 1) < sprite_left) {
        goto composite_done;
    }

    sprite_top = requested_y;
    sprite_height = source_height;
    if ((int)(sprite_height + sprite_top - 1) < destination_top) {
        goto composite_done;
    }
    if ((int)(destination_top + destination_height - 1) < sprite_top) {
        goto composite_done;
    }

    destination_stride = destination_width;
    if ((destination_region->clip_width & 3) != 0) {
        destination_stride = (destination_width - (destination_region->clip_width & 3)) + 4;
    }

    if (destination_left < sprite_left) {
        destination_x_skip = sprite_left - destination_left;
    } else {
        destination_x_skip = 0;
    }

    if (destination_top < sprite_top) {
        destination_y_skip = sprite_top - destination_top;
    } else {
        destination_y_skip = 0;
    }

    if (sprite_left < destination_left) {
        copy_width = (sprite_left - destination_left) + sprite_width;
        if (destination_width < copy_width) {
            copy_width = destination_width;
        }
    } else {
        copy_width = sprite_width;
        if (destination_width < sprite_width + destination_x_skip) {
            copy_width = destination_width - destination_x_skip;
        }
    }

    if (sprite_top < destination_top) {
        copy_height = (sprite_top - destination_top) + sprite_height;
        if (destination_height < copy_height) {
            copy_height = destination_height;
        }
    } else {
        copy_height = sprite_height;
        if (destination_height < sprite_height + destination_y_skip) {
            copy_height = destination_height - destination_y_skip;
        }
    }

    source_stride = source_width * source_columns_per_row;
    if ((source_width * source_columns_per_row & 3) != 0) {
        source_stride = (source_stride - (source_stride & 3)) + 4;
    }

    if (destination_top < sprite_top) {
        destination_height = (destination_top - sprite_top) + destination_height;
    }
    destination_start_offset = (destination_height - 1) * destination_stride + destination_x_skip;

    if (destination_top < sprite_top) {
        destination_height_word = destination_height_word - (short)destination_y_skip;
    }
    destination_limit =
        destination_buffer +
        (short)((destination_height_word - (short)copy_height) * (short)destination_stride);

    if (destination_top < sprite_top) {
        frame_offset = source_frame * source_width;
        row_offset = (sprite_height - 1) * source_stride;
    } else {
        row_offset = source_frame * source_width;
        frame_offset = ((sprite_top - destination_top) + sprite_height - 1) * source_stride;
    }
    source_start_offset = frame_offset + row_offset - 1;

    if (horizontal_flip == 1) {
        source_start_offset = source_start_offset + (source_width - copy_width);
        if (destination_left > sprite_left) {
            source_start_offset = source_start_offset + (sprite_left - destination_left);
        }
    } else {
        if (destination_left >= sprite_left) {
            source_start_offset = source_start_offset + (destination_left - sprite_left);
        }
    }

    transparent = transparent_index;
    if (horizontal_flip != 0) {
        goto composite_flipped;
    }

    source_cursor = source_pixels + source_start_offset + 1;
    destination_cursor = destination_buffer + destination_start_offset;
    column = 0;
    do {
        do {
            if (*source_cursor != transparent) {
                *destination_cursor = *source_cursor;
            }
            ++column;
            ++destination_cursor;
            ++source_cursor;
        } while (column < copy_width);
        destination_cursor -= column;
        source_cursor -= column;
        column = 0;
        source_cursor -= source_stride;
        destination_cursor -= destination_stride;
    } while (destination_limit <= destination_cursor);

composite_done:
    return;

composite_flipped:
    destination_cursor = destination_buffer + destination_start_offset;
    source_cursor = source_pixels + source_start_offset + copy_width;
    column = 0;
    do {
        do {
            if (*source_cursor != transparent) {
                *destination_cursor = *source_cursor;
            }
            ++column;
            ++destination_cursor;
            --source_cursor;
        } while (column < copy_width);
        destination_cursor -= column;
        column = 0;
        source_cursor += copy_width;
        source_cursor -= source_stride;
        destination_cursor -= destination_stride;
    } while (destination_limit <= destination_cursor);
    goto composite_done;
}

#pragma optimize("", on)

#endif
