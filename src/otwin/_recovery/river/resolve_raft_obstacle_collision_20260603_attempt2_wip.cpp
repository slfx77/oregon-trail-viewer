// Isolated recovery attempt for OtResolveRaftObstacleCollision @ 0x00426ed0.
//
// Disabled by default so unfinished source cannot perturb the normal
// match-candidate link image.

#ifndef OTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260603_ATTEMPT2_WIP
#define OTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260603_ATTEMPT2_WIP 0
#endif

#if OTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260603_ATTEMPT2_WIP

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
struct RaftObstacleCollisionState_00426ed0_Attempt2 {
    char reserved_00[0x58];
    const char* crash_wave_resource;
    char reserved_5c[0x20];
    int raft;
    int obstacles[3];

    void OtRenderRaftSpriteRowDependency_20260603_Attempt2(void* dc, int layer);
    int OtResolveRaftObstacleCollision_20260603_Attempt2(void* dc);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

int RaftObstacleCollisionState_00426ed0_Attempt2::
    OtResolveRaftObstacleCollision_20260603_Attempt2(void* dc)
{
    int self;
    int result;
    int raft_y;
    int slot;
    register unsigned int raft_width;
    register int raft_x;
    register unsigned int raft_height;
    int* obstacle_slot;
    int raft_bottom;
    int obstacle_height_local;
    int obstacle;
    register int obstacle_x;
    register unsigned int obstacle_width;
    register int obstacle_y;
    register unsigned int obstacle_height;

    self = (int)this;
    obstacle = *(int*)(self + 0x7c);
    result = 0;
    raft_y = (int)*(short*)(obstacle + 0x2a);
    slot = 1;
    raft_width = (unsigned int)*(unsigned short*)(obstacle + 0x2c);
    raft_x = (int)*(short*)(obstacle + 0x28);
    raft_height = (unsigned int)*(unsigned short*)(obstacle + 0x2e);
    obstacle_slot = (int*)(self + 0x80);

    do {
        obstacle = *obstacle_slot;
        if (*(short*)(obstacle + 0x1e) != 0) {
            obstacle_width = (unsigned int)*(unsigned short*)(obstacle + 0x2c);
            obstacle_height = (unsigned int)*(unsigned short*)(obstacle + 0x2e);
            obstacle_x = (int)*(short*)(obstacle + 0x28);
            obstacle_y = (int)*(short*)(obstacle + 0x2a);
            obstacle_height_local = (int)obstacle_height;
            raft_bottom = (int)(raft_y + raft_height - 1);

            if (obstacle_y + 10 <= raft_bottom) {
                if ((int)(obstacle_y + obstacle_height - 10) >= raft_y) {
                    if (obstacle_y + 20 > raft_bottom) {
                        if ((int)(raft_x + raft_width - 1) < obstacle_x + 30) {
                            goto next_obstacle;
                        }
                        if ((int)(obstacle_x + obstacle_width - 31) < raft_x) {
                            goto next_obstacle;
                        }
                    }

                    if (obstacle_y + 30 > raft_bottom) {
                        if ((int)(raft_x + raft_width - 1) < obstacle_x + 20) {
                            goto next_obstacle;
                        }
                        if ((int)(obstacle_x + obstacle_width - 21) < raft_x) {
                            goto next_obstacle;
                        }
                    }

                    if (obstacle_y + 35 > raft_bottom) {
                        if ((int)(raft_x + raft_width - 1) < obstacle_x + 15) {
                            goto next_obstacle;
                        }
                        if ((int)(obstacle_x + obstacle_width - 16) < raft_x) {
                            goto next_obstacle;
                        }
                    }

                    obstacle_height_local = obstacle_y + obstacle_height_local - 21;
                    if (raft_y >= obstacle_height_local) {
                        goto next_obstacle;
                    }
                    if ((int)(raft_x + raft_width - 1) < obstacle_x + 10) {
                        goto next_obstacle;
                    }
                    if ((int)(obstacle_x + obstacle_width - 11) < raft_x) {
                        goto next_obstacle;
                    }
                    if (raft_y >= obstacle_height_local) {
                        goto next_obstacle;
                    }

                    if (obstacle_x + ((int)obstacle_width >> 1) >
                        raft_x + ((int)raft_width >> 1)) {
                        *(short*)(*(int*)(self + 0x7c) + 0x0c) = 3;
                    } else {
                        *(short*)(*(int*)(self + 0x7c) + 0x0c) = 5;
                    }

                    OtRenderRaftSpriteRowDependency_20260603_Attempt2(dc, 0);
                    result = slot;
                    if (g_waveAudioEnabled != 0) {
                        if (g_waveAudioAvailable != 0) {
                            OtCloseWaveAudioDevice_0040d0a0_RealCpp();
                        }
                        sndPlaySoundA(0, 0);
                        sndPlaySoundA(*(const char**)(self + 0x58), 5);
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

void RaftObstacleCollisionState_00426ed0_Attempt2::
    OtRenderRaftSpriteRowDependency_20260603_Attempt2(void*, int)
{
}

#pragma optimize("", on)

#endif
