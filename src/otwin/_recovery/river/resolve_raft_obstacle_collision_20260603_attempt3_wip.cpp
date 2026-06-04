// Isolated recovery attempt for OtResolveRaftObstacleCollision @ 0x00426ed0.
//
// Disabled by default so unfinished source cannot perturb the normal
// match-candidate link image.

#ifndef OTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260603_ATTEMPT3_WIP
#define OTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260603_ATTEMPT3_WIP 0
#endif

#if OTWIN_ENABLE_RESOLVE_RAFT_OBSTACLE_COLLISION_20260603_ATTEMPT3_WIP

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
struct RaftObstacleCollisionState_00426ed0_Attempt3 {
    char reserved_00[0x58];
    const char* crash_wave_resource;
    char reserved_5c[0x20];
    int raft;
    int obstacles[3];

    void OtRenderRaftSpriteRowDependency_20260603_Attempt3(void* dc, int layer);
    int OtResolveRaftObstacleCollision_20260603_Attempt3(void* dc);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

int RaftObstacleCollisionState_00426ed0_Attempt3::
    OtResolveRaftObstacleCollision_20260603_Attempt3(void* dc)
{
    int self;
    int raft_bottom;
    int raft_y;
    int slot;
    int obstacle_height;
    int* obstacle_slot;
    int result;
    unsigned int raft_height;
    int obstacle;
    register unsigned int obstacle_width;
    register int obstacle_y;
    register int obstacle_x;
    register int raft_x;
    register unsigned int raft_width;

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
        if (*(short*)(*obstacle_slot + 0x1e) != 0) {
            obstacle = *obstacle_slot;
            obstacle_x = (int)*(short*)(obstacle + 0x28);
            obstacle_width = (unsigned int)*(unsigned short*)(obstacle + 0x2c);
            obstacle_y = (int)*(short*)(obstacle + 0x2a);
            obstacle_height = (unsigned int)*(unsigned short*)(obstacle + 0x2e);
            raft_bottom = (int)(raft_y + raft_height - 1);

            if ((((((obstacle_y + 10 <= raft_bottom) &&
                    (raft_y <= obstacle_y + obstacle_height - 10)) &&
                   ((obstacle_y + 20 <= raft_bottom) ||
                    ((obstacle_x + 30 <=
                         (int)(raft_x + raft_width - 1)) &&
                     (raft_x <=
                         (int)(obstacle_x + obstacle_width - 31))))) &&
                  ((obstacle_y + 30 <= raft_bottom) ||
                   ((obstacle_x + 20 <=
                        (int)(raft_x + raft_width - 1)) &&
                    (raft_x <=
                        (int)(obstacle_x + obstacle_width - 21))))) &&
                 (((obstacle_y + 35 <= raft_bottom) ||
                   ((obstacle_x + 15 <=
                        (int)(raft_x + raft_width - 1)) &&
                    (raft_x <=
                        (int)(obstacle_x + obstacle_width - 16)))) &&
                  (raft_y < obstacle_y + obstacle_height - 21))) &&
                (((obstacle_x + 10 <=
                      (int)(raft_x + raft_width - 1)) &&
                  (raft_x <=
                      (int)(obstacle_x + obstacle_width - 11))) &&
                 (raft_y < obstacle_y + obstacle_height - 21))) {
                if (raft_x + ((int)raft_width >> 1) <
                    obstacle_x + ((int)obstacle_width >> 1)) {
                    *(short*)(*(int*)(self + 0x7c) + 0x0c) = 3;
                } else {
                    *(short*)(*(int*)(self + 0x7c) + 0x0c) = 5;
                }

                ((RaftObstacleCollisionState_00426ed0_Attempt3*)self)->
                    OtRenderRaftSpriteRowDependency_20260603_Attempt3(dc, 0);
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

        ++obstacle_slot;
        ++slot;
    } while (slot <= 3);

    return result;
}

void RaftObstacleCollisionState_00426ed0_Attempt3::
    OtRenderRaftSpriteRowDependency_20260603_Attempt3(void*, int)
{
}

#pragma optimize("", on)

#endif
