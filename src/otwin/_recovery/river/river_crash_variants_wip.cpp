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
