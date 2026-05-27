// WIP semantic recovery for trail travel overlay/render rows toward 80%.
//
// Enabled in the scaffold-drain WIP baseline so unfinished probe symbols can
// replace exact scaffolds while their byte shape is refined.

#if 1

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" unsigned int __cdecl strlen(const char* text);
#pragma intrinsic(strlen)

extern "C" int (__stdcall *PTR_FillRgn_00406760_wip)(
    void* dc,
    void* region,
    void* brush) = 0;
extern "C" int (__stdcall *PTR_DeleteObject_00406760_wip)(void* object) = 0;

extern "C" int (__stdcall *PTR_FillRect_0042af80_wip)(
    void* dc,
    const void* rect,
    void* brush) = 0;
extern "C" int (__stdcall *PTR_SetBkMode_0042af80_wip)(
    void* dc,
    int mode) = 0;
extern "C" unsigned long (__stdcall *PTR_SetTextColor_0042af80_wip)(
    void* dc,
    unsigned long color) = 0;
extern "C" void* (__stdcall *PTR_SelectObject_0042af80_wip)(
    void* dc,
    void* object) = 0;
extern "C" unsigned int (__stdcall *PTR_SetTextAlign_0042af80_wip)(
    void* dc,
    unsigned int flags) = 0;
extern "C" int (__stdcall *PTR_LoadStringA_0042af80_wip)(
    void* module,
    unsigned int resource_id,
    char* buffer,
    int buffer_length) = 0;
extern "C" int (__stdcall *PTR_TextOutA_0042af80_wip)(
    void* dc,
    int x,
    int y,
    const char* text,
    int text_length) = 0;

#pragma pack(push, 1)
struct JourneyState_00406400_wip {
    char reserved_000[0x50];
    short scene_index;
    char reserved_052[0x36];
    short travel_pace_units;
    char reserved_08a[0x0c];
    short trail_continue_days;
};

struct PositionedBitmap_00406400_wip {
    char reserved_000[0x28];

    int OtBlitWrappedPositionedBitmapDependency_00406400_wip(
        void* dc,
        int source_x,
        int source_y);
};

struct TrailTravelAnimation_00406400_wip {
    char reserved_000[0x14];
    unsigned int background_interval;
    char reserved_018[0x08];
    int background_frame_count;
    char reserved_024[0x30];
    int background_source_x;
    unsigned int foreground_interval;
    char reserved_05c[0x08];
    int foreground_frame_count;
    char reserved_068[0x30];
    int foreground_source_x;
    char reserved_09c[0x10];
    PositionedBitmap_00406400_wip travel_frames[5];
    char reserved_174[0xf0];
    int active_frame_index;

    unsigned int OtAnimateTrailTravelFramesAlt1_00406400_RealCpp(
        void* dc,
        unsigned int tick);
    unsigned int OtAnimateTrailTravelFramesAlt2_00406400_RealCpp(
        void* dc,
        unsigned int tick);
    unsigned int OtAnimateTrailTravelFramesAlt3_00406400_RealCpp(
        void* dc,
        unsigned int tick);
    void OtAnimateTrailTravelFramesAlt4_00406400_RealCpp(
        void* dc,
        unsigned int tick);
    void OtAnimateTrailTravelFramesAlt5_00406400_RealCpp(
        void* dc,
        unsigned int tick);
    void OtAnimateTrailTravelFramesAlt6_00406400_RealCpp(
        void* dc,
        unsigned int tick);
    void OtAnimateTrailTravelFramesAlt7_00406400_RealCpp(
        void* dc,
        unsigned int tick);
    void OtAnimateTrailTravelFramesAlt8_00406400_RealCpp(
        void* dc,
        unsigned int tick);
    void OtAnimateTrailTravelFramesAlt9_00406400_RealCpp(
        void* dc,
        unsigned int tick);
    void OtAnimateTrailTravelFramesAlt10_00406400_RealCpp(
        void* dc,
        unsigned int tick);
};

struct TrailEventOverlay_00406760_wip {
    char reserved_000[0x10];
    void* event_fill_region;
    char reserved_014[0x98];
    PositionedBitmap_00406400_wip travel_frames[5];
    char reserved_174[0x28];
    PositionedBitmap_00406400_wip scene_11_overlay;
    PositionedBitmap_00406400_wip scene_13_overlay;
    PositionedBitmap_00406400_wip scene_12_overlay;
    PositionedBitmap_00406400_wip stopped_overlay;
    PositionedBitmap_00406400_wip scene_20_overlay;
    int active_frame_index;

