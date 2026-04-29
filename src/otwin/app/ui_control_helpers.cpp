// Dedicated UI control-helper conversion trials.
//
// These functions are small enough that we can keep the recovered semantics
// readable while still iterating on VC4 code shape.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int (__stdcall *PTR_IsWindowEnabled_0042c070_37pct)(void*) = 0;
extern "C" int (__stdcall *PTR_EnableWindow_0042c070_37pct)(void*, int) = 0;
extern "C" void* (__stdcall *PTR_GetDlgItem_0042a510_37pct)(void*, int) = 0;
extern "C" int (__stdcall *PTR_ShowWindow_0042a510_37pct)(void*, int) = 0;
extern "C" int (__stdcall *PTR_GetWindowTextLengthA_0040feb0_37pct)(void*) = 0;
extern "C" long (__stdcall *PTR_SendMessageA_0040feb0_37pct)(
    void*,
    unsigned int,
    unsigned int,
    long) = 0;
extern "C" __declspec(dllimport) int __stdcall GetWindowTextLengthA(void*);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(
    void*,
    unsigned int,
    unsigned int,
    long);

#pragma comment(lib, "user32.lib")

#pragma pack(push, 1)
struct EditCaretState_0040feb0_37pct {
    void* edit_control;

    void OtMoveEditCaretToEndAlt9_0040feb0_37pct();
    void OtMoveEditCaretToEndAlt10_0040feb0_37pct();
    void OtMoveEditCaretToEndAlt11_0040feb0_37pct();
    void OtMoveEditCaretToEndAlt12_0040feb0_37pct();
    void OtMoveEditCaretToEndAlt13_0040feb0_37pct();
    void OtMoveEditCaretToEndAlt14_0040feb0_37pct();
    void OtMoveEditCaretToEndAlt15_0040feb0_37pct();
    void OtMoveEditCaretToEndAlt16_0040feb0_37pct();
    void OtMoveEditCaretToEndAlt17_0040feb0_37pct();
    void OtMoveEditCaretToEndAlt18_0040feb0_37pct();
    void OtMoveEditCaretToEndAlt19_0040feb0_37pct();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __stdcall OtSetControlEnabledStateAlt1_0042c070_37pct(
    void* control,
    int enabled,
    int)
{
    register void* window = control;
    register int requested = enabled;
    register int (__stdcall *is_window_enabled)(void*) = PTR_IsWindowEnabled_0042c070_37pct;

    if (requested != 0) {
        if (is_window_enabled(window) == 0) {
            PTR_EnableWindow_0042c070_37pct(window, requested);
        }
    } else if (is_window_enabled(window) != 0) {
        PTR_EnableWindow_0042c070_37pct(window, requested);
    }
}

extern "C" void __stdcall OtSetControlEnabledStateAlt2_0042c070_37pct(
    void* control,
    int enabled,
    int)
{
    register int (__stdcall *is_window_enabled)(void*) = PTR_IsWindowEnabled_0042c070_37pct;
    register void* window = control;
    register int requested = enabled;

    if (requested != 0) {
        if (is_window_enabled(window) == 0) {
            PTR_EnableWindow_0042c070_37pct(window, requested != 0);
        }
        return;
    }

    if (is_window_enabled(window) != 0) {
        PTR_EnableWindow_0042c070_37pct(window, requested);
    }
}

extern "C" void __stdcall OtSetControlEnabledStateAlt3_0042c070_37pct(
    void* control,
    int enabled,
    int)
{
    register void* window = control;
    register int requested = enabled;
    register int (__stdcall *is_window_enabled)(void*);

    if (requested != 0) {
        is_window_enabled = PTR_IsWindowEnabled_0042c070_37pct;
        if (is_window_enabled(window) == 0) {
            PTR_EnableWindow_0042c070_37pct(window, requested);
        }
        return;
    }

    is_window_enabled = PTR_IsWindowEnabled_0042c070_37pct;
    if (is_window_enabled(window) != 0) {
        PTR_EnableWindow_0042c070_37pct(window, requested);
    }
}

extern "C" void __stdcall OtSetControlEnabledStateAlt4_0042c070_37pct(
    void* control,
    int enabled,
    int)
{
    register void* window = control;
    register int requested = enabled;
    register int (__stdcall *is_window_enabled)(void*);

    if (requested != 0) {
        if ((is_window_enabled = PTR_IsWindowEnabled_0042c070_37pct)(window) == 0) {
            PTR_EnableWindow_0042c070_37pct(window, requested);
        }
        return;
    }

    if ((is_window_enabled = PTR_IsWindowEnabled_0042c070_37pct)(window) != 0) {
        PTR_EnableWindow_0042c070_37pct(window, requested);
    }
}

extern "C" void __stdcall OtSetControlEnabledStateAlt5_0042c070_37pct(
    void* control,
    int enabled,
    int)
{
    // Purpose: change a control's enabled state only when the requested state differs from the current one.
    // Parameters:
    // - control: child window/control whose enabled state is being synchronized.
    // - enabled: requested enabled state, passed through to EnableWindow when a transition is needed.
    // - unused: preserved trailing stack argument from the original helper's call footprint.
    register void* window = control;
    register int requested = enabled;
    int (__stdcall *is_window_enabled)(void*);

    if (requested != 0) {
        is_window_enabled = PTR_IsWindowEnabled_0042c070_37pct;
        if (is_window_enabled(window) == 0) {
            goto ApplyRequestedState;
        }
        goto Done;
    }

    is_window_enabled = PTR_IsWindowEnabled_0042c070_37pct;
    if (requested != 0) {
        goto Done;
    }
    if (is_window_enabled(window) == 0) {
        goto Done;
    }

ApplyRequestedState:
    PTR_EnableWindow_0042c070_37pct(window, requested);

Done:
    return;
}

extern "C" void __stdcall OtSetControlEnabledStateAlt6_0042c070_37pct(
    void* control,
    int enabled,
    int)
{
    // Purpose: alternate branch-shaped semantic trial for conditional EnableWindow dispatch.
    // Parameters:
    // - control: child window/control whose enabled state is checked and possibly updated.
    // - enabled: requested enabled state.
    // - unused: preserved trailing stack argument from the original helper's call footprint.
    register void* window = control;
    register int requested = enabled;
    register int (__stdcall *is_window_enabled)(void*);

    if (requested != 0) {
        is_window_enabled = PTR_IsWindowEnabled_0042c070_37pct;
        if (is_window_enabled(window) == 0) {
            PTR_EnableWindow_0042c070_37pct(window, requested);
        }
        return;
    }

    is_window_enabled = PTR_IsWindowEnabled_0042c070_37pct;
    if (requested == 0 && is_window_enabled(window) != 0) {
        PTR_EnableWindow_0042c070_37pct(window, requested);
    }
}

extern "C" void __stdcall OtSwapVisiblePaceButtonAlt4_0042a510_37pct(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    register void* owner = dialog;
    register void* (__stdcall *get_item)(void*, int) = PTR_GetDlgItem_0042a510_37pct;
    void* button = get_item(owner, old_button_index + 0x0fde);
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510_37pct;

    show_window(button, 0);
    button = get_item(owner, new_button_index + 0x0fde);
    show_window(button, 5);
}

extern "C" void __stdcall OtSwapVisiblePaceButtonAlt5_0042a510_37pct(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    register void* owner = dialog;
    register void* (__stdcall *get_item)(void*, int) = PTR_GetDlgItem_0042a510_37pct;
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510_37pct;

    show_window(get_item(owner, old_button_index + 0x0fde), 0);
    show_window(get_item(owner, new_button_index + 0x0fde), 5);
}

extern "C" void __stdcall OtSwapVisiblePaceButtonAlt6_0042a510_37pct(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    void* owner = dialog;
    register void* (__stdcall *get_item)(void*, int);
    register int (__stdcall *show_window)(void*, int);

    get_item = PTR_GetDlgItem_0042a510_37pct;
    show_window = PTR_ShowWindow_0042a510_37pct;
    show_window(get_item(owner, old_button_index + 0x0fde), 0);
    show_window(get_item(owner, new_button_index + 0x0fde), 5);
}

extern "C" void __stdcall OtSwapVisiblePaceButtonAlt7_0042a510_37pct(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    register void* owner = dialog;
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510_37pct;
    register void* (__stdcall *get_item)(void*, int) = PTR_GetDlgItem_0042a510_37pct;

    show_window(get_item(owner, old_button_index + 0x0fde), 0);
    show_window(get_item(owner, new_button_index + 0x0fde), 5);
}

extern "C" void __stdcall OtSwapVisiblePaceButtonAlt8_0042a510_37pct(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    register void* owner = dialog;
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510_37pct;
    register void* (__stdcall *get_item)(void*, int) = PTR_GetDlgItem_0042a510_37pct;
    void* button = get_item(owner, old_button_index + 0x0fde);

    show_window(button, 0);
    button = get_item(owner, new_button_index + 0x0fde);
    show_window(button, 5);
}

extern "C" void __stdcall OtSwapVisiblePaceButtonAlt9_0042a510_37pct(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    // Purpose: hide the currently visible pace button and show the replacement pace button.
    // Parameters:
    // - dialog: owner dialog that contains the pace radio/button controls.
    // - old_button_index: zero-based pace-choice slot currently visible.
    // - new_button_index: zero-based pace-choice slot that should become visible.
    register void* owner = dialog;
    register void* (__stdcall *get_item)(void*, int);
    register int (__stdcall *show_window)(void*, int);
    void* button;

    get_item = PTR_GetDlgItem_0042a510_37pct;
    button = get_item(owner, old_button_index + 0x0fde);
    show_window = PTR_ShowWindow_0042a510_37pct;
    show_window(button, 0);
    button = get_item(owner, new_button_index + 0x0fde);
    show_window(button, 5);
}

extern "C" void __stdcall OtSwapVisiblePaceButtonAlt10_0042a510_37pct(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    // Purpose: alternate register-shaped trial for swapping the visible pace button.
    // Parameters:
    // - dialog: owner dialog that contains the pace radio/button controls.
    // - old_button_index: zero-based pace-choice slot currently visible.
    // - new_button_index: zero-based pace-choice slot that should become visible.
    register void* owner = dialog;
    register int (__stdcall *show_window)(void*, int);
    void* button;
    register void* (__stdcall *get_item)(void*, int);

    get_item = PTR_GetDlgItem_0042a510_37pct;
    button = get_item(owner, old_button_index + 0x0fde);
    show_window = PTR_ShowWindow_0042a510_37pct;
    show_window(button, 0);
    button = get_item(owner, new_button_index + 0x0fde);
    show_window(button, 5);
}

extern "C" void __stdcall OtSwapVisiblePaceButtonAlt11_0042a510_37pct(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    // Purpose: alternate live-range trial for swapping the visible pace button.
    // Parameters:
    // - dialog: owner dialog that contains the pace radio/button controls.
    // - old_button_index: zero-based pace-choice slot currently visible.
    // - new_button_index: zero-based pace-choice slot that should become visible.
    register void* owner = dialog;
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510_37pct;
    void* button;
    register void* (__stdcall *get_item)(void*, int);

    get_item = PTR_GetDlgItem_0042a510_37pct;
    button = get_item(owner, old_button_index + 0x0fde);
    show_window(button, 0);
    button = get_item(owner, new_button_index + 0x0fde);
    show_window(button, 5);
}

extern "C" void __stdcall OtSwapVisibleRationButtonAlt4_0042a550_37pct(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    register void* owner = dialog;
    register void* (__stdcall *get_item)(void*, int) = PTR_GetDlgItem_0042a510_37pct;
    void* button = get_item(owner, old_button_index + 0x0fd7);
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510_37pct;

    show_window(button, 0);
    button = get_item(owner, new_button_index + 0x0fd7);
    show_window(button, 5);
}

extern "C" void __stdcall OtSwapVisibleRationButtonAlt5_0042a550_37pct(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    register void* owner = dialog;
    register void* (__stdcall *get_item)(void*, int) = PTR_GetDlgItem_0042a510_37pct;
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510_37pct;

    show_window(get_item(owner, old_button_index + 0x0fd7), 0);
    show_window(get_item(owner, new_button_index + 0x0fd7), 5);
}

extern "C" void __stdcall OtSwapVisibleRationButtonAlt6_0042a550_37pct(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    void* owner = dialog;
    register void* (__stdcall *get_item)(void*, int);
    register int (__stdcall *show_window)(void*, int);

    get_item = PTR_GetDlgItem_0042a510_37pct;
    show_window = PTR_ShowWindow_0042a510_37pct;
    show_window(get_item(owner, old_button_index + 0x0fd7), 0);
    show_window(get_item(owner, new_button_index + 0x0fd7), 5);
}

extern "C" void __stdcall OtSwapVisibleRationButtonAlt7_0042a550_37pct(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    register void* owner = dialog;
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510_37pct;
    register void* (__stdcall *get_item)(void*, int) = PTR_GetDlgItem_0042a510_37pct;

    show_window(get_item(owner, old_button_index + 0x0fd7), 0);
    show_window(get_item(owner, new_button_index + 0x0fd7), 5);
}

extern "C" void __stdcall OtSwapVisibleRationButtonAlt8_0042a550_37pct(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    register void* owner = dialog;
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510_37pct;
    register void* (__stdcall *get_item)(void*, int) = PTR_GetDlgItem_0042a510_37pct;
    void* button = get_item(owner, old_button_index + 0x0fd7);

    show_window(button, 0);
    button = get_item(owner, new_button_index + 0x0fd7);
    show_window(button, 5);
}

extern "C" void __stdcall OtSwapVisibleRationButtonAlt9_0042a550_37pct(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    // Purpose: hide the currently visible ration button and show the replacement ration button.
    // Parameters:
    // - dialog: owner dialog that contains the ration selection controls.
    // - old_button_index: zero-based ration-choice slot currently visible.
    // - new_button_index: zero-based ration-choice slot that should become visible.
    register void* owner = dialog;
    register void* (__stdcall *get_item)(void*, int);
    register int (__stdcall *show_window)(void*, int);
    void* button;

    get_item = PTR_GetDlgItem_0042a510_37pct;
    button = get_item(owner, old_button_index + 0x0fd7);
    show_window = PTR_ShowWindow_0042a510_37pct;
    show_window(button, 0);
    button = get_item(owner, new_button_index + 0x0fd7);
    show_window(button, 5);
}

extern "C" void __stdcall OtSwapVisibleRationButtonAlt10_0042a550_37pct(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    // Purpose: alternate register-shaped trial for swapping the visible ration button.
    // Parameters:
    // - dialog: owner dialog that contains the ration selection controls.
    // - old_button_index: zero-based ration-choice slot currently visible.
    // - new_button_index: zero-based ration-choice slot that should become visible.
    register void* owner = dialog;
    register int (__stdcall *show_window)(void*, int);
    void* button;
    register void* (__stdcall *get_item)(void*, int);

    get_item = PTR_GetDlgItem_0042a510_37pct;
    button = get_item(owner, old_button_index + 0x0fd7);
    show_window = PTR_ShowWindow_0042a510_37pct;
    show_window(button, 0);
    button = get_item(owner, new_button_index + 0x0fd7);
    show_window(button, 5);
}

extern "C" void __stdcall OtSwapVisibleRationButtonAlt11_0042a550_37pct(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    // Purpose: alternate live-range trial for swapping the visible ration button.
    // Parameters:
    // - dialog: owner dialog that contains the ration selection controls.
    // - old_button_index: zero-based ration-choice slot currently visible.
    // - new_button_index: zero-based ration-choice slot that should become visible.
    register void* owner = dialog;
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510_37pct;
    void* button;
    register void* (__stdcall *get_item)(void*, int);

    get_item = PTR_GetDlgItem_0042a510_37pct;
    button = get_item(owner, old_button_index + 0x0fd7);
    show_window(button, 0);
    button = get_item(owner, new_button_index + 0x0fd7);
    show_window(button, 5);
}

void EditCaretState_0040feb0_37pct::OtMoveEditCaretToEndAlt9_0040feb0_37pct()
{
    register EditCaretState_0040feb0_37pct* state = this;
    register void* edit = state->edit_control;
    int text_length = PTR_GetWindowTextLengthA_0040feb0_37pct(edit);
    register long (__stdcall *send_message)(void*, unsigned int, unsigned int, long);

    send_message = PTR_SendMessageA_0040feb0_37pct;
    send_message(edit, 0x00b1, static_cast<unsigned int>(text_length), text_length);
    edit = state->edit_control;
    send_message(edit, 0x00b7, 0, 0);
}

void EditCaretState_0040feb0_37pct::OtMoveEditCaretToEndAlt10_0040feb0_37pct()
{
    register EditCaretState_0040feb0_37pct* state = this;
    int text_length = PTR_GetWindowTextLengthA_0040feb0_37pct(state->edit_control);
    register long (__stdcall *send_message)(void*, unsigned int, unsigned int, long);

    send_message = PTR_SendMessageA_0040feb0_37pct;
    send_message(
        state->edit_control,
        0x00b1,
        static_cast<unsigned int>(text_length),
        text_length);
    send_message(state->edit_control, 0x00b7, 0, 0);
}

void EditCaretState_0040feb0_37pct::OtMoveEditCaretToEndAlt11_0040feb0_37pct()
{
    register long (__stdcall *send_message)(void*, unsigned int, unsigned int, long);
    register EditCaretState_0040feb0_37pct* state = this;
    int text_length = PTR_GetWindowTextLengthA_0040feb0_37pct(state->edit_control);

    send_message = PTR_SendMessageA_0040feb0_37pct;
    send_message(
        state->edit_control,
        0x00b1,
        static_cast<unsigned int>(text_length),
        text_length);
    send_message(state->edit_control, 0x00b7, 0, 0);
}

void EditCaretState_0040feb0_37pct::OtMoveEditCaretToEndAlt12_0040feb0_37pct()
{
    register long (__stdcall *send_message)(void*, unsigned int, unsigned int, long);
    register EditCaretState_0040feb0_37pct* state = this;
    unsigned int selection_end =
        static_cast<unsigned int>(PTR_GetWindowTextLengthA_0040feb0_37pct(state->edit_control));

    send_message = PTR_SendMessageA_0040feb0_37pct;
    send_message(state->edit_control, 0x00b1, selection_end, selection_end);
    send_message(state->edit_control, 0x00b7, 0, 0);
}

void EditCaretState_0040feb0_37pct::OtMoveEditCaretToEndAlt13_0040feb0_37pct()
{
    register EditCaretState_0040feb0_37pct* state = this;
    int text_length = PTR_GetWindowTextLengthA_0040feb0_37pct(state->edit_control);
    unsigned int selection_start = static_cast<unsigned int>(text_length);
    void* edit = state->edit_control;
    register long (__stdcall *send_message)(void*, unsigned int, unsigned int, long);

    send_message = PTR_SendMessageA_0040feb0_37pct;
    send_message(edit, 0x00b1, selection_start, text_length);
    edit = state->edit_control;
    send_message(edit, 0x00b7, 0, 0);
}

void EditCaretState_0040feb0_37pct::OtMoveEditCaretToEndAlt14_0040feb0_37pct()
{
    register EditCaretState_0040feb0_37pct* state = this;
    int text_length = PTR_GetWindowTextLengthA_0040feb0_37pct(state->edit_control);
    unsigned int selection_start = static_cast<unsigned int>(text_length);
    register long (__stdcall *send_message)(void*, unsigned int, unsigned int, long);

    (send_message = PTR_SendMessageA_0040feb0_37pct)(
        state->edit_control,
        0x00b1,
        selection_start,
        text_length);
    (send_message = PTR_SendMessageA_0040feb0_37pct)(state->edit_control, 0x00b7, 0, 0);
}

void EditCaretState_0040feb0_37pct::OtMoveEditCaretToEndAlt15_0040feb0_37pct()
{
    register EditCaretState_0040feb0_37pct* state = this;
    register long (__stdcall *send_message)(void*, unsigned int, unsigned int, long);
    int text_length = PTR_GetWindowTextLengthA_0040feb0_37pct(state->edit_control);
    void* edit = state->edit_control;

    send_message = PTR_SendMessageA_0040feb0_37pct;
    send_message(edit, 0x00b1, static_cast<unsigned int>(text_length), text_length);
    edit = state->edit_control;
    send_message(edit, 0x00b7, 0, 0);
}

void EditCaretState_0040feb0_37pct::OtMoveEditCaretToEndAlt16_0040feb0_37pct()
{
    register EditCaretState_0040feb0_37pct* state = this;
    int text_length = PTR_GetWindowTextLengthA_0040feb0_37pct(state->edit_control);
    unsigned int selection_end = static_cast<unsigned int>(text_length);
    register long (__stdcall *send_message)(void*, unsigned int, unsigned int, long);
    void* edit = state->edit_control;

    send_message = PTR_SendMessageA_0040feb0_37pct;
    send_message(edit, 0x00b1, selection_end, text_length);
    edit = state->edit_control;
    send_message(edit, 0x00b7, 0, 0);
}

void EditCaretState_0040feb0_37pct::OtMoveEditCaretToEndAlt17_0040feb0_37pct()
{
    register EditCaretState_0040feb0_37pct* state = this;
    int text_length = PTR_GetWindowTextLengthA_0040feb0_37pct(state->edit_control);
    register long (__stdcall *send_message)(void*, unsigned int, unsigned int, long);
    register long (__stdcall *dispatch)(void*, unsigned int, unsigned int, long);

    send_message = PTR_SendMessageA_0040feb0_37pct;
    dispatch = send_message;
    dispatch(
        state->edit_control,
        0x00b1,
        static_cast<unsigned int>(text_length),
        text_length);
    dispatch(state->edit_control, 0x00b7, 0, 0);
}

void EditCaretState_0040feb0_37pct::OtMoveEditCaretToEndAlt18_0040feb0_37pct()
{
    register EditCaretState_0040feb0_37pct* state = this;
    int text_length = PTR_GetWindowTextLengthA_0040feb0_37pct(state->edit_control);
    long (__stdcall * volatile send_message)(void*, unsigned int, unsigned int, long);

    send_message = PTR_SendMessageA_0040feb0_37pct;
    send_message(
        state->edit_control,
        0x00b1,
        static_cast<unsigned int>(text_length),
        text_length);
    send_message(state->edit_control, 0x00b7, 0, 0);
}

void EditCaretState_0040feb0_37pct::OtMoveEditCaretToEndAlt19_0040feb0_37pct()
{
    // Purpose: move the active edit control's insertion point to the end of the text and scroll it into view.
    // Parameters:
    // - this->edit_control: target edit control that receives EM_SETSEL and EM_SCROLLCARET.
    register EditCaretState_0040feb0_37pct* state = this;
    int text_length = GetWindowTextLengthA(state->edit_control);

    SendMessageA(
        state->edit_control,
        0x00b1,
        static_cast<unsigned int>(text_length),
        text_length);
    SendMessageA(state->edit_control, 0x00b7, 0, 0);
}

#pragma optimize("", on)
