// Focused semantic promotion for the rafting sprite-row redraw helper.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct RaftSprite_00426740 {
    char reserved_00[0x1e];
    short active;

    void OtExtractSpriteRegionToBufferDependency_00426740(
        void* background,
        void* scratch);
    void OtCompositeSpriteIntoBufferDependency_00426740(
        RaftSprite_00426740* selected,
        void* scratch,
        void* background);
    void OtBlitSpriteBufferDependency_00426740(
        void* dc,
        void* background,
        void* scratch);
};

struct RaftingState_00426740 {
    char reserved_00[0x70];
    void* scratch_pixels;
    void* background_bitmap;
    char reserved_78[4];
    RaftSprite_00426740* sprites[4];

    void OtRiver_RenderRaftSpriteRow_00426740_RealCpp(void* dc, int slot);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void RaftSprite_00426740::OtExtractSpriteRegionToBufferDependency_00426740(
    void*,
    void*)
{
}

void RaftSprite_00426740::OtCompositeSpriteIntoBufferDependency_00426740(
    RaftSprite_00426740*,
    void*,
    void*)
{
}

void RaftSprite_00426740::OtBlitSpriteBufferDependency_00426740(
    void*,
    void*,
    void*)
{
}

void RaftingState_00426740::OtRiver_RenderRaftSpriteRow_00426740_RealCpp(
    void* dc,
    int slot)
{
    register RaftSprite_00426740** selected = &sprites[slot];
    register RaftingState_00426740* state = this;

    (*selected)->OtExtractSpriteRegionToBufferDependency_00426740(
        state->background_bitmap,
        state->scratch_pixels);

    register int remaining = 3;
    register RaftSprite_00426740** current = &state->sprites[3];
    do {
        if ((*current)->active != 0) {
            (*current)->OtCompositeSpriteIntoBufferDependency_00426740(
                *selected,
                state->scratch_pixels,
                state->background_bitmap);
        }

        --current;
        --remaining;
    } while (remaining >= 0);

    (*selected)->OtBlitSpriteBufferDependency_00426740(
        dc,
        state->background_bitmap,
        state->scratch_pixels);
}

#pragma optimize("", on)
