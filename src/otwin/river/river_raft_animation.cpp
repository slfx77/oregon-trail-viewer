// Semantic recovery candidates for rafting animation timing and blits.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *StretchDIBitsFn_00426ad0)(
    void* dc,
    int dest_x,
    int dest_y,
    int dest_width,
    int dest_height,
    int src_x,
    int src_y,
    int src_width,
    int src_height,
    const void* bits,
    const void* bitmap_info,
    unsigned int usage,
    unsigned long raster_op);

extern "C" unsigned int (__stdcall *PTR_GetTickCount_00426ad0)() = 0;
extern "C" StretchDIBitsFn_00426ad0 PTR_StretchDIBits_00426ad0 = 0;

extern "C" __declspec(dllimport) unsigned int __stdcall timeGetTime();
extern "C" __declspec(dllimport) int __stdcall StretchDIBits(
    void* dc,
    int dest_x,
    int dest_y,
    int dest_width,
    int dest_height,
    int src_x,
    int src_y,
    int src_width,
    int src_height,
    const void* bits,
    const void* bitmap_info,
    unsigned int usage,
    unsigned long raster_op);

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "winmm.lib")

#pragma pack(push, 1)
struct RaftAnimationState_00426ad0 {
    char reserved_00[0x38];
    void* bitmap_bits;
    char reserved_3c[4];
    void* bitmap_info;
    unsigned int last_tick;
    int frame_index;

    void OtRiver_TickRaftAnimation_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationAlt1_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationAlt2_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationAlt3_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationAlt4_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationAlt5_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationAlt6_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationAlt7_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationAlt8_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationAlt11_00426ad0_RealCpp(void* dc);
};

struct RaftAnimationStateVolatile_00426ad0 {
    char reserved_00[0x38];
    void* volatile bitmap_bits;
    char reserved_3c[4];
    void* volatile bitmap_info;
    unsigned int last_tick;
    int frame_index;