    void* OtCreateTrailGroundBrushDependency_00406760_wip(void* dc);
    void OtRenderTrailEventOverlayFrameAlt1_00406760_RealCpp(
        void* dc,
        int event_overlay);
    void OtRenderTrailEventOverlayFrameAlt2_00406760_RealCpp(
        void* dc,
        int event_overlay);
    void OtRenderTrailEventOverlayFrameAlt3_00406760_RealCpp(
        void* dc,
        int event_overlay);
};

struct TrailSceneCaptionRect_0042af80_wip {
    int left;
    int top;
    int right;
    int bottom;
};

struct TrailSceneCaptionState_0042af80_wip {
    char reserved_000[0x790];
    int caption_left_base;
    char reserved_794[0x24];
    int text_left;
    int reserved_7bc;
    int text_right;
    int caption_top_base;
    char reserved_7c8[0x1d0];
    int caption_right_base;

    void OtDrawTrailSceneCaptionAlt1_0042af80_RealCpp(void* dc);
    void OtDrawTrailSceneCaptionAlt2_0042af80_RealCpp(void* dc);
    void OtDrawTrailSceneCaptionAlt3_0042af80_RealCpp(void* dc);
};
#pragma pack(pop)

extern "C" JourneyState_00406400_wip* g_journeyState_00406400_wip = 0;
extern "C" short g_activeTrailEventScene_00406760_wip = 0;
extern "C" void* g_resourceModule_0042af80_wip = 0;
extern "C" void* g_captionBrush_0042af80_wip = 0;
extern "C" void* g_captionFont_0042af80_wip = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

unsigned int TrailTravelAnimation_00406400_wip::
    OtAnimateTrailTravelFramesAlt1_00406400_RealCpp(
        void* dc,
        unsigned int tick)
{
    register TrailTravelAnimation_00406400_wip* overlay = this;
    register unsigned int frame_tick = tick;
    int pace = g_journeyState_00406400_wip->travel_pace_units / 5;

    if ((frame_tick & 3) == 0) {
        int frame_index = overlay->active_frame_index + 1;
        overlay->active_frame_index = frame_index;
        overlay->active_frame_index = frame_index % 5;
    }

    overlay->travel_frames[overlay->active_frame_index]
        .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);

    if (pace < 1) {
        overlay->foreground_interval = 4;
    } else {
        overlay->foreground_interval = 4 / pace + 1;
    }

    if ((frame_tick % overlay->foreground_interval) == 0) {
        int source_x = 1;
        if (overlay->foreground_source_x != 0) {
            source_x = overlay->foreground_source_x;
        }

        reinterpret_cast<PositionedBitmap_00406400_wip*>(
            reinterpret_cast<char*>(overlay) + 0x6c)
            ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
                dc,
                source_x,
                0);

        source_x = overlay->foreground_source_x - 2;
        overlay->foreground_source_x = source_x;
        if (source_x < 0) {
            overlay->foreground_source_x = overlay->foreground_frame_count - 2;
        }
    }

    if (pace < 1) {
        overlay->background_interval = 10;
    } else {
        overlay->background_interval = 10 / pace + 1;
    }

    unsigned int quotient = frame_tick / overlay->background_interval;
    if ((frame_tick % overlay->background_interval) == 0) {
        reinterpret_cast<PositionedBitmap_00406400_wip*>(
            reinterpret_cast<char*>(overlay) + 0x28)
            ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
                dc,
                overlay->background_source_x,
                0);

        quotient = overlay->background_source_x - 1;
        overlay->background_source_x = quotient;
        if (static_cast<int>(quotient) < 0) {
            quotient = overlay->background_frame_count - 1;
            overlay->background_source_x = quotient;
        }
    }

    return quotient;
}

unsigned int TrailTravelAnimation_00406400_wip::
    OtAnimateTrailTravelFramesAlt2_00406400_RealCpp(
        void* dc,
        unsigned int tick)
{
    register TrailTravelAnimation_00406400_wip* overlay = this;
    int pace = g_journeyState_00406400_wip->travel_pace_units / 5;

    if ((tick & 3) == 0) {
        int frame_index = overlay->active_frame_index + 1;
        overlay->active_frame_index = frame_index;
        overlay->active_frame_index = frame_index % 5;
    }

    overlay->travel_frames[overlay->active_frame_index]
        .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);

    unsigned int* foreground_interval = &overlay->foreground_interval;
    if (pace > 0) {
        *foreground_interval = 4 / pace + 1;
    } else {
        *foreground_interval = 4;
    }

    if ((tick % *foreground_interval) == 0) {
        int current_source_x = overlay->foreground_source_x;
        int source_x = 1;
        if (current_source_x != 0) {
            source_x = current_source_x;
        }

        reinterpret_cast<PositionedBitmap_00406400_wip*>(
            reinterpret_cast<char*>(overlay) + 0x6c)
            ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
                dc,
                source_x,
                0);

        source_x = overlay->foreground_source_x - 2;
        overlay->foreground_source_x = source_x;
        if (source_x < 0) {
            overlay->foreground_source_x = overlay->foreground_frame_count - 2;
        }
    }

    unsigned int* background_interval = &overlay->background_interval;
    if (pace > 0) {
        *background_interval = 10 / pace + 1;
    } else {
        *background_interval = 10;
    }

    unsigned int quotient = tick / *background_interval;
    if ((tick % *background_interval) == 0) {
        reinterpret_cast<PositionedBitmap_00406400_wip*>(
            reinterpret_cast<char*>(overlay) + 0x28)
            ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
                dc,
                overlay->background_source_x,
                0);

        quotient = overlay->background_source_x - 1;
        overlay->background_source_x = quotient;
        if (static_cast<int>(quotient) < 0) {
            quotient = overlay->background_frame_count - 1;
            overlay->background_source_x = quotient;
        }
    }

    return quotient;
}

