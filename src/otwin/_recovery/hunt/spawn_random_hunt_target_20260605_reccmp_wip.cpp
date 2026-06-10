// 2026-06-05 reccmp-guided semantic recovery probe for
// OtSpawnRandomHuntTarget @ 0x004129d0.
//
// Default-disabled while this row is still owned by the shared root WIP
// manifest symbol.

#ifndef OTWIN_ENABLE_SPAWN_RANDOM_HUNT_TARGET_20260605_RECCMP_WIP
#define OTWIN_ENABLE_SPAWN_RANDOM_HUNT_TARGET_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_SPAWN_RANDOM_HUNT_TARGET_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef unsigned long DWORD;
typedef DWORD (__stdcall *TimeGetTimeProc_004129d0_20260605)();

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);
extern "C" TimeGetTimeProc_004129d0_20260605
    PTR_timeGetTime_004129d0_20260605 = 0;

#pragma pack(push, 1)
struct HuntSprite_004129d0_20260605 {
    DWORD last_tick;
    DWORD tick_interval;
    void* source_pixels;
    short current_frame;
    short frame_count;
    short transparent_index;
    char reserved_012[0x08];
    short horizontal_flip;
    short target_type;
    short state;
    char reserved_020[0x08];
    short x;
    short y;
    short width;
    short height;
    char reserved_030[0x04];
    short fall_remove_y;
    short draw_order_key;

    void OtResetSpriteBlitterBitmapInfoDependency_004129d0_20260605();
};

struct HuntRuntimeState_004129d0_20260605 {
    char reserved_000[0x38];
    void* target_pixels[8];
    void* projectile_resource;
    void* projectile_pixels;
    int target_types[4];
    int hunt_scene_flip;
    int projectile_slope;
    int projectile_intercept;
    DWORD last_spawn_tick;
    char reserved_080[0xfc];
    HuntSprite_004129d0_20260605* sprite_slots[20];

