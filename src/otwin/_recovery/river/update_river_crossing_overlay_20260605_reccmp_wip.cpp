// Default-disabled source-shape probes for OtUpdateRiverCrossingOverlay
// @ 0x00427e80, size 0x72.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260605_RECCMP_WIP
#define OTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_UPDATE_RIVER_CROSSING_OVERLAY_20260605_RECCMP_WIP

#pragma pack(push, 1)
struct RcoJourney605 {
    char reserved_00[0x56];
    volatile short overlay_gate;
};

struct RcoJourney605Plain {
    char reserved_00[0x56];
    short overlay_gate;
};

struct RcoSprite605 {
    char reserved_00[0x28];
    short x;
    short y;
};

struct RcoState605 {
    char reserved_00[0x90];
    RcoSprite605* layers[8];

    void Wip136(void* dc, void* owner);
    void Wip137(void* dc, void* owner);
    void Wip138(void* dc, void* owner);
    void Wip139(void* dc, void* owner);
    void Wip140(void* dc, void* owner);
    void Wip141(void* dc, void* owner);
};

struct RcoBackdrop605 {
    void OtRenderRiverCrossingBackdrop_00428480_RealCpp(void* owner);
};

struct RcoView605 {
    void OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(void* dc, int layer);
};

struct RcoRemaining605 {
    void OtRenderRiverCrossingRemainingLayers_RealCpp(void* dc, void* owner);
};
#pragma pack(pop)

extern "C" RcoJourney605* g_rco_journey_00427e80_20260605 = 0;

#define OTWIN_RCO605_BODY() \
    state->layers[1]->x = (short)(state->layers[1]->x + 2); \
    owner_window = owner; \
    state->layers[1]->y = (short)(state->layers[1]->y + 1); \
    state->layers[0]->x = (short)(state->layers[0]->x + 2); \
    state->layers[0]->y = (short)(state->layers[0]->y + 1); \
    ((RcoBackdrop605*)state) \
        ->OtRenderRiverCrossingBackdrop_00428480_RealCpp(owner_window); \
    render_dc = dc; \
    ((RcoView605*)state) \
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 1); \
    ((RcoView605*)state) \
        ->OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(render_dc, 0); \
    ((RcoRemaining605*)state) \
        ->OtRenderRiverCrossingRemainingLayers_RealCpp(render_dc, owner_window)

#pragma optimize("s", off)
#pragma optimize("t", on)

// Branch-free asm diagnostic for the dead gate compare, with no forced
// stack-slot local. This tests whether the readable body alone still emits the
// original register/update schedule after a hand-spelled dead cmp.
void RcoState605::Wip136(void* dc, void* owner)
{
    __asm {
        mov eax, dword ptr [g_rco_journey_00427e80_20260605]
        cmp word ptr [eax+56h], 0
    }

    register RcoState605* state = this;
    register void* owner_window;
    register void* render_dc;

    OTWIN_RCO605_BODY();
}

// Same diagnostic, but with an otherwise unused volatile local. If VC4 keeps
// only the stack reservation, this is the exact prologue schedule the original
// needs before the readable overlay body.
void RcoState605::Wip137(void* dc, void* owner)
{
    volatile int stack_anchor;

    __asm {
        mov eax, dword ptr [g_rco_journey_00427e80_20260605]
        cmp word ptr [eax+56h], 0
    }

    register RcoState605* state = this;
    register void* owner_window;
    register void* render_dc;

    OTWIN_RCO605_BODY();
}

// Pure C++ exact-compare class retained as a source-only control for the new
// artifact; prior attempts showed this keeps a real branch/payload.
void RcoState605::Wip138(void* dc, void* owner)
{
    volatile short dead_assignment;
    register RcoState605* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney605Plain*)g_rco_journey_00427e80_20260605)
            ->overlay_gate == 0) {
        dead_assignment = 0;
    }

    OTWIN_RCO605_BODY();
}

// Inverted pure C++ control, checking whether the branch orientation moves the
// payload without perturbing the post-gate body.
void RcoState605::Wip139(void* dc, void* owner)
{
    volatile short dead_assignment;
    register RcoState605* state = this;
    register void* owner_window;
    register void* render_dc;

    if (((volatile RcoJourney605Plain*)g_rco_journey_00427e80_20260605)
            ->overlay_gate != 0) {
        dead_assignment = 0;
    }

    OTWIN_RCO605_BODY();
}

// Branch-free source-only gate expression, kept to confirm the byte-test class
// under the same TU/link layout as the 2026-06-05 probes.
void RcoState605::Wip140(void* dc, void* owner)
{
    register RcoState605* state = this;
    register void* owner_window;
    register void* render_dc;

    ((volatile RcoJourney605Plain*)g_rco_journey_00427e80_20260605)
        ->overlay_gate == 0;

    OTWIN_RCO605_BODY();
}

// Address-spelled branch-free source-only gate expression.
void RcoState605::Wip141(void* dc, void* owner)
{
    register RcoState605* state = this;
    register void* owner_window;
    register void* render_dc;

    (*(volatile short*)((char*)g_rco_journey_00427e80_20260605 + 0x56)) == 0;

    OTWIN_RCO605_BODY();
}

#undef OTWIN_RCO605_BODY

void RcoBackdrop605::OtRenderRiverCrossingBackdrop_00428480_RealCpp(void*)
{
}

void RcoView605::OtRenderRiverCrossingSpriteLayer_00428520_RealCpp(void*, int)
{
}

void RcoRemaining605::OtRenderRiverCrossingRemainingLayers_RealCpp(void*, void*)
{
}

#pragma optimize("", on)

#endif
