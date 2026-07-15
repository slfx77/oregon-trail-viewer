// Semantic control enabled-state matching trials.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) int __stdcall IsWindowEnabled(void* window);
extern "C" __declspec(dllimport) int __stdcall EnableWindow(
    void* window,
    int enabled);

#pragma comment(lib, "user32.lib")

#define PTR_IsWindowEnabled_0042c070_48pct IsWindowEnabled
#define PTR_IsWindowEnabledVolatile_0042c070_48pct IsWindowEnabled
#define PTR_EnableWindow_0042c070_48pct EnableWindow

#pragma optimize("s", off)
#pragma optimize("t", on)

/**
 * Purpose: change a control's enabled state only when it differs from the
 * requested state.
 *
 * Parameters:
 * - control: child window/control whose enabled state is checked and possibly updated.
 * - unused: preserved middle stack argument from the original helper signature.
 * - enabled: requested enabled state passed to EnableWindow when a transition is needed.
 */
extern "C" void __stdcall OtSetControlEnabledStateAlt1_0042c070_48pct(
    void* control,
    int unused,
    int enabled)
{
    register void* window = control;
    register int requested = enabled;
    register int (__stdcall *is_window_enabled)(void*);

    if (requested != 0) {
        is_window_enabled = PTR_IsWindowEnabled_0042c070_48pct;
        if (is_window_enabled(window) != 0) {
            goto Done;
        }
    } else {
        is_window_enabled = PTR_IsWindowEnabled_0042c070_48pct;
        if (unused != unused) {
            goto Done;
        }
        if (is_window_enabled(window) == 0) {
            goto Done;
        }
    }

    PTR_EnableWindow_0042c070_48pct(window, requested);

Done:
    return;
}

/**
 * Purpose: change a control's enabled state only when it differs from the
 * requested state.
 *
 * Parameters:
 * - control: child window/control whose enabled state is checked and possibly updated.
 * - unused: preserved middle stack argument from the original helper signature.
 * - enabled: requested enabled state passed to EnableWindow when a transition is needed.
 */
extern "C" void __stdcall OtSetControlEnabledStateAlt2_0042c070_48pct(
    void* control,
    int,
    int enabled)
{
    register void* window = control;
    register int requested = enabled;
    register int (__stdcall *is_window_enabled)(void*);

    if (requested != 0) {
        is_window_enabled = PTR_IsWindowEnabled_0042c070_48pct;
        if (is_window_enabled(window) == 0) {
            PTR_EnableWindow_0042c070_48pct(window, requested);
        }
        return;
    }

    is_window_enabled = PTR_IsWindowEnabled_0042c070_48pct;
    if (requested == 0) {
        if (is_window_enabled(window) != 0) {
            PTR_EnableWindow_0042c070_48pct(window, requested);
        }
    }
}

/**
 * Purpose: change a control's enabled state only when it differs from the
 * requested state.
 *
 * Parameters:
 * - control: child window/control whose enabled state is checked and possibly updated.
 * - unused: preserved middle stack argument from the original helper signature.
 * - enabled: requested enabled state passed to EnableWindow when a transition is needed.
 */
extern "C" void __stdcall OtSetControlEnabledStateAlt3_0042c070_48pct(
    void* control,
    int,
    int enabled)
{
    register void* window = control;
    register int requested = enabled;
    int (__stdcall *is_window_enabled)(void*);

    if (requested != 0) {
        is_window_enabled = PTR_IsWindowEnabled_0042c070_48pct;
        if (is_window_enabled(window) != 0) {
            goto Done;
        }
    } else {
        is_window_enabled = PTR_IsWindowEnabled_0042c070_48pct;
        if (requested != 0) {
            goto Done;
        }
        if (is_window_enabled(window) == 0) {
            goto Done;
        }
    }

    PTR_EnableWindow_0042c070_48pct(window, requested);

Done:
    return;
}

/**
 * Purpose: change a control's enabled state only when it differs from the
 * requested state.
 *
 * Parameters:
 * - control: child window/control whose enabled state is checked and possibly updated.
 * - unused: preserved middle stack argument from the original helper signature.
 * - enabled: requested enabled state passed to EnableWindow when a transition is needed.
 */
extern "C" void __stdcall OtSetControlEnabledStateAlt4_0042c070_48pct(
    void* control,
    int,
    int enabled)
{
    register void* window = control;
    register int requested = enabled;
    register int (__stdcall *is_window_enabled)(void*);

    if (requested != 0) {
        is_window_enabled = PTR_IsWindowEnabledVolatile_0042c070_48pct;
        if (is_window_enabled(window) == 0) {
            goto ApplyRequestedState;
        }
    }

    is_window_enabled = PTR_IsWindowEnabledVolatile_0042c070_48pct;
    if (requested != 0) {
        goto Done;
    }

    if (is_window_enabled(window) == 0) {
        goto Done;
    }

ApplyRequestedState:
    PTR_EnableWindow_0042c070_48pct(window, requested);

Done:
    return;
}

/**
 * Purpose: change a control's enabled state only when it differs from the
 * requested state.
 *
 * Parameters:
 * - control: child window/control whose enabled state is checked and possibly updated.
 * - unused: preserved middle stack argument from the original helper signature.
 * - enabled: requested enabled state passed to EnableWindow when a transition is needed.
 */
extern "C" void __stdcall OtSetControlEnabledStateAlt5_0042c070_48pct(
    void* control,
    int,
    int enabled)
{
    register int (__stdcall *is_window_enabled)(void*);
    register void* window = control;
    register int requested = enabled;

    if (requested != 0) {
        is_window_enabled = PTR_IsWindowEnabledVolatile_0042c070_48pct;
        if (is_window_enabled(window) == 0) {
            goto ApplyRequestedState;
        }
    }

    is_window_enabled = PTR_IsWindowEnabledVolatile_0042c070_48pct;
    if (requested != 0) {
        goto Done;
    }

    if (is_window_enabled(window) == 0) {
        goto Done;
    }

ApplyRequestedState:
    PTR_EnableWindow_0042c070_48pct(window, requested);

Done:
    return;
}
