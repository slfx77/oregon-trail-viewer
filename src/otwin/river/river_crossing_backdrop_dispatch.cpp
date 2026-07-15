// Focused semantic promotion for river-crossing backdrop phase dispatch.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct RiverCrossingBackdropSprite_00428480 {
    char reserved_00[0x0c];
    unsigned short frame;
    unsigned short frame_count;
    char reserved_10[0x0e];
    short active;
    char reserved_20[0x08];
    short x;
    short y;
    unsigned short width;
    unsigned short height;
};

struct RiverCrossingBackdropState_00428480 {
    char reserved_00[4];
    short phase;
    char reserved_06[0x9a];
    RiverCrossingBackdropSprite_00428480* foreground_layer;

    void OtRenderRiverCrossingBackdrop_00428480_RealCpp(void* owner);
};

struct RiverCrashBitmap_00428020_Product {
    char reserved_00[0x10];
    unsigned int width;
    unsigned int height;
};

struct RiverCrashState_00428020_Product {
    char reserved_00[0x8c];
    RiverCrashBitmap_00428020_Product* base_bitmap;
    char reserved_90[0x08];
    RiverCrossingBackdropSprite_00428480* primary;
    RiverCrossingBackdropSprite_00428480* aftermath;
    RiverCrossingBackdropSprite_00428480* debris;

    void OtAdvanceRiverCrashVariantA_Product_00428020(unsigned int tick);
    void OtAdvanceRiverCrashVariantB_Product_004281c0(unsigned int tick);
    void OtAdvanceRiverCrashVariantC_Product_00428370(unsigned int tick);
};

struct RiverCrashPreludeState_00427f40_Product {
    char reserved_00[0x9c];
    RiverCrossingBackdropSprite_00428480* source;
    RiverCrossingBackdropSprite_00428480* lead;
    RiverCrossingBackdropSprite_00428480* wake;
    RiverCrossingBackdropSprite_00428480* foam;
    RiverCrossingBackdropSprite_00428480* splash;

    void OtRiverCrashDialogPrelude_Product_00427f40(unsigned int tick);
};

struct RiverCounterOwner_00428180_Product {
    char reserved_00[0x98];
    RiverCrossingBackdropSprite_00428480* counters;

    void OtStepRiverCounterPairA_Product_00428180(unsigned int flags);
    void OtStepRiverCounterPairB_Product_004281a0(unsigned int flags);
};

struct RiverCrossingProgressState_004282e0 {
    void OtRiver_AdvanceCrossingProgress_004282e0_RealCpp(unsigned int tick);
};

struct RaftingDialogState_00428e10 {
    void OtPlayEmbeddedRaftCrashSoundAlt3_00428e10_RealCpp();
};
#pragma pack(pop)

extern "C" int g_waveAudioAvailable;

#pragma optimize("s", off)
#pragma optimize("t", on)

void RiverCrashPreludeState_00427f40_Product::
    OtRiverCrashDialogPrelude_Product_00427f40(unsigned int tick)
{
    if ((tick & 1) != 0) {
        return;
    }

    lead->x = (short)(lead->x - 2);
    if (wake->active == 0) {
        wake->active = 1;
        wake->x = source->x;
        wake->y = source->y;
        foam->active = 1;
        foam->x = source->x;
        foam->y = source->y;
        return;
    }

    --wake->y;
    ++foam->y;
    if (splash->active == 0) {
        splash->active = 1;
        splash->x = source->x;
        splash->y = source->y;
        return;
    }

    ++splash->x;
}

void RiverCounterOwner_00428180_Product::
    OtStepRiverCounterPairA_Product_00428180(unsigned int flags)
{
    if ((flags & 1) == 0) {
        counters->x = (short)(counters->x - 2);
        --counters->y;
    }
}

void RiverCounterOwner_00428180_Product::
    OtStepRiverCounterPairB_Product_004281a0(unsigned int flags)
{
    if ((flags & 1) == 0) {
        counters->x = (short)(counters->x - 2);
        --counters->y;
    }
}

void RiverCrashState_00428020_Product::
    OtAdvanceRiverCrashVariantA_Product_00428020(unsigned int tick)
{
    RiverCrossingBackdropSprite_00428480* sprite;

    if ((tick & 1) != 0) {
        return;
    }

    sprite = primary;
    if (sprite->active == 1) {
        if ((base_bitmap->height >> 1 <
                (unsigned int)(sprite->width >> 1) + (int)sprite->x) ||
            (base_bitmap->width >> 1 <
                (unsigned int)(sprite->height >> 1) + (int)sprite->y)) {
            sprite->x = (short)(sprite->x - 2);
            --sprite->y;
            return;
        }

        sprite->active = 0;
        aftermath->active = 1;
        aftermath->x = sprite->x;
        if (g_waveAudioAvailable != 0) {
            reinterpret_cast<RaftingDialogState_00428e10*>(this)->
                OtPlayEmbeddedRaftCrashSoundAlt3_00428e10_RealCpp();
            return;
        }
    } else if (aftermath->active == 1) {
        aftermath->x = (short)(aftermath->x - 2);
        --aftermath->y;
        if ((unsigned int)aftermath->frame >=
            (unsigned int)(aftermath->frame_count - 1)) {
            aftermath->active = 0;
            return;
        }
        ++aftermath->frame;
        return;
    } else if (debris->active == 0 && (tick & 3) == 0) {
        debris->active = 1;
        debris->x = aftermath->x;
        debris->y = aftermath->y;
    }
}

