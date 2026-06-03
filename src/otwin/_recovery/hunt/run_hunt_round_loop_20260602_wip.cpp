// Source-only semantic WIP for OtRunHuntRoundLoop @ 0x00414ba0.
//
// Manifest-selected semantic recovery candidate for OtRunHuntRoundLoop.

#ifndef OTWIN_ENABLE_RUN_HUNT_ROUND_LOOP_20260602_WIP
#define OTWIN_ENABLE_RUN_HUNT_ROUND_LOOP_20260602_WIP 1
#endif

#if OTWIN_ENABLE_RUN_HUNT_ROUND_LOOP_20260602_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef unsigned int UINT;
typedef unsigned long DWORD;
typedef long LPARAM;
typedef unsigned int WPARAM;
typedef int BOOL;
typedef void* HWND;
typedef void* HACCEL;

struct OtPoint_00414ba0_20260602 {
    long x;
    long y;
};

struct OtMsg_00414ba0_20260602 {
    HWND hwnd;
    UINT message;
    WPARAM wParam;
    LPARAM lParam;
    DWORD time;
    OtPoint_00414ba0_20260602 pt;
};

#pragma pack(push, 1)
struct HuntRuntimeState_00414ba0_20260602 {
    int redraw_pending;
    char reserved_004[0xa4];
    int active_round;
    int round_running;
    char reserved_0b0[0x04];
    int round_done;
    void* render_context;

    int OtRunHuntRoundLoopPriorShape_20260602_RealCpp(HWND dialog);
    int OtRunHuntRoundLoopAlt1_20260602_RealCpp(HWND dialog);
    int OtRunHuntRoundLoopAlt2_20260602_RealCpp(HWND dialog);
    int OtRunHuntRoundLoopAlt3_20260602_RealCpp(HWND dialog);
    int OtRunHuntRoundLoopAlt4_20260602_RealCpp(HWND dialog);
    int OtRunHuntRoundLoopAlt5_20260602_RealCpp(HWND dialog);
    int OtRunHuntRoundLoopAlt6_20260602_RealCpp(HWND dialog);

    void OtSpawnRandomHuntTargetDependency_20260602();
    void OtAdvanceHuntProjectileDependency_20260602(void* render_context);
    void OtAdvanceHuntTargetsDependency_20260602(void* render_context);
};
#pragma pack(pop)

extern "C" DWORD (__stdcall *PTR_timeGetTime_00414ba0_20260602)() = 0;
extern "C" BOOL (__stdcall *PTR_PeekMessageA_00414ba0_20260602)(
    OtMsg_00414ba0_20260602* message,
    HWND window,
    UINT first_message,
    UINT last_message,
    UINT remove_message) = 0;
extern "C" int (__stdcall *PTR_TranslateAcceleratorA_00414ba0_20260602)(
    HWND window,
    HACCEL accelerator,
    OtMsg_00414ba0_20260602* message) = 0;
extern "C" BOOL (__stdcall *PTR_IsDialogMessageA_00414ba0_20260602)(
    HWND dialog,
    OtMsg_00414ba0_20260602* message) = 0;
extern "C" BOOL (__stdcall *PTR_TranslateMessage_00414ba0_20260602)(
    const OtMsg_00414ba0_20260602* message) = 0;
extern "C" long (__stdcall *PTR_DispatchMessageA_00414ba0_20260602)(
    const OtMsg_00414ba0_20260602* message) = 0;

extern "C" int DAT_004390e4;
extern "C" HACCEL DAT_004390b4;

extern "C" __declspec(dllimport) DWORD __stdcall timeGetTime();
extern "C" __declspec(dllimport) BOOL __stdcall PeekMessageA(
    OtMsg_00414ba0_20260602* message,
    HWND window,
    UINT first_message,
    UINT last_message,
    UINT remove_message);
extern "C" __declspec(dllimport) int __stdcall TranslateAcceleratorA(
    HWND window,
    HACCEL accelerator,
    OtMsg_00414ba0_20260602* message);
extern "C" __declspec(dllimport) BOOL __stdcall IsDialogMessageA(
    HWND dialog,
    OtMsg_00414ba0_20260602* message);
extern "C" __declspec(dllimport) BOOL __stdcall TranslateMessage(
    const OtMsg_00414ba0_20260602* message);
extern "C" __declspec(dllimport) long __stdcall DispatchMessageA(
    const OtMsg_00414ba0_20260602* message);

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "winmm.lib")

#pragma optimize("s", off)
#pragma optimize("t", on)

void HuntRuntimeState_00414ba0_20260602::
    OtSpawnRandomHuntTargetDependency_20260602()
{
}

