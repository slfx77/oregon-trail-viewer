// Source-shaping probes for OtDispatchTrailScenePhaseCallbacks.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES
#define OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES 0
#endif

#ifndef OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260604_WORKER_PROBES
#define OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260604_WORKER_PROBES 0
#endif

#if OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260603_PROBES

#pragma pack(push, 1)
struct TrailScenePhaseCallback_00419200_wip20260603 {
    virtual void OtTickPhaseDependency_00419200_wip20260603(int tick);
    virtual void OtDispatchSelectedPhaseDependency_00419200_wip20260603();

    char reserved_04[4];
    short enabled;
    short phase;
    char reserved_0c[0x1c];
    short gated;
};

struct TrailScenePhaseRuntime_00419200_wip20260603 {
    char reserved_00[0x5a];
    short suppress_gated_callbacks;
};
#pragma pack(pop)

typedef void (*TrailScenePhaseTickProc_00419200_wip20260603)(
    TrailScenePhaseCallback_00419200_wip20260603* self,
    int tick);
typedef void (__fastcall *TrailScenePhaseFastDispatchProc_00419200_wip20260603)(
    TrailScenePhaseCallback_00419200_wip20260603* self);

struct TrailScenePhaseFastVTable_00419200_wip20260603 {
    TrailScenePhaseTickProc_00419200_wip20260603 tick;
    TrailScenePhaseFastDispatchProc_00419200_wip20260603 dispatch;
};

extern "C" TrailScenePhaseCallback_00419200_wip20260603*
    g_trailScenePhaseCallbacks_00419200[0x23];
extern "C" void* g_trailScenePhaseOwnerWindow_00419200;
extern "C" TrailScenePhaseRuntime_00419200_wip20260603*
    g_trailScenePhaseRuntime_00419200;
extern "C" short g_trailScenePhaseDispatchFlag_00419200;

extern "C" int __cdecl OtTrailScenePhaseGateDependency_00419200();

static __inline int OtClearTrailScenePhaseDispatchFlagAlt100_00419200(
    short zero)
{
    g_trailScenePhaseDispatchFlag_00419200 = zero;
    return 1;
}

static __inline int OtClearTrailScenePhaseDispatchFlagAlt101_00419200(
    short* dispatch_flag,
    short zero)
{
    *dispatch_flag = zero;
    return 1;
}

static __inline int OtClearTrailScenePhaseDispatchFlagAlt104_00419200(
    TrailScenePhaseCallback_00419200_wip20260603*,
    short zero)
{
    g_trailScenePhaseDispatchFlag_00419200 = zero;
    return 1;
}

static __inline void OtClearTrailScenePhaseDispatchFlagAlt162_00419200(
    short zero)
{
    g_trailScenePhaseDispatchFlag_00419200 = zero;
}

static __inline int OtMarkTrailScenePhaseDispatchedAlt164_00419200()
{
    return 1;
}

