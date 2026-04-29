// Reconstructed OTWIN32 hunting dialog setup, paint, and command flow.
//
// Evidence:
// - tools/ghidra/otwin32/output/onehundredfiftysecond_hunt_dialog_decompile.c
// - tools/ghidra/otwin32/output/onehundredfiftysecond_hunt_dialog_neighborhood.txt
//
// Status:
// - Source notes only. This file is not part of the build.
// - This file covers the dialog/screen shell around the hunt sprite lifecycle
//   reconstructed in hunt_sprites.cpp.

namespace otwin::reconstructed::hunt {

// Additional HuntState fields from the dialog shell:
// - +0xa8: background/paint-ready flag. Cursor hit testing only uses the hunt
//   rectangle after this becomes nonzero.
// - +0xac: active/enabled flag cleared by pause/deactivation messages.
// - +0xb0: cursor-zone code: 0x20 for hunt cursor, 0x40 for arrow cursor.
// - +0xb4: command flag set by control 0x901.
// - +0xb8: cached dialog HDC used by the hunt round loop and sprite redraws.
// - +0x160: background variant offset, cycled 0..2 by control 0x900.
//
// Embedded positioned-bitmap descriptors loaded during setup:
// - 0x903, 0x904, 0x905, 0x906 from the application module.
// These descriptors drive the two visible child controls 0x900 and 0x901 and
// related button/control artwork.

// 00415380
//
// WM_INITDIALOG setup helper for the hunt screen. The dialog is resized inside
// its parent with a 10-pixel margin, child controls 0x900 and 0x901 are scaled
// from dialog base units, and the persistent HuntState is allocated.
void OtSetupInitHuntDialog(/* HWND dialog */)
{
    // HCURSOR old_cursor = SetCursor(LoadCursorA(nullptr, IDC_WAIT));
    //
    // RECT parent_client;
    // GetClientRect(GetParent(dialog), &parent_client);
    // SetWindowPos(dialog, nullptr,
    //              parent_client.left + 10,
    //              parent_client.top + 10,
    //              width(parent_client) - 20,
    //              height(parent_client) - 20,
    //              SWP_NOZORDER);
    //
    // Scale/setup child controls 0x900 and 0x901.
    //
    // HuntState* state = allocate_object(0x1cc);
    // if (state == nullptr || OtCreateInitHuntDialogState(state) == nullptr) {
    //     MessageBoxA(GetParent(dialog), "Can't allocate local memory", "InitHuntDlg", 0);
    //     PostQuitMessage(0);
    //     return;
    // }
    //
    // OtLoadPositionedBitmapDescriptor(..., 0x903);
    // OtLoadPositionedBitmapDescriptor(..., 0x904);
    // OtLoadPositionedBitmapDescriptor(..., 0x905);
    // OtLoadPositionedBitmapDescriptor(..., 0x906);
    //
    // state->paint_ready = false;
    // state->active = true;
    // timeBeginPeriod(15);
    // state->dc = GetDC(dialog);
    // SelectPalette(state->dc, DAT_004390bc, false);
    // RealizePalette(state->dc);
    // state->control_901_flag = false;
    // SetWindowLongA(dialog, 8, reinterpret_cast<LONG>(state));
    //
    // OtResizeControl(dialog, 0x900, descriptor_0x903.width, descriptor_0x903.height);
    // OtResizeControl(dialog, 0x901, descriptor_0x904.width, descriptor_0x904.height);
    // SetCursor(old_cursor);
}

// 004155b0
//
// Paint helper for the hunt background. It reloads the active raw background
// every paint from resource `scene_base + variant_offset`.
//
// Background dimensions:
// - width  = 0x244 = 580
// - height = 0x132 = 306
// - destination = x 0x14, y 0x1e
void OtPaintInitHuntDialog(/* HWND dialog */)
{
    // HuntState* state = reinterpret_cast<HuntState*>(GetWindowLongA(dialog, 8));
    // PAINTSTRUCT ps;
    // HDC dc = BeginPaint(dialog, &ps);
    // SelectPalette(dc, DAT_004390bc, false);
    // RealizePalette(dc);
    //
    // if (state->background != nullptr) {
    //     OtFreeRawIndexedBitmap(state->background);
    //     free_object(state->background);
    // }
    //
    // state->background = allocate_object(0x20);
    // if (state->background != nullptr) {
    //     OtLoadRawIndexedBitmap(
    //         state->background,
    //         DAT_004390ac,
    //         0x244,
    //         0x132,
    //         MAKEINTRESOURCEA(state->scene_base_resource + state->scene_variant_offset));
    // }
    //
    // OtBlitRawIndexedBitmap(state->background, dc, 0x14, 0x1e);
    // state->paint_ready = true;
    // EndPaint(dialog, &ps);
}

// 00414d00
//
// Dialog procedure for the active hunt screen.
void OtInitHuntDialogProc(/* HWND dialog, UINT message, WPARAM wparam, LPARAM lparam */)
{
    // WM_INITDIALOG:
    //   DAT_004390c8 = dialog;
    //   OtSetupInitHuntDialog(dialog);
    //
    // WM_PAINT:
    //   Set wait cursor and set DAT_00439100 busy flag.
    //   Release the cached hunt DC, repaint the raw background, reacquire and
    //   palette-realize the cached DC, then redraw all 20 sprite slots.
    //
    // WM_DESTROY:
    //   timeEndPeriod(15);
    //   Release cached DC.
    //   OtDestroyHuntDialogState(state);
    //   free_object(state);
    //
    // WM_SETCURSOR:
    //   The cursor zone is derived from the 580x306 hunt rectangle:
    //     x 0x15..0x256, y 0x1f..0x14e -> custom hunt cursor.
    //   Outside that area, or before the background is paint-ready, the arrow
    //   cursor is used.
    //
    // WM_CTLCOLOR / owner-drawn child handling:
    //   Selects/realizes the global palette and blits positioned control art
    //   for controls 0x900 and 0x901.
    //
    // WM_COMMAND 0x900:
    //   Cycles background variant offset 0, 1, 2; reloads the 580x306 raw
    //   background from scene_base + variant_offset; clears all active sprites;
    //   and resets the last-shot timestamp.
    //
    // WM_COMMAND 0x901:
    //   Sets state->control_901_flag. The surrounding flow likely treats this
    //   as the start/continue action for the hunt round.
    //
    // WM_LBUTTONDOWN / WM_LBUTTONDBLCLK / WM_RBUTTONDOWN:
    //   Stores raw mouse x/y into state fields +0x168/+0x16c and calls
    //   OtHandleHuntShot(state).
    //
    // Message 0x464 or 0x465:
    //   Stops async sound and clears state->active.
    //
    // Message 0x466 or 0x467:
    //   Marks state->active.
    //
    // Message 0x473:
    //   Runs OtRunHuntRoundLoop. On success it allocates a two-int result block:
    //     result[0] = bullets_fired;
    //     result[1] = meat_pounds;
    //   Then sends parent message 0x474 with the result and posts parent
    //   message 0x472 before freeing the hunt dialog state.
}

}  // namespace otwin::reconstructed::hunt
