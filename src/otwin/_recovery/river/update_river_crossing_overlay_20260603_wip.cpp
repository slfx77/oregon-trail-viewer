// Isolated source-shape probes for OtUpdateRiverCrossingOverlay @ 0x00427e80.
// Default-disabled; enable with:
//   /DOTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260603_PROBES=1

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260603_PROBES
#define OTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260603_PROBES 0
#endif

#if OTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260603_PROBES

#pragma pack(push, 1)
struct RcoJourney603 {
    char reserved_00[0x56];
    volatile short overlay_gate;
};

struct RcoSprite603 {
    char reserved_00[0x28];
    short x;
    short y;
};

struct RcoState603 {
    char reserved_00[0x90];
    RcoSprite603* layers[8];

    void Alt34(void* dc, void* owner);
    void Alt40(void* dc, void* owner);
    void Alt41(void* dc, void* owner);
};

struct RcoBackdrop603 {
    void OtRenderRiverCrossingBackdrop_00428480_RealCpp(void* owner);
};

struct RcoView603 {
    void OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(void* dc, int layer);
};

struct RcoRemaining603 {
    void OtRenderRiverCrossingRemainingLayers_RealCpp(void* dc, void* owner);
};
#pragma pack(pop)

extern "C" RcoJourney603* g_journeyState_00427e80_probe_20260603 = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

// Baseline duplicate of the current manifest idea, isolated for diffing
// without perturbing src/otwin/river/river_crossing_overlay_update.cpp.
void RcoState603::Alt34(void* dc, void* owner)
{
    volatile short gate = g_journeyState_00427e80_probe_20260603->overlay_gate;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    gate == 0;

    state->layers[1]->x = (short)(state->layers[1]->x + 2);
    owner_window = owner;
    state->layers[1]->y = (short)(state->layers[1]->y + 1);
    state->layers[0]->x = (short)(state->layers[0]->x + 2);
    state->layers[0]->y = (short)(state->layers[0]->y + 1);

    ((RcoBackdrop603*)state)
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner_window);
    render_dc = dc;
    ((RcoView603*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 1);
    ((RcoView603*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 0);
    ((RcoRemaining603*)state)
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(render_dc, owner_window);
}

// Direct member-access probe. This coaxes VC4 into EAX for layer[1], but it
// reorders the y update before the owner load and keeps the stack-byte test.
void RcoState603::Alt40(void* dc, void* owner)
{
    volatile short gate = g_journeyState_00427e80_probe_20260603->overlay_gate;

    gate == 0;

    layers[1]->x = (short)(layers[1]->x + 2);
    layers[1]->y = (short)(layers[1]->y + 1);
    layers[0]->x = (short)(layers[0]->x + 2);
    layers[0]->y = (short)(layers[0]->y + 1);

    ((RcoBackdrop603*)this)
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner);
    ((RcoView603*)this)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(dc, 1);
    ((RcoView603*)this)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(dc, 0);
    ((RcoRemaining603*)this)
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(dc, owner);
}

// Explicit reload probe. It was intended to keep one load per coordinate
// update, but VC4 still merges the layer[1] x/y updates.
void RcoState603::Alt41(void* dc, void* owner)
{
    volatile short gate = g_journeyState_00427e80_probe_20260603->overlay_gate;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;
    RcoSprite603* layer;

    gate == 0;

    layer = state->layers[1];
    layer->x = (short)(layer->x + 2);
    layer = state->layers[1];
    owner_window = owner;
    layer->y = (short)(layer->y + 1);
    layer = state->layers[0];
    layer->x = (short)(layer->x + 2);
    layer = state->layers[0];
    layer->y = (short)(layer->y + 1);

    ((RcoBackdrop603*)state)
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner_window);
    render_dc = dc;
    ((RcoView603*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 1);
    ((RcoView603*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 0);
    ((RcoRemaining603*)state)
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(render_dc, owner_window);
}

void RcoBackdrop603::OtRenderRiverCrossingBackdrop_00428480_RealCpp(void*)
{
}

void RcoView603::OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(void*, int)
{
}

void RcoRemaining603::OtRenderRiverCrossingRemainingLayers_RealCpp(void*, void*)
{
}

#pragma optimize("", on)

#endif
