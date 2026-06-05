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

struct RcoJourney603Plain {
    char reserved_00[0x56];
    short overlay_gate;
};

struct RcoJourney603Unsigned {
    char reserved_00[0x56];
    volatile unsigned short overlay_gate;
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
    void Alt42(void* dc, void* owner);
    void Alt43(void* dc, void* owner);
    void Alt44(void* dc, void* owner);
    void Alt45(void* dc, void* owner);
    void Alt46(void* dc, void* owner);
    void Alt47(void* dc, void* owner);
    void Alt48(void* dc, void* owner);
    void Alt49(void* dc, void* owner);
    void Alt50(void* dc, void* owner);
    void Alt51(void* dc, void* owner);
    void Alt52(void* dc, void* owner);
    void Alt53(void* dc, void* owner);
    void Alt54(void* dc, void* owner);
    void Alt55(void* dc, void* owner);
    void Alt56(void* dc, void* owner);
    void Alt57(void* dc, void* owner);
    void Alt58(void* dc, void* owner);
    void Alt59(void* dc, void* owner);
    void Alt60(void* dc, void* owner);
    void Alt61(void* dc, void* owner);
    void Alt62(void* dc, void* owner);
    void Alt63(void* dc, void* owner);
    void Alt64(void* dc, void* owner);
    void Alt65(void* dc, void* owner);
    void Alt66(void* dc, void* owner);
    void Alt67(void* dc, void* owner);
    void Alt68(void* dc, void* owner);
    void Alt69(void* dc, void* owner);
    void Alt70(void* dc, void* owner);
    void Alt71(void* dc, void* owner);
    void Alt72(void* dc, void* owner);
    void Alt73(void* dc, void* owner);
    void Alt74(void* dc, void* owner);
    void Alt75(void* dc, void* owner);
    void Alt76(void* dc, void* owner);
    void Alt77(void* dc, void* owner);
    void Alt78(void* dc, void* owner);
    void Alt79(void* dc, void* owner);
    void Alt80(void* dc, void* owner);
    void Alt81(void* dc, void* owner);
    void Alt82(void* dc, void* owner);
    void Alt83(void* dc, void* owner);
    void Alt84(void* dc, void* owner);
    void Alt85(void* dc, void* owner);
    void Alt86(void* dc, void* owner);
    void Alt87(void* dc, void* owner);
    void Alt88(void* dc, void* owner);
    void Alt89(void* dc, void* owner);
    void Alt90(void* dc, void* owner);
    void Alt91(void* dc, void* owner);
    void Alt92(void* dc, void* owner);
    void Alt93(void* dc, void* owner);
    void Alt94(void* dc, void* owner);
    void Alt95(void* dc, void* owner);
    void Alt96(void* dc, void* owner);
    void Alt97(void* dc, void* owner);
    void Alt98(void* dc, void* owner);
    void Alt99(void* dc, void* owner);
    void Alt100(void* dc, void* owner);
    void Alt101(void* dc, void* owner);
    void Alt102(void* dc, void* owner);
    void Alt103(void* dc, void* owner);
    void Alt104(void* dc, void* owner);
    void Alt105(void* dc, void* owner);
    void Alt106(void* dc, void* owner);
    void Alt107(void* dc, void* owner);
    void Alt108(void* dc, void* owner);
    void Alt109(void* dc, void* owner);
    void Alt110(void* dc, void* owner);
    void Alt111(void* dc, void* owner);
    void Alt112(void* dc, void* owner);
    void Alt113(void* dc, void* owner);
    void Alt114(void* dc, void* owner);
    void Alt115(void* dc, void* owner);
    void Alt116(void* dc, void* owner);
    void Alt117(void* dc, void* owner);
    void Alt118(void* dc, void* owner);
    void Alt119(void* dc, void* owner);
    void Alt120(void* dc, void* owner);
    void Alt121(void* dc, void* owner);
    void Alt122(void* dc, void* owner);
    void Alt123(void* dc, void* owner);
    void Alt124(void* dc, void* owner);
    void Alt125(void* dc, void* owner);
    void Alt126(void* dc, void* owner);
    void Alt127(void* dc, void* owner);
    void Alt128(void* dc, void* owner);
    void Alt129(void* dc, void* owner);
    void Alt130(void* dc, void* owner);
    void Alt131(void* dc, void* owner);
    void Alt132(void* dc, void* owner);
    void Alt133(void* dc, void* owner);
    void Alt134(void* dc, void* owner);
    void Alt135(void* dc, void* owner);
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
extern "C" volatile short g_rco_zero_00427e80_probe_20260604 = 0;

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

// Volatile empty-if probe. Prior non-volatile empty-if shapes deleted the
// read entirely; this checks whether VC4 keeps a dead word compare.
void RcoState603::Alt42(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (g_journeyState_00427e80_probe_20260603->overlay_gate == 0) {
    }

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

// Same as Alt42, but with an otherwise-unused volatile local to see whether
// VC4 reserves the original four-byte stack slot without emitting a spill.
void RcoState603::Alt43(void* dc, void* owner)
{
    volatile int unused_stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (g_journeyState_00427e80_probe_20260603->overlay_gate == 0) {
    }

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

// Explicit address-form volatile empty-if probe for the gate read.
void RcoState603::Alt44(void* dc, void* owner)
{
    volatile int unused_stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if ((*(volatile short*)((char*)g_journeyState_00427e80_probe_20260603 + 0x56)) == 0) {
    }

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

// Direct member-access plus volatile empty-if, combining the only probe that
// put layer[1] in EAX with a gate form that might produce a true cmp.
void RcoState603::Alt45(void* dc, void* owner)
{
    register void* owner_window;
    register void* render_dc;

    if (g_journeyState_00427e80_probe_20260603->overlay_gate == 0) {
    }

    layers[1]->x = (short)(layers[1]->x + 2);
    owner_window = owner;
    layers[1]->y = (short)(layers[1]->y + 1);
    layers[0]->x = (short)(layers[0]->x + 2);
    layers[0]->y = (short)(layers[0]->y + 1);

    ((RcoBackdrop603*)this)
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner_window);
    render_dc = dc;
    ((RcoView603*)this)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 1);
    ((RcoView603*)this)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 0);
    ((RcoRemaining603*)this)
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(render_dc, owner_window);
}

// Alt45 with the unused volatile stack local.
void RcoState603::Alt46(void* dc, void* owner)
{
    volatile int unused_stack_slot;
    register void* owner_window;
    register void* render_dc;

    if (g_journeyState_00427e80_probe_20260603->overlay_gate == 0) {
    }

    layers[1]->x = (short)(layers[1]->x + 2);
    owner_window = owner;
    layers[1]->y = (short)(layers[1]->y + 1);
    layers[0]->x = (short)(layers[0]->x + 2);
    layers[0]->y = (short)(layers[0]->y + 1);

    ((RcoBackdrop603*)this)
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner_window);
    render_dc = dc;
    ((RcoView603*)this)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 1);
    ((RcoView603*)this)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 0);
    ((RcoRemaining603*)this)
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(render_dc, owner_window);
}