void HuntRuntimeState_00414ba0_20260602::
    OtAdvanceHuntProjectileDependency_20260602(void*)
{
}

void HuntRuntimeState_00414ba0_20260602::
    OtAdvanceHuntTargetsDependency_20260602(void*)
{
}

int HuntRuntimeState_00414ba0_20260602::
    OtRunHuntRoundLoopPriorShape_20260602_RealCpp(HWND dialog)
{
    DWORD (__stdcall *get_tick)();
    DWORD start_tick;
    int result;
    OtMsg_00414ba0_20260602 message;

    redraw_pending = 0;
    result = 1;
    get_tick = timeGetTime;
    start_tick = get_tick();
    while (round_done == 0) {
        if (PeekMessageA(&message, 0, 0, 0, 0) != 0) {
            if (message.message == 0x12) {
                result = 0;
                round_done = 1;
            } else {
                PeekMessageA(&message, 0, 0, 0, 1);
                if (TranslateAcceleratorA(
                        message.hwnd,
                        DAT_004390b4,
                        &message) == 0 &&
                    IsDialogMessageA(dialog, &message) == 0) {
                    TranslateMessage(&message);
                    DispatchMessageA(&message);
                }
            }
        } else {
            if (round_running == 1) {
                if (get_tick() - start_tick >=
                    static_cast<DWORD>(DAT_004390e4 * 1000)) {
                    round_done = 1;
                }
                if (round_running == 1) {
                    if (active_round == 1) {
                        OtSpawnRandomHuntTargetDependency_20260602();
                    }
                }
            }

            if (active_round == 1 && round_running == 1) {
                get_tick();
                OtAdvanceHuntProjectileDependency_20260602(render_context);
                OtAdvanceHuntTargetsDependency_20260602(render_context);
                OtAdvanceHuntProjectileDependency_20260602(render_context);
            }
        }
    }

    return result;
}

int HuntRuntimeState_00414ba0_20260602::
    OtRunHuntRoundLoopAlt1_20260602_RealCpp(HWND dialog)
{
    register HuntRuntimeState_00414ba0_20260602* state;
    register DWORD (__stdcall *get_tick)();
    DWORD start_tick;
    int result;
    OtMsg_00414ba0_20260602 message;

    state = this;
    state->redraw_pending = 0;
    result = 1;
    get_tick = PTR_timeGetTime_00414ba0_20260602;
    start_tick = get_tick();

    if (state->round_done != 0) {
        return result;
    }

    register HWND dialog_window = dialog;
    do {
        if (PTR_PeekMessageA_00414ba0_20260602(&message, 0, 0, 0, 0) != 0) {
            if (message.message == 0x12) {
                result = 0;
                state->round_done = 1;
            } else {
                PTR_PeekMessageA_00414ba0_20260602(&message, 0, 0, 0, 1);
                if (PTR_TranslateAcceleratorA_00414ba0_20260602(
                        message.hwnd,
                        DAT_004390b4,
                        &message) == 0 &&
                    PTR_IsDialogMessageA_00414ba0_20260602(
                        dialog_window,
                        &message) == 0) {
                    PTR_TranslateMessage_00414ba0_20260602(&message);
                    PTR_DispatchMessageA_00414ba0_20260602(&message);
                }
            }
        } else {
            if (state->round_running == 1) {
                if (get_tick() - start_tick >=
                    static_cast<DWORD>(DAT_004390e4 * 1000)) {
                    state->round_done = 1;
                }
                if (state->round_running == 1) {
                    if (state->active_round != 1) {
                        goto loop_tail;
                    }
                    state->OtSpawnRandomHuntTargetDependency_20260602();
                }
            }

            if (state->active_round == 1 && state->round_running == 1) {
                get_tick();
                state->OtAdvanceHuntProjectileDependency_20260602(
                    state->render_context);
                state->OtAdvanceHuntTargetsDependency_20260602(
                    state->render_context);
                state->OtAdvanceHuntProjectileDependency_20260602(
                    state->render_context);
            }
        }
loop_tail:
        ;
    } while (state->round_done == 0);

    return result;
}

