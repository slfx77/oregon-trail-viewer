// Product semantic WIP for rafting animation timing and blits.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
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
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void RaftAnimationState_00426ad0::
    OtRiver_TickRaftAnimation_00426ad0_RealCpp(void* dc)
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

#pragma optimize("", on)
