// Reconstructed OTWIN32 application dialog/menu helpers.
//
// Evidence:
// - tools/ghidra/otwin32/output/onehundredfortyninth_audio_entrypoints_labeled_decompile.c
// - tools/ghidra/otwin32/output/onehundredfortyeighth_audio_entrypoints_neighborhood.txt
//
// Status:
// - Source notes only. This file is not part of the build.

namespace otwin::reconstructed::app {

// 00401530
//
// Shared modal-dialog wrapper used across the app/trail UI. The original
// normalizes an init_param of -1 into a null LPARAM before calling
// DialogBoxParamA, then immediately refreshes the parent window after the modal
// dialog closes.
void OtRunModalDialogAndRefreshParent()
{
    // if (init_param == -1) {
    //     init_param = 0;
    // }
    //
    // int result = DialogBoxParamA(instance, template_name, parent_window, dialog_proc, init_param);
    // UpdateWindow(parent_window);
    // return result;
}

// 00405720
//
// Toggles one checked item in the application's Options submenu and redraws the
// main menu bar. The helper specifically operates on submenu index 2 under the
// application's main menu.
void OtToggleMenuItemCheckState()
{
    // HMENU main_menu = GetMenu(main_window);
    // HMENU options_submenu = GetSubMenu(main_menu, 2);
    // UINT current_state = GetMenuState(options_submenu, menu_item_id, 0);
    //
    // if ((current_state & MF_CHECKED) != 0) {
    //     CheckMenuItem(options_submenu, menu_item_id, MF_UNCHECKED);
    // } else {
    //     CheckMenuItem(options_submenu, menu_item_id, MF_CHECKED);
    // }
    //
    // DrawMenuBar(main_window);
}

// 0040feb0
//
// Moves the edit selection/caret to the end of the current text and then
// scrolls the caret into view. The original issues EM_SETSEL(length, length)
// followed by EM_SCROLLCARET on the same edit control.
void OtMoveEditCaretToEnd()
{
    // int text_length = GetWindowTextLengthA(edit_control);
    // SendMessageA(edit_control, EM_SETSEL, static_cast<WPARAM>(text_length), text_length);
    // SendMessageA(edit_control, EM_SCROLLCARET, 0, 0);
}

// 0042a510
//
// Hides the currently visible pace-selection control and shows the newly
// selected one. The dialog stores the pace buttons in a contiguous ID range
// starting at control ID 0x0fde.
void OtSwapVisiblePaceButton()
{
    // HWND old_button = GetDlgItem(dialog, old_button_index + 0x0fde);
    // ShowWindow(old_button, SW_HIDE);
    //
    // HWND new_button = GetDlgItem(dialog, new_button_index + 0x0fde);
    // ShowWindow(new_button, SW_SHOW);
}

// 0042a550
//
// Hides the currently visible ration-selection control and shows the newly
// selected one. The ration button IDs are laid out as a contiguous range
// starting at control ID 0x0fd7.
void OtSwapVisibleRationButton()
{
    // HWND old_button = GetDlgItem(dialog, old_button_index + 0x0fd7);
    // ShowWindow(old_button, SW_HIDE);
    //
    // HWND new_button = GetDlgItem(dialog, new_button_index + 0x0fd7);
    // ShowWindow(new_button, SW_SHOW);
}

// 0042c070
//
// Synchronizes a child control's enabled state with the requested boolean.
// The original only calls EnableWindow when the current enabled state differs
// from the requested state.
void OtSetControlEnabledState()
{
    // if (enabled != 0) {
    //     if (IsWindowEnabled(control) == 0) {
    //         EnableWindow(control, enabled);
    //     }
    //     return;
    // }
    //
    // if (IsWindowEnabled(control) != 0) {
    //     EnableWindow(control, enabled);
    // }
}

}  // namespace otwin::reconstructed::app
