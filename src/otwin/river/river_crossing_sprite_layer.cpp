// Focused semantic promotion for river-crossing sprite-layer redraw.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct RiverCrossingSpriteLayer_00428520 {
    char reserved_00[0x1e];
    short active;

    void OtExtractSpriteRegionToBufferDependency_00428520(
        void* background,
        void* scratch);
    void OtCompositeSpriteIntoBufferDependency_00428520(
        RiverCrossingSpriteLayer_00428520* selected,
        void* scratch,
        void* background);
    void OtBlitSpriteBufferDependency_00428520(
        void* dc,
        void* background,
        void* scratch);
};

struct RiverCrossingView_00428520 {
    char reserved_00[0x48];
    void* scratch_pixels;
    char reserved_4c[0x40];
    void* background_bitmap;
    RiverCrossingSpriteLayer_00428520* layers[8];

    void OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(
        void* dc,
        int layer);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void RiverCrossingSpriteLayer_00428520::
    OtExtractSpriteRegionToBufferDependency_00428520(
        void*,
        void*)
{
}

void RiverCrossingSpriteLayer_00428520::
    OtCompositeSpriteIntoBufferDependency_00428520(
        RiverCrossingSpriteLayer_00428520*,
        void*,
        void*)
{
}

void RiverCrossingSpriteLayer_00428520::
    OtBlitSpriteBufferDependency_00428520(
        void*,
        void*,
        void*)
{
}

void RiverCrossingView_00428520::OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(
    void* dc,
    int layer)
{
    register RiverCrossingSpriteLayer_00428520** selected = &layers[layer];
    register RiverCrossingView_00428520* state = this;

    if (*selected != 0) {
        (*selected)->OtExtractSpriteRegionToBufferDependency_00428520(
            state->background_bitmap,
            state->scratch_pixels);

        register int remaining;
        register RiverCrossingSpriteLayer_00428520** current;

        current = state->layers;
        remaining = 8;
        do {
            if (*current != 0 && (*current)->active != 0) {
                (*current)->OtCompositeSpriteIntoBufferDependency_00428520(
                    *selected,
                    state->scratch_pixels,
                    state->background_bitmap);
            }

            ++current;
            --remaining;
        } while (remaining != 0);

        (*selected)->OtBlitSpriteBufferDependency_00428520(
            dc,
            state->background_bitmap,
            state->scratch_pixels);
    }
}

#pragma optimize("", on)