unsigned int TrailTravelAnimation_00406400_wip::
    OtAnimateTrailTravelFramesAlt3_00406400_RealCpp(
        void* dc,
        unsigned int tick)
{
    TrailTravelAnimation_00406400_wip* overlay = this;
    int pace = g_journeyState_00406400_wip->travel_pace_units / 5;

    if ((tick & 3) == 0) {
        int frame_index = overlay->active_frame_index + 1;
        overlay->active_frame_index = frame_index;
        overlay->active_frame_index = frame_index % 5;
    }

    overlay->travel_frames[overlay->active_frame_index]
        .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);

    unsigned int* foreground_interval = &overlay->foreground_interval;
    if (pace > 0) {
        *foreground_interval = 4 / pace + 1;
    } else {
        *foreground_interval = 4;
    }

    if ((tick % *foreground_interval) == 0) {
        int current_source_x = overlay->foreground_source_x;
        int source_x = 1;
        if (current_source_x != 0) {
            source_x = current_source_x;
        }

        reinterpret_cast<PositionedBitmap_00406400_wip*>(
            reinterpret_cast<char*>(overlay) + 0x6c)
            ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
                dc,
                source_x,
                0);

        source_x = overlay->foreground_source_x - 2;
        overlay->foreground_source_x = source_x;
        if (source_x < 0) {
            overlay->foreground_source_x = overlay->foreground_frame_count - 2;
        }
    }

    unsigned int* background_interval = &overlay->background_interval;
    if (pace > 0) {
        *background_interval = 10 / pace + 1;
    } else {
        *background_interval = 10;
    }

    unsigned int quotient = tick / *background_interval;
    if ((tick % *background_interval) == 0) {
        reinterpret_cast<PositionedBitmap_00406400_wip*>(
            reinterpret_cast<char*>(overlay) + 0x28)
            ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
                dc,
                overlay->background_source_x,
                0);

        quotient = overlay->background_source_x - 1;
        overlay->background_source_x = quotient;
        if (static_cast<int>(quotient) < 0) {
            quotient = overlay->background_frame_count - 1;
            overlay->background_source_x = quotient;
        }
    }

    return quotient;
}

void TrailTravelAnimation_00406400_wip::
    OtAnimateTrailTravelFramesAlt4_00406400_RealCpp(
        void* dc,
        unsigned int tick)
{
    TrailTravelAnimation_00406400_wip* overlay = this;
    int pace = g_journeyState_00406400_wip->travel_pace_units / 5;

    if ((tick & 3) == 0) {
        int frame_index = overlay->active_frame_index + 1;
        overlay->active_frame_index = frame_index;
        overlay->active_frame_index = frame_index % 5;
    }

    overlay->travel_frames[overlay->active_frame_index]
        .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);

    unsigned int* foreground_interval = &overlay->foreground_interval;
    if (pace > 0) {
        *foreground_interval = 4 / pace + 1;
    } else {
        *foreground_interval = 4;
    }

    if ((tick % *foreground_interval) == 0) {
        int current_source_x = overlay->foreground_source_x;
        int source_x = 1;
        if (current_source_x != 0) {
            source_x = current_source_x;
        }

        reinterpret_cast<PositionedBitmap_00406400_wip*>(
            reinterpret_cast<char*>(overlay) + 0x6c)
            ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
                dc,
                source_x,
                0);

        source_x = overlay->foreground_source_x - 2;
        overlay->foreground_source_x = source_x;
        if (source_x < 0) {
            overlay->foreground_source_x = overlay->foreground_frame_count - 2;
        }
    }

    unsigned int* background_interval = &overlay->background_interval;
    if (pace > 0) {
        *background_interval = 10 / pace + 1;
    } else {
        *background_interval = 10;
    }

    if ((tick % *background_interval) == 0) {
        reinterpret_cast<PositionedBitmap_00406400_wip*>(
            reinterpret_cast<char*>(overlay) + 0x28)
            ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
                dc,
                overlay->background_source_x,
                0);

        int source_x = overlay->background_source_x - 1;
        overlay->background_source_x = source_x;
        if (source_x < 0) {
            overlay->background_source_x = overlay->background_frame_count - 1;
        }
    }
}

