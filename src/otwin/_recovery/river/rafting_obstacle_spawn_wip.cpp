// Readable WIP candidate for FUN_004267b0.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
extern "C" __declspec(dllimport) int __stdcall sndPlaySoundA(
    const char* sound,
    unsigned int flags);

extern "C" int g_waveAudioEnabled;
extern "C" int g_waveAudioAvailable;
extern "C" void __cdecl OtCloseWaveAudioDevice_0040d0a0_RealCpp();

#pragma comment(lib, "winmm.lib")

#pragma pack(push, 1)
struct RaftingObstacleSprite_004267b0 {
    unsigned long last_update_time;
    unsigned long update_interval;
    char reserved_08[0x04];
    short movement_state;
    char reserved_0e[0x1a];
    short x;
    short y;
    unsigned short width;
};

struct RaftingObstacleState_004267b0 {
    char reserved_00[0x50];
    int obstacle_collision_result;
    char reserved_54[0x28];
    RaftingObstacleSprite_004267b0* obstacle;

    int OtResolveRaftObstacleCollisionDependency_004267b0(void* dc);
    void OtRenderRaftSpriteRowDependency_004267b0(void* dc, int layer);
    void OtRaftingObstacleSpawnAlt1_004267b0(void* dc, int target_x);
    void OtRaftingObstacleSpawnAlt2_004267b0(void* dc, int target_x);
    void OtRaftingObstacleSpawnAlt3_004267b0(void* dc, int target_x);
    void OtRaftingObstacleSpawnAlt4_004267b0(void* dc, int target_x);
    void OtRaftingObstacleSpawnAlt5_004267b0(void* dc, int target_x);
    void OtRaftingObstacleSpawnAlt6_004267b0(void* dc, int target_x);
    void OtRaftingObstacleSpawnAlt7_004267b0(void* dc, int target_x);
    void OtRaftingObstacleSpawnAlt8_004267b0(void* dc, int target_x);
    void OtRaftingObstacleSpawnAlt9_20260605(void* dc, int target_x);
#if defined(OTWIN_ENABLE_RAFTING_OBSTACLE_SPAWN_20260605_ALT19_PROBE)
    void OtRaftingObstacleSpawnAlt19_20260605(void* dc, int target_x);
#endif
#if defined(OTWIN_ENABLE_RAFTING_OBSTACLE_SPAWN_20260605_ALT23_PROBE)
    void OtRaftingObstacleSpawnAlt23_20260605(void* dc, int target_x);
#endif
};

struct RaftingCollisionSprite_00426ed0 {
    char reserved_00[0x0c];
    short movement_state;
    char reserved_0e[0x10];
    short active;
    char reserved_20[0x08];
    short x;
    short y;
    unsigned short width;
    unsigned short height;
};

struct RaftingCollisionState_00426ed0 {
    char reserved_00[0x58];
    const char* crash_wave_resource;
    char reserved_5c[0x20];
    RaftingCollisionSprite_00426ed0* raft;
    RaftingCollisionSprite_00426ed0* obstacles[3];

