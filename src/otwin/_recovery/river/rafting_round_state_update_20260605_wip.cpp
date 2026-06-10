// Default-disabled source-shape probe for FUN_00426c20 / rafting round
// obstacle state update.

#ifndef OTWIN_ENABLE_RAFTING_ROUND_STATE_UPDATE_20260605_WIP
#define OTWIN_ENABLE_RAFTING_ROUND_STATE_UPDATE_20260605_WIP 0
#endif

#if OTWIN_ENABLE_RAFTING_ROUND_STATE_UPDATE_20260605_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

#pragma comment(lib, "winmm.lib")

#pragma pack(push, 1)
struct RaftingRoundSprite_00426c20 {
    unsigned long last_update_time;
    unsigned long update_interval;
    char reserved_08[0x04];
    short movement_state;
    char reserved_0e[0x10];
    short active;
    char reserved_20[0x08];
    short x;
    short y;
    unsigned short width;
    unsigned short height;
    char reserved_30[0x04];
    short course_index;

    void OtExtractSpriteRegionToBuffer_00426c20(
        void* scratch_buffer,
        void* base_bitmap);
    void OtCompositeSpriteIntoBuffer_00426c20(
        RaftingRoundSprite_00426c20* source_sprite,
        void* base_bitmap,
        void* scratch_buffer);
    void OtBlitSpriteBuffer_00426c20(
        void* dc,
        void* scratch_buffer,
        void* base_bitmap);
};

struct RaftingRoundState_00426c20 {
    char reserved_00[0x4c];
    unsigned long last_obstacle_spawn_time;
    int obstacle_collision_result;
    char reserved_54[0x1c];
    void* base_bitmap;
    void* scratch_buffer;
    char reserved_78[0x04];
    RaftingRoundSprite_00426c20* sprites[4];

    int OtResolveRaftObstacleCollision_00426c20(void* dc);
    void OtRenderRaftSpriteRow_00426c20(void* dc, unsigned int layer);
    void OtRaftingRoundStateUpdate_00426c20_Wip(void* dc);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("y", on)

int RaftingRoundState_00426c20::OtResolveRaftObstacleCollision_00426c20(
    void*)
{
    return 0;
}

void RaftingRoundState_00426c20::OtRenderRaftSpriteRow_00426c20(
    void*,
    unsigned int)
{
}

void RaftingRoundSprite_00426c20::OtExtractSpriteRegionToBuffer_00426c20(
    void*,
    void*)
{
}

void RaftingRoundSprite_00426c20::OtCompositeSpriteIntoBuffer_00426c20(
    RaftingRoundSprite_00426c20*,
    void*,
    void*)
{
}

void RaftingRoundSprite_00426c20::OtBlitSpriteBuffer_00426c20(
    void*,
    void*,
    void*)
{
}

void RaftingRoundState_00426c20::
    OtRaftingRoundStateUpdate_00426c20_Wip(void* dc)
{
    unsigned long now;
    register RaftingRoundSprite_00426c20** sprite_slot;
    register int slot;
    unsigned int scan_slot;

    now = timeGetTime();
    int course_x[24] = {
        0x0af,
        0x0c8,
        0x0e1,
        0x0f0,
        0x0fa,
        0x0ff,
        0x109,
        0x10e,
        0x118,
        0x122,
        0x136,
        0x154,
        0x037,
        0x055,
        0x073,
        0x091,
        0x0af,
        0x0f0,
        0x118,
        0x127,
        0x145,
        0x163,
        0x181,
        0x19f,
    };
    slot = 1;
    sprite_slot = &sprites[1];
    do {
        RaftingRoundSprite_00426c20* sprite = *sprite_slot;
        if (sprite->active != 0) {
            if (sprite->update_interval < now - sprite->last_update_time) {
                short y;
                short* y_slot;
                int course;
                int scale;
                int sprite_base;

                sprite->last_update_time = now;
                y = (*sprite_slot)->y;
                y_slot = &(*sprite_slot)->y;
                if (y < 0x46) {
                    *y_slot = static_cast<short>(y + 3);
                    (*sprite_slot)->movement_state = 6;
                } else if (y < 0x5a) {
                    *y_slot = static_cast<short>(y + 4);
                    (*sprite_slot)->movement_state = 5;
                } else if (y < 0x6e) {
                    *y_slot = static_cast<short>(y + 5);
                    (*sprite_slot)->movement_state = 4;
                } else if (y < 0x7d) {
                    *y_slot = static_cast<short>(y + 6);
                    (*sprite_slot)->movement_state = 3;
                } else if (y < 0x87) {
                    *y_slot = static_cast<short>(y + 7);
                    (*sprite_slot)->movement_state = 2;
                } else if (y < 0x91) {
                    *y_slot = static_cast<short>(y + 7);
                    (*sprite_slot)->movement_state = 1;
                } else {
                    *y_slot = static_cast<short>(y + 7);
                    (*sprite_slot)->movement_state = 0;
                }

                course = (*sprite_slot)->course_index;
                scale = -0x6b6c / (course_x[course + 12] - course_x[course]);
                (*sprite_slot)->x =
                    static_cast<short>(
                        (((10 - (*sprite_slot)->y) * 100) +
                         ((course_x[course] - 0x37) * scale)) /
                        scale);

                sprite_base = reinterpret_cast<int>(*sprite_slot);
                if (0x1ae <
                    static_cast<int>(
                        static_cast<short>(
                            *reinterpret_cast<short*>(sprite_base + 0x28)) +
                        static_cast<unsigned short>(
                            *reinterpret_cast<unsigned short*>(
                                sprite_base + 0x2c)))) {
                    *reinterpret_cast<unsigned short*>(sprite_base + 0x28) =
                        static_cast<unsigned short>(
                            0x1ae -
                            *reinterpret_cast<unsigned short*>(
                                sprite_base + 0x2c));
                }

                if ((*sprite_slot)->y > 0x113) {
                    (*sprite_slot)->active = 0;
                    last_obstacle_spawn_time = timeGetTime();
                    (*sprite_slot)->OtExtractSpriteRegionToBuffer_00426c20(
                        scratch_buffer,
                        base_bitmap);
                    scan_slot = 0;
                    while (scan_slot < 4) {
                        RaftingRoundSprite_00426c20* scan_sprite =
                            sprites[scan_slot];
                        if (scan_sprite->active != 0) {
                            if (slot != scan_slot) {
                                scan_sprite->OtCompositeSpriteIntoBuffer_00426c20(
                                    *sprite_slot,
                                    base_bitmap,
                                    scratch_buffer);
                            }
                        }
                        ++scan_slot;
                    }
                    (*sprite_slot)->OtBlitSpriteBuffer_00426c20(
                        dc,
                        scratch_buffer,
                        base_bitmap);
                } else {
                    obstacle_collision_result =
                        OtResolveRaftObstacleCollision_00426c20(dc);
                    OtRenderRaftSpriteRow_00426c20(dc, slot);
                }
            }
        }
        ++sprite_slot;
        ++slot;
    } while (slot <= 3);
}

#pragma optimize("", on)

#endif