void TrailTravelAnimation_00406400_wip::
    OtAnimateTrailTravelFramesAlt5_00406400_RealCpp(
        void* dc,
        unsigned int tick)
{
    TrailTravelAnimation_00406400_wip* overlay = this;
    int pace = g_journeyState_00406400_wip->travel_pace_units / 5;

    if ((tick & 3) == 0) {
        int frame_index = overlay->active_frame_index + 1;
        overlay->active_frame_index = frame_index;
        overlay->active_frame_index = frame_index % 5;
    }

    overlay->travel_frames[overlay->active_frame_index]
        .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);

    unsigned int* foreground_interval = &overlay->foreground_interval;
    if (pace > 0) {
        *foreground_interval = 4 / pace + 1;
    } else {
        *foreground_interval = 4;
    }

    if ((tick % *foreground_interval) == 0) {
        register int current_source_x = overlay->foreground_source_x;
        int source_x = 1;
        PositionedBitmap_00406400_wip* foreground_frame =
            reinterpret_cast<PositionedBitmap_00406400_wip*>(
                reinterpret_cast<char*>(overlay) + 0x6c);

        if (current_source_x != 0) {
            source_x = current_source_x;
        }

        foreground_frame->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
            dc,
            source_x,
            0);

        source_x = overlay->foreground_source_x - 2;
        overlay->foreground_source_x = source_x;
        if (source_x < 0) {
            overlay->foreground_source_x = overlay->foreground_frame_count - 2;
        }
    }

    unsigned int* background_interval = &overlay->background_interval;
    if (pace > 0) {
        *background_interval = 10 / pace + 1;
    } else {
        *background_interval = 10;
    }

    if ((tick % *background_interval) == 0) {
        reinterpret_cast<PositionedBitmap_00406400_wip*>(
            reinterpret_cast<char*>(overlay) + 0x28)
            ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
                dc,
                overlay->background_source_x,
                0);

        int source_x = overlay->background_source_x - 1;
        overlay->background_source_x = source_x;
        if (source_x < 0) {
            overlay->background_source_x = overlay->background_frame_count - 1;
        }
    }
}

void TrailTravelAnimation_00406400_wip::
    OtAnimateTrailTravelFramesAlt6_00406400_RealCpp(
        void* dc,
        unsigned int tick)
{
    register TrailTravelAnimation_00406400_wip* overlay = this;
    int pace = g_journeyState_00406400_wip->travel_pace_units / 5;

    if ((tick & 3) == 0) {
        int frame_index = overlay->active_frame_index + 1;
        overlay->active_frame_index = frame_index;
        overlay->active_frame_index = frame_index % 5;
    }

    overlay->travel_frames[overlay->active_frame_index]
        .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);

    unsigned int* foreground_interval = &overlay->foreground_interval;
    if (pace > 0) {
        *foreground_interval = 4 / pace + 1;
    } else {
        *foreground_interval = 4;
    }

    if ((tick % *foreground_interval) == 0) {
        register int source_x = 1;
        int current_source_x = overlay->foreground_source_x;
        PositionedBitmap_00406400_wip* foreground_frame =
            reinterpret_cast<PositionedBitmap_00406400_wip*>(
                reinterpret_cast<char*>(overlay) + 0x6c);

        if (current_source_x != 0) {
            source_x = current_source_x;
        }

        foreground_frame->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
            dc,
            source_x,
            0);

        source_x = overlay->foreground_source_x - 2;
        overlay->foreground_source_x = source_x;
        if (source_x < 0) {
            overlay->foreground_source_x = overlay->foreground_frame_count - 2;
        }
    }

    unsigned int* background_interval = &overlay->background_interval;
    if (pace > 0) {
        *background_interval = 10 / pace + 1;
    } else {
        *background_interval = 10;
    }

    if ((tick % *background_interval) == 0) {
        PositionedBitmap_00406400_wip* background_frame =
            reinterpret_cast<PositionedBitmap_00406400_wip*>(
                reinterpret_cast<char*>(overlay) + 0x28);
        background_frame->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
            dc,
            overlay->background_source_x,
            0);

        int source_x = overlay->background_source_x - 1;
        overlay->background_source_x = source_x;
        if (source_x < 0) {
            overlay->background_source_x = overlay->background_frame_count - 1;
        }
    }
}