int HuntRuntimeState_00414ba0_20260602::
    OtRunHuntRoundLoopAlt2_20260602_RealCpp(HWND dialog)
{
    DWORD (__stdcall *get_tick)();
    DWORD start_tick;
    int result;
    OtMsg_00414ba0_20260602 message;

    redraw_pending = 0;
    result = 1;
    get_tick = PTR_timeGetTime_00414ba0_20260602;
    start_tick = get_tick();
    if (round_done != 0) {
        return result;
    }

    do {
        if (PTR_PeekMessageA_00414ba0_20260602(&message, 0, 0, 0, 0) != 0) {
            if (message.message == 0x12) {
                result = 0;
                round_done = 1;
            } else {
                PTR_PeekMessageA_00414ba0_20260602(&message, 0, 0, 0, 1);
                if (PTR_TranslateAcceleratorA_00414ba0_20260602(
                        message.hwnd,
                        DAT_004390b4,
                        &message) == 0 &&
                    PTR_IsDialogMessageA_00414ba0_20260602(
                        dialog,
                        &message) == 0) {
                    PTR_TranslateMessage_00414ba0_20260602(&message);
                    PTR_DispatchMessageA_00414ba0_20260602(&message);
                }
            }
        } else {
            if (round_running == 1) {
                if (get_tick() - start_tick >=
                    static_cast<DWORD>(DAT_004390e4 * 1000)) {
                    round_done = 1;
                }
                if (round_running == 1) {
                    if (active_round != 1) {
                        goto loop_tail;
                    }
                    OtSpawnRandomHuntTargetDependency_20260602();
                }
            }

            if (active_round == 1 && round_running == 1) {
                get_tick();
                OtAdvanceHuntProjectileDependency_20260602(render_context);
                OtAdvanceHuntTargetsDependency_20260602(render_context);
                OtAdvanceHuntProjectileDependency_20260602(render_context);
            }
        }
loop_tail:
        ;
    } while (round_done == 0);

    return result;
}

int HuntRuntimeState_00414ba0_20260602::
    OtRunHuntRoundLoopAlt3_20260602_RealCpp(HWND dialog)
{
    HuntRuntimeState_00414ba0_20260602* state;
    DWORD (__stdcall *get_tick)();
    DWORD start_tick;
    int result;
    OtMsg_00414ba0_20260602 message;

    redraw_pending = 0;
    state = this;
    result = 1;
    get_tick = PTR_timeGetTime_00414ba0_20260602;
    start_tick = get_tick();
    register HWND dialog_window = dialog;
    while (state->round_done == 0) {
        if (PTR_PeekMessageA_00414ba0_20260602(&message, 0, 0, 0, 0) != 0) {
            if (message.message == 0x12) {
                result = 0;
                state->round_done = 1;
            } else {
                PTR_PeekMessageA_00414ba0_20260602(&message, 0, 0, 0, 1);
                if (PTR_TranslateAcceleratorA_00414ba0_20260602(
                        message.hwnd,
                        DAT_004390b4,
                        &message) == 0 &&
                    PTR_IsDialogMessageA_00414ba0_20260602(
                        dialog_window,
                        &message) == 0) {
                    PTR_TranslateMessage_00414ba0_20260602(&message);
                    PTR_DispatchMessageA_00414ba0_20260602(&message);
                }
            }
        } else {
            if (state->round_running == 1) {
                if (get_tick() - start_tick >=
                    static_cast<DWORD>(DAT_004390e4 * 1000)) {
                    state->round_done = 1;
                }
                if (state->round_running == 1) {
                    if (state->active_round == 1) {
                        state->OtSpawnRandomHuntTargetDependency_20260602();
                    }
                }
            }

            if (state->active_round == 1 && state->round_running == 1) {
                get_tick();
                state->OtAdvanceHuntProjectileDependency_20260602(
                    state->render_context);
                state->OtAdvanceHuntTargetsDependency_20260602(
                    state->render_context);
                state->OtAdvanceHuntProjectileDependency_20260602(
                    state->render_context);
            }
        }
    }

    return result;
}

int HuntRuntimeState_00414ba0_20260602::
    OtRunHuntRoundLoopAlt4_20260602_RealCpp(HWND dialog)
{
    HuntRuntimeState_00414ba0_20260602* state;
    DWORD (__stdcall *get_tick)();
    DWORD start_tick;
    int result;
    OtMsg_00414ba0_20260602 message;

    redraw_pending = 0;
    state = this;
    result = 1;
    get_tick = timeGetTime;
    start_tick = get_tick();
    while (state->round_done == 0) {
        if (PeekMessageA(&message, 0, 0, 0, 0) != 0) {
            if (message.message == 0x12) {
                result = 0;
                state->round_done = 1;
            } else {
                PeekMessageA(&message, 0, 0, 0, 1);
                if (TranslateAcceleratorA(
                        message.hwnd,
                        DAT_004390b4,
                        &message) == 0 &&
                    IsDialogMessageA(dialog, &message) == 0) {
                    TranslateMessage(&message);
                    DispatchMessageA(&message);
                }
            }
        } else {
            if (state->round_running == 1) {
                if (get_tick() - start_tick >=
                    static_cast<DWORD>(DAT_004390e4 * 1000)) {
                    state->round_done = 1;
                }
                if (state->round_running == 1) {
                    if (state->active_round == 1) {
                        state->OtSpawnRandomHuntTargetDependency_20260602();
                    }
                }
            }

            if (state->active_round == 1 && state->round_running == 1) {
                get_tick();
                state->OtAdvanceHuntProjectileDependency_20260602(
                    state->render_context);
                state->OtAdvanceHuntTargetsDependency_20260602(
                    state->render_context);
                state->OtAdvanceHuntProjectileDependency_20260602(
                    state->render_context);
            }
        }
    }

    return result;
}