    void OtSpawnRandomHuntTarget_000129d0_20260605_ReccmpP1();
    int OtRollHuntTargetSpawnChanceDependency_004129d0_20260605(
        int target_type);
    int OtAllocateOrderedHuntSpriteSlotDependency_004129d0_20260605(
        int draw_order_key);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void HuntSprite_004129d0_20260605::
    OtResetSpriteBlitterBitmapInfoDependency_004129d0_20260605()
{
}

int HuntRuntimeState_004129d0_20260605::
    OtRollHuntTargetSpawnChanceDependency_004129d0_20260605(int)
{
    return 0;
}

int HuntRuntimeState_004129d0_20260605::
    OtAllocateOrderedHuntSpriteSlotDependency_004129d0_20260605(int)
{
    return -1;
}

void HuntRuntimeState_004129d0_20260605::
    OtSpawnRandomHuntTarget_000129d0_20260605_ReccmpP1()
{
    int side_variant;
    int selected_slot;
    int left_height[10];
    int right_height[10];
    int left_width[10];
    int right_width[10];
    int frame_count[10];
    int tick_interval[10];
    register HuntRuntimeState_004129d0_20260605* state;
    register int target_type;
    register int y;
    int slot;
    register HuntSprite_004129d0_20260605* sprite;
    DWORD now;

    state = this;

    left_width[0] = 0x25;
    left_width[1] = 0x27;
    left_width[2] = 0x27;
    left_width[3] = 0x3a;
    left_width[5] = 0x34;
    left_width[6] = 0x3a;
    left_width[7] = 0x34;
    left_width[4] = 0x38;
    left_width[8] = 0x21;
    left_height[2] = 0x25;
    left_height[3] = 0x26;
    left_height[0] = 0x17;
    left_width[9] = 0x19;
    left_height[4] = 0x2f;
    left_height[6] = 0x32;
    left_height[8] = 0x26;
    left_height[1] = 0x13;
    left_height[5] = 0x2b;
    right_width[1] = 0x24;
    right_width[0] = 0x20;
    right_width[3] = 0x34;
    left_height[7] = 0x1a;
    left_height[9] = 0x1e;
    right_width[5] = 0x30;
    right_height[7] = 0x16;
    right_width[6] = 0x36;
    right_width[7] = 0x2c;
    right_height[2] = 0x25;
    right_width[8] = 0x1c;
    right_height[0] = 0x14;
    right_height[1] = 0x12;
    right_height[2] = 0x25;
    right_height[3] = 0x22;
    frame_count[0] = 5;
    right_width[9] = 0x16;
    frame_count[1] = 5;
    right_height[4] = 0x2a;
    right_height[5] = 0x28;
    right_height[6] = 0x2f;
    right_height[8] = 0x20;
    right_height[9] = 0x1a;
    frame_count[2] = 6;
    frame_count[3] = 9;
    frame_count[4] = 9;
    frame_count[6] = 9;
    frame_count[5] = 8;
    frame_count[7] = 0x0a;
    tick_interval[0] = 0x4b;
    tick_interval[3] = 0xc8;
    tick_interval[4] = 0x96;
    tick_interval[5] = 0x55;
    tick_interval[6] = 0xaf;
    tick_interval[7] = 0x7d;
    frame_count[8] = 0x0c;
    frame_count[9] = 0x0c;
    tick_interval[1] = 0x5a;
    tick_interval[2] = 0x5a;
    tick_interval[9] = 0x50;
    tick_interval[8] = 0x5a;

    selected_slot = OtRandomBelow_RealCpp(4);
    target_type = state->target_types[selected_slot];
    side_variant = OtRandomBelow_RealCpp(2);

    now = PTR_timeGetTime_004129d0_20260605();
    if (now - state->last_spawn_tick < 300) {
        return;
    }

    state->last_spawn_tick = now;
    if (!state->OtRollHuntTargetSpawnChanceDependency_004129d0_20260605(
            target_type)) {
        return;
    }

    if (target_type < 8) {
        if (side_variant == 0) {
            y = OtRandomBelow_RealCpp(
                    0x32 - left_height[target_type]) + 0xc3;
        } else {
            y = OtRandomBelow_RealCpp(
                    0x2f - right_height[target_type]) + 0xa0;
        }
    } else {
        if (side_variant == 0) {
            y = 0x28 - OtRandomBelow_RealCpp(
                    0x32 - left_height[target_type]);
        } else {
            y = 0x46 - OtRandomBelow_RealCpp(
                    0x28 - right_height[target_type]);
        }
    }

    if (side_variant == 0) {
        slot = state->
            OtAllocateOrderedHuntSpriteSlotDependency_004129d0_20260605(
                left_height[target_type] + y - 5);
    } else {
        slot = state->
            OtAllocateOrderedHuntSpriteSlotDependency_004129d0_20260605(
                right_height[target_type] + y - 5);
    }

    if (slot == -1) {
        return;
    }

    sprite = state->sprite_slots[slot];
    if (side_variant == 0) {
        sprite->draw_order_key =
            (short)(left_height[target_type] + y - 5);
        sprite->state = 1;
        sprite->source_pixels = state->target_pixels[selected_slot * 2];
        sprite->width = (short)left_width[target_type];
        sprite->height = (short)left_height[target_type];
    } else {
        sprite->draw_order_key =
            (short)(right_height[target_type] + y - 5);
        sprite->state = 1;
        sprite->source_pixels =
            state->target_pixels[selected_slot * 2 + 1];
        sprite->width = (short)right_width[target_type];
        sprite->height = (short)right_height[target_type];
    }

    sprite->frame_count = (short)frame_count[target_type];
    sprite->current_frame = 0;
    sprite->transparent_index = 0xe1;
    sprite->tick_interval = tick_interval[target_type];
    sprite->target_type = (short)target_type;
    sprite->y = (short)y;

    if (target_type != 2) {
        if (OtRandomBelow_RealCpp(2) == 0) {
            sprite->x = -60;
            sprite->horizontal_flip = 0;
        } else {
            sprite->x = 640;
            sprite->horizontal_flip = 1;
        }
    } else if (state->hunt_scene_flip == 0) {
        sprite->x = -60;
        sprite->horizontal_flip = 0;
    } else {
        sprite->x = 640;
        sprite->horizontal_flip = 1;
    }

    sprite->OtResetSpriteBlitterBitmapInfoDependency_004129d0_20260605();
}

#pragma optimize("", on)

#endif
