// Focused source-shaping probes for OtDispatchTrailScenePhaseCallbacks.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260605_RECCMP_PROBES
#define OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260605_RECCMP_PROBES 0
#endif

#if OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260605_RECCMP_PROBES

#pragma pack(push, 1)
struct TrailScenePhaseCallback_00419200_wip20260605 {
    virtual void OtTickPhaseDependency_00419200_wip20260605(int tick);
    virtual void OtDispatchSelectedPhaseDependency_00419200_wip20260605();

    char reserved_04[4];
    short enabled;
    short phase;
    char reserved_0c[0x1c];
    short gated;
};

struct TrailScenePhaseRuntime_00419200_wip20260605 {
    char reserved_00[0x5a];
    short suppress_gated_callbacks;
};
#pragma pack(pop)

typedef void (*TrailScenePhaseTickProc_00419200_wip20260605)(
    TrailScenePhaseCallback_00419200_wip20260605* self,
    int tick);
typedef void (__fastcall *TrailScenePhaseFastDispatchProc_00419200_wip20260605)(
    TrailScenePhaseCallback_00419200_wip20260605* self);

struct TrailScenePhaseFastVTable_00419200_wip20260605 {
    TrailScenePhaseTickProc_00419200_wip20260605 tick;
    TrailScenePhaseFastDispatchProc_00419200_wip20260605 dispatch;
};

extern "C" TrailScenePhaseCallback_00419200_wip20260605*
    g_trailScenePhaseCallbacks_00419200[0x23];
extern "C" void* g_trailScenePhaseOwnerWindow_00419200;
extern "C" TrailScenePhaseRuntime_00419200_wip20260605*
    g_trailScenePhaseRuntime_00419200;
extern "C" short g_trailScenePhaseDispatchFlag_00419200;

extern "C" int __cdecl OtTrailScenePhaseGateDependency_00419200();

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt300_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260605** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260605*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                selected_callback
                    ->OtDispatchSelectedPhaseDependency_00419200_wip20260605();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260605(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt301_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260605** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260605*
                    selected_callback = *slot;
                volatile short* dispatch_flag =
                    &g_trailScenePhaseDispatchFlag_00419200;
                any_dispatched = ((*dispatch_flag = (short)zero), 1);
                selected_callback
                    ->OtDispatchSelectedPhaseDependency_00419200_wip20260605();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260605(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt302_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260605** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260605*
                    selected_callback = *slot;
                if (g_trailScenePhaseDispatchFlag_00419200 = (short)zero) {
                    selected_callback
                        ->OtDispatchSelectedPhaseDependency_00419200_wip20260605();
                } else {
                    any_dispatched = 1;
                    selected_callback
                        ->OtDispatchSelectedPhaseDependency_00419200_wip20260605();
                }
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260605(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt303_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260605** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260605*
                    selected_callback = *slot;
                switch (g_trailScenePhaseDispatchFlag_00419200 =
                            (short)zero) {
                case 0:
                    any_dispatched = 1;
                    selected_callback
                        ->OtDispatchSelectedPhaseDependency_00419200_wip20260605();
                    break;
                default:
                    selected_callback
                        ->OtDispatchSelectedPhaseDependency_00419200_wip20260605();
                    break;
                }
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260605(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt304_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260605** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260605*
                    selected_callback = *slot;
                while (g_trailScenePhaseDispatchFlag_00419200 =
                           (short)zero) {
                    any_dispatched = zero;
                }
                any_dispatched = 1;
                selected_callback
                    ->OtDispatchSelectedPhaseDependency_00419200_wip20260605();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260605(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt305_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260605** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260605*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                if (callback_index != zero) {
                    any_dispatched = 1;
                    selected_callback
                        ->OtDispatchSelectedPhaseDependency_00419200_wip20260605();
                }
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260605(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt306_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260605** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260605*
                    selected_callback =
                        (g_trailScenePhaseDispatchFlag_00419200 =
                             (short)zero,
                         *slot);
                any_dispatched = 1;
                selected_callback
                    ->OtDispatchSelectedPhaseDependency_00419200_wip20260605();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260605(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt307_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260605** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260605*
                    selected_callback = *slot;
                short stored_zero = (short)zero;
                g_trailScenePhaseDispatchFlag_00419200 = stored_zero;
                any_dispatched = (stored_zero == zero);
                selected_callback
                    ->OtDispatchSelectedPhaseDependency_00419200_wip20260605();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260605(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt308_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register int* slot =
            (int*)&g_trailScenePhaseCallbacks_00419200[(short)callback_index];
        register int callback = *slot;

        if (*(short*)(callback + 8) != zero &&
            *(short*)(callback + 10) == phase) {
            if (*(short*)(callback + 0x28) == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register int selected_callback = *(int*)slot;
                if (g_trailScenePhaseDispatchFlag_00419200 = (short)zero) {
                    (*(TrailScenePhaseFastDispatchProc_00419200_wip20260605*)
                        (*(int*)selected_callback + 4))
                        ((TrailScenePhaseCallback_00419200_wip20260605*)
                             selected_callback);
                } else {
                    any_dispatched = 1;
                    (*(TrailScenePhaseFastDispatchProc_00419200_wip20260605*)
                        (*(int*)selected_callback + 4))
                        ((TrailScenePhaseCallback_00419200_wip20260605*)
                             selected_callback);
                }
            }

            ((TrailScenePhaseCallback_00419200_wip20260605*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260605(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt309_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register int* slot =
            (int*)&g_trailScenePhaseCallbacks_00419200[(short)callback_index];
        register int callback = *slot;

        if (*(short*)(callback + 8) != zero &&
            *(short*)(callback + 10) == phase) {
            if (*(short*)(callback + 0x28) == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register int selected_callback =
                    (g_trailScenePhaseDispatchFlag_00419200 =
                         (short)zero,
                     *(int*)slot);
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260605*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260605*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260605*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260605(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt310_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260605** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260605*
                    selected_callback = *slot;
                switch (g_trailScenePhaseDispatchFlag_00419200 =
                            (short)zero) {
                case 0:
                    any_dispatched = 1;
                    break;
                }
                selected_callback
                    ->OtDispatchSelectedPhaseDependency_00419200_wip20260605();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260605(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt311_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260605** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260605*
                    selected_callback = *slot;
                if ((g_trailScenePhaseDispatchFlag_00419200 =
                         (short)zero) == zero) {
                    any_dispatched = 1;
                }
                selected_callback
                    ->OtDispatchSelectedPhaseDependency_00419200_wip20260605();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260605(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt312_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260605** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260605*
                    selected_callback = *slot;
                if (g_trailScenePhaseDispatchFlag_00419200 = (short)zero) {
                    any_dispatched = zero;
                }
                any_dispatched = 1;
                selected_callback
                    ->OtDispatchSelectedPhaseDependency_00419200_wip20260605();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260605(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

#endif
