// Focused semantic promotion for river-crossing overlay update/redraw.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct RiverCrossingJourneyState_00427e80 {
    char reserved_00[0x56];
    volatile short overlay_gate;
};

struct RiverCrossingOverlaySprite_00427e80 {
    char reserved_00[0x28];
    short x;
    short y;
};

struct RiverCrossingOverlayState_00427e80 {
    char reserved_00[0x90];
    RiverCrossingOverlaySprite_00427e80* layers[8];

    void OtUpdateRiverCrossingOverlay_00427e80_RealCpp(
        void* dc,
        void* owner);
    void OtUpdateRiverCrossingOverlayAlt1_00427e80_RealCpp(
        void* dc,
        void* owner);
    void OtUpdateRiverCrossingOverlayAlt2_00427e80_RealCpp(
        void* dc,
        void* owner);
    void OtUpdateRiverCrossingOverlayAlt3_00427e80_RealCpp(
        void* dc,
        void* owner);
    void OtUpdateRiverCrossingOverlayAlt4_00427e80_RealCpp(
        void* dc,
        void* owner);
    void OtUpdateRiverCrossingOverlayAlt5_00427e80_RealCpp(
        void* dc,
        void* owner);
};

struct RiverCrossingBackdropState_00428480 {
    void OtRenderRiverCrossingBackdrop_00428480_RealCpp(void* owner);
};

struct RiverCrossingView_00428520 {
    void OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(
        void* dc,
        int layer);
};

struct RiverCrossingState_00428e80 {
    void OtRenderRiverCrossingRemainingLayers_RealCpp(
        void* dc,
        void* owner);
};
#pragma pack(pop)

extern "C" RiverCrossingJourneyState_00427e80* g_journeyState_00427e80 = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

void RiverCrossingOverlayState_00427e80::OtUpdateRiverCrossingOverlay_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    register RiverCrossingOverlayState_00427e80* state = this;

    g_journeyState_00427e80->overlay_gate == 0;

    state->layers[1]->x = (short)(state->layers[1]->x + 2);

    register void* owner_window = owner;

    state->layers[1]->y = (short)(state->layers[1]->y + 1);
    state->layers[0]->x = (short)(state->layers[0]->x + 2);
    state->layers[0]->y = (short)(state->layers[0]->y + 1);

    ((RiverCrossingBackdropState_00428480*)state)
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner_window);

    register void* render_dc = dc;

    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 1);
    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 0);
    ((RiverCrossingState_00428e80*)state)
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(render_dc, owner_window);
}

void RiverCrossingOverlayState_00427e80::OtUpdateRiverCrossingOverlayAlt1_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    register RiverCrossingOverlayState_00427e80* state = this;
    int unused_stack_slot;

    g_journeyState_00427e80->overlay_gate == 0;
    unused_stack_slot;

    state->layers[1]->x = (short)(state->layers[1]->x + 2);

    register void* owner_window = owner;

    state->layers[1]->y = (short)(state->layers[1]->y + 1);
    state->layers[0]->x = (short)(state->layers[0]->x + 2);
    state->layers[0]->y = (short)(state->layers[0]->y + 1);

    ((RiverCrossingBackdropState_00428480*)state)
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner_window);

    register void* render_dc = dc;

    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 1);
    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 0);
    ((RiverCrossingState_00428e80*)state)
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(render_dc, owner_window);
}

void RiverCrossingOverlayState_00427e80::OtUpdateRiverCrossingOverlayAlt2_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    register RiverCrossingOverlayState_00427e80* state = this;
    volatile int unused_stack_slot;

    g_journeyState_00427e80->overlay_gate == 0;
    unused_stack_slot = 0;

    state->layers[1]->x = (short)(state->layers[1]->x + 2);

    register void* owner_window = owner;

    state->layers[1]->y = (short)(state->layers[1]->y + 1);
    state->layers[0]->x = (short)(state->layers[0]->x + 2);
    state->layers[0]->y = (short)(state->layers[0]->y + 1);

    ((RiverCrossingBackdropState_00428480*)state)
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner_window);

    register void* render_dc = dc;

    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 1);
    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 0);
    ((RiverCrossingState_00428e80*)state)
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(render_dc, owner_window);
}

void RiverCrossingOverlayState_00427e80::OtUpdateRiverCrossingOverlayAlt3_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    register RiverCrossingOverlayState_00427e80* state = this;
    volatile short gate = g_journeyState_00427e80->overlay_gate;

    gate == 0;

    state->layers[1]->x = (short)(state->layers[1]->x + 2);

    register void* owner_window = owner;

    state->layers[1]->y = (short)(state->layers[1]->y + 1);
    state->layers[0]->x = (short)(state->layers[0]->x + 2);
    state->layers[0]->y = (short)(state->layers[0]->y + 1);

    ((RiverCrossingBackdropState_00428480*)state)
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner_window);

    register void* render_dc = dc;

    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 1);
    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 0);
    ((RiverCrossingState_00428e80*)state)
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(render_dc, owner_window);
}

void RiverCrossingOverlayState_00427e80::OtUpdateRiverCrossingOverlayAlt4_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    register RiverCrossingOverlayState_00427e80* state = this;
    register void* render_dc = dc;
    register void* owner_window = owner;

    g_journeyState_00427e80->overlay_gate == 0;

    state->layers[1]->x = (short)(state->layers[1]->x + 2);
    state->layers[1]->y = (short)(state->layers[1]->y + 1);
    state->layers[0]->x = (short)(state->layers[0]->x + 2);
    state->layers[0]->y = (short)(state->layers[0]->y + 1);

    ((RiverCrossingBackdropState_00428480*)state)
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner_window);
    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 1);
    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 0);
    ((RiverCrossingState_00428e80*)state)
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(render_dc, owner_window);
}

void RiverCrossingOverlayState_00427e80::OtUpdateRiverCrossingOverlayAlt5_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    register RiverCrossingOverlayState_00427e80* state;
    RiverCrossingOverlaySprite_00427e80* layer;
    register void* owner_window;
    register void* render_dc;

    state = this;
    g_journeyState_00427e80->overlay_gate == 0;

    layer = state->layers[1];
    layer->x = (short)(layer->x + 2);

    owner_window = owner;

    layer->y = (short)(layer->y + 1);

    layer = state->layers[0];
    layer->x = (short)(layer->x + 2);
    layer->y = (short)(layer->y + 1);

    ((RiverCrossingBackdropState_00428480*)state)
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner_window);

    render_dc = dc;

    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 1);
    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 0);
    ((RiverCrossingState_00428e80*)state)
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(render_dc, owner_window);
}

#pragma optimize("", on)
