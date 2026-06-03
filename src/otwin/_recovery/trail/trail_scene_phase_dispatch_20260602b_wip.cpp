// Source-shaping probes for OtDispatchTrailScenePhaseCallbacks.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260602B_PROBES
#define OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260602B_PROBES 0
#endif

#if OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260602B_PROBES

#pragma pack(push, 1)
struct TrailScenePhaseCallback_00419200_wip20260602b {
    virtual void OtTickPhaseDependency_00419200_wip20260602b(int tick);
    virtual void OtDispatchSelectedPhaseDependency_00419200_wip20260602b();

    char reserved_04[4];
    short enabled;
    short phase;
    char reserved_0c[0x1c];
    short gated;
};

struct TrailScenePhaseRuntime_00419200_wip20260602b {
    char reserved_00[0x5a];
    short suppress_gated_callbacks;
};
#pragma pack(pop)

typedef void (*TrailScenePhaseTickProc_00419200_wip20260602b)(
    TrailScenePhaseCallback_00419200_wip20260602b* self,
    int tick);
typedef void (__fastcall *TrailScenePhaseFastDispatchProc_00419200_wip20260602b)(
    TrailScenePhaseCallback_00419200_wip20260602b* self);

struct TrailScenePhaseFastVTable_00419200_wip20260602b {
    TrailScenePhaseTickProc_00419200_wip20260602b tick;
    TrailScenePhaseFastDispatchProc_00419200_wip20260602b dispatch;
};

extern "C" TrailScenePhaseCallback_00419200_wip20260602b*
    g_trailScenePhaseCallbacks_00419200[0x23];
extern "C" void* g_trailScenePhaseOwnerWindow_00419200;
extern "C" TrailScenePhaseRuntime_00419200_wip20260602b*
    g_trailScenePhaseRuntime_00419200;
extern "C" short g_trailScenePhaseDispatchFlag_00419200;

extern "C" int __cdecl OtTrailScenePhaseGateDependency_00419200();

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt81_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260602b** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260602b*
                    selected_callback = *slot;
                any_dispatched = 1;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260602b();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt82_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260602b** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260602b*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260602b();
                any_dispatched = 1;
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt83_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260602b** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260602b*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260602b();
                any_dispatched = (zero == 0);
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt84_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260602b** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260602b*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                (*(TrailScenePhaseFastVTable_00419200_wip20260602b**)
                    selected_callback)->dispatch(selected_callback);
                any_dispatched = 1;
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt85_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260602b** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260602b*
                    selected_callback = *slot;
                any_dispatched = 1;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                (*(TrailScenePhaseFastVTable_00419200_wip20260602b**)
                    selected_callback)->dispatch(selected_callback);
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt86_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260602b** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260602b*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                if (zero == 0) {
                    selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260602b();
                    any_dispatched = 1;
                }
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt87_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260602b** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260602b*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260602b();
dispatched_alt87:
                any_dispatched = 1;
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt88_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260602b** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260602b*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260602b();
                if (selected_callback == *slot) {
                    any_dispatched = 1;
                }
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt89_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260602b** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260602b*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 == zero);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260602b();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt90_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260602b** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260602b*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = !g_trailScenePhaseDispatchFlag_00419200;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260602b();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt91_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260602b** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260602b*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 + 1);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260602b();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt92_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260602b** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260602b*
                    selected_callback = *slot;
                volatile short* dispatch_flag =
                    &g_trailScenePhaseDispatchFlag_00419200;
                *dispatch_flag = (short)zero;
                any_dispatched = (*dispatch_flag == zero);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260602b();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt93_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260602b** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260602b*
                    selected_callback = *slot;
                short stored_dispatch_flag;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                stored_dispatch_flag = g_trailScenePhaseDispatchFlag_00419200;
                any_dispatched = stored_dispatch_flag + 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260602b();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt94_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260602b** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260602b*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched =
                    ((g_trailScenePhaseDispatchFlag_00419200 == zero) ||
                     any_dispatched);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260602b();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt95_00419200_RealCpp(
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
                register int selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260602b*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260602b*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260602b*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt96_00419200_RealCpp(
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
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260602b*)
                    (*(int*)*slot + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260602b*)*slot);
            }

            ((TrailScenePhaseCallback_00419200_wip20260602b*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt97_00419200_RealCpp(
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
                register int selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260602b*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260602b*)
                         selected_callback);
                any_dispatched = 1;
            }

            ((TrailScenePhaseCallback_00419200_wip20260602b*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt98_00419200_RealCpp(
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
                register int selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched =
                    (*(short*)&g_trailScenePhaseDispatchFlag_00419200 == zero);
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260602b*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260602b*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260602b*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260602b(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

#endif
