// Readable WIP replacements for river crash animation exact scaffolds.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct RiverCrashSprite_00428020_Wip {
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

struct RiverCrashBitmap_00428020_Wip {
    char reserved_00[0x10];
    unsigned int width;
    unsigned int height;
};

struct RiverCrashState_00428020_Wip {
    char reserved_00[0x8c];
    RiverCrashBitmap_00428020_Wip* base_bitmap;
    char reserved_90[0x08];
    RiverCrashSprite_00428020_Wip* primary;
    RiverCrashSprite_00428020_Wip* aftermath;
    RiverCrashSprite_00428020_Wip* debris;

    void OtPlayEmbeddedRaftCrashSoundDependency_00428020();
    void OtAdvanceRiverCrashVariantA_00028020_RawThiscallWip(unsigned int tick);
    void OtAdvanceRiverCrashVariantB_000281c0_RawThiscallWip(unsigned int tick);
    void OtAdvanceRiverCrashVariantC_00028370_RawThiscallWip(unsigned int tick);
};

struct RiverCrashPreludeState_00427f40_Wip {
    char reserved_00[0x9c];
    RiverCrashSprite_00428020_Wip* source;
    RiverCrashSprite_00428020_Wip* lead;
    RiverCrashSprite_00428020_Wip* wake;
    RiverCrashSprite_00428020_Wip* foam;
    RiverCrashSprite_00428020_Wip* splash;

    void OtRiverCrashDialogPrelude_00427f40_RealCpp(int tick);
};
#pragma pack(pop)

extern "C" int g_waveAudioAvailable;
extern "C" void __cdecl OtPlayEmbeddedRaftCrashSoundDependency_00428020(
    RiverCrashState_00428020_Wip* state);

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtPlayEmbeddedRaftCrashSoundDependency_00428020(
    RiverCrashState_00428020_Wip*)
{
}

void RiverCrashState_00428020_Wip::OtPlayEmbeddedRaftCrashSoundDependency_00428020()
{
}

void RiverCrashState_00428020_Wip::
    OtAdvanceRiverCrashVariantA_00028020_RawThiscallWip(unsigned int tick)
{
    short sprite_x_value;
    short* sprite_x;
    unsigned short sprite_width;
    register unsigned int frame_limit;
    register short frame_value;
    register short* frame;
    register short* debris_active;
    int primary_sprite;
    int aftermath_sprite;

    if ((tick & 1) == 0) {
        primary_sprite = *(int*)((char*)this + 0x98);
        if (*(short*)(primary_sprite + 0x1e) == 1) {
            sprite_width = *(unsigned short*)(primary_sprite + 0x2c);
            sprite_x = (short*)(primary_sprite + 0x28);
            sprite_x_value = *sprite_x;
            if ((*(unsigned int*)(*(int*)((char*)this + 0x8c) + 0x14) >> 1 <
                    (unsigned int)(sprite_width >> 1) + (int)sprite_x_value) ||
                (*(unsigned int*)(*(int*)((char*)this + 0x8c) + 0x10) >> 1 <
                    (unsigned int)(*(unsigned short*)(primary_sprite + 0x2e) >> 1) +
                        (int)*(short*)(primary_sprite + 0x2a))) {
                *sprite_x = (short)(sprite_x_value - 2);
                --*(short*)(*(int*)((char*)this + 0x98) + 0x2a);
                return;
            }
            *(short*)(primary_sprite + 0x1e) = 0;
            *(short*)(*(int*)((char*)this + 0x9c) + 0x1e) = 1;
            *(short*)(*(int*)((char*)this + 0x9c) + 0x28) =
                *(short*)(*(int*)((char*)this + 0x98) + 0x28);
            if (g_waveAudioAvailable != 0) {
                OtPlayEmbeddedRaftCrashSoundDependency_00428020();
                return;
            }
        } else {
            aftermath_sprite = *(int*)((char*)this + 0x9c);
            if (*(short*)(aftermath_sprite + 0x1e) == 1) {
                *(short*)(aftermath_sprite + 0x28) =
                    (short)(*(short*)(aftermath_sprite + 0x28) - 2);
                --*(short*)(*(int*)((char*)this + 0x9c) + 0x2a);
                aftermath_sprite = *(int*)((char*)this + 0x9c);
                frame_limit = *(unsigned short*)(aftermath_sprite + 0x0e);
                frame = (short*)(aftermath_sprite + 0x0c);
                frame_value = *frame;
                --frame_limit;
                if ((int)frame_limit <= (int)(unsigned short)frame_value) {
                    *(short*)(aftermath_sprite + 0x1e) = 0;
                    return;
                }
                ++frame_value;
                *frame = frame_value;
                return;
            }
            debris_active = (short*)(*(int*)((char*)this + 0xa0) + 0x1e);
            if (*debris_active == 0 && (tick & 3) == 0) {
                *debris_active = 1;
                *(short*)(*(int*)((char*)this + 0xa0) + 0x28) =
                    *(short*)(*(int*)((char*)this + 0x9c) + 0x28);
                *(short*)(*(int*)((char*)this + 0xa0) + 0x2a) =
                    *(short*)(*(int*)((char*)this + 0x9c) + 0x2a);
            }
        }
    }
}

