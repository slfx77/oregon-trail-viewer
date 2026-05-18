// Focused semantic promotion for river-crossing backdrop phase dispatch.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct RiverCrossingBackdropSprite_00428480 {
    char reserved_00[0x1e];
    short active;
};

struct RiverCrossingBackdropState_00428480 {
    char reserved_00[4];
    short phase;
    char reserved_06[0x9a];
    RiverCrossingBackdropSprite_00428480* foreground_layer;

    void OtRenderRiverCrossingBackdrop_00428480_RealCpp(void* owner);
};
#pragma pack(pop)

extern "C" void __stdcall OtRiver_RenderForegroundBackdrop_00428480(void* owner);
extern "C" void __stdcall OtRiver_RenderApproachBackdrop_00428480(void* owner);
extern "C" void __stdcall OtRiver_RenderMidCrossingBackdrop_00428480(void* owner);
extern "C" void __stdcall OtRiver_RenderLossBackdrop_00428480(void* owner);
extern "C" void __stdcall OtRiver_RenderSuccessBackdrop_00428480(void* owner);
extern "C" void __stdcall OtRiver_RenderIdleBackdrop_00428480(void* owner);
extern "C" void __stdcall OtRiver_RenderDefaultBackdrop_00428480(void* owner);

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __stdcall OtRiver_RenderForegroundBackdrop_00428480(void*)
{
}

extern "C" void __stdcall OtRiver_RenderApproachBackdrop_00428480(void*)
{
}

extern "C" void __stdcall OtRiver_RenderMidCrossingBackdrop_00428480(void*)
{
}

extern "C" void __stdcall OtRiver_RenderLossBackdrop_00428480(void*)
{
}

extern "C" void __stdcall OtRiver_RenderSuccessBackdrop_00428480(void*)
{
}

extern "C" void __stdcall OtRiver_RenderIdleBackdrop_00428480(void*)
{
}

extern "C" void __stdcall OtRiver_RenderDefaultBackdrop_00428480(void*)
{
}

void RiverCrossingBackdropState_00428480::OtRenderRiverCrossingBackdrop_00428480_RealCpp(
    void* owner)
{
    register RiverCrossingBackdropSprite_00428480* foreground = foreground_layer;

    if (foreground != 0 && foreground->active == 1) {
        OtRiver_RenderForegroundBackdrop_00428480(owner);
        return;
    }

    register short current_phase = phase;
    if (current_phase == 0 || current_phase == 1) {
        OtRiver_RenderApproachBackdrop_00428480(owner);
        return;
    }

    if (current_phase == 2 || current_phase == 3) {
        OtRiver_RenderMidCrossingBackdrop_00428480(owner);
        return;
    }

    if (current_phase == 4) {
        OtRiver_RenderLossBackdrop_00428480(owner);
        return;
    }

    if (current_phase == 5) {
        OtRiver_RenderSuccessBackdrop_00428480(owner);
        return;
    }

    if (current_phase == 6) {
        OtRiver_RenderIdleBackdrop_00428480(owner);
        return;
    }

    OtRiver_RenderDefaultBackdrop_00428480(owner);
}

#pragma optimize("", on)