void RiverCrashState_00428020_Product::
    OtAdvanceRiverCrashVariantB_Product_004281c0(unsigned int tick)
{
    RiverCrossingBackdropSprite_00428480* sprite;

    if ((tick & 1) != 0) {
        return;
    }

    sprite = primary;
    if (sprite->active == 1) {
        if ((base_bitmap->height >> 1 <
                (unsigned int)(sprite->width >> 1) + (int)sprite->x) ||
            (base_bitmap->width >> 1 <
                (unsigned int)(sprite->height >> 1) + (int)sprite->y)) {
            sprite->x = (short)(sprite->x - 2);
            --sprite->y;
            return;
        }

        sprite->active = 0;
        aftermath->active = 1;
        aftermath->x = sprite->x;
        if (g_waveAudioAvailable != 0) {
            reinterpret_cast<RaftingDialogState_00428e10*>(this)->
                OtPlayEmbeddedRaftCrashSoundAlt3_00428e10_RealCpp();
            return;
        }
    } else if (aftermath->active == 1) {
        aftermath->active = 0;
        return;
    } else if (debris->active == 0 && (tick & 3) == 0) {
        debris->active = 1;
        debris->x = aftermath->x;
        debris->y = aftermath->y;
    }
}

void RiverCrashState_00428020_Product::
    OtAdvanceRiverCrashVariantC_Product_00428370(unsigned int tick)
{
    RiverCrossingBackdropSprite_00428480* sprite;

    if ((tick % 6) != 0) {
        return;
    }

    sprite = primary;
    if (sprite->active == 1) {
        sprite->x = (short)(sprite->x - 2);
        --sprite->y;
        if (sprite->frame >= 3) {
            sprite->active = 0;
            aftermath->active = 1;
            aftermath->x = sprite->x;
            return;
        }
        ++sprite->frame;
        return;
    }

    if (debris->active == 1) {
        return;
    }

    sprite = aftermath;
    if (sprite->frame >= 2) {
        if (sprite->active == 1) {
            sprite->active = 0;
            if (g_waveAudioAvailable != 0) {
                reinterpret_cast<RaftingDialogState_00428e10*>(this)->
                    OtPlayEmbeddedRaftCrashSoundAlt3_00428e10_RealCpp();
                return;
            }
        } else {
            debris->active = 1;
            debris->x = sprite->x;
            debris->y = sprite->y;
        }
        return;
    }

    ++sprite->frame;
}

void RiverCrossingBackdropState_00428480::OtRenderRiverCrossingBackdrop_00428480_RealCpp(
    void* owner)
{
    register RiverCrossingBackdropSprite_00428480* foreground = foreground_layer;

    if (foreground != 0 && foreground->active == 1) {
        reinterpret_cast<RiverCrashPreludeState_00427f40_Product*>(this)->
            OtRiverCrashDialogPrelude_Product_00427f40(
                (unsigned int)owner);
        return;
    }

    register short current_phase = phase;
    if (current_phase == 0 || current_phase == 1) {
        reinterpret_cast<RiverCrossingProgressState_004282e0*>(this)->
            OtRiver_AdvanceCrossingProgress_004282e0_RealCpp(
                (unsigned int)owner);
        return;
    }

    if (current_phase == 2 || current_phase == 3) {
        reinterpret_cast<RiverCrashState_00428020_Product*>(this)->
            OtAdvanceRiverCrashVariantC_Product_00428370(
                (unsigned int)owner);
        return;
    }

    if (current_phase == 4) {
        reinterpret_cast<RiverCounterOwner_00428180_Product*>(this)->
            OtStepRiverCounterPairB_Product_004281a0(
                (unsigned int)owner);
        return;
    }

    if (current_phase == 5) {
        reinterpret_cast<RiverCrashState_00428020_Product*>(this)->
            OtAdvanceRiverCrashVariantB_Product_004281c0(
                (unsigned int)owner);
        return;
    }

    if (current_phase == 6) {
        reinterpret_cast<RiverCounterOwner_00428180_Product*>(this)->
            OtStepRiverCounterPairA_Product_00428180(
                (unsigned int)owner);
        return;
    }

    reinterpret_cast<RiverCrashState_00428020_Product*>(this)->
        OtAdvanceRiverCrashVariantA_Product_00428020(
            (unsigned int)owner);
}

#pragma optimize("", on)
