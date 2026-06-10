// Default-disabled source-shape probes for FUN_00426880 / 0x00426880.
//
// Enable with /DOTWIN_ENABLE_RAFTING_OBSTACLE_ADVANCE_20260605_WIP.

#if defined(OTWIN_ENABLE_RAFTING_OBSTACLE_ADVANCE_20260605_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

#pragma comment(lib, "winmm.lib")

#pragma pack(push, 1)
struct RaftingAdvanceSprite_00426880 {
    unsigned long last_update_time;
    unsigned long update_interval;
    char reserved_08[0x20];
    short x;
    short y;

    void OtExtractSpriteRegionToBufferDependency_00426880(
        void* scratch_buffer,
        void* base_bitmap);
    void OtCompositeSpriteIntoBufferDependency_00426880(
        RaftingAdvanceSprite_00426880* destination_region,
        void* base_bitmap,
        void* scratch_buffer);
    void OtBlitSpriteBufferDependency_00426880(
        void* dc,
        void* scratch_buffer,
        void* base_bitmap);
};

struct RaftingAdvanceState_00426880 {
    char reserved_00[0x2c];
    int obstacle_frame;
    char reserved_30[0x40];
    void* base_bitmap;
    void* scratch_buffer;
    RaftingAdvanceSprite_00426880* obstacle;