static __inline TrailScenePhaseCallback_00419200_wip20260603*
OtPassTrailScenePhaseCallbackAlt165_00419200(
    TrailScenePhaseCallback_00419200_wip20260603* callback)
{
    return callback;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt99_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt100_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                any_dispatched =
                    OtClearTrailScenePhaseDispatchFlagAlt100_00419200(
                        (short)zero);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt101_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                any_dispatched =
                    OtClearTrailScenePhaseDispatchFlagAlt101_00419200(
                        &g_trailScenePhaseDispatchFlag_00419200,
                        (short)zero);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt102_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback;
                any_dispatched =
                    ((void)(g_trailScenePhaseDispatchFlag_00419200 =
                                (short)((selected_callback = *slot)
                                            ? zero
                                            : zero)),
                     1);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt103_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback;
                if ((selected_callback = *slot) || 1) {
                    g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                    any_dispatched = 1;
                    selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
                }
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt104_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                any_dispatched =
                    OtClearTrailScenePhaseDispatchFlagAlt104_00419200(
                        selected_callback,
                        (short)zero);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt105_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                register int dispatched_value = zero;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                ++dispatched_value;
                any_dispatched = dispatched_value;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

#pragma optimize("g", off)
extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt106_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}
#pragma optimize("", on)

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt107_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt108_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                __asm {
                }
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt109_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                __asm {
                }
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt110_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)((int)(selected_callback = *slot) -
                            (int)selected_callback);
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt111_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)(zero * (selected_callback == selected_callback));
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt112_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)((selected_callback = *slot), zero);
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt113_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)(zero +
                            ((int)(selected_callback = *slot) & zero));
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt114_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register short* dispatch_flag =
                    &g_trailScenePhaseDispatchFlag_00419200;
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                *dispatch_flag = (short)zero;
                any_dispatched =
                    (dispatch_flag == &g_trailScenePhaseDispatchFlag_00419200);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt115_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register short* dispatch_flag =
                    &g_trailScenePhaseDispatchFlag_00419200;
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                *dispatch_flag = (short)zero;
                any_dispatched =
                    ((int)dispatch_flag -
                     (int)&g_trailScenePhaseDispatchFlag_00419200) +
                    1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt116_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                register short* dispatch_flag =
                    (short*)((char*)selected_callback +
                             ((char*)&g_trailScenePhaseDispatchFlag_00419200 -
                              (char*)selected_callback));
                *dispatch_flag = (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt117_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched =
                    (&g_trailScenePhaseDispatchFlag_00419200 != 0);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt118_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                volatile short* dispatch_flag =
                    &g_trailScenePhaseDispatchFlag_00419200;
                *dispatch_flag = (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt119_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                volatile short* dispatch_flag =
                    &g_trailScenePhaseDispatchFlag_00419200;
                *dispatch_flag = (short)zero;
                any_dispatched =
                    (dispatch_flag == &g_trailScenePhaseDispatchFlag_00419200);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt120_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)((int)selected_callback - (int)selected_callback);
                any_dispatched = 1;
                (*slot)->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt121_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)((int)(selected_callback = *slot) -
                            (int)selected_callback);
                any_dispatched = 1;
                (*slot)->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt122_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)((int)*slot - (int)*slot);
                any_dispatched = 1;
                (*slot)->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt123_00419200_RealCpp(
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
                register int selected_callback = *(volatile int*)slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt124_00419200_RealCpp(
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
                register int selected_callback;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)((selected_callback = *(volatile int*)slot) -
                            selected_callback);
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt125_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                (*slot)->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}
#pragma optimize("", on)

#pragma optimize("t", on)
extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt126_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                (*slot)->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}
#pragma optimize("", on)

#pragma optimize("s", off)
extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt127_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                (*slot)->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}
#pragma optimize("", on)

