// Isolated source-shaping candidate for FUN_0042edc0.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *InvalidateRectFn_0042edc0)(
    void* window,
    void* rect,
    int erase);
typedef int (__stdcall *UpdateWindowFn_0042edc0)(void* window);

extern "C" void* g_trailRefreshInvalidRect_0042edc0 = 0;
extern "C" InvalidateRectFn_0042edc0 PTR_InvalidateRect_0042edc0 = 0;
extern "C" UpdateWindowFn_0042edc0 PTR_UpdateWindow_0042edc0 = 0;

#pragma pack(push, 1)
struct TrailRefreshDispatchState_0042edc0 {
    char reserved_00[0x0c];
    int dispatch_mode;
    int dispatch_flags;
    char reserved_14[4];
    void* window;
};

struct TrailActionDispatchTarget_0042edc0 {
    void OtTrailActionCaseA_Dependency_0042edc0(void* window, int command);
    void OtTrailActionCaseB_Dependency_0042edc0(void* window, int command);
    void OtTrailActionCaseC_Dependency_0042edc0(void* window, int command);
};
#pragma pack(pop)

extern "C" TrailActionDispatchTarget_0042edc0*
    g_trailActionDispatchTarget_0042edc0 = 0;

void TrailActionDispatchTarget_0042edc0::
    OtTrailActionCaseA_Dependency_0042edc0(void*, int)
{
}

void TrailActionDispatchTarget_0042edc0::
    OtTrailActionCaseB_Dependency_0042edc0(void*, int)
{
}

void TrailActionDispatchTarget_0042edc0::
    OtTrailActionCaseC_Dependency_0042edc0(void*, int)
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtRefreshTrailWindowAndDispatchState_0042edc0_TrailMicro(
    void*,
    TrailRefreshDispatchState_0042edc0* refresh_state,
    int command)
{
    register TrailRefreshDispatchState_0042edc0* state = refresh_state;

    PTR_InvalidateRect_0042edc0(state->window, g_trailRefreshInvalidRect_0042edc0, 0);
    PTR_UpdateWindow_0042edc0(state->window);

    switch (state->dispatch_mode) {
    case 1:
        if ((state->dispatch_flags & 4) != 0) {
            g_trailActionDispatchTarget_0042edc0->
                OtTrailActionCaseA_Dependency_0042edc0(state->window, command);
        } else {
            g_trailActionDispatchTarget_0042edc0->
                OtTrailActionCaseC_Dependency_0042edc0(state->window, command);
        }
        break;
    case 2:
        if ((state->dispatch_flags & 1) != 0) {
            g_trailActionDispatchTarget_0042edc0->
                OtTrailActionCaseB_Dependency_0042edc0(state->window, command);
        } else if ((state->dispatch_flags & 4) != 0) {
            g_trailActionDispatchTarget_0042edc0->
                OtTrailActionCaseA_Dependency_0042edc0(state->window, command);
        } else {
            g_trailActionDispatchTarget_0042edc0->
                OtTrailActionCaseC_Dependency_0042edc0(state->window, command);
        }
        break;
    }
}

#pragma optimize("", on)