void TrailTravelAnimation_00406400_wip::
    OtAnimateTrailTravelFramesAlt7_00406400_RealCpp(
        void* dc,
        unsigned int tick)
{
    TrailTravelAnimation_00406400_wip* overlay = this;
    int pace = g_journeyState_00406400_wip->travel_pace_units / 5;

    if ((tick & 3) == 0) {
        int frame_index = overlay->active_frame_index + 1;
        overlay->active_frame_index = frame_index;
        overlay->active_frame_index = frame_index % 5;
    }

    overlay->travel_frames[overlay->active_frame_index]
        .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);

    unsigned int* foreground_interval = &overlay->foreground_interval;
    if (pace > 0) {
        *foreground_interval = 4 / pace + 1;
    } else {
        *foreground_interval = 4;
    }

    if ((tick % *foreground_interval) == 0) {
        register int current_source_x = overlay->foreground_source_x;
        register int source_x = 1;

        if (current_source_x != 0) {
            source_x = current_source_x;
        }

        PositionedBitmap_00406400_wip* foreground_frame =
            reinterpret_cast<PositionedBitmap_00406400_wip*>(
                reinterpret_cast<char*>(overlay) + 0x6c);
        foreground_frame->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
            dc,
            source_x,
            0);

        source_x = overlay->foreground_source_x - 2;
        overlay->foreground_source_x = source_x;
        if (source_x < 0) {
            overlay->foreground_source_x = overlay->foreground_frame_count - 2;
        }
    }

    unsigned int* background_interval = &overlay->background_interval;
    if (pace > 0) {
        *background_interval = 10 / pace + 1;
    } else {
        *background_interval = 10;
    }

    if ((tick % *background_interval) == 0) {
        reinterpret_cast<PositionedBitmap_00406400_wip*>(
            reinterpret_cast<char*>(overlay) + 0x28)
            ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
                dc,
                overlay->background_source_x,
                0);

        int source_x = overlay->background_source_x - 1;
        overlay->background_source_x = source_x;
        if (source_x < 0) {
            overlay->background_source_x = overlay->background_frame_count - 1;
        }
    }
}

void TrailTravelAnimation_00406400_wip::
    OtAnimateTrailTravelFramesAlt8_00406400_RealCpp(
        void* dc,
        unsigned int tick)
{
    register TrailTravelAnimation_00406400_wip* overlay = this;
    int pace = g_journeyState_00406400_wip->travel_pace_units / 5;

    if ((tick & 3) == 0) {
        int frame_index = overlay->active_frame_index + 1;
        overlay->active_frame_index = frame_index;
        overlay->active_frame_index = frame_index % 5;
    }

    overlay->travel_frames[overlay->active_frame_index]
        .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);

    unsigned int* foreground_interval = &overlay->foreground_interval;
    if (pace > 0) {
        *foreground_interval = 4 / pace + 1;
    } else {
        *foreground_interval = 4;
    }

    if ((tick % *foreground_interval) == 0) {
        int current_source_x = overlay->foreground_source_x;
        register int source_x = 1;

        if (current_source_x != 0) {
            source_x = current_source_x;
        }

        PositionedBitmap_00406400_wip* foreground_frame =
            reinterpret_cast<PositionedBitmap_00406400_wip*>(
                reinterpret_cast<char*>(overlay) + 0x6c);
        foreground_frame->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
            dc,
            source_x,
            0);

        source_x = overlay->foreground_source_x - 2;
        overlay->foreground_source_x = source_x;
        if (source_x < 0) {
            overlay->foreground_source_x = overlay->foreground_frame_count - 2;
        }
    }

    unsigned int* background_interval = &overlay->background_interval;
    if (pace > 0) {
        *background_interval = 10 / pace + 1;
    } else {
        *background_interval = 10;
    }

    if ((tick % *background_interval) == 0) {
        reinterpret_cast<PositionedBitmap_00406400_wip*>(
            reinterpret_cast<char*>(overlay) + 0x28)
            ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
                dc,
                overlay->background_source_x,
                0);

        int source_x = overlay->background_source_x - 1;
        overlay->background_source_x = source_x;
        if (source_x < 0) {
            overlay->background_source_x = overlay->background_frame_count - 1;
        }
    }
}