    int OtRaftingObstacleAdvanceA_00426880(void* dc);
    int OtRaftingObstacleAdvanceB_00426880(void* dc);
    int OtRaftingObstacleAdvanceC_00426880(void* dc);
    int OtRaftingObstacleAdvanceD_00426880(void* dc);
    int OtRaftingObstacleAdvanceE_00426880(void* dc);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma optimize("y", on)

void RaftingAdvanceSprite_00426880::
    OtExtractSpriteRegionToBufferDependency_00426880(
        void*,
        void*)
{
}

void RaftingAdvanceSprite_00426880::
    OtCompositeSpriteIntoBufferDependency_00426880(
        RaftingAdvanceSprite_00426880*,
        void*,
        void*)
{
}

void RaftingAdvanceSprite_00426880::
    OtBlitSpriteBufferDependency_00426880(
        void*,
        void*,
        void*)
{
}

int RaftingAdvanceState_00426880::OtRaftingObstacleAdvanceA_00426880(
    void* dc)
{
    int frames[60];
    unsigned long now;
    RaftingAdvanceSprite_00426880* sprite;

    frames[0] = 0x21c;
    frames[1] = 0x21c;
    frames[2] = 0x21c;
    frames[3] = 0x21d;
    frames[4] = 0x21d;
    frames[5] = 0x21d;
    frames[6] = 0x21e;
    frames[7] = 0x21e;
    frames[8] = 0x21e;
    frames[9] = 0x21f;
    frames[10] = 0x21f;
    frames[11] = 0x220;
    frames[12] = 0x220;
    frames[13] = 0x220;
    frames[14] = 0x220;
    frames[19] = 0x224;
    frames[15] = 0x222;
    frames[16] = 0x222;
    frames[17] = 0x222;
    frames[18] = 0x222;
    frames[20] = 0x224;
    frames[21] = 0x224;
    frames[24] = 0x224;
    frames[25] = 0x224;
    frames[22] = 0x226;
    frames[27] = 0x222;
    frames[30] = 0x21f;
    frames[31] = 0x21f;
    frames[28] = 0x221;
    frames[29] = 0x221;
    frames[32] = 0x21d;
    frames[33] = 0x21b;
    frames[34] = 0x21b;
    frames[23] = 0x226;
    frames[26] = 0x223;
    frames[35] = 0x219;
    frames[36] = 0x217;
    frames[37] = 0x217;
    frames[38] = 0x215;
    frames[39] = 0x215;
    frames[40] = 0x212;
    frames[41] = 0x212;
    frames[42] = 0x210;
    frames[43] = 0x210;
    frames[44] = 0x20f;
    frames[45] = 0x20f;
    frames[48] = 0x20c;
    frames[46] = 0x20d;
    frames[47] = 0x20d;
    frames[49] = 0x20b;
    frames[50] = 0x20b;
    frames[51] = 0x20c;
    frames[52] = 0x20d;
    frames[53] = 0x20d;
    frames[54] = 0x20d;
    frames[55] = 0x20e;
    frames[56] = 0x20e;
    frames[57] = 0x20e;
    frames[58] = 0x20e;
    frames[59] = 0x20e;

    now = timeGetTime();
    sprite = obstacle;
    if (now - sprite->last_update_time < sprite->update_interval) {
        return 0;
    }

    sprite->last_update_time = now;
    sprite->y = static_cast<short>(sprite->y - 6);
    sprite->x = static_cast<short>(frames[obstacle_frame] - 0x2f);
    ++obstacle_frame;
    sprite->OtExtractSpriteRegionToBufferDependency_00426880(
        scratch_buffer,
        base_bitmap);
    sprite->OtCompositeSpriteIntoBufferDependency_00426880(
        sprite,
        base_bitmap,
        scratch_buffer);
    sprite->OtBlitSpriteBufferDependency_00426880(
        dc,
        scratch_buffer,
        base_bitmap);
    return !(obstacle_frame - 0x39);
}

int RaftingAdvanceState_00426880::OtRaftingObstacleAdvanceB_00426880(
    void* dc)
{
    int frames[60];
    unsigned long now;
    register RaftingAdvanceState_00426880* state;
    register RaftingAdvanceSprite_00426880* sprite;

    state = this;
    frames[0] = 0x21c;
    frames[1] = 0x21c;
    frames[2] = 0x21c;
    frames[3] = 0x21d;
    frames[4] = 0x21d;
    frames[5] = 0x21d;
    frames[6] = 0x21e;
    frames[7] = 0x21e;
    frames[8] = 0x21e;
    frames[9] = 0x21f;
    frames[10] = 0x21f;
    frames[11] = 0x220;
    frames[12] = 0x220;
    frames[13] = 0x220;
    frames[14] = 0x220;
    frames[19] = 0x224;
    frames[15] = 0x222;
    frames[16] = 0x222;
    frames[17] = 0x222;
    frames[18] = 0x222;
    frames[20] = 0x224;
    frames[21] = 0x224;
    frames[24] = 0x224;
    frames[25] = 0x224;
    frames[22] = 0x226;
    frames[27] = 0x222;
    frames[30] = 0x21f;
    frames[31] = 0x21f;
    frames[28] = 0x221;
    frames[29] = 0x221;
    frames[32] = 0x21d;
    frames[33] = 0x21b;
    frames[34] = 0x21b;
    frames[23] = 0x226;
    frames[26] = 0x223;
    frames[35] = 0x219;
    frames[36] = 0x217;
    frames[37] = 0x217;
    frames[38] = 0x215;
    frames[39] = 0x215;
    frames[40] = 0x212;
    frames[41] = 0x212;
    frames[42] = 0x210;
    frames[43] = 0x210;
    frames[44] = 0x20f;
    frames[45] = 0x20f;
    frames[48] = 0x20c;
    frames[46] = 0x20d;
    frames[47] = 0x20d;
    frames[49] = 0x20b;
    frames[50] = 0x20b;
    frames[51] = 0x20c;
    frames[52] = 0x20d;
    frames[53] = 0x20d;
    frames[54] = 0x20d;
    frames[55] = 0x20e;
    frames[56] = 0x20e;
    frames[57] = 0x20e;
    frames[58] = 0x20e;
    frames[59] = 0x20e;

    now = timeGetTime();
    sprite = state->obstacle;
    if (now - sprite->last_update_time < sprite->update_interval) {
        return 0;
    }

    sprite->last_update_time = now;
    sprite->y = static_cast<short>(sprite->y - 6);
    sprite->x = static_cast<short>(frames[state->obstacle_frame] - 0x2f);
    ++state->obstacle_frame;
    sprite->OtExtractSpriteRegionToBufferDependency_00426880(
        state->scratch_buffer,
        state->base_bitmap);
    sprite->OtCompositeSpriteIntoBufferDependency_00426880(
        sprite,
        state->base_bitmap,
        state->scratch_buffer);
    sprite->OtBlitSpriteBufferDependency_00426880(
        dc,
        state->scratch_buffer,
        state->base_bitmap);
    return !(state->obstacle_frame - 0x39);
}

int RaftingAdvanceState_00426880::OtRaftingObstacleAdvanceC_00426880(
    void* dc)
{
    int frames[60];
    unsigned long now;

    frames[0] = 0x21c;
    frames[1] = 0x21c;
    frames[2] = 0x21c;
    frames[3] = 0x21d;
    frames[4] = 0x21d;
    frames[5] = 0x21d;
    frames[6] = 0x21e;
    frames[7] = 0x21e;
    frames[8] = 0x21e;
    frames[9] = 0x21f;
    frames[10] = 0x21f;
    frames[11] = 0x220;
    frames[12] = 0x220;
    frames[13] = 0x220;
    frames[14] = 0x220;
    frames[19] = 0x224;
    frames[15] = 0x222;
    frames[16] = 0x222;
    frames[17] = 0x222;
    frames[18] = 0x222;
    frames[20] = 0x224;
    frames[21] = 0x224;
    frames[24] = 0x224;
    frames[25] = 0x224;
    frames[22] = 0x226;
    frames[27] = 0x222;
    frames[30] = 0x21f;
    frames[31] = 0x21f;
    frames[28] = 0x221;
    frames[29] = 0x221;
    frames[32] = 0x21d;
    frames[33] = 0x21b;
    frames[34] = 0x21b;
    frames[23] = 0x226;
    frames[26] = 0x223;
    frames[35] = 0x219;
    frames[36] = 0x217;
    frames[37] = 0x217;
    frames[38] = 0x215;
    frames[39] = 0x215;
    frames[40] = 0x212;
    frames[41] = 0x212;
    frames[42] = 0x210;
    frames[43] = 0x210;
    frames[44] = 0x20f;
    frames[45] = 0x20f;
    frames[48] = 0x20c;
    frames[46] = 0x20d;
    frames[47] = 0x20d;
    frames[49] = 0x20b;
    frames[50] = 0x20b;
    frames[51] = 0x20c;
    frames[52] = 0x20d;
    frames[53] = 0x20d;
    frames[54] = 0x20d;
    frames[55] = 0x20e;
    frames[56] = 0x20e;
    frames[57] = 0x20e;
    frames[58] = 0x20e;
    frames[59] = 0x20e;

    now = timeGetTime();
    if (now - obstacle->last_update_time < obstacle->update_interval) {
        return 0;
    }

    obstacle->last_update_time = now;
    obstacle->y = static_cast<short>(obstacle->y - 6);
    obstacle->x = static_cast<short>(frames[obstacle_frame] - 0x2f);
    ++obstacle_frame;
    obstacle->OtExtractSpriteRegionToBufferDependency_00426880(
        scratch_buffer,
        base_bitmap);
    obstacle->OtCompositeSpriteIntoBufferDependency_00426880(
        obstacle,
        base_bitmap,
        scratch_buffer);
    obstacle->OtBlitSpriteBufferDependency_00426880(
        dc,
        scratch_buffer,
        base_bitmap);
    return !(obstacle_frame - 0x39);
}

int RaftingAdvanceState_00426880::OtRaftingObstacleAdvanceD_00426880(
    void* dc)
{
    volatile int frames[60];
    unsigned long now;

    frames[0] = 0x21c;
    frames[1] = 0x21c;
    frames[2] = 0x21c;
    frames[3] = 0x21d;
    frames[4] = 0x21d;
    frames[5] = 0x21d;
    frames[6] = 0x21e;
    frames[7] = 0x21e;
    frames[8] = 0x21e;
    frames[9] = 0x21f;
    frames[10] = 0x21f;
    frames[11] = 0x220;
    frames[12] = 0x220;
    frames[13] = 0x220;
    frames[14] = 0x220;
    frames[19] = 0x224;
    frames[15] = 0x222;
    frames[16] = 0x222;
    frames[17] = 0x222;
    frames[18] = 0x222;
    frames[20] = 0x224;
    frames[21] = 0x224;
    frames[24] = 0x224;
    frames[25] = 0x224;
    frames[22] = 0x226;
    frames[27] = 0x222;
    frames[30] = 0x21f;
    frames[31] = 0x21f;
    frames[28] = 0x221;
    frames[29] = 0x221;
    frames[32] = 0x21d;
    frames[33] = 0x21b;
    frames[34] = 0x21b;
    frames[23] = 0x226;
    frames[26] = 0x223;
    frames[35] = 0x219;
    frames[36] = 0x217;
    frames[37] = 0x217;
    frames[38] = 0x215;
    frames[39] = 0x215;
    frames[40] = 0x212;
    frames[41] = 0x212;
    frames[42] = 0x210;
    frames[43] = 0x210;
    frames[44] = 0x20f;
    frames[45] = 0x20f;
    frames[48] = 0x20c;
    frames[46] = 0x20d;
    frames[47] = 0x20d;
    frames[49] = 0x20b;
    frames[50] = 0x20b;
    frames[51] = 0x20c;
    frames[52] = 0x20d;
    frames[53] = 0x20d;
    frames[54] = 0x20d;
    frames[55] = 0x20e;
    frames[56] = 0x20e;
    frames[57] = 0x20e;
    frames[58] = 0x20e;
    frames[59] = 0x20e;

    now = timeGetTime();
    if (now - obstacle->last_update_time < obstacle->update_interval) {
        return 0;
    }

    obstacle->last_update_time = now;
    obstacle->y = static_cast<short>(obstacle->y - 6);
    obstacle->x = static_cast<short>(frames[obstacle_frame] - 0x2f);
    ++obstacle_frame;
    obstacle->OtExtractSpriteRegionToBufferDependency_00426880(
        scratch_buffer,
        base_bitmap);
    obstacle->OtCompositeSpriteIntoBufferDependency_00426880(
        obstacle,
        base_bitmap,
        scratch_buffer);
    obstacle->OtBlitSpriteBufferDependency_00426880(
        dc,
        scratch_buffer,
        base_bitmap);
    return !(obstacle_frame - 0x39);
}

int RaftingAdvanceState_00426880::OtRaftingObstacleAdvanceE_00426880(
    void* dc)
{
    int frames[60] = {
        0x21c,
        0x21c,
        0x21c,
        0x21d,
        0x21d,
        0x21d,
        0x21e,
        0x21e,
        0x21e,
        0x21f,
        0x21f,
        0x220,
        0x220,
        0x220,
        0x220,
        0x222,
        0x222,
        0x222,
        0x222,
        0x224,
        0x224,
        0x224,
        0x226,
        0x226,
        0x224,
        0x224,
        0x223,
        0x222,
        0x221,
        0x221,
        0x21f,
        0x21f,
        0x21d,
        0x21b,
        0x21b,
        0x219,
        0x217,
        0x217,
        0x215,
        0x215,
        0x212,
        0x212,
        0x210,
        0x210,
        0x20f,
        0x20f,
        0x20d,
        0x20d,
        0x20c,
        0x20b,
        0x20b,
        0x20c,
        0x20d,
        0x20d,
        0x20d,
        0x20e,
        0x20e,
        0x20e,
        0x20e,
        0x20e,
    };
    unsigned long now;

    now = timeGetTime();
    if (now - obstacle->last_update_time < obstacle->update_interval) {
        return 0;
    }

    obstacle->last_update_time = now;
    obstacle->y = static_cast<short>(obstacle->y - 6);
    obstacle->x = static_cast<short>(frames[obstacle_frame] - 0x2f);
    ++obstacle_frame;
    obstacle->OtExtractSpriteRegionToBufferDependency_00426880(
        scratch_buffer,
        base_bitmap);
    obstacle->OtCompositeSpriteIntoBufferDependency_00426880(
        obstacle,
        base_bitmap,
        scratch_buffer);
    obstacle->OtBlitSpriteBufferDependency_00426880(
        dc,
        scratch_buffer,
        base_bitmap);
    return !(obstacle_frame - 0x39);
}

#pragma optimize("", on)

#endif