// Pointer-local reload probe with the volatile empty-if gate.
void RcoState603::Alt47(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;
    RcoSprite603* layer;

    if (g_journeyState_00427e80_probe_20260603->overlay_gate == 0) {
    }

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

// Register pointer-local variant, trading reload fidelity for allocator shape.
void RcoState603::Alt48(void* dc, void* owner)
{
    register RcoState603* state = this;
    register RcoSprite603* layer;
    register void* owner_window;
    register void* render_dc;

    if (g_journeyState_00427e80_probe_20260603->overlay_gate == 0) {
    }

    layer = state->layers[1];
    layer->x = (short)(layer->x + 2);
    owner_window = owner;
    layer->y = (short)(layer->y + 1);
    layer = state->layers[0];
    layer->x = (short)(layer->x + 2);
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

// Inverted comparison spelling for the volatile empty-if gate.
void RcoState603::Alt49(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (0 == g_journeyState_00427e80_probe_20260603->overlay_gate) {
    }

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

#define OTWIN_RCO_STATE_BODY_20260603() \
    state->layers[1]->x = (short)(state->layers[1]->x + 2); \
    owner_window = owner; \
    state->layers[1]->y = (short)(state->layers[1]->y + 1); \
    state->layers[0]->x = (short)(state->layers[0]->x + 2); \
    state->layers[0]->y = (short)(state->layers[0]->y + 1); \
    ((RcoBackdrop603*)state) \
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner_window); \
    render_dc = dc; \
    ((RcoView603*)state) \
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 1); \
    ((RcoView603*)state) \
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 0); \
    ((RcoRemaining603*)state) \
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(render_dc, owner_window)