    void OtRiver_TickRaftAnimationAlt9_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationAlt10_00426ad0_RealCpp(void* dc);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

#pragma optimize("w", on)
void RaftAnimationState_00426ad0::OtRiver_TickRaftAnimation_00426ad0_RealCpp(
    void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationState_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        register void* bits = state->bitmap_bits;

        state->last_tick = tick;

        StretchDIBits(
            target_dc,
            0x34,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0x4c,
            0x48,
            0x4c,
            bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        StretchDIBits(
            target_dc,
            0x19c,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0,
            0x48,
            0x4c,
            state->bitmap_bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}
#pragma optimize("w", off)

void RaftAnimationState_00426ad0::OtRiver_TickRaftAnimationAlt4_00426ad0_RealCpp(
    void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationState_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        state->last_tick = tick;
        register void* bits = state->bitmap_bits;

        StretchDIBits(
            target_dc,
            0x34,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0x4c,
            0x48,
            0x4c,
            bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        StretchDIBits(
            target_dc,
            0x19c,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0,
            0x48,
            0x4c,
            state->bitmap_bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationState_00426ad0::OtRiver_TickRaftAnimationAlt5_00426ad0_RealCpp(
    void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationState_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        state->last_tick = tick;

        StretchDIBits(
            target_dc,
            0x34,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0x4c,
            0x48,
            0x4c,
            state->bitmap_bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        StretchDIBits(
            target_dc,
            0x19c,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0,
            0x48,
            0x4c,
            state->bitmap_bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationState_00426ad0::OtRiver_TickRaftAnimationAlt6_00426ad0_RealCpp(
    void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationState_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        register void* bits = state->bitmap_bits;

        StretchDIBits(
            target_dc,
            0x34,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0x4c,
            0x48,
            0x4c,
            bits,
            (state->last_tick = tick, state->bitmap_info),
            1,
            0x00cc0020ul);

        StretchDIBits(
            target_dc,
            0x19c,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0,
            0x48,
            0x4c,
            state->bitmap_bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationState_00426ad0::OtRiver_TickRaftAnimationAlt11_00426ad0_RealCpp(
    void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationState_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        register void* bits;

        StretchDIBits(
            target_dc,
            0x34,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0x4c,
            0x48,
            0x4c,
            bits,
            (state->last_tick = tick, state->bitmap_info),
            (bits = state->bitmap_bits, 1),
            0x00cc0020ul);

        StretchDIBits(
            target_dc,
            0x19c,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0,
            0x48,
            0x4c,
            state->bitmap_bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationState_00426ad0::OtRiver_TickRaftAnimationAlt7_00426ad0_RealCpp(
    void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationState_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        StretchDIBits(
            target_dc,
            0x34,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0x4c,
            0x48,
            0x4c,
            state->bitmap_bits,
            (state->last_tick = tick, state->bitmap_info),
            1,
            0x00cc0020ul);

        StretchDIBits(
            target_dc,
            0x19c,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0,
            0x48,
            0x4c,
            state->bitmap_bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationState_00426ad0::OtRiver_TickRaftAnimationAlt8_00426ad0_RealCpp(
    void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationState_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        void* bits;
        void* info;

        StretchDIBits(
            target_dc,
            0x34,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0x4c,
            0x48,
            0x4c,
            bits,
            (state->last_tick = tick, state->bitmap_info),
            (bits = state->bitmap_bits, 1),
            0x00cc0020ul);

        StretchDIBits(
            target_dc,
            0x19c,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0,
            0x48,
            0x4c,
            bits,
            (info = state->bitmap_info,
             bits = state->bitmap_bits,
             info),
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationStateVolatile_00426ad0::
    OtRiver_TickRaftAnimationAlt9_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateVolatile_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        state->last_tick = tick;

        StretchDIBits(
            target_dc,
            0x34,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0x4c,
            0x48,
            0x4c,
            state->bitmap_bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        StretchDIBits(
            target_dc,
            0x19c,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0,
            0x48,
            0x4c,
            state->bitmap_bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationStateVolatile_00426ad0::
    OtRiver_TickRaftAnimationAlt10_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateVolatile_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        void* bits;
        void* info;

        StretchDIBits(
            target_dc,
            0x34,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0x4c,
            0x48,
            0x4c,
            bits,
            (state->last_tick = tick, state->bitmap_info),
            (bits = state->bitmap_bits, 1),
            0x00cc0020ul);

        StretchDIBits(
            target_dc,
            0x19c,
            0x13,
            0x48,
            0x4c,
            state->frame_index * 0x48,
            0,
            0x48,
            0x4c,
            bits,
            (info = state->bitmap_info,
             bits = state->bitmap_bits,
             info),
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationState_00426ad0::OtRiver_TickRaftAnimationAlt1_00426ad0_RealCpp(
    void* dc)
{
    register RaftAnimationState_00426ad0* state = this;
    register unsigned int tick = PTR_GetTickCount_00426ad0();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        state->last_tick = tick;

        PTR_StretchDIBits_00426ad0(
            dc,
            0x34,
            0x13,
            0x48,
            0x4c,
            (state->frame_index << 3) +
                ((state->frame_index << 3) << 3),
            0x4c,
            0x48,
            0x4c,
            state->bitmap_bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        PTR_StretchDIBits_00426ad0(
            dc,
            0x19c,
            0x13,
            0x48,
            0x4c,
            (state->frame_index << 3) +
                ((state->frame_index << 3) << 3),
            0,
            0x48,
            0x4c,
            state->bitmap_bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationState_00426ad0::OtRiver_TickRaftAnimationAlt2_00426ad0_RealCpp(
    void* dc)
{
    register RaftAnimationState_00426ad0* state = this;
    register unsigned int tick = PTR_GetTickCount_00426ad0();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        state->last_tick = tick;

        register StretchDIBitsFn_00426ad0 stretch =
            PTR_StretchDIBits_00426ad0;

        stretch(
            dc,
            0x34,
            0x13,
            0x48,
            0x4c,
            (state->frame_index << 3) +
                ((state->frame_index << 3) << 3),
            0x4c,
            0x48,
            0x4c,
            state->bitmap_bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        stretch(
            dc,
            0x19c,
            0x13,
            0x48,
            0x4c,
            (state->frame_index << 3) +
                ((state->frame_index << 3) << 3),
            0,
            0x48,
            0x4c,
            state->bitmap_bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationState_00426ad0::OtRiver_TickRaftAnimationAlt3_00426ad0_RealCpp(
    void* dc)
{
    register RaftAnimationState_00426ad0* state = this;
    register unsigned int tick = PTR_GetTickCount_00426ad0();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        register StretchDIBitsFn_00426ad0 stretch;
        register void* bits;
        register void* bitmap_info;

        bits = state->bitmap_bits;
        bitmap_info = state->bitmap_info;
        state->last_tick = tick;
        stretch = PTR_StretchDIBits_00426ad0;

        stretch(
            dc,
            0x34,
            0x13,
            0x48,
            0x4c,
            (state->frame_index << 3) +
                ((state->frame_index << 3) << 3),
            0x4c,
            0x48,
            0x4c,
            bits,
            bitmap_info,
            1,
            0x00cc0020ul);

        bitmap_info = state->bitmap_info;
        bits = state->bitmap_bits;
        stretch(
            dc,
            0x19c,
            0x13,
            0x48,
            0x4c,
            (state->frame_index << 3) +
                ((state->frame_index << 3) << 3),
            0,
            0x48,
            0x4c,
            bits,
            bitmap_info,
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

#pragma optimize("", on)