void TrailTravelAnimation_00406400_wip::
    OtAnimateTrailTravelFramesAlt9_00406400_RealCpp(
        void* dc,
        unsigned int tick)
{
    TrailTravelAnimation_00406400_wip* overlay = this;
    int pace = g_journeyState_00406400_wip->travel_pace_units / 5;

    if ((tick & 3) == 0) {
        int frame_index = overlay->active_frame_index + 1;
        overlay->active_frame_index = frame_index;
        overlay->active_frame_index = frame_index % 5;
    }

    overlay->travel_frames[overlay->active_frame_index]
        .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);

    unsigned int* foreground_interval = &overlay->foreground_interval;
    if (pace > 0) {
        *foreground_interval = 4 / pace + 1;
    } else {
        *foreground_interval = 4;
    }

    if ((tick % *foreground_interval) == 0) {
        int source_x = 1;
        int current_source_x = overlay->foreground_source_x;
        if (current_source_x != 0) {
            source_x = current_source_x;
        }

        reinterpret_cast<PositionedBitmap_00406400_wip*>(
            reinterpret_cast<char*>(overlay) + 0x6c)
            ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
                dc,
                source_x,
                0);

        source_x = overlay->foreground_source_x - 2;
        overlay->foreground_source_x = source_x;
        if (source_x < 0) {
            overlay->foreground_source_x = overlay->foreground_frame_count - 2;
        }
    }

    unsigned int* background_interval = &overlay->background_interval;
    if (pace > 0) {
        *background_interval = 10 / pace + 1;
    } else {
        *background_interval = 10;
    }

    if ((tick % *background_interval) == 0) {
        reinterpret_cast<PositionedBitmap_00406400_wip*>(
            reinterpret_cast<char*>(overlay) + 0x28)
            ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
                dc,
                overlay->background_source_x,
                0);

        int source_x = overlay->background_source_x - 1;
        overlay->background_source_x = source_x;
        if (source_x < 0) {
            overlay->background_source_x = overlay->background_frame_count - 1;
        }
    }
}

void TrailTravelAnimation_00406400_wip::
    OtAnimateTrailTravelFramesAlt10_00406400_RealCpp(
        void* dc,
        unsigned int tick)
{
    TrailTravelAnimation_00406400_wip* overlay = this;
    int pace = g_journeyState_00406400_wip->travel_pace_units / 5;

    if ((tick & 3) == 0) {
        int frame_index = overlay->active_frame_index + 1;
        overlay->active_frame_index = frame_index;
        overlay->active_frame_index = frame_index % 5;
    }

    overlay->travel_frames[overlay->active_frame_index]
        .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);

    unsigned int* foreground_interval = &overlay->foreground_interval;
    if (pace > 0) {
        *foreground_interval = 4 / pace + 1;
    } else {
        *foreground_interval = 4;
    }

    if ((tick % *foreground_interval) == 0) {
        int source_x;
        int current_source_x = overlay->foreground_source_x;
        source_x = 1;
        if (current_source_x != 0) {
            source_x = current_source_x;
        }

        reinterpret_cast<PositionedBitmap_00406400_wip*>(
            reinterpret_cast<char*>(overlay) + 0x6c)
            ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
                dc,
                source_x,
                0);

        source_x = overlay->foreground_source_x - 2;
        overlay->foreground_source_x = source_x;
        if (source_x < 0) {
            overlay->foreground_source_x = overlay->foreground_frame_count - 2;
        }
    }

    unsigned int* background_interval = &overlay->background_interval;
    if (pace > 0) {
        *background_interval = 10 / pace + 1;
    } else {
        *background_interval = 10;
    }

    if ((tick % *background_interval) == 0) {
        reinterpret_cast<PositionedBitmap_00406400_wip*>(
            reinterpret_cast<char*>(overlay) + 0x28)
            ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
                dc,
                overlay->background_source_x,
                0);

        int source_x = overlay->background_source_x - 1;
        overlay->background_source_x = source_x;
        if (source_x < 0) {
            overlay->background_source_x = overlay->background_frame_count - 1;
        }
    }
}

void TrailEventOverlay_00406760_wip::
    OtRenderTrailEventOverlayFrameAlt1_00406760_RealCpp(
        void* dc,
        int)
{
    register TrailEventOverlay_00406760_wip* overlay = this;

    switch (g_activeTrailEventScene_00406760_wip) {
    case 0x11:
        overlay->scene_11_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    case 0x12:
        overlay->scene_12_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    case 0x13:
        overlay->scene_13_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    case 0x17:
        overlay->stopped_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    case 0x19:
    case 0x1f:
    {
        void* brush = overlay->OtCreateTrailGroundBrushDependency_00406760_wip(dc);
        PTR_FillRgn_00406760_wip(dc, overlay->event_fill_region, brush);
        PTR_DeleteObject_00406760_wip(brush);
        return;
    }
    case 0x20:
        overlay->scene_20_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    }

    if (g_journeyState_00406400_wip->trail_continue_days < 1) {
        overlay->stopped_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    }

    overlay->travel_frames[overlay->active_frame_index]
        .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
}

