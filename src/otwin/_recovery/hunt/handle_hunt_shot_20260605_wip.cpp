// Isolated source-shaping candidate for OtHandleHuntShot @ 0x00414620.
//
// Default-disabled while this row is still owned by the shared root WIP
// manifest symbol.

#ifndef OTWIN_ENABLE_HANDLE_HUNT_SHOT_20260605_WIP
#define OTWIN_ENABLE_HANDLE_HUNT_SHOT_20260605_WIP 0
#endif

#if OTWIN_ENABLE_HANDLE_HUNT_SHOT_20260605_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef unsigned long DWORD;
typedef int (__stdcall *SndPlaySoundProc_00414620)(
    const char* sound,
    unsigned int flags);

#pragma pack(push, 1)
struct HuntSprite_00414620_20260605 {
    DWORD last_tick;
    DWORD tick_interval;
    void* source_pixels;
    short current_frame;
    short frame_count;
    short transparent_index;
    char reserved_012[0x08];
    unsigned short trajectory_mode;
    short target_type;
    short state;
    char reserved_020[0x08];
    short x;
    short y;
    unsigned short width;
    short height;
    char reserved_030[0x04];
    short fall_remove_y;
    short draw_order_key;

    void OtResetSpriteBlitterBitmapInfoDependency_00414620_20260605();
};

struct HuntRuntimeState_00414620_20260605 {
    char reserved_000[0x10];
    int bullets_fired;
    int bullets_available;
    char reserved_018[0x44];
    void* projectile_pixels;
    char reserved_060[0x14];
    int projectile_slope;
    int projectile_intercept;
    char reserved_07c[0x18];
    const char* shot_sound;
    const char* empty_click_sound;
    char reserved_09c[0xc0];
    DWORD last_shot_timestamp;
    char reserved_160[0x08];
    int shot_x;
    int shot_y;
    char reserved_170[0x0c];
    HuntSprite_00414620_20260605* sprite_slots[20];

    void OtHandleHuntShot_00014620_20260605_Wip();
    int OtAllocateOrderedHuntSpriteSlotDependency_00414620_20260605(
        int draw_order_key);
};
#pragma pack(pop)

extern "C" int DAT_004390e8 = 0;
extern "C" SndPlaySoundProc_00414620
    PTR_sndPlaySoundA_00414620_20260605 = 0;

extern "C" __declspec(dllimport) DWORD __stdcall timeGetTime();

#pragma comment(lib, "winmm.lib")

#pragma optimize("s", off)
#pragma optimize("t", on)

void HuntSprite_00414620_20260605::
    OtResetSpriteBlitterBitmapInfoDependency_00414620_20260605()
{
}

int HuntRuntimeState_00414620_20260605::
    OtAllocateOrderedHuntSpriteSlotDependency_00414620_20260605(int)
{
    return 0;
}

void HuntRuntimeState_00414620_20260605::
    OtHandleHuntShot_00014620_20260605_Wip()
{
    int shot_y_value;
    int shot_x_value;
    int slot;
    HuntSprite_00414620_20260605** slots;
    HuntSprite_00414620_20260605** cursor;
    register HuntSprite_00414620_20260605** projectile_slot_cell;
    register int trajectory_mode;
    int projectile_state;
    register int x_delta;
    int y_delta;
    register SndPlaySoundProc_00414620 play_sound;

    shot_y_value = shot_y;
    shot_x_value = shot_x;
    shot_y_value -= 0x1e;
    shot_x_value -= 0x14;
    shot_y = shot_y_value;
    shot_x = shot_x_value;

    if (shot_x_value <= 0) {
        return;
    }
    shot_x_value += 5;
    if (shot_x_value > 0x243) {
        return;
    }
    if (shot_y_value <= 0) {
        return;
    }
    shot_y_value += 5;
    if (shot_y_value >= 0x122) {
        return;
    }

    if (bullets_available == 0) {
        if (DAT_004390e8 != 0) {
            play_sound = PTR_sndPlaySoundA_00414620_20260605;
            play_sound(0, 0);
            play_sound(empty_click_sound, 5);
        }
        return;
    }

    slot = 0;
    slots = sprite_slots;
    cursor = slots;
    do {
        short sprite_state = (*cursor)->state;
        if (sprite_state == 0) {
            break;
        }
        if (sprite_state == 99) {
            return;
        }
        ++cursor;
        ++slot;
    } while (slot < 19);

    trajectory_mode = 0;
    slot = OtAllocateOrderedHuntSpriteSlotDependency_00414620_20260605(
        trajectory_mode);
    if (slot == -1) {
        return;
    }

    projectile_slot_cell = &sprite_slots[slot];
    projectile_state = 99;
    (*projectile_slot_cell)->draw_order_key = (short)trajectory_mode;
    (*projectile_slot_cell)->state = (short)projectile_state;
    (*projectile_slot_cell)->source_pixels = projectile_pixels;
    (*projectile_slot_cell)->width = 5;
    (*projectile_slot_cell)->height = 5;
    (*projectile_slot_cell)->frame_count = 1;
    (*projectile_slot_cell)->current_frame = 0;
    (*projectile_slot_cell)->transparent_index = 0xe1;
    (*projectile_slot_cell)->tick_interval = 0xb;
    (*projectile_slot_cell)->target_type = (short)projectile_state;
    (*projectile_slot_cell)->y = 0x122;
    (*projectile_slot_cell)->x = 0x121;

    x_delta = shot_x - 0x121;
    y_delta = shot_y - 0x122;
    if (x_delta <= -3 || 3 <= x_delta) {
        if (x_delta > 0) {
            trajectory_mode = 4;
            if (x_delta <= -y_delta) {
                trajectory_mode = 3;
            }
        } else {
            trajectory_mode = 1;
            if (y_delta <= x_delta) {
                trajectory_mode = 2;
            }
        }
    }
    (*projectile_slot_cell)->trajectory_mode = (unsigned short)trajectory_mode;

    if (trajectory_mode != 0) {
        int slope;
        int scaled_shot_x;

        slope = (y_delta * 1000) / x_delta;
        scaled_shot_x = shot_x * slope;
        projectile_slope = slope;
        projectile_intercept = shot_y + scaled_shot_x / -1000;
    }

    (*projectile_slot_cell)->
        OtResetSpriteBlitterBitmapInfoDependency_00414620_20260605();

    slot = 0;
    cursor = slots;
    do {
        short sprite_state = (*cursor)->state;
        if (sprite_state == 0) {
            break;
        }
        if (sprite_state == 4 || sprite_state == 6) {
            unsigned short half_width;
            int sprite_x;

            (*cursor)->state = 1;
            half_width = (*cursor)->width;
            sprite_x = (*cursor)->x;
            (*cursor)->trajectory_mode = 0;
            if ((int)(half_width >> 1) + sprite_x <= 0x121) {
                (*cursor)->trajectory_mode = 1;
            }
        }
        ++cursor;
        ++slot;
    } while (slot < 19);

    if (DAT_004390e8 != 0) {
        play_sound = PTR_sndPlaySoundA_00414620_20260605;
        play_sound(0, 0);
        play_sound(shot_sound, 5);
    }

    --bullets_available;
    ++bullets_fired;
    last_shot_timestamp = timeGetTime();
}

#pragma optimize("", on)

#endif