void RiverCrashPreludeState_00427f40_Wip::
    OtRiverCrashDialogPrelude_00427f40_RealCpp(int tick)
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

void RiverCrashState_00428020_Wip::
    OtAdvanceRiverCrashVariantB_000281c0_RawThiscallWip(unsigned int tick)
{
    short* psVar3;
    short sVar1;
    unsigned short uVar2;
    int iVar2;

    if ((tick & 1) == 0) {
        iVar2 = *(int*)((char*)this + 0x98);
        if (*(short*)(iVar2 + 0x1e) == 1) {
            uVar2 = *(unsigned short*)(iVar2 + 0x2c);
            psVar3 = (short*)(iVar2 + 0x28);
            sVar1 = *psVar3;
            if ((*(unsigned int*)(*(int*)((char*)this + 0x8c) + 0x14) >> 1 <
                    (unsigned int)(uVar2 >> 1) + (int)sVar1) ||
                (*(unsigned int*)(*(int*)((char*)this + 0x8c) + 0x10) >> 1 <
                    (unsigned int)(*(unsigned short*)(iVar2 + 0x2e) >> 1) +
                        (int)*(short*)(iVar2 + 0x2a))) {
                *psVar3 = (short)(sVar1 - 2);
                psVar3 = (short*)(*(int*)((char*)this + 0x98) + 0x2a);
                --*psVar3;
                return;
            }
            *(short*)(iVar2 + 0x1e) = 0;
            *(short*)(*(int*)((char*)this + 0x9c) + 0x1e) = 1;
            *(short*)(*(int*)((char*)this + 0x9c) + 0x28) =
                *(short*)(*(int*)((char*)this + 0x98) + 0x28);
            if (g_waveAudioAvailable != 0) {
                OtPlayEmbeddedRaftCrashSoundDependency_00428020();
                return;
            }
        } else {
            psVar3 = (short*)(*(int*)((char*)this + 0x9c) + 0x1e);
            if (*psVar3 == 1) {
                *psVar3 = 0;
                return;
            }
            psVar3 = (short*)(*(int*)((char*)this + 0xa0) + 0x1e);
            if ((*psVar3 == 0) && ((tick & 3) == 0)) {
                *psVar3 = 1;
                *(short*)(*(int*)((char*)this + 0xa0) + 0x28) =
                    *(short*)(*(int*)((char*)this + 0x9c) + 0x28);
                *(short*)(*(int*)((char*)this + 0xa0) + 0x2a) =
                    *(short*)(*(int*)((char*)this + 0x9c) + 0x2a);
            }
        }
    }
}

void RiverCrashState_00428020_Wip::
    OtAdvanceRiverCrashVariantC_00028370_RawThiscallWip(unsigned int tick)
{
    register short frame_value;
    short* frame;
    int primary_sprite;
    register short debris_active;
    register short* debris_active_flag;

    if ((tick % 6) != 0) {
        return;
    }

    primary_sprite = *(int*)((char*)this + 0x98);
    if (*(short*)(primary_sprite + 0x1e) == 1) {
        *(short*)(primary_sprite + 0x28) =
            (short)(*(short*)(primary_sprite + 0x28) - 2);
        --*(short*)(*(int*)((char*)this + 0x98) + 0x2a);
        primary_sprite = *(int*)((char*)this + 0x98);
        frame = (short*)(primary_sprite + 0x0c);
        frame_value = *frame;
        if ((unsigned short)frame_value >= 3) {
            *(short*)(primary_sprite + 0x1e) = 0;
            *(short*)(*(int*)((char*)this + 0x9c) + 0x1e) = 1;
            *(short*)(*(int*)((char*)this + 0x9c) + 0x28) =
                *(short*)(*(int*)((char*)this + 0x98) + 0x28);
            return;
        }
        ++frame_value;
        *frame = frame_value;
        return;
    }

    debris_active_flag = (short*)(*(int*)((char*)this + 0xa0) + 0x1e);
    debris_active = *debris_active_flag;
    if (debris_active == 1) {
        return;
    }

    primary_sprite = *(int*)((char*)this + 0x9c);
    frame = (short*)(primary_sprite + 0x0c);
    frame_value = *frame;
    if ((unsigned short)frame_value >= 2) {
        if (*(short*)(primary_sprite + 0x1e) == 1) {
            *(short*)(primary_sprite + 0x1e) = 0;
            if (g_waveAudioAvailable != 0) {
                OtPlayEmbeddedRaftCrashSoundDependency_00428020();
                return;
            }
        } else if (debris_active == 0) {
            *debris_active_flag = 1;
            *(short*)(*(int*)((char*)this + 0xa0) + 0x28) =
                *(short*)(*(int*)((char*)this + 0x9c) + 0x28);
            *(short*)(*(int*)((char*)this + 0xa0) + 0x2a) =
                *(short*)(*(int*)((char*)this + 0x9c) + 0x2a);
            return;
        }
        return;
    }

    ++frame_value;
    *frame = frame_value;
}