void RcoState603::Alt50(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    switch (g_journeyState_00427e80_probe_20260603->overlay_gate) {
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt51(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    switch (g_journeyState_00427e80_probe_20260603->overlay_gate) {
    case 0:
        break;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt52(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    switch (g_journeyState_00427e80_probe_20260603->overlay_gate) {
    default:
        break;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt53(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (g_journeyState_00427e80_probe_20260603->overlay_gate < 1) {
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt54(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (g_journeyState_00427e80_probe_20260603->overlay_gate <= 0) {
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt55(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (g_journeyState_00427e80_probe_20260603->overlay_gate != 0) {
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt56(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (g_journeyState_00427e80_probe_20260603->overlay_gate) {
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt57(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    (void)g_journeyState_00427e80_probe_20260603->overlay_gate;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt58(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;
    volatile short* gate;

    gate = &g_journeyState_00427e80_probe_20260603->overlay_gate;
    *gate == 0;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt59(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;
    short gate;

    gate = g_journeyState_00427e80_probe_20260603->overlay_gate;
    gate == 0;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt60(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;
    register RcoJourney603* journey;

    journey = g_journeyState_00427e80_probe_20260603;
    journey->overlay_gate == 0;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt61(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    ((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
        ->overlay_gate == 0;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt62(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    ((RcoJourney603Unsigned*)g_journeyState_00427e80_probe_20260603)
        ->overlay_gate == 0;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt63(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt64(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        goto after_gate;
    }
after_gate:

    OTWIN_RCO_STATE_BODY_20260603();
}

#define OTWIN_RCO_STATE_BODY_OWNER_PRESET_20260604() \
    state->layers[1]->x = (short)(state->layers[1]->x + 2); \
    state->layers[1]->y = (short)(state->layers[1]->y + 1); \
    state->layers[0]->x = (short)(state->layers[0]->x + 2); \
    state->layers[0]->y = (short)(state->layers[0]->y + 1); \
    ((RcoBackdrop603*)state) \
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner_window); \
    render_dc = dc; \
    ((RcoView603*)state) \
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 1); \
    ((RcoView603*)state) \
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 0); \
    ((RcoRemaining603*)state) \
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(render_dc, owner_window)

void RcoState603::Alt65(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        owner_window = owner;
    } else {
        owner_window = owner;
    }

    OTWIN_RCO_STATE_BODY_OWNER_PRESET_20260604();
}

void RcoState603::Alt66(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (g_journeyState_00427e80_probe_20260603->overlay_gate == 0) {
        owner_window = owner;
    } else {
        owner_window = owner;
    }

    OTWIN_RCO_STATE_BODY_OWNER_PRESET_20260604();
}

void RcoState603::Alt67(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    owner_window =
        (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
             ->overlay_gate == 0) ? owner : owner;

    OTWIN_RCO_STATE_BODY_OWNER_PRESET_20260604();
}

void RcoState603::Alt68(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;
    short zero = 0;

    g_journeyState_00427e80_probe_20260603->overlay_gate == zero;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt69(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    g_journeyState_00427e80_probe_20260603->overlay_gate ==
        g_rco_zero_00427e80_probe_20260604;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt70(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    this->layers[1]->x = (short)(this->layers[1]->x + 2);
    owner_window = owner;
    this->layers[1]->y = (short)(this->layers[1]->y + 1);
    this->layers[0]->x = (short)(this->layers[0]->x + 2);
    this->layers[0]->y = (short)(this->layers[0]->y + 1);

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

void RcoState603::Alt71(void* dc, void* owner)
{
    volatile short gate = g_journeyState_00427e80_probe_20260603->overlay_gate;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    gate == 0;

    this->layers[1]->x = (short)(this->layers[1]->x + 2);
    owner_window = owner;
    this->layers[1]->y = (short)(this->layers[1]->y + 1);
    this->layers[0]->x = (short)(this->layers[0]->x + 2);
    this->layers[0]->y = (short)(this->layers[0]->y + 1);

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

void RcoState603::Alt72(void* dc, void* owner)
{
    register RcoState603* state = this;
    RcoSprite603** layers_base = this->layers;
    register void* owner_window;
    register void* render_dc;

    layers_base[1]->x = (short)(layers_base[1]->x + 2);
    owner_window = owner;
    layers_base[1]->y = (short)(layers_base[1]->y + 1);
    layers_base[0]->x = (short)(layers_base[0]->x + 2);
    layers_base[0]->y = (short)(layers_base[0]->y + 1);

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

void RcoState603::Alt73(void* dc, void* owner)
{
    register RcoState603* state = this;
    RcoSprite603* layer1;
    RcoSprite603* layer0;
    register void* owner_window;
    register void* render_dc;

    layer1 = this->layers[1];
    layer1->x = (short)(layer1->x + 2);
    owner_window = owner;
    layer1 = this->layers[1];
    layer1->y = (short)(layer1->y + 1);
    layer0 = this->layers[0];
    layer0->x = (short)(layer0->x + 2);
    layer0 = this->layers[0];
    layer0->y = (short)(layer0->y + 1);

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

void RcoState603::Alt74(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    (g_journeyState_00427e80_probe_20260603->overlay_gate == 0) &&
        ((owner_window = owner), 0);

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt75(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    (void)(g_journeyState_00427e80_probe_20260603->overlay_gate - 0);

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt76(void* dc, void* owner)
{
    int stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        owner_window = owner;
    } else {
        owner_window = owner;
    }
    stack_slot;

    OTWIN_RCO_STATE_BODY_OWNER_PRESET_20260604();
}

void RcoState603::Alt77(void* dc, void* owner)
{
    volatile int stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        owner_window = owner;
    } else {
        owner_window = owner;
    }
    stack_slot;

    OTWIN_RCO_STATE_BODY_OWNER_PRESET_20260604();
}

void RcoState603::Alt78(void* dc, void* owner)
{
    char stack_slot[4];
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        owner_window = owner;
    } else {
        owner_window = owner;
    }
    stack_slot;

    OTWIN_RCO_STATE_BODY_OWNER_PRESET_20260604();
}

void RcoState603::Alt79(void* dc, void* owner)
{
    volatile char stack_slot[4];
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        owner_window = owner;
    } else {
        owner_window = owner;
    }
    stack_slot[0];

    OTWIN_RCO_STATE_BODY_OWNER_PRESET_20260604();
}

void RcoState603::Alt80(void* dc, void* owner)
{
    int compare_result;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        compare_result = 0;
    } else {
        compare_result = 0;
    }
    compare_result;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt81(void* dc, void* owner)
{
    volatile int compare_result;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        compare_result = 0;
    } else {
        compare_result = 0;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt82(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        state = this;
    } else {
        state = this;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt83(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* render_dc;
    register void* owner_window;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        owner_window = owner;
    } else {
        owner_window = owner;
    }

    OTWIN_RCO_STATE_BODY_OWNER_PRESET_20260604();
}

void RcoState603::Alt84(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        render_dc = dc;
    } else {
        render_dc = dc;
    }

    state->layers[1]->x = (short)(state->layers[1]->x + 2);
    owner_window = owner;
    state->layers[1]->y = (short)(state->layers[1]->y + 1);
    state->layers[0]->x = (short)(state->layers[0]->x + 2);
    state->layers[0]->y = (short)(state->layers[0]->y + 1);

    ((RcoBackdrop603*)state)
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner_window);
    ((RcoView603*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 1);
    ((RcoView603*)state)
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 0);
    ((RcoRemaining603*)state)
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(render_dc, owner_window);
}

void RcoState603::Alt85(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        owner_window = owner;
    }

    state->layers[1]->x = (short)(state->layers[1]->x + 2);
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

void RcoState603::Alt86(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    owner_window =
        (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
             ->overlay_gate == 0,
         owner);

    OTWIN_RCO_STATE_BODY_OWNER_PRESET_20260604();
}

void RcoState603::Alt87(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    owner_window =
        (g_journeyState_00427e80_probe_20260603->overlay_gate == 0, owner);

    OTWIN_RCO_STATE_BODY_OWNER_PRESET_20260604();
}

void RcoState603::Alt88(void* dc, void* owner)
{
    volatile int stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    owner_window =
        (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
             ->overlay_gate == 0,
         owner);
    stack_slot;

    OTWIN_RCO_STATE_BODY_OWNER_PRESET_20260604();
}

void RcoState603::Alt89(void* dc, void* owner)
{
    volatile int stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
         ->overlay_gate == 0,
     stack_slot);

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt90(void* dc, void* owner)
{
    int dead_assignment;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        dead_assignment = 0;
    }
    dead_assignment;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt91(void* dc, void* owner)
{
    volatile int dead_assignment;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        dead_assignment = 0;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt92(void* dc, void* owner)
{
    int compare_result;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    compare_result =
        (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
             ->overlay_gate == 0);
    compare_result;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt93(void* dc, void* owner)
{
    volatile int compare_result;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    compare_result =
        (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
             ->overlay_gate == 0);

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt94(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        owner_window = owner;
    }
    owner_window = owner;

    OTWIN_RCO_STATE_BODY_OWNER_PRESET_20260604();
}

void RcoState603::Alt95(void* dc, void* owner)
{
    volatile char dead_assignment;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        dead_assignment = 0;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt96(void* dc, void* owner)
{
    volatile short dead_assignment;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        dead_assignment = 0;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt97(void* dc, void* owner)
{
    volatile char dead_read;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        dead_read;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt98(void* dc, void* owner)
{
    volatile short dead_read;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        dead_read;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt99(void* dc, void* owner)
{
    volatile int dead_read;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        dead_read;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt100(void* dc, void* owner)
{
    volatile short dead_assignment;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate != 0) {
        dead_assignment = 0;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt101(void* dc, void* owner)
{
    volatile short dead_assignment;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        dead_assignment = dead_assignment;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt102(void* dc, void* owner)
{
    volatile short dead_read;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate != 0) {
        dead_read;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt103(void* dc, void* owner)
{
    volatile short dead_assignment;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
    } else {
        dead_assignment = 0;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt104(void* dc, void* owner)
{
    volatile short dead_assignment;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate != 0) {
    } else {
        dead_assignment = 0;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt105(void* dc, void* owner)
{
    volatile short dead_assignment;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        goto after_gate;
    }
    dead_assignment = 0;
after_gate:

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt106(void* dc, void* owner)
{
    volatile short dead_assignment;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate != 0) {
        goto after_gate;
    }
    dead_assignment = 0;
after_gate:

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt107(void* dc, void* owner)
{
    volatile short stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        goto after_gate;
    }
after_gate:
    stack_slot;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt108(void* dc, void* owner)
{
    volatile short stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate != 0) {
        goto after_gate;
    }
after_gate:
    stack_slot;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt109(void* dc, void* owner)
{
    volatile int stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
    } else {
    }
    stack_slot;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt110(void* dc, void* owner)
{
    volatile short stack_slot;
    int compare_result;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    compare_result =
        (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
             ->overlay_gate == 0);
    if (compare_result) {
    }
    stack_slot;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt111(void* dc, void* owner)
{
    volatile short dead_assignment;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    switch (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
                ->overlay_gate) {
    case 0:
        dead_assignment = 0;
        break;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt112(void* dc, void* owner)
{
    volatile short dead_assignment;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    switch (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
                ->overlay_gate) {
    default:
        break;
    case 0:
        dead_assignment = 0;
        break;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt113(void* dc, void* owner)
{
    volatile short stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    while (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
               ->overlay_gate == 0) {
        break;
    }
    stack_slot;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt114(void* dc, void* owner)
{
    volatile short stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    &stack_slot;
    ((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
        ->overlay_gate < 0;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt115(void* dc, void* owner)
{
    volatile short stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    &stack_slot;
    ((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
        ->overlay_gate >= 0;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt116(void* dc, void* owner)
{
    volatile short stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    &stack_slot;
    ((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
        ->overlay_gate <= 0;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt117(void* dc, void* owner)
{
    volatile short stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    &stack_slot;
    ((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
        ->overlay_gate > 0;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt118(void* dc, void* owner)
{
    volatile short stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    &stack_slot;
    (*(volatile short*)((char*)g_journeyState_00427e80_probe_20260603 + 0x56)) <
        0;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt119(void* dc, void* owner)
{
    volatile short stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    &stack_slot;
    (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
         ->overlay_gate -
     1) == -1;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt120(void* dc, void* owner)
{
    volatile short stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    &stack_slot;
    !((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
         ->overlay_gate;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt121(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    ((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
        ->overlay_gate < 0;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt122(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    ((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
        ->overlay_gate >= 0;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt123(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
         ->overlay_gate -
     1) == -1;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt124(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
    } else {
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt125(void* dc, void* owner)
{
    volatile short stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
    } else {
    }
    stack_slot = stack_slot;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt126(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        goto after_gate;
    } else {
        goto after_gate;
    }
after_gate:

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt127(void* dc, void* owner)
{
    volatile short stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        goto after_gate;
    } else {
        goto after_gate;
    }
after_gate:
    stack_slot = stack_slot;

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt128(void* dc, void* owner)
{
    volatile short stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        ;
    } else {
        stack_slot = stack_slot;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt129(void* dc, void* owner)
{
    volatile short stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate != 0) {
        ;
    } else {
        stack_slot = stack_slot;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt130(void* dc, void* owner)
{
    volatile short stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        stack_slot;
    } else {
        stack_slot;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt131(void* dc, void* owner)
{
    volatile short stack_slot;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate != 0) {
        stack_slot;
    } else {
        stack_slot;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt132(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        state->layers[1]->x = (short)(state->layers[1]->x + 2);
    } else {
        state->layers[1]->x = (short)(state->layers[1]->x + 2);
    }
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

#pragma optimize("g", on)
void RcoState603::Alt133(void* dc, void* owner)
{
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

void RcoState603::Alt134(void* dc, void* owner)
{
    volatile short dead_assignment;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        dead_assignment = 0;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}

#pragma optimize("a", off)
void RcoState603::Alt135(void* dc, void* owner)
{
    volatile short dead_assignment;
    register RcoState603* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney603Plain*)g_journeyState_00427e80_probe_20260603)
            ->overlay_gate == 0) {
        dead_assignment = 0;
    }

    OTWIN_RCO_STATE_BODY_20260603();
}
#pragma optimize("a", on)
#pragma optimize("g", off)

#undef OTWIN_RCO_STATE_BODY_OWNER_PRESET_20260604
#undef OTWIN_RCO_STATE_BODY_20260603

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
