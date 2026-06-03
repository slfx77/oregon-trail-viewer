// Isolated source-shape probes for OtUpdateRiverCrossingOverlay @ 0x00427e80.
// Keep default-disabled unless actively testing this one function.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#define OTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260602_PROBES 0

#if OTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260602_PROBES

#pragma pack(push, 1)
struct RiverCrossingJourneyState_00427e80_probe {
    char reserved_00[0x56];
    volatile short overlay_gate;
};

struct RiverCrossingJourneyStatePlain_00427e80_probe {
    char reserved_00[0x56];
    short overlay_gate;
};

struct RiverCrossingOverlaySprite_00427e80_probe {
    char reserved_00[0x28];
    short x;
    short y;
};

struct RiverCrossingOverlayState_00427e80_probe {
    char reserved_00[0x90];
    RiverCrossingOverlaySprite_00427e80_probe* layers[8];

    void OtUpdateRiverCrossingOverlayAlt14_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt15_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt16_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt17_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt18_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt19_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt20_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt21_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt22_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt23_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt24_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt25_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt26_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt27_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt28_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt29_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt30_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt31_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt32_00427e80_RealCpp(void* dc, void* owner);
    void OtUpdateRiverCrossingOverlayAlt33_00427e80_RealCpp(void* dc, void* owner);
};

struct RiverCrossingBackdropState_00428480 {
    void OtRenderRiverCrossingBackdrop_00428480_RealCpp(void* owner);
};

struct RiverCrossingView_00428520 {
    void OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(void* dc, int layer);
};

struct RiverCrossingState_00428e80 {
    void OtRenderRiverCrossingRemainingLayers_RealCpp(void* dc, void* owner);
};
#pragma pack(pop)

extern "C" RiverCrossingJourneyState_00427e80_probe* g_journeyState_00427e80;

#define OTWIN_RIVER_OVERLAY_BODY(EXPR) \
    register RiverCrossingOverlayState_00427e80_probe* state = this; \
    register void* owner_window; \
    register void* render_dc; \
    EXPR; \
    state->layers[1]->x = (short)(state->layers[1]->x + 2); \
    owner_window = owner; \
    state->layers[1]->y = (short)(state->layers[1]->y + 1); \
    state->layers[0]->x = (short)(state->layers[0]->x + 2); \
    state->layers[0]->y = (short)(state->layers[0]->y + 1); \
    ((RiverCrossingBackdropState_00428480*)state) \
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner_window); \
    render_dc = dc; \
    ((RiverCrossingView_00428520*)state) \
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 1); \
    ((RiverCrossingView_00428520*)state) \
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 0); \
    ((RiverCrossingState_00428e80*)state) \
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(render_dc, owner_window)

#define OTWIN_RIVER_OVERLAY_BODY_STACK(EXPR) \
    register RiverCrossingOverlayState_00427e80_probe* state = this; \
    volatile int stack_slot; \
    register void* owner_window; \
    register void* render_dc; \
    EXPR; \
    stack_slot; \
    state->layers[1]->x = (short)(state->layers[1]->x + 2); \
    owner_window = owner; \
    state->layers[1]->y = (short)(state->layers[1]->y + 1); \
    state->layers[0]->x = (short)(state->layers[0]->x + 2); \
    state->layers[0]->y = (short)(state->layers[0]->y + 1); \
    ((RiverCrossingBackdropState_00428480*)state) \
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner_window); \
    render_dc = dc; \
    ((RiverCrossingView_00428520*)state) \
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 1); \
    ((RiverCrossingView_00428520*)state) \
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 0); \
    ((RiverCrossingState_00428e80*)state) \
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(render_dc, owner_window)

