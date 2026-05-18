// Semantic recovery candidates for trail scene phase callback dispatch.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct TrailScenePhaseCallback_00419200 {
    virtual void OtTickPhaseDependency_00419200(int tick);
    virtual void OtDispatchSelectedPhaseDependency_00419200();

    char reserved_04[4];
    short enabled;
    short phase;
    char reserved_0c[0x1c];
    short gated;
};

struct TrailScenePhaseRuntime_00419200 {
    char reserved_00[0x5a];
    short suppress_gated_callbacks;
};
#pragma pack(pop)

extern "C" TrailScenePhaseCallback_00419200*
    g_trailScenePhaseCallbacks_00419200[0x23] = {0};
extern "C" void* g_trailScenePhaseOwnerWindow_00419200 = 0;
extern "C" TrailScenePhaseRuntime_00419200*
    g_trailScenePhaseRuntime_00419200 = 0;
extern "C" volatile short g_trailScenePhaseDispatchFlag_00419200 = 0;

extern "C" int __cdecl OtTrailScenePhaseGateDependency_00419200();

void TrailScenePhaseCallback_00419200::OtDispatchSelectedPhaseDependency_00419200()
{
}

void TrailScenePhaseCallback_00419200::OtTickPhaseDependency_00419200(int)
{
}

extern "C" int __cdecl OtTrailScenePhaseGateDependency_00419200()
{
    return 0;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacks_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200* selected_callback =
                    *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                {
                    register int dispatched_value = 1;
                    any_dispatched = dispatched_value;
                }
                selected_callback->OtDispatchSelectedPhaseDependency_00419200();
            }

            (*slot)->OtTickPhaseDependency_00419200(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt1_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200* selected_callback =
                    *slot;
                volatile short* dispatch_flag =
                    &g_trailScenePhaseDispatchFlag_00419200;
                *dispatch_flag = (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200();
            }

            (*slot)->OtTickPhaseDependency_00419200(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt2_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200* selected_callback =
                    *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = zero + 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200();
            }

            (*slot)->OtTickPhaseDependency_00419200(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt3_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200* selected_callback =
                    *slot;
                any_dispatched =
                    !(g_trailScenePhaseDispatchFlag_00419200 = (short)zero);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200();
            }

            (*slot)->OtTickPhaseDependency_00419200(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt4_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200* selected_callback =
                    *slot;
                short dispatch_flag_value = (short)zero;
                g_trailScenePhaseDispatchFlag_00419200 = dispatch_flag_value;
                any_dispatched = dispatch_flag_value + 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200();
            }

            (*slot)->OtTickPhaseDependency_00419200(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt5_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                short dispatch_flag_value = (short)zero;
                g_trailScenePhaseDispatchFlag_00419200 = dispatch_flag_value;
                any_dispatched = dispatch_flag_value + 1;
                (*slot)->OtDispatchSelectedPhaseDependency_00419200();
            }

            (*slot)->OtTickPhaseDependency_00419200(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}
