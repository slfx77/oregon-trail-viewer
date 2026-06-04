// Default-disabled source-shape probes for OtExtractSpriteRegionToBuffer
// @ 0x00410840.
//
// Enable with /DOTWIN_ENABLE_EXTRACT_SPRITE_REGION_20260603_WIP.
// Extra ordered-temp probes require that macro plus
// /DOTWIN_ENABLE_EXTRACT_SPRITE_REGION_20260603_EXTRA_PROBES.

#if defined(OTWIN_ENABLE_EXTRACT_SPRITE_REGION_20260603_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct RawIndexedBitmap_00410840_20260603 {
    unsigned long indexed_pixels_handle;
    unsigned char* indexed_pixels;
    unsigned long bitmap_info_handle;
    void* bitmap_info;
    int height;
    int width;
    int last_x;
    int last_y;
};

struct SpriteBlitter_00410840_20260603 {
    unsigned long source_resource_handle;
    unsigned int unused_flags;
    unsigned char* source_pixels;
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

    void OtExtractSpriteRegionToBuffer_00410840_20260603_SourceWip(
        RawIndexedBitmap_00410840_20260603* source,
        unsigned char* scratch_buffer);

    void OtExtractSpriteRegionToBuffer_00410840_20260603_RegisterWip(
        RawIndexedBitmap_00410840_20260603* source,
        unsigned char* scratch_buffer);

    void OtExtractSpriteRegionToBuffer_00410840_20260603_PointerLoopWip(
        RawIndexedBitmap_00410840_20260603* source,
        unsigned char* scratch_buffer);

#if defined(OTWIN_ENABLE_EXTRACT_SPRITE_REGION_20260603_EXTRA_PROBES)
    void OtExtractSpriteRegionToBuffer_00410840_20260603_LiteralWip(
        RawIndexedBitmap_00410840_20260603* source,
        unsigned char* scratch_buffer);