void TrailEventOverlay_00406760_wip::
    OtRenderTrailEventOverlayFrameAlt2_00406760_RealCpp(
        void* dc,
        int)
{
    register TrailEventOverlay_00406760_wip* overlay = this;

    switch (g_activeTrailEventScene_00406760_wip) {
    case 0x11:
        overlay->scene_11_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    case 0x12:
        overlay->scene_12_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    case 0x13:
        overlay->scene_13_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    case 0x17:
        overlay->stopped_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    case 0x19:
    case 0x1f:
    {
        register void* brush =
            overlay->OtCreateTrailGroundBrushDependency_00406760_wip(dc);
        PTR_FillRgn_00406760_wip(dc, overlay->event_fill_region, brush);
        PTR_DeleteObject_00406760_wip(brush);
        return;
    }
    case 0x20:
        overlay->scene_20_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    }

    if (g_journeyState_00406400_wip->trail_continue_days <= 0) {
        overlay->stopped_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    }

    overlay->travel_frames[overlay->active_frame_index]
        .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
}

void TrailSceneCaptionState_0042af80_wip::
    OtDrawTrailSceneCaptionAlt1_0042af80_RealCpp(void* dc)
{
    register void* device_context = dc;
    TrailSceneCaptionState_0042af80_wip* state = this;
    void* old_font;
    TrailSceneCaptionRect_0042af80_wip caption_rect;
    char caption_text[40];

    reinterpret_cast<PositionedBitmap_00406400_wip*>(
        reinterpret_cast<char*>(state) +
        0x7a0 +
        (static_cast<int>(g_journeyState_00406400_wip->scene_index) * 5 * 8))
        ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
            device_context,
            0,
            0);

    caption_rect.left = state->caption_left_base + 3;
    caption_rect.right = state->caption_right_base - 15;
    caption_rect.top = state->caption_top_base + 5;
    caption_rect.bottom = caption_rect.top + 0x16;
    PTR_FillRect_0042af80_wip(
        device_context,
        &caption_rect,
        g_captionBrush_0042af80_wip);

    int (__stdcall *set_bk_mode)(void*, int) = PTR_SetBkMode_0042af80_wip;
    set_bk_mode(device_context, 1);
    PTR_SetTextColor_0042af80_wip(device_context, 0);
    old_font = PTR_SelectObject_0042af80_wip(
        device_context,
        g_captionFont_0042af80_wip);
    unsigned int old_align = PTR_SetTextAlign_0042af80_wip(device_context, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(caption_text);
    for (int i = 0; i < 10; ++i) {
        clear[i] = 0;
    }

    PTR_LoadStringA_0042af80_wip(
        g_resourceModule_0042af80_wip,
        static_cast<unsigned int>(
            static_cast<int>(g_journeyState_00406400_wip->scene_index) + 0x70),
        caption_text,
        0x27);

    PTR_TextOutA_0042af80_wip(
        device_context,
        state->text_left + ((state->text_right - state->text_left) / 2),
        state->caption_top_base + 5,
        caption_text,
        strlen(caption_text));

    PTR_SetTextAlign_0042af80_wip(device_context, old_align);
    PTR_SelectObject_0042af80_wip(device_context, old_font);
}

void TrailSceneCaptionState_0042af80_wip::
    OtDrawTrailSceneCaptionAlt2_0042af80_RealCpp(void* dc)
{
    register void* device_context = dc;
    TrailSceneCaptionState_0042af80_wip* state = this;
    void* old_font;
    TrailSceneCaptionRect_0042af80_wip caption_rect;
    char caption_text[40];

    reinterpret_cast<PositionedBitmap_00406400_wip*>(
        reinterpret_cast<char*>(state) +
        0x7a0 +
        (static_cast<int>(g_journeyState_00406400_wip->scene_index) * 5 * 8))
        ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
            device_context,
            0,
            0);

    caption_rect.left = state->caption_left_base + 3;
    caption_rect.right = state->caption_right_base - 15;
    caption_rect.top = state->caption_top_base + 5;
    caption_rect.bottom = caption_rect.top + 0x16;
    PTR_FillRect_0042af80_wip(
        device_context,
        &caption_rect,
        g_captionBrush_0042af80_wip);

    int (__stdcall *set_bk_mode)(void*, int) = PTR_SetBkMode_0042af80_wip;
    set_bk_mode(device_context, 1);
    PTR_SetTextColor_0042af80_wip(device_context, 0);
    old_font = PTR_SelectObject_0042af80_wip(
        device_context,
        g_captionFont_0042af80_wip);
    register unsigned int old_align =
        PTR_SetTextAlign_0042af80_wip(device_context, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(caption_text);
    for (int i = 0; i < 10; ++i) {
        clear[i] = 0;
    }

    int buffer_length = 0x27;
    unsigned int resource_id =
        static_cast<unsigned int>(
            static_cast<int>(g_journeyState_00406400_wip->scene_index) + 0x70);
    PTR_LoadStringA_0042af80_wip(
        g_resourceModule_0042af80_wip,
        resource_id,
        caption_text,
        buffer_length);

    PTR_TextOutA_0042af80_wip(
        device_context,
        state->text_left + ((state->text_right - state->text_left) / 2),
        state->caption_top_base + 5,
        caption_text,
        strlen(caption_text));

    PTR_SetTextAlign_0042af80_wip(device_context, old_align);
    PTR_SelectObject_0042af80_wip(device_context, old_font);
}

