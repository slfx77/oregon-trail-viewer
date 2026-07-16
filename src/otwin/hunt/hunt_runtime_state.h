#ifndef OTWIN_HUNT_RUNTIME_STATE_H
#define OTWIN_HUNT_RUNTIME_STATE_H

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This recovered runtime requires 32-bit MSVC."
#endif

typedef unsigned long OtHuntTick;

#pragma pack(push, 1)
struct HuntSprite_004122b0_Product {
    OtHuntTick last_tick;
    OtHuntTick tick_interval;
    unsigned char* source_pixels;
    short animation_frame;
    unsigned short source_columns_per_row;
    unsigned short transparent_index;
    char reserved_012[0x08];
    unsigned short trajectory_mode;
    unsigned short target_type;
    short state;
    char reserved_020[0x08];
    short x;
    short y;
    unsigned short width;
    unsigned short height;
    char reserved_030[0x04];
    short fall_remove_y;
    short draw_order_key;
};

struct HuntPositionedBitmap_004122b0_Product {
    char storage[0x28];

    HuntPositionedBitmap_004122b0_Product();
    ~HuntPositionedBitmap_004122b0_Product();
};

struct HuntRawIndexedBitmap_004122b0_Product {
    char storage;
};

struct HuntRuntimeState_004122b0_Product {
    int redraw_pending;
    void* state_memory_handle;
    unsigned char* scratch_pixels;
    int meat_pounds;
    int bullets_fired;
    int bullets_available;
    void* target_resource_pairs[8];
    void* target_sprite_pixels[8];
    void* projectile_resource;
    void* projectile_pixels;
    int target_types[4];
    int target_side;
    int projectile_slope;
    int projectile_intercept;
    OtHuntTick last_spawn_tick;
    void* sound_resources[5];
    const char* sound_data[5];
    int active_round;
    int round_running;
    int cursor_state;
    int round_done;
    void* render_context;
    HuntPositionedBitmap_004122b0_Product bitmap_0bc;
    HuntPositionedBitmap_004122b0_Product bitmap_0e4;
    HuntPositionedBitmap_004122b0_Product bitmap_10c;
    HuntPositionedBitmap_004122b0_Product bitmap_134;
    OtHuntTick last_shot_tick;
    int scene_variant_offset;
    int scene_base_resource;
    int shot_x;
    int shot_y;
    void* default_cursor;
    void* hunt_cursor;
    HuntRawIndexedBitmap_004122b0_Product* frame_buffer;
    HuntSprite_004122b0_Product* sprite_slots[20];

    ~HuntRuntimeState_004122b0_Product();

    int OtCurrentHuntSceneResourceId_00413030() const
    {
        return scene_variant_offset + scene_base_resource;
    }

    int OtChooseHuntSceneResourceId_Product();
    void OtRemoveHuntSpriteSlot_Product(int slot_index);
    int OtAdvanceHuntTargetPathing_00413030_Product(int slot_index);
    void OtAdvanceHuntTargets_00413d20_Product(void* draw_context);
    void OtAdvanceHuntProjectile_00414450_Product(void* draw_context);
    void OtResolveHuntShotHit_Product();
    void OtRedrawHuntSceneWithoutSpriteSlot_Product(
        void* draw_context,
        int omitted_slot);
    void OtRedrawHuntSpriteSlot_Product(void* draw_context, int slot);
};

#pragma pack(pop)

typedef char HuntRuntimeState_004122b0_Product_size_must_be_0x1cc[
    sizeof(HuntRuntimeState_004122b0_Product) == 0x1cc ? 1 : -1];

#endif