int HuntRuntimeState_00414ba0_20260602::
    OtRunHuntRoundLoopAlt5_20260602_RealCpp(HWND dialog)
{
    register HuntRuntimeState_00414ba0_20260602* state;
    DWORD (__stdcall *get_tick)();
    DWORD start_tick;
    int result;
    OtMsg_00414ba0_20260602 message;

    redraw_pending = 0;
    state = this;
    result = 1;
    get_tick = PTR_timeGetTime_00414ba0_20260602;
    start_tick = get_tick();
    while (state->round_done == 0) {
        if (PTR_PeekMessageA_00414ba0_20260602(&message, 0, 0, 0, 0) != 0) {
            if (message.message == 0x12) {
                result = 0;
                state->round_done = 1;
            } else {
                PTR_PeekMessageA_00414ba0_20260602(&message, 0, 0, 0, 1);
                if (PTR_TranslateAcceleratorA_00414ba0_20260602(
                        message.hwnd,
                        DAT_004390b4,
                        &message) == 0 &&
                    PTR_IsDialogMessageA_00414ba0_20260602(
                        dialog,
                        &message) == 0) {
                    PTR_TranslateMessage_00414ba0_20260602(&message);
                    PTR_DispatchMessageA_00414ba0_20260602(&message);
                }
            }
        } else {
            if (state->round_running == 1) {
                if (get_tick() - start_tick >=
                    static_cast<DWORD>(DAT_004390e4 * 1000)) {
                    state->round_done = 1;
                }
                if (state->round_running == 1) {
                    if (state->active_round == 1) {
                        state->OtSpawnRandomHuntTargetDependency_20260602();
                    }
                }
            }

            if (state->active_round == 1 && state->round_running == 1) {
                get_tick();
                state->OtAdvanceHuntProjectileDependency_20260602(
                    state->render_context);
                state->OtAdvanceHuntTargetsDependency_20260602(
                    state->render_context);
                state->OtAdvanceHuntProjectileDependency_20260602(
                    state->render_context);
            }
        }
    }

    return result;
}

int HuntRuntimeState_00414ba0_20260602::
    OtRunHuntRoundLoopAlt6_20260602_RealCpp(HWND dialog)
{
    HuntRuntimeState_00414ba0_20260602* state;
    register DWORD (__stdcall *get_tick)();
    DWORD start_tick;
    int result;
    OtMsg_00414ba0_20260602 message;

    redraw_pending = 0;
    state = this;
    result = 1;
    get_tick = PTR_timeGetTime_00414ba0_20260602;
    start_tick = get_tick();
    register HWND dialog_window = dialog;
    while (state->round_done == 0) {
        if (PTR_PeekMessageA_00414ba0_20260602(&message, 0, 0, 0, 0) != 0) {
            if (message.message == 0x12) {
                result = 0;
                state->round_done = 1;
            } else {
                PTR_PeekMessageA_00414ba0_20260602(&message, 0, 0, 0, 1);
                if (PTR_TranslateAcceleratorA_00414ba0_20260602(
                        message.hwnd,
                        DAT_004390b4,
                        &message) == 0 &&
                    PTR_IsDialogMessageA_00414ba0_20260602(
                        dialog_window,
                        &message) == 0) {
                    PTR_TranslateMessage_00414ba0_20260602(&message);
                    PTR_DispatchMessageA_00414ba0_20260602(&message);
                }
            }
        } else {
            if (state->round_running == 1) {
                if (get_tick() - start_tick >=
                    static_cast<DWORD>(DAT_004390e4 * 1000)) {
                    state->round_done = 1;
                }
                if (state->round_running == 1) {
                    if (state->active_round == 1) {
                        state->OtSpawnRandomHuntTargetDependency_20260602();
                    }
                }
            }

            if (state->active_round == 1 && state->round_running == 1) {
                get_tick();
                state->OtAdvanceHuntProjectileDependency_20260602(
                    state->render_context);
                state->OtAdvanceHuntTargetsDependency_20260602(
                    state->render_context);
                state->OtAdvanceHuntProjectileDependency_20260602(
                    state->render_context);
            }
        }
    }

    return result;
}

#pragma optimize("", on)

#endif
