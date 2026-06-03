// Isolated recovery candidate for OtResolveRaftObstacleCollision @ 0x00426ed0.
//
// Keep this TU disabled by default while the function is not byte-closed so it
// does not perturb the normal match-candidate link order.

#ifndef OTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260603_WIP
#define OTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260603_WIP 0
#endif

#if OTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260603_WIP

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
struct RaftObstacleCollisionSprite_00426ed0_20260603 {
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

struct RaftObstacleCollisionState_00426ed0_20260603 {
    char reserved_00[0x58];
    const char* crash_wave_resource;
    char reserved_5c[0x20];
    RaftObstacleCollisionSprite_00426ed0_20260603* raft;
    RaftObstacleCollisionSprite_00426ed0_20260603* obstacles[3];

    void OtRenderRaftSpriteRowDependency_20260603(void* dc, int layer);
    int OtResolveRaftObstacleCollision_20260603(void* dc);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

int RaftObstacleCollisionState_00426ed0_20260603::
    OtResolveRaftObstacleCollision_20260603(void* dc)
{
    int obstacle_height;
    unsigned short raft_width_u;
    int obstacle;
    unsigned int obstacle_width_u;
    int raft_y;
    int obstacle_y;
    int obstacle_x;
    int raft_x;
    unsigned int raft_height_u;
    int raft_bottom;
    int* obstacle_slot;
    int result;
    int slot;

    obstacle = *(int*)((char*)this + 0x7c);
    result = 0;
    raft_y = (int)*(short*)(obstacle + 0x2a);
    slot = 1;
    raft_width_u = *(unsigned short*)(obstacle + 0x2c);
    raft_x = (int)*(short*)(obstacle + 0x28);
    raft_height_u = (unsigned int)*(unsigned short*)(obstacle + 0x2e);
    obstacle_slot = (int*)((char*)this + 0x80);

    do {
        obstacle = *obstacle_slot;
        if (*(short*)(obstacle + 0x1e) != 0) {
            obstacle_x = (int)*(short*)(obstacle + 0x28);
            obstacle_width_u = (unsigned int)*(unsigned short*)(obstacle + 0x2c);
            obstacle_y = (int)*(short*)(obstacle + 0x2a);
            obstacle_height = (int)*(unsigned short*)(obstacle + 0x2e);
            raft_bottom = (int)((raft_height_u - 1) + raft_y);
            if (obstacle_y + 10 <= raft_bottom) {
                int obstacle_bottom = obstacle_y + obstacle_height - 10;
                if (raft_y <= obstacle_bottom) {
                    if (obstacle_y + 20 > raft_bottom) {
                        if ((int)(raft_x + raft_width_u - 1) <
                            obstacle_x + 30) {
                            goto next_obstacle;
                        }
                        if ((int)(obstacle_x + obstacle_width_u - 31) <
                            raft_x) {
                            goto next_obstacle;
                        }
                    }

                    if (obstacle_y + 30 > raft_bottom) {
                        if ((int)(raft_x + raft_width_u - 1) <
                            obstacle_x + 20) {
                            goto next_obstacle;
                        }
                        if ((int)(obstacle_x + obstacle_width_u - 21) <
                            raft_x) {
                            goto next_obstacle;
                        }
                    }

                    if (obstacle_y + 35 > raft_bottom) {
                        if ((int)(raft_x + raft_width_u - 1) <
                            obstacle_x + 15) {
                            goto next_obstacle;
                        }
                        if ((int)(obstacle_x + obstacle_width_u - 16) <
                            raft_x) {
                            goto next_obstacle;
                        }
                    }

                    obstacle_bottom = obstacle_y + obstacle_height - 21;
                    if (raft_y >= obstacle_bottom) {
                        goto next_obstacle;
                    }
                    if ((int)(raft_x + raft_width_u - 1) < obstacle_x + 10) {
                        goto next_obstacle;
                    }
                    if ((int)(obstacle_x + obstacle_width_u - 11) < raft_x) {
                        goto next_obstacle;
                    }
                    if (raft_y >= obstacle_bottom) {
                        goto next_obstacle;
                    }

                    if (obstacle_x + ((int)obstacle_width_u >> 1) >
                        raft_x + ((int)raft_width_u >> 1)) {
                        (*(RaftObstacleCollisionSprite_00426ed0_20260603**)
                            ((char*)this + 0x7c))->movement_state = 3;
                    } else {
                        (*(RaftObstacleCollisionSprite_00426ed0_20260603**)
                            ((char*)this + 0x7c))->movement_state = 5;
                    }

                    OtRenderRaftSpriteRowDependency_20260603(dc, 0);
                    result = slot;
                    if (g_waveAudioEnabled != 0) {
                        if (g_waveAudioAvailable != 0) {
                            OtCloseWaveAudioDevice_0040d0a0_RealCpp();
                        }
                        sndPlaySoundA(0, 0);
                        sndPlaySoundA(
                            *(const char**)((char*)this + 0x58),
                            5);
                    }
                }
            }
        }

next_obstacle:
        ++obstacle_slot;
        ++slot;
    } while (slot < 4);

    return result;
}

void RaftObstacleCollisionState_00426ed0_20260603::
    OtRenderRaftSpriteRowDependency_20260603(void*, int)
{
}

#pragma optimize("", on)

#endif