    void OtExtractSpriteRegionToBuffer_00410840_20260603_OrderedWip(
        RawIndexedBitmap_00410840_20260603* source,
        unsigned char* scratch_buffer);
#endif
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("y", off)

void SpriteBlitter_00410840_20260603::
    OtExtractSpriteRegionToBuffer_00410840_20260603_SourceWip(
        RawIndexedBitmap_00410840_20260603* source,
        unsigned char* scratch_buffer)
{
    int source_stride;
    int clip_x_int;
    int clip_y_int;
    int clip_right;
    int clip_bottom;
    unsigned int width_as_int;
    unsigned int scratch_stride;
    unsigned char* scratch_last_row;
    unsigned char* source_row;
    unsigned int copied;
    unsigned int copy_width;

    if (scratch_buffer != 0) {
        source_stride = source->width;
        if ((source_stride & 3) != 0) {
            source_stride = (source_stride - (source_stride & 3)) + 4;
        }

        clip_x = requested_x;
        if (previous_x <= requested_x) {
            clip_x = previous_x;
        }

        clip_y = requested_y;
        if (previous_y <= requested_y) {
            clip_y = previous_y;
        }

        if (previous_x < requested_x) {
            clip_width = (unsigned short)((source_width - previous_x) + requested_x);
        } else {
            clip_width = (unsigned short)((source_width - requested_x) + previous_x);
        }

        if (previous_y < requested_y) {
            clip_height = (unsigned short)((source_height - previous_y) + requested_y);
        } else {
            clip_height = (unsigned short)((source_height - requested_y) + previous_y);
        }

        clip_x_int = clip_x;
        if (clip_x_int < source->width) {
            clip_y_int = clip_y;
            if (clip_y_int < source->height) {
                width_as_int = clip_width;
                clip_right = (clip_x_int + width_as_int) - 1;
                if (-1 < clip_right) {
                    clip_bottom = (clip_y_int + clip_height) - 1;
                    if (-1 < clip_bottom) {
                        if (source->width <= clip_right) {
                            clip_width = (unsigned short)source->width - clip_x;
                        }
                        if (source->height <= clip_bottom) {
                            clip_height = (unsigned short)source->height - clip_y;
                        }
                        if (clip_x < 0) {
                            clip_x = 0;
                            clip_width = (unsigned short)(clip_width + clip_x_int);
                        }
                        if (clip_y < 0) {
                            clip_y = 0;
                            clip_height = (unsigned short)(clip_height + clip_y_int);
                        }

                        width_as_int = clip_width;
                        if (width_as_int == 0) {
                            return;
                        }
                        if (clip_height == 0) {
                            return;
                        }

                        copy_width = width_as_int;
                        scratch_stride = copy_width;
                        if ((clip_width & 3) != 0) {
                            scratch_stride = (copy_width - (clip_width & 3)) + 4;
                        }

                        scratch_last_row =
                            scratch_buffer + ((unsigned int)clip_height - 1) * scratch_stride;
                        if (source->indexed_pixels == 0) {
                            return;
                        }

                        source_row =
                            source->indexed_pixels +
                            (((source->height - (int)clip_y) - (unsigned int)clip_height) *
                             source_stride) +
                            (int)clip_x;
                        do {
                            copied = 0;
                            do {
                                *scratch_buffer = *source_row;
                                ++scratch_buffer;
                                ++source_row;
                                ++copied;
                            } while (copied < copy_width);
                            source_row += source_stride - copy_width;
                            scratch_buffer += scratch_stride - copied;
                        } while (scratch_buffer <= scratch_last_row);
                        return;
                    }
                }
            }
        }

        clip_width = 0;
        clip_height = 0;
    }
}

void SpriteBlitter_00410840_20260603::
    OtExtractSpriteRegionToBuffer_00410840_20260603_RegisterWip(
        RawIndexedBitmap_00410840_20260603* source,
        unsigned char* scratch_buffer)
{
    register SpriteBlitter_00410840_20260603* sprite = this;
    register RawIndexedBitmap_00410840_20260603* bitmap = source;
    register unsigned char* scratch = scratch_buffer;
    int source_stride;
    int clip_x_int;
    int clip_y_int;
    int right_edge;
    int bottom_edge;
    unsigned int clip_width_full;
    unsigned int scratch_stride;
    unsigned char* scratch_last_row;
    unsigned char* source_row;
    unsigned int column;

    if (scratch != 0) {
        source_stride = bitmap->width;
        if ((source_stride & 3) != 0) {
            source_stride = (source_stride - (source_stride & 3)) + 4;
        }

        sprite->clip_x = sprite->requested_x;
        if (sprite->previous_x <= sprite->requested_x) {
            sprite->clip_x = sprite->previous_x;
        }

        sprite->clip_y = sprite->requested_y;
        if (sprite->previous_y <= sprite->requested_y) {
            sprite->clip_y = sprite->previous_y;
        }

        if (sprite->previous_x < sprite->requested_x) {
            sprite->clip_width =
                (unsigned short)((sprite->source_width - sprite->previous_x) +
                                 sprite->requested_x);
        } else {
            sprite->clip_width =
                (unsigned short)((sprite->source_width - sprite->requested_x) +
                                 sprite->previous_x);
        }

        if (sprite->previous_y < sprite->requested_y) {
            sprite->clip_height =
                (unsigned short)((sprite->source_height - sprite->previous_y) +
                                 sprite->requested_y);
        } else {
            sprite->clip_height =
                (unsigned short)((sprite->source_height - sprite->requested_y) +
                                 sprite->previous_y);
        }

        clip_x_int = sprite->clip_x;
        if (clip_x_int < bitmap->width) {
            clip_y_int = sprite->clip_y;
            if (clip_y_int < bitmap->height) {
                clip_width_full = sprite->clip_width;
                right_edge = clip_x_int + clip_width_full - 1;
                if (right_edge >= 0) {
                    bottom_edge = clip_y_int + sprite->clip_height - 1;
                    if (bottom_edge >= 0) {
                        if (bitmap->width <= right_edge) {
                            sprite->clip_width = (unsigned short)bitmap->width - sprite->clip_x;
                        }
                        if (bitmap->height <= bottom_edge) {
                            sprite->clip_height = (unsigned short)bitmap->height - sprite->clip_y;
                        }
                        if (sprite->clip_x < 0) {
                            sprite->clip_x = 0;
                            sprite->clip_width =
                                (unsigned short)(sprite->clip_width + clip_x_int);
                        }
                        if (sprite->clip_y < 0) {
                            sprite->clip_y = 0;
                            sprite->clip_height =
                                (unsigned short)(sprite->clip_height + clip_y_int);
                        }

                        clip_width_full = sprite->clip_width;
                        if (clip_width_full == 0 || sprite->clip_height == 0) {
                            return;
                        }

                        scratch_stride = clip_width_full;
                        if ((sprite->clip_width & 3) != 0) {
                            scratch_stride =
                                (clip_width_full - (sprite->clip_width & 3)) + 4;
                        }

                        scratch_last_row =
                            scratch + ((unsigned int)sprite->clip_height - 1) * scratch_stride;
                        if (bitmap->indexed_pixels == 0) {
                            return;
                        }

                        source_row =
                            bitmap->indexed_pixels +
                            (((bitmap->height - (int)sprite->clip_y) -
                              (unsigned int)sprite->clip_height) *
                             source_stride) +
                            (int)sprite->clip_x;
                        do {
                            column = 0;
                            do {
                                *scratch = *source_row;
                                ++scratch;
                                ++source_row;
                                ++column;
                            } while (column < clip_width_full);
                            scratch -= column;
                            source_row += source_stride - clip_width_full;
                            scratch += scratch_stride;
                        } while (scratch <= scratch_last_row);
                        return;
                    }
                }
            }
        }

        sprite->clip_width = 0;
        sprite->clip_height = 0;
    }
}

void SpriteBlitter_00410840_20260603::
    OtExtractSpriteRegionToBuffer_00410840_20260603_PointerLoopWip(
        RawIndexedBitmap_00410840_20260603* source,
        unsigned char* scratch_buffer)
{
    int source_stride;
    short work_x;
    short work_y;
    unsigned short work_width;
    unsigned short work_height;
    int left_edge;
    int top_edge;
    int right_edge;
    int bottom_edge;
    unsigned int copy_width;
    unsigned int scratch_stride;
    unsigned char* scratch_limit;
    unsigned char* source_pixel;
    unsigned int column;

    if (scratch_buffer == 0) {
        return;
    }

    source_stride = source->width;
    if ((source_stride & 3) != 0) {
        source_stride = (source_stride - (source_stride & 3)) + 4;
    }

    work_x = requested_x;
    if (previous_x <= requested_x) {
        work_x = previous_x;
    }
    clip_x = work_x;

    work_y = requested_y;
    if (previous_y <= requested_y) {
        work_y = previous_y;
    }
    clip_y = work_y;

    if (previous_x < requested_x) {
        work_width = (unsigned short)((source_width - previous_x) + requested_x);
    } else {
        work_width = (unsigned short)((source_width - requested_x) + previous_x);
    }
    clip_width = work_width;

    if (previous_y < requested_y) {
        work_height = (unsigned short)((source_height - previous_y) + requested_y);
    } else {
        work_height = (unsigned short)((source_height - requested_y) + previous_y);
    }
    clip_height = work_height;

    left_edge = work_x;
    top_edge = work_y;
    if (left_edge >= source->width || top_edge >= source->height) {
        clip_width = 0;
        clip_height = 0;
        return;
    }

    right_edge = ((int)(unsigned int)work_width + left_edge) - 1;
    if (right_edge < 0) {
        clip_width = 0;
        clip_height = 0;
        return;
    }

    bottom_edge = ((int)(unsigned int)work_height + top_edge) - 1;
    if (bottom_edge < 0) {
        clip_width = 0;
        clip_height = 0;
        return;
    }

    if (source->width <= right_edge) {
        clip_width = (unsigned short)source->width - work_x;
    }
    if (source->height <= bottom_edge) {
        clip_height = (unsigned short)source->height - work_y;
    }
    if (work_x < 0) {
        clip_x = 0;
        clip_width = (unsigned short)(clip_width + work_x);
    }
    if (work_y < 0) {
        clip_y = 0;
        clip_height = (unsigned short)(clip_height + work_y);
    }

    copy_width = clip_width;
    if (copy_width == 0) {
        return;
    }
    if (clip_height == 0) {
        return;
    }

    scratch_stride = copy_width;
    if ((clip_width & 3) != 0) {
        scratch_stride = (copy_width - (clip_width & 3)) + 4;
    }
    scratch_limit = scratch_buffer + ((unsigned int)clip_height - 1) * scratch_stride;
    if (source->indexed_pixels == 0) {
        return;
    }

    source_pixel =
        source->indexed_pixels +
        (((source->height - (int)clip_y) - (unsigned int)clip_height) * source_stride) +
        (int)clip_x;
    do {
        column = 0;
        do {
            *scratch_buffer = *source_pixel;
            ++scratch_buffer;
            ++source_pixel;
            ++column;
        } while (column < copy_width);
        scratch_buffer -= column;
        source_pixel += source_stride - copy_width;
        scratch_buffer += scratch_stride;
    } while (scratch_buffer <= scratch_limit);
}

#if defined(OTWIN_ENABLE_EXTRACT_SPRITE_REGION_20260603_EXTRA_PROBES)

void SpriteBlitter_00410840_20260603::
    OtExtractSpriteRegionToBuffer_00410840_20260603_LiteralWip(
        RawIndexedBitmap_00410840_20260603* source,
        unsigned char* scratch_buffer)
{
    int source_stride;
    int left_edge;
    int top_edge;
    unsigned short width_word;
    unsigned short height_word;
    int right_edge;
    int bottom_edge;
    short previous_x_value;
    short previous_y_value;
    unsigned int copy_width;
    short clipped_x;
    short clipped_y;
    unsigned int scratch_stride;
    unsigned char* scratch_limit;
    unsigned int column;
    unsigned char* source_pixel;

    if (scratch_buffer != 0) {
        source_stride = source->width;
        if ((source_stride & 3) != 0) {
            source_stride = (source_stride - (source_stride & 3)) + 4;
        }

        previous_x_value = previous_x;
        clipped_x = requested_x;
        if (previous_x_value <= requested_x) {
            clipped_x = previous_x_value;
        }

        previous_y_value = previous_y;
        clipped_y = requested_y;
        clip_x = clipped_x;
        if (previous_y_value <= requested_y) {
            clipped_y = previous_y_value;
        }
        clip_y = clipped_y;

        if (previous_x_value < requested_x) {
            previous_x_value =
                (short)((source_width - previous_x_value) + requested_x);
        } else {
            previous_x_value =
                (short)((source_width - requested_x) + previous_x_value);
        }
        clip_width = (unsigned short)previous_x_value;

        if (previous_y_value < requested_y) {
            previous_y_value =
                (short)((source_height - previous_y_value) + requested_y);
        } else {
            previous_y_value =
                (short)((source_height - requested_y) + previous_y_value);
        }
        clip_height = (unsigned short)previous_y_value;

        left_edge = clipped_x;
        if (left_edge < source->width) {
            top_edge = clipped_y;
            if (top_edge < source->height) {
                width_word = clip_width;
                right_edge = (int)(unsigned int)width_word + left_edge - 1;
                if (right_edge >= 0) {
                    height_word = clip_height;
                    bottom_edge = (int)(unsigned int)height_word + top_edge - 1;
                    if (bottom_edge >= 0) {
                        if (source->width <= right_edge) {
                            clip_width = (unsigned short)source->width - clipped_x;
                        }
                        if (source->height <= bottom_edge) {
                            clip_height = (unsigned short)source->height - clipped_y;
                        }
                        if (clipped_x < 0) {
                            clip_x = 0;
                            clip_width = (unsigned short)(clip_width + clipped_x);
                        }
                        if (clipped_y < 0) {
                            clip_y = 0;
                            clip_height = (unsigned short)(clip_height + clipped_y);
                        }

                        width_word = clip_width;
                        if (width_word == 0) {
                            return;
                        }
                        height_word = clip_height;
                        if (height_word == 0) {
                            return;
                        }

                        copy_width = width_word;
                        scratch_stride = copy_width;
                        if ((width_word & 3) != 0) {
                            scratch_stride =
                                (copy_width - (width_word & 3)) + 4;
                        }

                        scratch_limit =
                            scratch_buffer +
                            ((unsigned int)height_word - 1) * scratch_stride;
                        if (source->indexed_pixels == 0) {
                            return;
                        }

                        source_pixel =
                            source->indexed_pixels +
                            (((source->height - (int)clip_y) -
                              (unsigned int)height_word) *
                             source_stride) +
                            (int)clip_x;
                        column = 0;
                        do {
                            do {
                                *scratch_buffer = *source_pixel;
                                ++scratch_buffer;
                                ++source_pixel;
                                ++column;
                            } while (column < copy_width);
                            source_pixel += source_stride - copy_width;
                            column = 0;
                            scratch_buffer += scratch_stride - copy_width;
                        } while (scratch_buffer <= scratch_limit);
                        return;
                    }
                }
            }
        }

        clip_width = 0;
        clip_height = 0;
    }
}

void SpriteBlitter_00410840_20260603::
    OtExtractSpriteRegionToBuffer_00410840_20260603_OrderedWip(
        RawIndexedBitmap_00410840_20260603* source,
        unsigned char* scratch_buffer)
{
    int source_stride;
    int clip_x_int;
    int clip_y_int;
    int clip_right;
    int clip_bottom;
    unsigned int width_as_int;
    unsigned int scratch_stride;
    unsigned char* scratch_last_row;
    unsigned char* source_row;
    unsigned int copied;
    unsigned int copy_width;
    register short previous_x_value;
    register short previous_y_value;
    register short clipped_x;
    register short clipped_y;

    if (scratch_buffer != 0) {
        source_stride = source->width;
        if ((source_stride & 3) != 0) {
            source_stride = (source_stride - (source_stride & 3)) + 4;
        }

        previous_x_value = previous_x;
        clipped_x = requested_x;
        if (previous_x_value <= requested_x) {
            clipped_x = previous_x_value;
        }

        previous_y_value = previous_y;
        clipped_y = requested_y;
        clip_x = clipped_x;
        if (previous_y_value <= requested_y) {
            clipped_y = previous_y_value;
        }
        clip_y = clipped_y;

        if (previous_x_value < requested_x) {
            clip_width =
                (unsigned short)((source_width - previous_x_value) + requested_x);
        } else {
            clip_width =
                (unsigned short)((source_width - requested_x) + previous_x_value);
        }

        if (previous_y_value < requested_y) {
            clip_height =
                (unsigned short)((source_height - previous_y_value) + requested_y);
        } else {
            clip_height =
                (unsigned short)((source_height - requested_y) + previous_y_value);
        }

        clip_x_int = clipped_x;
        if (clip_x_int < source->width) {
            clip_y_int = clipped_y;
            if (clip_y_int < source->height) {
                width_as_int = clip_width;
                clip_right = (clip_x_int + width_as_int) - 1;
                if (-1 < clip_right) {
                    clip_bottom = (clip_y_int + clip_height) - 1;
                    if (-1 < clip_bottom) {
                        if (source->width <= clip_right) {
                            clip_width = (unsigned short)source->width - clipped_x;
                        }
                        if (source->height <= clip_bottom) {
                            clip_height = (unsigned short)source->height - clipped_y;
                        }
                        if (clipped_x < 0) {
                            clip_x = 0;
                            clip_width = (unsigned short)(clip_width + clipped_x);
                        }
                        if (clipped_y < 0) {
                            clip_y = 0;
                            clip_height = (unsigned short)(clip_height + clipped_y);
                        }

                        width_as_int = clip_width;
                        if (width_as_int == 0) {
                            return;
                        }
                        if (clip_height == 0) {
                            return;
                        }

                        copy_width = width_as_int;
                        scratch_stride = copy_width;
                        if ((clip_width & 3) != 0) {
                            scratch_stride = (copy_width - (clip_width & 3)) + 4;
                        }

                        scratch_last_row =
                            scratch_buffer + ((unsigned int)clip_height - 1) *
                            scratch_stride;
                        if (source->indexed_pixels == 0) {
                            return;
                        }

                        source_row =
                            source->indexed_pixels +
                            (((source->height - (int)clip_y) -
                              (unsigned int)clip_height) *
                             source_stride) +
                            (int)clip_x;
                        do {
                            copied = 0;
                            do {
                                *scratch_buffer = *source_row;
                                ++scratch_buffer;
                                ++source_row;
                                ++copied;
                            } while (copied < copy_width);
                            source_row += source_stride - copy_width;
                            scratch_buffer += scratch_stride - copied;
                        } while (scratch_buffer <= scratch_last_row);
                        return;
                    }
                }
            }
        }

        clip_width = 0;
        clip_height = 0;
    }
}

#endif

#pragma optimize("", on)

#endif