void TrailSceneCaptionState_0042af80_wip::
    OtDrawTrailSceneCaptionAlt3_0042af80_RealCpp(void* dc)
{
    register void* device_context = dc;
    register TrailSceneCaptionState_0042af80_wip* state = this;
    void* old_font;
    TrailSceneCaptionRect_0042af80_wip caption_rect;
    char caption_text[40];

    reinterpret_cast<PositionedBitmap_00406400_wip*>(
        reinterpret_cast<char*>(state) +
        0x7a0 +
        (static_cast<int>(g_journeyState_00406400_wip->scene_index) * 5 * 8))
        ->OtBlitWrappedPositionedBitmapDependency_00406400_wip(
            device_context,
            0,
            0);

    caption_rect.left = state->caption_left_base + 3;
    caption_rect.right = state->caption_right_base - 15;
    caption_rect.top = state->caption_top_base + 5;
    caption_rect.bottom = caption_rect.top + 0x16;
    PTR_FillRect_0042af80_wip(
        device_context,
        &caption_rect,
        g_captionBrush_0042af80_wip);

    int (__stdcall *set_bk_mode)(void*, int) = PTR_SetBkMode_0042af80_wip;
    set_bk_mode(device_context, 1);
    PTR_SetTextColor_0042af80_wip(device_context, 0);
    old_font = PTR_SelectObject_0042af80_wip(
        device_context,
        g_captionFont_0042af80_wip);
    register unsigned int old_align =
        PTR_SetTextAlign_0042af80_wip(device_context, 6);

    unsigned long* clear = reinterpret_cast<unsigned long*>(caption_text);
    for (int i = 0; i < 10; ++i) {
        clear[i] = 0;
    }

    int buffer_length = 0x27;
    unsigned int resource_id =
        static_cast<unsigned int>(
            static_cast<int>(g_journeyState_00406400_wip->scene_index) + 0x70);
    PTR_LoadStringA_0042af80_wip(
        g_resourceModule_0042af80_wip,
        resource_id,
        caption_text,
        buffer_length);

    PTR_TextOutA_0042af80_wip(
        device_context,
        state->text_left + ((state->text_right - state->text_left) / 2),
        state->caption_top_base + 5,
        caption_text,
        strlen(caption_text));

    PTR_SetTextAlign_0042af80_wip(device_context, old_align);
    PTR_SelectObject_0042af80_wip(device_context, old_font);
}

void TrailEventOverlay_00406760_wip::
    OtRenderTrailEventOverlayFrameAlt3_00406760_RealCpp(
        void* dc,
        int)
{
    register TrailEventOverlay_00406760_wip* overlay = this;

    switch (g_activeTrailEventScene_00406760_wip) {
    case 0x11:
        overlay->scene_11_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    case 0x12:
        overlay->scene_12_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    case 0x13:
        overlay->scene_13_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    case 0x17:
        overlay->stopped_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    case 0x19:
    case 0x1f:
    {
        register void* brush =
            overlay->OtCreateTrailGroundBrushDependency_00406760_wip(dc);
        PTR_FillRgn_00406760_wip(dc, overlay->event_fill_region, brush);
        PTR_DeleteObject_00406760_wip(brush);
        return;
    }
    case 0x20:
        overlay->scene_20_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    }

    if (g_journeyState_00406400_wip->trail_continue_days <= 0) {
        overlay->stopped_overlay
            .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
        return;
    }

    overlay->travel_frames[overlay->active_frame_index]
        .OtBlitWrappedPositionedBitmapDependency_00406400_wip(dc, 0, 0);
}

int PositionedBitmap_00406400_wip::
    OtBlitWrappedPositionedBitmapDependency_00406400_wip(void*, int, int)
{
    return 0;
}

void* TrailEventOverlay_00406760_wip::
    OtCreateTrailGroundBrushDependency_00406760_wip(void*)
{
    return 0;
}

#pragma optimize("", on)

#endif
