// Additional source-shaping probes for OtDispatchTrailScenePhaseCallbacks.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct TrailScenePhaseCallback_00419200_wip2 {
    virtual void OtTickPhaseDependency_00419200_wip2(int tick);
    virtual void OtDispatchSelectedPhaseDependency_00419200_wip2();

    char reserved_04[4];
    short enabled;
    short phase;
    char reserved_0c[0x1c];
    short gated;
};

struct TrailScenePhaseRuntime_00419200_wip2 {
    char reserved_00[0x5a];
    short suppress_gated_callbacks;
};
#pragma pack(pop)

typedef void (*TrailScenePhaseTickProc_00419200_wip2)(
    TrailScenePhaseCallback_00419200_wip2* self,
    int tick);
typedef void (__fastcall *TrailScenePhaseFastDispatchProc_00419200_wip2)(
    TrailScenePhaseCallback_00419200_wip2* self);

struct TrailScenePhaseFastVTable_00419200_wip2 {
    TrailScenePhaseTickProc_00419200_wip2 tick;
    TrailScenePhaseFastDispatchProc_00419200_wip2 dispatch;
};

extern "C" TrailScenePhaseCallback_00419200_wip2*
    g_trailScenePhaseCallbacks_00419200[0x23];
extern "C" void* g_trailScenePhaseOwnerWindow_00419200;
extern "C" TrailScenePhaseRuntime_00419200_wip2*
    g_trailScenePhaseRuntime_00419200;
extern "C" volatile short g_trailScenePhaseDispatchFlag_00419200;

extern "C" int __cdecl OtTrailScenePhaseGateDependency_00419200();

static __inline int OtMarkTrailScenePhaseDispatchedAlt35_00419200(
    short zero)
{
    g_trailScenePhaseDispatchFlag_00419200 = zero;
    return 1;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt34_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt35_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                any_dispatched =
                    OtMarkTrailScenePhaseDispatchedAlt35_00419200(
                        (short)zero);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt36_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                do {
                    g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                    any_dispatched = 1;
                } while (zero != 0);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt37_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                if (zero == 0) {
                    any_dispatched = 1;
                }
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt38_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
dispatch_selected_callback:
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt39_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 == zero);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt40_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                int dispatched_value;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                dispatched_value = 1;
                any_dispatched = dispatched_value;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

#pragma optimize("t", off)
extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt41_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}
#pragma optimize("", on)

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt67_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = zero;
                ++any_dispatched;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt68_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                short dispatch_flag_value = (short)zero;
                g_trailScenePhaseDispatchFlag_00419200 = dispatch_flag_value;
                any_dispatched = dispatch_flag_value + 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt69_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = (zero == 0);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt70_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                register TrailScenePhaseFastVTable_00419200_wip2* dispatch_table =
                    *(TrailScenePhaseFastVTable_00419200_wip2**)selected_callback;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                dispatch_table->dispatch(selected_callback);
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt71_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                volatile short* dispatch_flag =
                    &g_trailScenePhaseDispatchFlag_00419200;
                *dispatch_flag = (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt72_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                if (selected_callback == *slot) {
                    any_dispatched = 1;
                }
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

#pragma optimize("s", on)
#pragma optimize("t", off)
extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt73_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}
#pragma optimize("", on)

#pragma optimize("a", on)
extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt74_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}
#pragma optimize("a", off)

#pragma optimize("t", off)
extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt63_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)((int)selected_callback - (int)selected_callback);
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}
#pragma optimize("", on)

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt50_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                *(short*)&g_trailScenePhaseDispatchFlag_00419200 =
                    (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt51_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback =
                        (TrailScenePhaseCallback_00419200_wip2*)
                            ((char*)*slot + zero);
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt52_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = (sizeof(*selected_callback) != zero);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt53_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = ((int)sizeof(selected_callback) == 4);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt54_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = !zero;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt55_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched += 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt56_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                register int dispatched_value = 1;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = dispatched_value;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt57_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                register TrailScenePhaseCallback_00419200_wip2*
                    dispatch_callback = selected_callback;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                dispatch_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt58_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)(zero + ((int)selected_callback & zero));
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt59_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 =
                         (short)zero) + 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt60_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                short stored_dispatch_flag =
                    (g_trailScenePhaseDispatchFlag_00419200 = (short)zero);
                any_dispatched = stored_dispatch_flag + 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt61_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                any_dispatched =
                    ((*(short*)&g_trailScenePhaseDispatchFlag_00419200 =
                          (short)zero) + 1);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt62_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                register short* dispatch_flag =
                    (short*)&g_trailScenePhaseDispatchFlag_00419200;
                any_dispatched = ((*dispatch_flag = (short)zero) + 1);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt46_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                register TrailScenePhaseCallback_00419200_wip2*
                    dispatch_callback =
                        (g_trailScenePhaseDispatchFlag_00419200 =
                             (short)zero,
                         selected_callback);
                any_dispatched = 1;
                dispatch_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt47_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = (selected_callback != 0);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt48_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = (selected_callback == *slot);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt49_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                (*(TrailScenePhaseFastVTable_00419200_wip2**)selected_callback)
                    ->dispatch(selected_callback);
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

#pragma optimize("s", off)
extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt42_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}
#pragma optimize("", on)

#pragma optimize("a", off)
extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt43_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}
#pragma optimize("", on)

#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt44_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}
#pragma optimize("", on)

#pragma optimize("t", off)
extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt45_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                if (zero == 0) {
                    any_dispatched = 1;
                }
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt64_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                any_dispatched =
                    ((g_trailScenePhaseDispatchFlag_00419200 =
                          (short)zero) == zero);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt65_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                any_dispatched =
                    ((g_trailScenePhaseDispatchFlag_00419200 =
                          (short)zero),
                     1);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt66_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 == zero);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt76_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)(zero * any_dispatched);
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt77_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)(any_dispatched & zero);
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt78_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)(any_dispatched && zero);
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt79_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (selected_callback = *slot, (short)zero);
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt80_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip2** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip2*
                    selected_callback;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)(zero * (int)(selected_callback = *slot));
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip2();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip2(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}
#pragma optimize("", on)