#pragma optimize("", on)
#pragma optimize("s", off)
#pragma optimize("t", on)

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt14_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    register RiverCrossingOverlayState_00427e80_probe* state = this;
    volatile int stack_slot;

    !g_journeyState_00427e80->overlay_gate;
    stack_slot;

    state->layers[1]->x = (short)(state->layers[1]->x + 2);
    state->layers[1]->y = (short)(state->layers[1]->y + 1);
    state->layers[0]->x = (short)(state->layers[0]->x + 2);
    state->layers[0]->y = (short)(state->layers[0]->y + 1);

    ((RiverCrossingBackdropState_00428480*)state)
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner);
    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(dc, 1);
    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(dc, 0);
    ((RiverCrossingState_00428e80*)state)
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(dc, owner);
}

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt15_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    register RiverCrossingOverlayState_00427e80_probe* state = this;
    volatile int stack_slot;

    g_journeyState_00427e80->overlay_gate != 0;
    stack_slot;

    state->layers[1]->x = (short)(state->layers[1]->x + 2);
    state->layers[1]->y = (short)(state->layers[1]->y + 1);
    state->layers[0]->x = (short)(state->layers[0]->x + 2);
    state->layers[0]->y = (short)(state->layers[0]->y + 1);

    ((RiverCrossingBackdropState_00428480*)state)
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner);
    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(dc, 1);
    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(dc, 0);
    ((RiverCrossingState_00428e80*)state)
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(dc, owner);
}

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt16_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    register RiverCrossingOverlayState_00427e80_probe* state = this;
    volatile int stack_slot;

    g_journeyState_00427e80->overlay_gate <= 0;
    stack_slot;

    state->layers[1]->x = (short)(state->layers[1]->x + 2);
    state->layers[1]->y = (short)(state->layers[1]->y + 1);
    state->layers[0]->x = (short)(state->layers[0]->x + 2);
    state->layers[0]->y = (short)(state->layers[0]->y + 1);

    ((RiverCrossingBackdropState_00428480*)state)
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner);
    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(dc, 1);
    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(dc, 0);
    ((RiverCrossingState_00428e80*)state)
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(dc, owner);
}

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt17_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    register RiverCrossingOverlayState_00427e80_probe* state = this;
    volatile int stack_slot;

    g_journeyState_00427e80->overlay_gate < 1;
    stack_slot;

    state->layers[1]->x = (short)(state->layers[1]->x + 2);
    state->layers[1]->y = (short)(state->layers[1]->y + 1);
    state->layers[0]->x = (short)(state->layers[0]->x + 2);
    state->layers[0]->y = (short)(state->layers[0]->y + 1);

    ((RiverCrossingBackdropState_00428480*)state)
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner);
    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(dc, 1);
    ((RiverCrossingView_00428520*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(dc, 0);
    ((RiverCrossingState_00428e80*)state)
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(dc, owner);
}

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt18_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    register RiverCrossingOverlayState_00427e80_probe* state = this;
    volatile int stack_slot;
    register void* owner_window;
    register void* render_dc;

    !g_journeyState_00427e80->overlay_gate;
    stack_slot;

    state->layers[1]->x = (short)(state->layers[1]->x + 2);
    owner_window = owner;
    state->layers[1]->y = (short)(state->layers[1]->y + 1);
    state->layers[0]->x = (short)(state->layers[0]->x + 2);
    state->layers[0]->y = (short)(state->layers[0]->y + 1);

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

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt19_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    register RiverCrossingOverlayState_00427e80_probe* state = this;
    register void* owner_window;
    register void* render_dc;

    !g_journeyState_00427e80->overlay_gate;

    state->layers[1]->x = (short)(state->layers[1]->x + 2);
    owner_window = owner;
    state->layers[1]->y = (short)(state->layers[1]->y + 1);
    state->layers[0]->x = (short)(state->layers[0]->x + 2);
    state->layers[0]->y = (short)(state->layers[0]->y + 1);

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

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt20_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    register RiverCrossingOverlayState_00427e80_probe* state = this;
    register void* owner_window;
    register void* render_dc;

    g_journeyState_00427e80->overlay_gate != 0;

    state->layers[1]->x = (short)(state->layers[1]->x + 2);
    owner_window = owner;
    state->layers[1]->y = (short)(state->layers[1]->y + 1);
    state->layers[0]->x = (short)(state->layers[0]->x + 2);
    state->layers[0]->y = (short)(state->layers[0]->y + 1);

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

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt21_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    register RiverCrossingOverlayState_00427e80_probe* state = this;
    register void* owner_window;
    register void* render_dc;

    g_journeyState_00427e80->overlay_gate <= 0;

    state->layers[1]->x = (short)(state->layers[1]->x + 2);
    owner_window = owner;
    state->layers[1]->y = (short)(state->layers[1]->y + 1);
    state->layers[0]->x = (short)(state->layers[0]->x + 2);
    state->layers[0]->y = (short)(state->layers[0]->y + 1);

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

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt22_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    OTWIN_RIVER_OVERLAY_BODY(
        (*(volatile short*)((char*)g_journeyState_00427e80 + 0x56)) == 0);
}

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt23_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    OTWIN_RIVER_OVERLAY_BODY_STACK(
        (*(volatile short*)((char*)g_journeyState_00427e80 + 0x56)) == 0);
}

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt24_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    OTWIN_RIVER_OVERLAY_BODY(
        (*(volatile unsigned short*)((char*)g_journeyState_00427e80 + 0x56)) == 0);
}

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt25_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    OTWIN_RIVER_OVERLAY_BODY(
        (*(volatile short*)&g_journeyState_00427e80->overlay_gate) == 0);
}

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt26_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    OTWIN_RIVER_OVERLAY_BODY(
        0 == (*(volatile short*)((char*)g_journeyState_00427e80 + 0x56)));
}

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt27_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    OTWIN_RIVER_OVERLAY_BODY(
        (void)(*(volatile short*)((char*)g_journeyState_00427e80 + 0x56)));
}

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt28_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    OTWIN_RIVER_OVERLAY_BODY(
        (*(volatile short*)((char*)g_journeyState_00427e80 + 0x56)) || 0);
}

#pragma optimize("", off)

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt29_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    OTWIN_RIVER_OVERLAY_BODY(
        g_journeyState_00427e80->overlay_gate == 0);
}

#pragma optimize("", on)
#pragma optimize("s", off)
#pragma optimize("t", on)

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt30_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    OTWIN_RIVER_OVERLAY_BODY(
        if (((RiverCrossingJourneyStatePlain_00427e80_probe*)g_journeyState_00427e80)->overlay_gate == 0) { });
}

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt31_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    OTWIN_RIVER_OVERLAY_BODY(
        ((RiverCrossingJourneyStatePlain_00427e80_probe*)g_journeyState_00427e80)->overlay_gate == 0);
}

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt32_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    OTWIN_RIVER_OVERLAY_BODY_STACK(
        if (((RiverCrossingJourneyStatePlain_00427e80_probe*)g_journeyState_00427e80)->overlay_gate == 0) { });
}

void RiverCrossingOverlayState_00427e80_probe::OtUpdateRiverCrossingOverlayAlt33_00427e80_RealCpp(
    void* dc,
    void* owner)
{
    OTWIN_RIVER_OVERLAY_BODY_STACK(
        ((RiverCrossingJourneyStatePlain_00427e80_probe*)g_journeyState_00427e80)->overlay_gate == 0);
}

#pragma optimize("", on)

#undef OTWIN_RIVER_OVERLAY_BODY_STACK
#undef OTWIN_RIVER_OVERLAY_BODY

#endif
