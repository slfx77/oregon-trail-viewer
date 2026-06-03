// Extra source-only probes for the raft animation tick blit schedule.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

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

typedef int (__stdcall *StretchDIBitsFnExtra_00426ad0)(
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
struct RaftAnimationStateExtra_00426ad0 {
    char reserved_00[0x38];
    void* bitmap_bits;
    char reserved_3c[4];
    void* bitmap_info;
    unsigned int last_tick;
    int frame_index;

    void OtRiver_TickRaftAnimationExtra1_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra2_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra3_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra4_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra5_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra6_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra7_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra8_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra9_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra10_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra11_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra12_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra13_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra14_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra15_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra16_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra17_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra18_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra19_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra20_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra21_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra22_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra23_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra24_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra25_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra26_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra27_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra28_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra29_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra30_00426ad0_RealCpp(void* dc);
    void OtRiver_TickRaftAnimationExtra31_00426ad0_RealCpp(void* dc);
#if 0
    // Scoped /Ow fixes the push/load schedule here but swaps EBX/EDI roles.
    void OtRiver_TickRaftAnimationExtra32_00426ad0_RealCpp(void* dc);
#endif
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra1_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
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
            (bits = state->bitmap_bits),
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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra2_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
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
            (bits = state->bitmap_bits),
            state->bitmap_info,
            (state->last_tick = tick, 1),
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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra3_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        register void* bits;
        register void* info;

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
            (info = state->bitmap_info, state->last_tick = tick, info),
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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra4_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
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
            state->bitmap_info,
            (state->last_tick = tick, 1),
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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra5_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        void* bits = state->bitmap_bits;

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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra6_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        const void* bits = state->bitmap_bits;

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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra7_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        register unsigned long raster_op = 0x00cc0020ul;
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
            raster_op);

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
            raster_op);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra8_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        unsigned long raster_op = 0x00cc0020ul;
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
            raster_op);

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
            raster_op);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra9_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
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
            (0x00cc0000ul | 0x20ul));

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
            (0x00cc0000ul | 0x20ul));

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra10_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        volatile void* bits = state->bitmap_bits;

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
            (const void*)bits,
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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra11_00426ad0_RealCpp(void* dc)
{
    void* target_dc = dc;
    RaftAnimationStateExtra_00426ad0* state = this;
    unsigned int tick = timeGetTime();
    unsigned int elapsed = tick - state->last_tick;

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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra12_00426ad0_RealCpp(void* dc)
{
    register RaftAnimationStateExtra_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        register void* bits = state->bitmap_bits;

        StretchDIBits(
            dc,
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
            dc,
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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra13_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        register void* bits = *(void**)((char*)state + 0x38);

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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra14_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        void** bits_slot = &state->bitmap_bits;
        register void* bits = *bits_slot;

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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra15_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra16_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        void* bits;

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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra17_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        register void* bits;
        register unsigned int usage = 1;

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
            (bits = state->bitmap_bits, usage),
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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra18_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        volatile void* bits;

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
            (const void*)bits,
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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra19_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        register void* bits;
        StretchDIBitsFnExtra_00426ad0 blit = StretchDIBits;

        blit(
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

        blit(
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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra20_00426ad0_RealCpp(void* dc)
{
    void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra21_00426ad0_RealCpp(void* dc)
{
    register RaftAnimationStateExtra_00426ad0* state = this;
    register void* target_dc = dc;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        register void* bits;
        register void* target_dc_again = target_dc;

        StretchDIBits(
            target_dc_again,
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
            target_dc_again,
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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra22_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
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
            state->bitmap_bits,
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
            state->bitmap_info,
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra23_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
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
            state->bitmap_bits,
            (state->last_tick = tick, state->bitmap_info),
            (bits = state->bitmap_bits, bits ? 1 : 1),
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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra24_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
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
            (bits = state->bitmap_bits),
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
            bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra25_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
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
            (bits = state->bitmap_bits),
            state->bitmap_info,
            (state->last_tick = tick, 1),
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
            state->bitmap_info,
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra26_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        register void* bits;
        register void* info;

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
            (info = state->bitmap_info, state->last_tick = tick, info),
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
            info,
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra27_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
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
            (bits = *(void**)((char*)state + 0x38)),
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
            bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra28_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        register void* bits = 0;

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
            bits = state->bitmap_bits,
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
            bits,
            state->bitmap_info,
            1,
            0x00cc0020ul);

        ++state->frame_index;
        if (state->frame_index > 7) {
            state->frame_index = 0;
        }
    }
}

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra29_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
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
            (bits = state->bitmap_bits),
            (state->last_tick = tick, state->bitmap_info),
            (bits, 1),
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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra30_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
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
            (1 + (((unsigned int)(bits = state->bitmap_bits)) & 0)),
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

void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra31_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
    register unsigned int tick = timeGetTime();
    register unsigned int elapsed = tick - state->last_tick;

    if (elapsed > 0x12c) {
        register void* bits;
        register unsigned int usage;

        usage = 1;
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
            (bits = state->bitmap_bits, usage),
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

#if 0
// Non-closing isolated probe: 14/149 because target_dc and StretchDIBits
// occupy EDI/EBX instead of the original EBX/EDI.
#pragma optimize("w", on)
void RaftAnimationStateExtra_00426ad0::
    OtRiver_TickRaftAnimationExtra32_00426ad0_RealCpp(void* dc)
{
    register void* target_dc = dc;
    register RaftAnimationStateExtra_00426ad0* state = this;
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
#endif

#pragma optimize("", on)
