// Isolated recovery candidate for OtResolveRaftObstacleCollision @ 0x00426ed0.
//
// Disabled by default so unfinished source cannot perturb the normal
// match-candidate link image.

#ifndef OTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260605_RECCMP_WIP
#define OTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) int __stdcall sndPlaySoundA(
    const char* sound,
    unsigned int flags);

extern "C" int g_waveAudioEnabled;
extern "C" int g_waveAudioAvailable;
extern "C" void __cdecl OtCloseWaveAudioDevice_0040d0a0_RealCpp();

#pragma comment(lib, "winmm.lib")

#pragma pack(push, 1)
struct RaftObstacleCollisionSprite_00426ed0_20260605 {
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

struct RaftObstacleCollisionState_00426ed0_20260605 {
    char reserved_00[0x58];
    const char* crash_wave_resource;
    char reserved_5c[0x20];
    RaftObstacleCollisionSprite_00426ed0_20260605* raft;
    RaftObstacleCollisionSprite_00426ed0_20260605* obstacles[3];

    void OtRenderRaftSpriteRowDependency_20260605(void* dc, int layer);
    int OtResolveRaftObstacleCollision_20260605_Reccmp(void* dc);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

int RaftObstacleCollisionState_00426ed0_20260605::
    OtResolveRaftObstacleCollision_20260605_Reccmp(void* dc)
{
    int result;
    RaftObstacleCollisionSprite_00426ed0_20260605* raft_sprite;
    int raft_y;
    int raft_bottom;
    int slot;
    int raft_x;
    int raft_width;
    int raft_height;
    RaftObstacleCollisionSprite_00426ed0_20260605** obstacle_slot;

    raft_sprite = raft;
    result = 0;
    raft_y = raft_sprite->y;
    slot = 1;
    raft_width = raft_sprite->width;
    raft_x = raft_sprite->x;
    raft_height = raft_sprite->height;
    obstacle_slot = &obstacles[0];

    do {
        RaftObstacleCollisionSprite_00426ed0_20260605* obstacle =
            *obstacle_slot;
        if (obstacle->active != 0) {
            int obstacle_x = obstacle->x;
            int obstacle_width = obstacle->width;
            int obstacle_y = obstacle->y;
            int obstacle_height = obstacle->height;
            int obstacle_bottom;

            raft_bottom = raft_height + raft_y - 1;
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

                    OtRenderRaftSpriteRowDependency_20260605(dc, 0);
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

void RaftObstacleCollisionState_00426ed0_20260605::
    OtRenderRaftSpriteRowDependency_20260605(void*, int)
{
}

#pragma optimize("", on)

#endif