static int OtRiverCrashPrimaryHasReachedCenter_00428020(
    RiverCrashState_00428020_Wip* state,
    RiverCrashSprite_00428020_Wip* sprite)
{
    if ((state->base_bitmap->height >> 1) <
        (unsigned int)((sprite->width >> 1) + sprite->x)) {
        return 0;
    }
    if ((state->base_bitmap->width >> 1) <
        (unsigned int)((sprite->height >> 1) + sprite->y)) {
        return 0;
    }
    return 1;
}

static void OtRiverCrashNudgePrimary_00428020(
    RiverCrashSprite_00428020_Wip* sprite)
{
    sprite->x = (short)(sprite->x - 2);
    sprite->y = (short)(sprite->y - 1);
}

static void OtRiverCrashSpawnDebris_00428020(
    RiverCrashState_00428020_Wip* state)
{
    state->debris->active = 1;
    state->debris->x = state->aftermath->x;
    state->debris->y = state->aftermath->y;
}

// Variant A moves the primary crash sprite to the bitmap center, plays impact
// audio, walks the aftermath frames, then optionally spawns trailing debris.
extern "C" void __cdecl OtAdvanceRiverCrashVariantA_00028020_Wip(
    RiverCrashState_00428020_Wip* state,
    unsigned int tick)
{
    RiverCrashSprite_00428020_Wip* sprite;

    if ((tick & 1) != 0) {
        return;
    }

    sprite = state->primary;
    if (sprite->active == 1) {
        if (!OtRiverCrashPrimaryHasReachedCenter_00428020(state, sprite)) {
            OtRiverCrashNudgePrimary_00428020(sprite);
            return;
        }

        sprite->active = 0;
        state->aftermath->active = 1;
        state->aftermath->x = sprite->x;
        if (g_waveAudioAvailable != 0) {
            OtPlayEmbeddedRaftCrashSoundDependency_00428020(state);
        }
        return;
    }

    sprite = state->aftermath;
    if (sprite->active == 1) {
        sprite->x = (short)(sprite->x - 2);
        sprite->y = (short)(sprite->y - 1);
        if (sprite->frame >= sprite->frame_count - 1) {
            sprite->active = 0;
            return;
        }
        ++sprite->frame;
        return;
    }

    if (state->debris->active == 0 && (tick & 3) == 0) {
        OtRiverCrashSpawnDebris_00428020(state);
    }
}

// Variant B shares the primary impact behavior, but clears the immediate
// aftermath sprite instead of animating it through a longer frame sequence.
extern "C" void __cdecl OtAdvanceRiverCrashVariantB_000281c0_Wip(
    RiverCrashState_00428020_Wip* state,
    unsigned int tick)
{
    RiverCrashSprite_00428020_Wip* sprite;

    if ((tick & 1) != 0) {
        return;
    }

    sprite = state->primary;
    if (sprite->active == 1) {
        if (!OtRiverCrashPrimaryHasReachedCenter_00428020(state, sprite)) {
            OtRiverCrashNudgePrimary_00428020(sprite);
            return;
        }

        sprite->active = 0;
        state->aftermath->active = 1;
        state->aftermath->x = sprite->x;
        if (g_waveAudioAvailable != 0) {
            OtPlayEmbeddedRaftCrashSoundDependency_00428020(state);
        }
        return;
    }

    if (state->aftermath->active == 1) {
        state->aftermath->active = 0;
        return;
    }

    if (state->debris->active == 0 && (tick & 3) == 0) {
        OtRiverCrashSpawnDebris_00428020(state);
    }
}

// Variant C advances only every sixth tick, drives a short primary animation,
// then either plays impact audio or spawns the trailing debris sprite.
extern "C" unsigned int __cdecl OtAdvanceRiverCrashVariantC_00028370_Wip(
    RiverCrashState_00428020_Wip* state,
    unsigned int tick)
{
    RiverCrashSprite_00428020_Wip* sprite;

    if (tick % 6 != 0) {
        return tick / 6;
    }

    sprite = state->primary;
    if (sprite->active == 1) {
        OtRiverCrashNudgePrimary_00428020(sprite);
        if (sprite->frame > 2) {
            sprite->active = 0;
            state->aftermath->active = 1;
            state->aftermath->x = sprite->x;
            return (unsigned int)state->aftermath;
        }
        ++sprite->frame;
        return sprite->frame;
    }

    if (state->debris->active != 1) {
        sprite = state->aftermath;
        if (sprite->frame < 2) {
            ++sprite->frame;
            return sprite->frame;
        }
        if (sprite->active == 1) {
            sprite->active = 0;
            if (g_waveAudioAvailable != 0) {
                OtPlayEmbeddedRaftCrashSoundDependency_00428020(state);
            }
        } else if (state->debris->active == 0) {
            OtRiverCrashSpawnDebris_00428020(state);
            return state->debris->x;
        }
    }

    return tick / 6;
}

#pragma optimize("", on)