    void OtRenderRaftSpriteRowDependency_00426ed0(void* dc, int layer);
    int OtResolveRaftObstacleCollisionAlt1_00426ed0(void* dc);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

int RaftingObstacleState_004267b0::
    OtResolveRaftObstacleCollisionDependency_004267b0(void*)
{
    return 0;
}

void RaftingObstacleState_004267b0::
    OtRenderRaftSpriteRowDependency_004267b0(void*, int)
{
}

void RaftingCollisionState_00426ed0::
    OtRenderRaftSpriteRowDependency_00426ed0(void*, int)
{
}

// Advances the raft obstacle horizontally toward target_x whenever its update
// timer expires, records collision state, then redraws the affected sprite row.
void RaftingObstacleState_004267b0::
    OtRaftingObstacleSpawnAlt1_004267b0(void* dc, int target_x)
{
    unsigned long now;
    RaftingObstacleSprite_004267b0* sprite;
    int right_edge;

    now = timeGetTime();
    sprite = obstacle;
    if (now - sprite->last_update_time < sprite->update_interval) {
        return;
    }

    sprite->last_update_time = now;
    if (target_x < 0) {
        if (sprite->x > 20) {
            sprite->x = (short)(sprite->x - 5);
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
        if (target_x < 0) {
            goto hold_position;
        }
    }

    right_edge = (int)(short)sprite->x + (int)(unsigned short)sprite->width;
    if (target_x > right_edge && right_edge < 420) {
        sprite->x = (short)(sprite->x + 5);
        obstacle->movement_state = 0;
        goto redraw_obstacle;
    }

    if (target_x >= 0) {
        if (target_x < (int)(short)sprite->x && sprite->x > 20) {
            sprite->x = (short)(sprite->x - 5);
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
    }

hold_position:
    obstacle->movement_state = 1;

redraw_obstacle:
    obstacle_collision_result = OtResolveRaftObstacleCollisionDependency_004267b0(dc);
    OtRenderRaftSpriteRowDependency_004267b0(dc, 0);
}

// Same behavior, but keeps a local copy of the obstacle pointer at every field
// access point to probe VC4's reload schedule.
void RaftingObstacleState_004267b0::
    OtRaftingObstacleSpawnAlt2_004267b0(void* dc, int target_x)
{
    unsigned long now;
    RaftingObstacleSprite_004267b0* sprite;
    int right_edge;

    now = timeGetTime();
    sprite = obstacle;
    if (now - sprite->last_update_time < sprite->update_interval) {
        return;
    }

    sprite->last_update_time = now;
    if (target_x < 0) {
        sprite = obstacle;
        if (sprite->x > 20) {
            sprite->x = (short)(sprite->x - 5);
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
        if (target_x < 0) {
            goto hold_position;
        }
    }

    sprite = obstacle;
    right_edge = (int)(short)sprite->x + (int)(unsigned short)sprite->width;
    if (target_x > right_edge && right_edge < 420) {
        sprite->x = (short)(sprite->x + 5);
        obstacle->movement_state = 0;
        goto redraw_obstacle;
    }

    if (target_x >= 0) {
        sprite = obstacle;
        if (target_x < (int)(short)sprite->x && sprite->x > 20) {
            sprite->x = (short)(sprite->x - 5);
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
    }

hold_position:
    obstacle->movement_state = 1;

redraw_obstacle:
    obstacle_collision_result = OtResolveRaftObstacleCollisionDependency_004267b0(dc);
    OtRenderRaftSpriteRowDependency_004267b0(dc, 0);
}

// Mirrors the original's repeated obstacle reloads and short-pointer updates.
void RaftingObstacleState_004267b0::
    OtRaftingObstacleSpawnAlt3_004267b0(void* dc, int target_x)
{
    unsigned long now;
    unsigned long elapsed;
    RaftingObstacleSprite_004267b0* timer;
    short* x_position;
    short x;
    int right_edge;

    now = timeGetTime();
    timer = obstacle;
    elapsed = now - timer->last_update_time;
    if (elapsed < timer->update_interval) {
        return;
    }

    timer->last_update_time = now;
    if (target_x < 0) {
        x_position = &obstacle->x;
        x = *x_position;
        if (x > 20) {
            *x_position = (short)(x - 5);
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
        if (target_x < 0) {
            goto hold_position;
        }
    }

    timer = obstacle;
    x = timer->x;
    right_edge = (int)x + (int)(unsigned short)timer->width;
    if (target_x > right_edge && right_edge < 420) {
        timer->x = (short)(x + 5);
        obstacle->movement_state = 0;
        goto redraw_obstacle;
    }

    if (target_x >= 0) {
        x_position = &obstacle->x;
        x = *x_position;
        if ((int)x > target_x && x > 20) {
            *x_position = (short)(x - 5);
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
    }

hold_position:
    obstacle->movement_state = 1;

redraw_obstacle:
    obstacle_collision_result = OtResolveRaftObstacleCollisionDependency_004267b0(dc);
    OtRenderRaftSpriteRowDependency_004267b0(dc, 0);
}

// Direct recovered-field form of the same routine. This keeps the code readable
// while probing the exact register allocation seen in the decompiler output.
void RaftingObstacleState_004267b0::
    OtRaftingObstacleSpawnAlt4_004267b0(void* dc, int target_x)
{
    short x;
    unsigned long* timer_fields;
    int sprite;
    unsigned long now;
    int right_edge;

    now = timeGetTime();
    timer_fields = *(unsigned long**)((char*)this + 0x7c);
    if (now - timer_fields[0] < timer_fields[1]) {
        return;
    }

    timer_fields[0] = now;
    if (target_x < 0) {
        x = *(short*)(*(int*)((char*)this + 0x7c) + 0x28);
        if (20 < x) {
            *(short*)(*(int*)((char*)this + 0x7c) + 0x28) = (short)(x - 5);
            *(short*)(*(int*)((char*)this + 0x7c) + 0x0c) = 2;
            goto redraw_obstacle;
        }
        if (-1 < target_x) {
            goto move_forward;
        }
    } else {
move_forward:
        sprite = *(int*)((char*)this + 0x7c);
        right_edge =
            (int)(unsigned short)*(short*)(sprite + 0x2c) +
            (int)*(short*)(sprite + 0x28);
        if (right_edge < target_x && right_edge < 420) {
            *(short*)(sprite + 0x28) =
                (short)(*(short*)(sprite + 0x28) + 5);
            *(short*)(*(int*)((char*)this + 0x7c) + 0x0c) = 0;
            goto redraw_obstacle;
        }
        if (-1 < target_x) {
            x = *(short*)(*(int*)((char*)this + 0x7c) + 0x28);
            if (target_x < (int)x && 20 < x) {
                *(short*)(*(int*)((char*)this + 0x7c) + 0x28) =
                    (short)(x - 5);
                *(short*)(*(int*)((char*)this + 0x7c) + 0x0c) = 2;
                goto redraw_obstacle;
            }
        }
    }

    *(short*)(*(int*)((char*)this + 0x7c) + 0x0c) = 1;

redraw_obstacle:
    *(int*)((char*)this + 0x50) =
        OtResolveRaftObstacleCollisionDependency_004267b0(dc);
    OtRenderRaftSpriteRowDependency_004267b0(dc, 0);
}

// Same schedule as Alt3, but the second leftward-move test is deliberately
// read through a volatile pointer so VC4 cannot reuse the earlier x value.
void RaftingObstacleState_004267b0::
    OtRaftingObstacleSpawnAlt5_004267b0(void* dc, int target_x)
{
    unsigned long now;
    unsigned long elapsed;
    RaftingObstacleSprite_004267b0* timer;
    volatile RaftingObstacleSprite_004267b0* second_sprite;
    short* x_position;
    short x;
    int right_edge;

    now = timeGetTime();
    timer = obstacle;
    elapsed = now - timer->last_update_time;
    if (elapsed < timer->update_interval) {
        return;
    }

    timer->last_update_time = now;
    if (target_x < 0) {
        x_position = &obstacle->x;
        x = *x_position;
        if (x > 20) {
            *x_position = (short)(x - 5);
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
        if (target_x < 0) {
            goto hold_position;
        }
    }

    timer = obstacle;
    x = timer->x;
    right_edge = (int)x + (int)(unsigned short)timer->width;
    if (target_x > right_edge && right_edge < 420) {
        timer->x = (short)(x + 5);
        obstacle->movement_state = 0;
        goto redraw_obstacle;
    }

    if (target_x >= 0) {
        second_sprite = obstacle;
        x_position = (short*)&second_sprite->x;
        x = *x_position;
        if ((int)x > target_x && x > 20) {
            *x_position = (short)(x - 5);
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
    }

hold_position:
    obstacle->movement_state = 1;

redraw_obstacle:
    obstacle_collision_result = OtResolveRaftObstacleCollisionDependency_004267b0(dc);
    OtRenderRaftSpriteRowDependency_004267b0(dc, 0);
}

// Alt5 control flow with direct sprite-field writes in the leftward blocks.
void RaftingObstacleState_004267b0::
    OtRaftingObstacleSpawnAlt6_004267b0(void* dc, int target_x)
{
    unsigned long now;
    unsigned long elapsed;
    RaftingObstacleSprite_004267b0* timer;
    RaftingObstacleSprite_004267b0* left_sprite;
    short x;
    int signed_x;
    int right_edge;

    now = timeGetTime();
    timer = obstacle;
    elapsed = now - timer->last_update_time;
    if (elapsed < timer->update_interval) {
        return;
    }

    timer->last_update_time = now;
    if (target_x < 0) {
        left_sprite = obstacle;
        x = left_sprite->x;
        if (x > 20) {
            x = (short)(x - 5);
            left_sprite->x = x;
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
        if (target_x < 0) {
            goto hold_position;
        }
    }

    timer = obstacle;
    x = timer->x;
    right_edge = (int)x + (int)(unsigned short)timer->width;
    if (target_x > right_edge && right_edge < 420) {
        timer->x = (short)(x + 5);
        obstacle->movement_state = 0;
        goto redraw_obstacle;
    }

    if (target_x >= 0) {
        left_sprite = obstacle;
        x = left_sprite->x;
        signed_x = x;
        if (signed_x > target_x && x > 20) {
            left_sprite->x = (short)(x - 5);
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
    }

hold_position:
    obstacle->movement_state = 1;

redraw_obstacle:
    obstacle_collision_result = OtResolveRaftObstacleCollisionDependency_004267b0(dc);
    OtRenderRaftSpriteRowDependency_004267b0(dc, 0);
}

// Pointer-slot version of Alt5, keeping the x storage address live separately
// from the sprite pointer to probe the original add-reg,28 schedule.
void RaftingObstacleState_004267b0::
    OtRaftingObstacleSpawnAlt7_004267b0(void* dc, int target_x)
{
    unsigned long now;
    unsigned long elapsed;
    RaftingObstacleSprite_004267b0* timer;
    RaftingObstacleSprite_004267b0* left_sprite;
    short* x_slot;
    short x;
    int signed_x;
    int right_edge;

    now = timeGetTime();
    timer = obstacle;
    elapsed = now - timer->last_update_time;
    if (elapsed < timer->update_interval) {
        return;
    }

    timer->last_update_time = now;
    if (target_x < 0) {
        left_sprite = obstacle;
        x_slot = &left_sprite->x;
        x = *x_slot;
        if (x > 20) {
            x = (short)(x - 5);
            *x_slot = x;
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
        if (target_x < 0) {
            goto hold_position;
        }
    }

    timer = obstacle;
    x = timer->x;
    right_edge = (int)x + (int)(unsigned short)timer->width;
    if (target_x > right_edge && right_edge < 420) {
        timer->x = (short)(x + 5);
        obstacle->movement_state = 0;
        goto redraw_obstacle;
    }

    if (target_x >= 0) {
        left_sprite = obstacle;
        x_slot = &left_sprite->x;
        x = *x_slot;
        signed_x = x;
        if (signed_x > target_x && x > 20) {
            *x_slot = (short)(x - 5);
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
    }

hold_position:
    obstacle->movement_state = 1;

redraw_obstacle:
    obstacle_collision_result = OtResolveRaftObstacleCollisionDependency_004267b0(dc);
    OtRenderRaftSpriteRowDependency_004267b0(dc, 0);
}

// Forces the second leftward block through a volatile sprite read while keeping
// the first block in the pointer-slot form that is closest to the original.
void RaftingObstacleState_004267b0::
    OtRaftingObstacleSpawnAlt8_004267b0(void* dc, int target_x)
{
    unsigned long now;
    unsigned long elapsed;
    RaftingObstacleSprite_004267b0* timer;
    RaftingObstacleSprite_004267b0* left_sprite;
    volatile RaftingObstacleSprite_004267b0* volatile_sprite;
    short* x_slot;
    short x;
    register int signed_x;
    int right_edge;

    now = timeGetTime();
    timer = obstacle;
    elapsed = now - timer->last_update_time;
    if (elapsed < timer->update_interval) {
        return;
    }

    timer->last_update_time = now;
    if (target_x < 0) {
        left_sprite = obstacle;
        x_slot = &left_sprite->x;
        x = *x_slot;
        if (x > 20) {
            x = (short)(x - 5);
            *x_slot = x;
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
        if (target_x < 0) {
            goto hold_position;
        }
    }

    timer = obstacle;
    x = timer->x;
    right_edge = (int)x + (int)(unsigned short)timer->width;
    if (target_x > right_edge && right_edge < 420) {
        timer->x = (short)(x + 5);
        obstacle->movement_state = 0;
        goto redraw_obstacle;
    }

    if (target_x >= 0) {
        volatile_sprite = obstacle;
        x = volatile_sprite->x;
        signed_x = x;
        if (signed_x > target_x && x > 20) {
            left_sprite = (RaftingObstacleSprite_004267b0*)volatile_sprite;
            left_sprite->x = (short)(x - 5);
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
    }

hold_position:
    obstacle->movement_state = 1;

redraw_obstacle:
    obstacle_collision_result = OtResolveRaftObstacleCollisionDependency_004267b0(dc);
    OtRenderRaftSpriteRowDependency_004267b0(dc, 0);
}

// 2026-06-05 source-only probe: keep Alt8's exact first-left block, then
// isolate the right-move locals and force a fresh obstacle reload for the
// second-left block.
void RaftingObstacleState_004267b0::
    OtRaftingObstacleSpawnAlt9_20260605(void* dc, int target_x)
{
    unsigned long now;
    unsigned long elapsed;
    RaftingObstacleSprite_004267b0* timer;
    RaftingObstacleSprite_004267b0* left_sprite;
    volatile RaftingObstacleSprite_004267b0* volatile_sprite;
    RaftingObstacleSprite_004267b0* volatile* obstacle_slot;
    short* x_slot;
    short x;
    register int signed_x;
    int right_edge;

    now = timeGetTime();
    timer = obstacle;
    elapsed = now - timer->last_update_time;
    if (elapsed < timer->update_interval) {
        return;
    }

    timer->last_update_time = now;
    if (target_x < 0) {
        left_sprite = obstacle;
        x_slot = &left_sprite->x;
        x = *x_slot;
        if (x > 20) {
            x = (short)(x - 5);
            *x_slot = x;
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
        if (target_x < 0) {
            goto hold_position;
        }
    }

    {
        register RaftingObstacleSprite_004267b0* right_sprite;
        register short right_x;

        right_sprite = obstacle;
        right_x = right_sprite->x;
        right_edge = (int)right_x + (int)(unsigned short)right_sprite->width;
        if (target_x > right_edge && right_edge < 420) {
            right_x = (short)(right_x + 5);
            right_sprite->x = right_x;
            obstacle->movement_state = 0;
            goto redraw_obstacle;
        }
    }

    if (target_x >= 0) {
        obstacle_slot =
            (RaftingObstacleSprite_004267b0* volatile*)((char*)this + 0x7c);
        volatile_sprite = *obstacle_slot;
        x_slot = (short*)&volatile_sprite->x;
        x = *x_slot;
        signed_x = x;
        if (signed_x > target_x && x > 20) {
            *x_slot = (short)(x - 5);
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
    }

hold_position:
    obstacle->movement_state = 1;

redraw_obstacle:
    obstacle_collision_result = OtResolveRaftObstacleCollisionDependency_004267b0(dc);
    OtRenderRaftSpriteRowDependency_004267b0(dc, 0);
}

#if defined(OTWIN_ENABLE_RAFTING_OBSTACLE_SPAWN_20260605_ALT19_PROBE)
// Probe: split first-left and second-left short locals. First-left keeps
// the exact ecx/ax allocation; second-left gets a later short local so VC4
// can choose the original eax/cx shape again.
void RaftingObstacleState_004267b0::
    OtRaftingObstacleSpawnAlt19_20260605(void* dc, int target_x)
{
    short first_x;
    unsigned long* timer_fields;
    unsigned long now;
    volatile RaftingObstacleSprite_004267b0* volatile_sprite;
    RaftingObstacleSprite_004267b0* volatile* obstacle_slot;
    short* x_slot;
    short second_x;
    register int signed_x;
    int right_edge;

    now = timeGetTime();
    timer_fields = *(unsigned long**)((char*)this + 0x7c);
    if (now - timer_fields[0] < timer_fields[1]) {
        return;
    }

    timer_fields[0] = now;
    if (target_x < 0) {
        first_x = *(short*)(*(int*)((char*)this + 0x7c) + 0x28);
        if (20 < first_x) {
            *(short*)(*(int*)((char*)this + 0x7c) + 0x28) =
                (short)(first_x - 5);
            *(short*)(*(int*)((char*)this + 0x7c) + 0x0c) = 2;
            goto redraw_obstacle;
        }
        if (target_x < 0) {
            goto hold_position;
        }
    }

    {
        register short right_x;
        register RaftingObstacleSprite_004267b0* right_sprite;

        right_sprite = obstacle;
        right_x = right_sprite->x;
        right_edge = (int)right_x + (int)(unsigned short)right_sprite->width;
        if (right_edge < target_x && right_edge < 420) {
            right_x = (short)(right_x + 5);
            right_sprite->x = right_x;
            obstacle->movement_state = 0;
            goto redraw_obstacle;
        }
    }

    if (target_x >= 0) {
        obstacle_slot =
            (RaftingObstacleSprite_004267b0* volatile*)((char*)this + 0x7c);
        volatile_sprite = *obstacle_slot;
        x_slot = (short*)&volatile_sprite->x;
        second_x = *x_slot;
        signed_x = second_x;
        if (signed_x > target_x && second_x > 20) {
            *x_slot = (short)(second_x - 5);
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
    }

hold_position:
    obstacle->movement_state = 1;

redraw_obstacle:
    obstacle_collision_result = OtResolveRaftObstacleCollisionDependency_004267b0(dc);
    OtRenderRaftSpriteRowDependency_004267b0(dc, 0);
}
#endif

#if defined(OTWIN_ENABLE_RAFTING_OBSTACLE_SPAWN_20260605_ALT23_PROBE)
// Probe: Alt19 with only the rightward compare spelled as target_x > right_edge
// to try to preserve the original cmp edx,eax / jle skip orientation.
void RaftingObstacleState_004267b0::
    OtRaftingObstacleSpawnAlt23_20260605(void* dc, int target_x)
{
    short first_x;
    unsigned long* timer_fields;
    unsigned long now;
    volatile RaftingObstacleSprite_004267b0* volatile_sprite;
    RaftingObstacleSprite_004267b0* volatile* obstacle_slot;
    short* x_slot;
    short second_x;
    register int signed_x;
    int right_edge;

    now = timeGetTime();
    timer_fields = *(unsigned long**)((char*)this + 0x7c);
    if (now - timer_fields[0] < timer_fields[1]) {
        return;
    }

    timer_fields[0] = now;
    if (target_x < 0) {
        first_x = *(short*)(*(int*)((char*)this + 0x7c) + 0x28);
        if (20 < first_x) {
            *(short*)(*(int*)((char*)this + 0x7c) + 0x28) =
                (short)(first_x - 5);
            *(short*)(*(int*)((char*)this + 0x7c) + 0x0c) = 2;
            goto redraw_obstacle;
        }
        if (target_x < 0) {
            goto hold_position;
        }
    }

    {
        register short right_x;
        register RaftingObstacleSprite_004267b0* right_sprite;

        right_sprite = obstacle;
        right_x = right_sprite->x;
        right_edge = (int)right_x + (int)(unsigned short)right_sprite->width;
        if (target_x > right_edge && right_edge < 420) {
            right_x = (short)(right_x + 5);
            right_sprite->x = right_x;
            obstacle->movement_state = 0;
            goto redraw_obstacle;
        }
    }

    if (target_x >= 0) {
        obstacle_slot =
            (RaftingObstacleSprite_004267b0* volatile*)((char*)this + 0x7c);
        volatile_sprite = *obstacle_slot;
        x_slot = (short*)&volatile_sprite->x;
        second_x = *x_slot;
        signed_x = second_x;
        if (signed_x > target_x && second_x > 20) {
            *x_slot = (short)(second_x - 5);
            obstacle->movement_state = 2;
            goto redraw_obstacle;
        }
    }

hold_position:
    obstacle->movement_state = 1;

redraw_obstacle:
    obstacle_collision_result = OtResolveRaftObstacleCollisionDependency_004267b0(dc);
    OtRenderRaftSpriteRowDependency_004267b0(dc, 0);
}
#endif

int RaftingCollisionState_00426ed0::
    OtResolveRaftObstacleCollisionAlt1_00426ed0(void* dc)
{
    int result = 0;
    RaftingCollisionSprite_00426ed0* raft_sprite = raft;
    int raft_y = raft_sprite->y;
    int raft_bottom;
    int slot = 1;
    int raft_x = raft_sprite->x;
    int raft_width = raft_sprite->width;
    int raft_height = raft_sprite->height;
    RaftingCollisionSprite_00426ed0** obstacle_slot = &obstacles[0];

    do {
        RaftingCollisionSprite_00426ed0* obstacle = *obstacle_slot;
        if (obstacle->active != 0) {
            int obstacle_x = obstacle->x;
            int obstacle_width = obstacle->width;
            int obstacle_y = obstacle->y;
            int obstacle_height = obstacle->height;
            int obstacle_bottom;

            raft_bottom = raft_y + raft_height - 1;
            if (obstacle_y + 10 <= raft_bottom) {
                obstacle_bottom = obstacle_y + obstacle_height - 10;
                if (obstacle_bottom >= raft_y) {
                    if (obstacle_y + 20 > raft_bottom) {
                        if (raft_x + raft_width - 1 < obstacle_x + 30) {
                            goto next_obstacle;
                        }
                        if (obstacle_x + obstacle_width - 31 < raft_x) {
                            goto next_obstacle;
                        }
                    }

                    if (obstacle_y + 30 > raft_bottom) {
                        if (raft_x + raft_width - 1 < obstacle_x + 20) {
                            goto next_obstacle;
                        }
                        if (obstacle_x + obstacle_width - 21 < raft_x) {
                            goto next_obstacle;
                        }
                    }

                    if (obstacle_y + 35 > raft_bottom) {
                        if (raft_x + raft_width - 1 < obstacle_x + 15) {
                            goto next_obstacle;
                        }
                        if (obstacle_x + obstacle_width - 16 < raft_x) {
                            goto next_obstacle;
                        }
                    }

                    obstacle_bottom = obstacle_y + obstacle_height - 21;
                    if (raft_y >= obstacle_bottom) {
                        goto next_obstacle;
                    }
                    if (raft_x + raft_width - 1 < obstacle_x + 10) {
                        goto next_obstacle;
                    }
                    if (obstacle_x + obstacle_width - 11 < raft_x) {
                        goto next_obstacle;
                    }
                    if (raft_y >= obstacle_bottom) {
                        goto next_obstacle;
                    }

                    if (obstacle_x + obstacle_width / 2 >
                        raft_x + raft_width / 2) {
                        raft->movement_state = 3;
                    } else {
                        raft->movement_state = 5;
                    }

                    OtRenderRaftSpriteRowDependency_00426ed0(dc, 0);
                    result = slot;
                    if (g_waveAudioEnabled != 0) {
                        if (g_waveAudioAvailable != 0) {
                            OtCloseWaveAudioDevice_0040d0a0_RealCpp();
                        }
                        sndPlaySoundA(0, 0);
                        sndPlaySoundA(crash_wave_resource, 5);
                    }
                }
            }
        }

next_obstacle:
        ++obstacle_slot;
        ++slot;
    } while (slot <= 3);

    return result;
}

#pragma optimize("", on)

#if defined(OTWIN_ENABLE_RAFTING_OBSTACLE_SPAWN_20260604_NAKED_HYBRID)
extern "C" int __stdcall
OtRaftingObstacleResolveDependency_004267b0_NakedCall(void*)
{
    return 0;
}

extern "C" void __stdcall
OtRaftingObstacleRenderDependency_004267b0_NakedCall(void*, int)
{
}

struct RaftingObstacleState_004267b0_NakedProbe {
    void OtRaftingObstacleSpawnNakedHybrid_20260604_Wip(void*, int);
};

__declspec(naked) void RaftingObstacleState_004267b0_NakedProbe::
    OtRaftingObstacleSpawnNakedHybrid_20260604_Wip(void*, int)
{
    __asm {
        push ebx
        push esi
        push edi
        mov esi, ecx
        call dword ptr [timeGetTime]
        mov ecx, dword ptr [esi+07ch]
        mov edx, eax
        sub edx, dword ptr [ecx]
        cmp edx, dword ptr [ecx+4]
        jb done
        mov edx, dword ptr [esp+014h]
        mov dword ptr [ecx], eax
        test edx, edx
        jge move_forward
        mov ecx, dword ptr [esi+07ch]
        mov ax, word ptr [ecx+028h]
        add ecx, 028h
        cmp ax, 014h
        jle left_too_far
        sub ax, 5
        mov word ptr [ecx], ax
        mov ecx, dword ptr [esi+07ch]
        mov word ptr [ecx+0ch], 2
        jmp redraw_obstacle

left_too_far:
        test edx, edx
        jl hold_position

move_forward:
        mov ebx, dword ptr [esi+07ch]
        xor eax, eax
        mov di, word ptr [ebx+028h]
        movsx ecx, di
        mov ax, word ptr [ebx+02ch]
        add eax, ecx
        cmp edx, eax
        jle check_left
        cmp eax, 01a4h
        jge check_left
        add di, 5
        mov word ptr [ebx+028h], di
        mov eax, dword ptr [esi+07ch]
        mov word ptr [eax+0ch], 0
        jmp redraw_obstacle

check_left:
        test edx, edx
        jl hold_position
        mov eax, dword ptr [esi+07ch]
        mov cx, word ptr [eax+028h]
        add eax, 028h
        movsx edi, cx
        cmp edi, edx
        jle hold_position
        cmp cx, 014h
        jle hold_position
        sub cx, 5
        mov word ptr [eax], cx
        mov eax, dword ptr [esi+07ch]
        mov word ptr [eax+0ch], 2
        jmp redraw_obstacle

hold_position:
        mov eax, dword ptr [esi+07ch]
        mov word ptr [eax+0ch], 1

redraw_obstacle:
        mov edi, dword ptr [esp+010h]
        mov ecx, esi
        push edi
        call OtRaftingObstacleResolveDependency_004267b0_NakedCall
        push 0
        mov ecx, esi
        push edi
        mov dword ptr [esi+050h], eax
        call OtRaftingObstacleRenderDependency_004267b0_NakedCall

done:
        pop edi
        pop esi
        pop ebx
        ret 8
    }
}
#endif