#pragma optimize("s", on)
#pragma optimize("t", off)
extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt128_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                (*slot)->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}
#pragma optimize("", on)

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt129_00419200_RealCpp(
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
                register int selected_callback;
                any_dispatched =
                    ((g_trailScenePhaseDispatchFlag_00419200 =
                          (short)(zero *
                                  (selected_callback = *(int*)slot))) ==
                     zero);
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt130_00419200_RealCpp(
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
                any_dispatched =
                    ((g_trailScenePhaseDispatchFlag_00419200 =
                          (short)(zero * selected_callback)) == zero);
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt131_00419200_RealCpp(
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
                any_dispatched =
                    ((g_trailScenePhaseDispatchFlag_00419200 =
                          (short)(selected_callback - selected_callback)) ==
                     zero);
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt132_00419200_RealCpp(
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
                register int selected_callback;
                any_dispatched =
                    ((g_trailScenePhaseDispatchFlag_00419200 =
                          (short)((selected_callback = *(int*)slot) -
                                  selected_callback)) == zero);
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt133_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback;
                any_dispatched =
                    ((g_trailScenePhaseDispatchFlag_00419200 =
                          (short)((int)(selected_callback = *slot) -
                                  (int)selected_callback)) == zero);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt134_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                any_dispatched =
                    ((g_trailScenePhaseDispatchFlag_00419200 =
                          (short)((int)selected_callback -
                                  (int)selected_callback)) == zero);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt135_00419200_RealCpp(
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
                __asm {
                    mov ecx, dword ptr [ebp]
                    mov word ptr [g_trailScenePhaseDispatchFlag_00419200], bx
                    mov edi, 1
                    mov eax, dword ptr [ecx]
                    call dword ptr [eax+4]
                }
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt136_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                *(volatile short*)&g_trailScenePhaseDispatchFlag_00419200 =
                    (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt137_00419200_RealCpp(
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
                *(volatile short*)&g_trailScenePhaseDispatchFlag_00419200 =
                    (short)zero;
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt138_00419200_RealCpp(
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
                register int selected_callback = *(volatile int*)slot;
                *(volatile short*)&g_trailScenePhaseDispatchFlag_00419200 =
                    (short)zero;
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt139_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                (*(volatile short*)&g_trailScenePhaseDispatchFlag_00419200 =
                     (short)zero,
                 any_dispatched = 1);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt140_00419200_RealCpp(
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
                (*(volatile short*)&g_trailScenePhaseDispatchFlag_00419200 =
                     (short)zero,
                 any_dispatched = 1);
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt141_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                *(volatile short*)&g_trailScenePhaseDispatchFlag_00419200 =
                    selected_callback ? (short)zero : (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt142_00419200_RealCpp(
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
                *(volatile short*)&g_trailScenePhaseDispatchFlag_00419200 =
                    selected_callback ? (short)zero : (short)zero;
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt143_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                *(volatile short*)&g_trailScenePhaseDispatchFlag_00419200 =
                    (short)zero;
                any_dispatched = (selected_callback == *slot);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt144_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                if (g_trailScenePhaseDispatchFlag_00419200 = (short)zero) {
                    any_dispatched = zero;
                }
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt145_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                if (g_trailScenePhaseDispatchFlag_00419200 = (short)zero) {
                    any_dispatched = zero;
                }
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt146_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 = (short)zero) +
                    1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt147_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 = (short)zero) +
                    1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt148_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                any_dispatched =
                    ((g_trailScenePhaseDispatchFlag_00419200 =
                          (short)zero) == zero);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt149_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                any_dispatched =
                    ((g_trailScenePhaseDispatchFlag_00419200 =
                          (short)zero) == zero);
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt150_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                if (!(g_trailScenePhaseDispatchFlag_00419200 =
                          (short)zero)) {
                    any_dispatched = 1;
                }
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt151_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                if (!(g_trailScenePhaseDispatchFlag_00419200 =
                          (short)zero)) {
                    any_dispatched = 1;
                }
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt152_00419200_RealCpp(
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
                register int selected_callback;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)(zero *
                            (selected_callback =
                                 *(int*)&g_trailScenePhaseCallbacks_00419200[
                                     (short)callback_index]));
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt153_00419200_RealCpp(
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
                register int selected_callback;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)(zero +
                            ((selected_callback =
                                  *(int*)&g_trailScenePhaseCallbacks_00419200[
                                      (short)callback_index]) &
                             zero));
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt154_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)(selected_callback - selected_callback);
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt155_00419200_RealCpp(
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
                register int selected_callback;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (selected_callback =
                         *(int*)&g_trailScenePhaseCallbacks_00419200[
                             (short)callback_index])
                        ? (short)zero
                        : (short)zero;
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt156_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                if (selected_callback) {
                    g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                    any_dispatched = 1;
                    (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                        (*(int*)selected_callback + 4))
                        ((TrailScenePhaseCallback_00419200_wip20260603*)
                             selected_callback);
                }
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt157_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                if (selected_callback != zero) {
                    g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                    any_dispatched = 1;
                    (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                        (*(int*)selected_callback + 4))
                        ((TrailScenePhaseCallback_00419200_wip20260603*)
                             selected_callback);
                }
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt158_00419200_RealCpp(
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
                register int selected_callback;
                *(short*)((char*)(selected_callback =
                                      *(int*)&g_trailScenePhaseCallbacks_00419200[
                                          (short)callback_index]) +
                          ((char*)&g_trailScenePhaseDispatchFlag_00419200 -
                           (char*)selected_callback)) = (short)zero;
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt159_00419200_RealCpp(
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
                register int selected_callback;
                (*(short*)&g_trailScenePhaseDispatchFlag_00419200 =
                     (short)(zero *
                             (selected_callback =
                                  *(int*)&g_trailScenePhaseCallbacks_00419200[
                                      (short)callback_index])),
                 any_dispatched = 1);
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt160_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}
#pragma optimize("", on)

#pragma optimize("s", off)
#pragma optimize("t", on)
extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt161_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}
#pragma optimize("", on)

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt162_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                OtClearTrailScenePhaseDispatchFlagAlt162_00419200(
                    (short)zero);
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt163_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                OtClearTrailScenePhaseDispatchFlagAlt162_00419200(
                    (short)zero);
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt164_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched =
                    OtMarkTrailScenePhaseDispatchedAlt164_00419200();
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt165_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback =
                        OtPassTrailScenePhaseCallbackAlt165_00419200(*slot);
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt166_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                do {
                    g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                    any_dispatched = 1;
                    selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
                } while (zero != 0);
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt167_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                do {
                    g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                    any_dispatched = 1;
                    (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                        (*(int*)selected_callback + 4))
                        ((TrailScenePhaseCallback_00419200_wip20260603*)
                             selected_callback);
                } while (zero != 0);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt168_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                (g_trailScenePhaseDispatchFlag_00419200 = (short)zero,
                 any_dispatched = 1,
                 selected_callback)
                    ->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt169_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         (g_trailScenePhaseDispatchFlag_00419200 =
                              (short)zero,
                          any_dispatched = 1,
                          selected_callback));
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt170_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                for (;;) {
                    g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                    any_dispatched = 1;
                    selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
                    break;
                }
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt171_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                for (;;) {
                    g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                    any_dispatched = 1;
                    (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                        (*(int*)selected_callback + 4))
                        ((TrailScenePhaseCallback_00419200_wip20260603*)
                             selected_callback);
                    break;
                }
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt172_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = (selected_callback == selected_callback);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt173_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = (selected_callback == selected_callback);
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt174_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched =
                    ((int)selected_callback - (int)selected_callback) + 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt175_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched =
                    (selected_callback - selected_callback) + 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt176_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                volatile short* dispatch_flag =
                    &g_trailScenePhaseDispatchFlag_00419200;
                *dispatch_flag = (short)zero;
                any_dispatched = (selected_callback == selected_callback);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt177_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                volatile short* dispatch_flag =
                    &g_trailScenePhaseDispatchFlag_00419200;
                *dispatch_flag = (short)zero;
                any_dispatched = (selected_callback == selected_callback);
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt178_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched =
                    ((int)selected_callback | 1) != zero;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt179_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = (selected_callback | 1) != zero;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt180_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
                any_dispatched = 1;
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt181_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
                any_dispatched = 1;
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt182_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 = (short)zero,
                     selected_callback
                         ->OtDispatchSelectedPhaseDependency_00419200_wip20260603(),
                     1);
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt183_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 = (short)zero,
                     (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                         (*(int*)selected_callback + 4))
                         ((TrailScenePhaseCallback_00419200_wip20260603*)
                              selected_callback),
                     1);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt184_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                if ((g_trailScenePhaseDispatchFlag_00419200 =
                         (short)zero) == zero) {
                    selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
                    any_dispatched = 1;
                }
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt185_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                if ((g_trailScenePhaseDispatchFlag_00419200 =
                         (short)zero) == zero) {
                    (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                        (*(int*)selected_callback + 4))
                        ((TrailScenePhaseCallback_00419200_wip20260603*)
                             selected_callback);
                    any_dispatched = 1;
                }
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt186_00419200_RealCpp(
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
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt187_00419200_RealCpp(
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
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
                any_dispatched = 1;
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt188_00419200_RealCpp(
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
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 = (short)zero,
                     (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                         (*(int*)selected_callback + 4))
                         ((TrailScenePhaseCallback_00419200_wip20260603*)
                              selected_callback),
                     1);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt189_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register int selected_callback = (int)*slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
                any_dispatched = 1;
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt190_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                if ((g_trailScenePhaseDispatchFlag_00419200 =
                         (short)zero) ||
                    (any_dispatched = 1)) {
                    selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
                }
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt191_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                if (!(g_trailScenePhaseDispatchFlag_00419200 =
                          (short)zero) &&
                    (any_dispatched = 1)) {
                    selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
                }
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt192_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                (g_trailScenePhaseDispatchFlag_00419200 = (short)zero) ||
                    (any_dispatched = 1,
                     selected_callback
                         ->OtDispatchSelectedPhaseDependency_00419200_wip20260603(),
                     1);
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt193_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)(zero & any_dispatched);
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt194_00419200_RealCpp(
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
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback =
                        (TrailScenePhaseCallback_00419200_wip20260603*)*slot;
                if ((g_trailScenePhaseDispatchFlag_00419200 =
                         (short)zero) ||
                    (any_dispatched = 1)) {
                    selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
                }
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

#if OTWIN_ENABLE_TRAIL_SCENE_PHASE_DISPATCH_20260604_WORKER_PROBES

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt195_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 = (short)zero) +
                    1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt196_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 = (short)zero) +
                    1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt197_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                any_dispatched =
                    ((g_trailScenePhaseDispatchFlag_00419200 = (short)zero) ==
                     zero);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt198_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                any_dispatched =
                    ((g_trailScenePhaseDispatchFlag_00419200 = (short)zero) ==
                     zero);
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt199_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 = (short)zero)
                        ? zero
                        : 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt200_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 = (short)zero)
                        ? zero
                        : 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt201_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 = (short)zero);
                ++any_dispatched;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt202_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 = (short)zero);
                ++any_dispatched;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt203_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                any_dispatched =
                    (*(volatile short*)&g_trailScenePhaseDispatchFlag_00419200 =
                         (short)zero) +
                    1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt204_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                any_dispatched =
                    (*(volatile short*)&g_trailScenePhaseDispatchFlag_00419200 =
                         (short)zero) +
                    1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt205_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched =
                    g_trailScenePhaseDispatchFlag_00419200 + 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt206_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched =
                    g_trailScenePhaseDispatchFlag_00419200 + 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt207_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 == zero);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt208_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched =
                    (g_trailScenePhaseDispatchFlag_00419200 == zero);
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt209_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                register short cleared_flag =
                    (g_trailScenePhaseDispatchFlag_00419200 = (short)zero);
                any_dispatched = cleared_flag + 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt210_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                register short cleared_flag =
                    (g_trailScenePhaseDispatchFlag_00419200 = (short)zero);
                any_dispatched = cleared_flag + 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt211_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched =
                    (selected_callback !=
                     (TrailScenePhaseCallback_00419200_wip20260603*)zero);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt212_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = (selected_callback != zero);
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt213_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = (*slot == selected_callback);
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt214_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched = (*(int*)slot == selected_callback);
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt215_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)(any_dispatched - any_dispatched);
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt216_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)(any_dispatched - any_dispatched);
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt217_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)(any_dispatched ^ any_dispatched);
                any_dispatched = 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt218_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                g_trailScenePhaseDispatchFlag_00419200 =
                    (short)(any_dispatched ^ any_dispatched);
                any_dispatched = 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt219_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                any_dispatched = 1;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt220_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                any_dispatched = 1;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt221_00419200_RealCpp(
    void* owner_window,
    int phase)
{
    register int zero = 0;
    register unsigned short callback_index = 1;
    register int any_dispatched = 0;

    g_trailScenePhaseOwnerWindow_00419200 = owner_window;
    do {
        register TrailScenePhaseCallback_00419200_wip20260603** slot =
            &g_trailScenePhaseCallbacks_00419200[(short)callback_index];

        if ((*slot)->enabled != zero && (*slot)->phase == phase) {
            if ((*slot)->gated == zero ||
                (OtTrailScenePhaseGateDependency_00419200() == 0 &&
                 g_trailScenePhaseRuntime_00419200->suppress_gated_callbacks ==
                     zero)) {
                register TrailScenePhaseCallback_00419200_wip20260603*
                    selected_callback = *slot;
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched |= 1;
                selected_callback->OtDispatchSelectedPhaseDependency_00419200_wip20260603();
            }

            (*slot)->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

extern "C" int __cdecl OtDispatchTrailScenePhaseCallbacksAlt222_00419200_RealCpp(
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
                    *(int*)&g_trailScenePhaseCallbacks_00419200[
                        (short)callback_index];
                g_trailScenePhaseDispatchFlag_00419200 = (short)zero;
                any_dispatched |= 1;
                (*(TrailScenePhaseFastDispatchProc_00419200_wip20260603*)
                    (*(int*)selected_callback + 4))
                    ((TrailScenePhaseCallback_00419200_wip20260603*)
                         selected_callback);
            }

            ((TrailScenePhaseCallback_00419200_wip20260603*)*slot)
                ->OtTickPhaseDependency_00419200_wip20260603(zero);
        }

        ++callback_index;
    } while ((short)callback_index <= 0x22);

    return any_dispatched;
}

#endif

#endif
