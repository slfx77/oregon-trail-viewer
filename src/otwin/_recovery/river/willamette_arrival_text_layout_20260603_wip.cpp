// 2026-06-03 isolated source-shape attempt for manifest row
// FUN_0040f870_0000f870.
//
// The manifest/WIP label calls this Willamette arrival text layout, but
// OtInitTrailJournalWindow installs 0x0040f870 as the trail-journal EDIT
// subclass procedure. Keep this default-disabled until the row is renamed or
// otherwise promoted.

#ifndef OTWIN_ENABLE_WILLAMETTE_ARRIVAL_TEXT_LAYOUT_20260603_WIP
#define OTWIN_ENABLE_WILLAMETTE_ARRIVAL_TEXT_LAYOUT_20260603_WIP 0
#endif

#if OTWIN_ENABLE_WILLAMETTE_ARRIVAL_TEXT_LAYOUT_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_0040f870;
typedef long LPARAM_0040f870;
typedef long LRESULT_0040f870;
typedef unsigned int UINT_0040f870;
typedef unsigned int WPARAM_0040f870;
typedef LRESULT_0040f870 (__stdcall *WNDPROC_0040f870)(
    HWND_0040f870 window,
    UINT_0040f870 message,
    WPARAM_0040f870 wparam,
    LPARAM_0040f870 lparam);

extern "C" __declspec(dllimport) LRESULT_0040f870 __stdcall SendMessageA(
    HWND_0040f870 window,
    UINT_0040f870 message,
    WPARAM_0040f870 wparam,
    LPARAM_0040f870 lparam);
extern "C" __declspec(dllimport) int __stdcall GetDlgCtrlID(
    HWND_0040f870 window);
extern "C" __declspec(dllimport) HWND_0040f870 __stdcall GetParent(
    HWND_0040f870 window);
extern "C" __declspec(dllimport) int __stdcall PostMessageA(
    HWND_0040f870 window,
    UINT_0040f870 message,
    WPARAM_0040f870 wparam,
    LPARAM_0040f870 lparam);
extern "C" __declspec(dllimport) int __stdcall IsWindow(
    HWND_0040f870 window);
extern "C" __declspec(dllimport) HWND_0040f870 __stdcall GetFocus();
extern "C" __declspec(dllimport) HWND_0040f870 __stdcall SetFocus(
    HWND_0040f870 window);
extern "C" __declspec(dllimport) LRESULT_0040f870 __stdcall CallWindowProcA(
    WNDPROC_0040f870 previous_proc,
    HWND_0040f870 window,
    UINT_0040f870 message,
    WPARAM_0040f870 wparam,
    LPARAM_0040f870 lparam);

#pragma comment(lib, "USER32.LIB")

#if OTWIN_WILLAMETTE_ARRIVAL_TEXT_LAYOUT_DEFINE_GLOBALS
extern "C" int g_trailJournalEditHasSelection_0040f870 = 0;
extern "C" int g_trailJournalEditSelectionDirty_0040f870 = 0;
extern "C" WNDPROC_0040f870 g_trailJournalPreviousWndProc_0040fc00 = 0;
#else
extern "C" int g_trailJournalEditHasSelection_0040f870;
extern "C" int g_trailJournalEditSelectionDirty_0040f870;
extern "C" WNDPROC_0040f870 g_trailJournalPreviousWndProc_0040fc00;
#endif

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" LRESULT_0040f870 __stdcall
OtTrailJournalEditWndProc_0040f870_20260603_Wip(
    HWND_0040f870 window,
    UINT_0040f870 message,
    WPARAM_0040f870 wparam,
    LPARAM_0040f870 lparam)
{
    register UINT_0040f870 current_message = message;
    register HWND_0040f870 edit_window;
    UINT_0040f870 no_selection_notify_code;

    switch (current_message) {
    case 8:
        edit_window = window;
        if (SendMessageA(edit_window, 0x00b8, 0, 0) != 0) {
            unsigned int control_id;

            g_trailJournalEditHasSelection_0040f870 = 1;
            g_trailJournalEditSelectionDirty_0040f870 = 1;
            control_id =
                (unsigned short)GetDlgCtrlID(edit_window);
            PostMessageA(
                GetParent(edit_window),
                0x0111,
                control_id | 0x04020000,
                (LPARAM_0040f870)edit_window);
        } else {
            PostMessageA(
                GetParent(edit_window),
                0x0111,
                (no_selection_notify_code & 0xffff) | 0x02000000,
                (LPARAM_0040f870)edit_window);
        }
        break;

    case 0x0115:
        if (IsWindow((HWND_0040f870)lparam) == 0) {
            edit_window = GetFocus();
            if (edit_window != window) {
                SetFocus(window);
            }
        }
        break;
    }

    return CallWindowProcA(
        g_trailJournalPreviousWndProc_0040fc00,
        window,
        current_message,
        wparam,
        lparam);
}

#pragma optimize("", on)

#endif

// 2026-06-04 isolated source-shape attempt for manifest row
// FUN_0040f950_0000f950.
//
// This is the text-paint/update lane that appends a pending arrival/status
// string to the trail journal edit control. Keep default-disabled until the
// byte shape closes and the row can be promoted deliberately.

#ifndef OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260604_WIP
#define OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260604_WIP 0
#endif

#if OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260604_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_0040f950;
typedef long LPARAM_0040f950;
typedef long LRESULT_0040f950;
typedef unsigned int UINT_0040f950;
typedef unsigned int WPARAM_0040f950;
typedef LRESULT_0040f950 (__stdcall *SendMessageFn_0040f950)(
    HWND_0040f950 window,
    UINT_0040f950 message,
    WPARAM_0040f950 wparam,
    LPARAM_0040f950 lparam);

extern "C" __declspec(dllimport) int __stdcall GetWindowTextLengthA(
    HWND_0040f950 window);
extern "C" __declspec(dllimport) LRESULT_0040f950 __stdcall SendMessageA(
    HWND_0040f950 window,
    UINT_0040f950 message,
    WPARAM_0040f950 wparam,
    LPARAM_0040f950 lparam);

#pragma comment(lib, "USER32.LIB")

extern "C" int __cdecl strlen(const char* text);
extern "C" int __cdecl strcmp(const char* left, const char* right);
extern "C" char* __cdecl strcpy(char* destination, const char* source);
extern "C" void* __cdecl memcpy(
    void* destination,
    const void* source,
    unsigned int size);
#pragma intrinsic(strlen)
#pragma intrinsic(strcmp)
#pragma intrinsic(strcpy)
#pragma intrinsic(memcpy)

struct WillametteArrivalTextCache_0040f950 {
    char pad_0000[0x0124];
    char current_line[0x001a];
    char previous_line[0x001a];
};

struct EditCaretState_0040f950 {
    HWND_0040f950 edit_control;

    void OtMoveEditCaretToEnd_0040feb0_20260604_Wip();
};

struct WillametteArrivalPaintState_0040f950 {
    HWND_0040f950 edit_control;

    int OtWillametteArrivalPaint_0040f950_20260604_Wip(
        char* pending_text);
    int OtRiverDialogDeviceContextPrompt_0040fb70_20260604_Wip();
};

#if OTWIN_WILLAMETTE_ARRIVAL_PAINT_DEFINE_GLOBALS
extern "C" WillametteArrivalTextCache_0040f950*
    g_willametteArrivalTextCache_00439d58_20260604 = 0;
extern "C" char g_emptyString_004395ac_20260604[1] = {0};
extern "C" int g_trailJournalEditHasSelection_0040f950_20260604 = 0;
extern "C" int g_trailJournalEditSelectionDirty_0040f950_20260604 = 0;
#else
extern "C" WillametteArrivalTextCache_0040f950*
    g_willametteArrivalTextCache_00439d58_20260604;
extern "C" char g_emptyString_004395ac_20260604[1];
extern "C" int g_trailJournalEditHasSelection_0040f950_20260604;
extern "C" int g_trailJournalEditSelectionDirty_0040f950_20260604;
#endif

#pragma optimize("s", off)
#pragma optimize("t", on)

int WillametteArrivalPaintState_0040f950::
    OtWillametteArrivalPaint_0040f950_20260604_Wip(char* pending_text)
{
    register WillametteArrivalPaintState_0040f950* state = this;
    register char* text = pending_text;
    SendMessageFn_0040f950 send_message;
    unsigned int text_length;
    unsigned int index;

    if (strlen(text) == 0) {
        return 0;
    }

    reinterpret_cast<EditCaretState_0040f950*>(state)->
        OtMoveEditCaretToEnd_0040feb0_20260604_Wip();

    if (strcmp(
            g_willametteArrivalTextCache_00439d58_20260604->previous_line,
            g_willametteArrivalTextCache_00439d58_20260604->current_line) != 0) {
        char* previous_line;
        unsigned int previous_length;
        register unsigned int projected_length;

        memcpy(
            g_willametteArrivalTextCache_00439d58_20260604->previous_line,
            g_willametteArrivalTextCache_00439d58_20260604->current_line,
            0x001a);

        previous_line =
            g_willametteArrivalTextCache_00439d58_20260604->previous_line;
        previous_length = strlen(previous_line);

        projected_length =
            previous_length + GetWindowTextLengthA(state->edit_control) + 2;
        if (projected_length >= 0x00007d00) {
            if (state->OtRiverDialogDeviceContextPrompt_0040fb70_20260604_Wip()
                    == 0) {
                return 0;
            }
        }

        send_message = SendMessageA;
        index = 0;
        send_message(state->edit_control, 0x0102, 0x000d, 0);

        if (previous_length != 0) {
            do {
                send_message(
                    state->edit_control,
                    0x0102,
                    (WPARAM_0040f950)(signed char)previous_line[index],
                    0);
                ++index;
            } while (previous_length > index);
        }

        send_message(state->edit_control, 0x0102, 0x000d, 0);
    } else {
        send_message = SendMessageA;
    }

    text_length = strlen(text);
    if (text_length + GetWindowTextLengthA(state->edit_control) + 5 >=
        0x00007d00) {
        if (state->OtRiverDialogDeviceContextPrompt_0040fb70_20260604_Wip()
                == 0) {
            return 0;
        }
    }

    index = 4;
    do {
        send_message(state->edit_control, 0x0102, 0x0020, 0);
        --index;
    } while (index != 0);

    index = 0;
    if (text_length != 0) {
        do {
            ++index;
            send_message(
                state->edit_control,
                0x0102,
                (WPARAM_0040f950)(signed char)text[index - 1],
                0);
        } while (text_length > index);
    }

    send_message(state->edit_control, 0x0102, 0x000d, 0);
    SendMessageA(state->edit_control, 0x00cd, 0, 0);

    strcpy(text, g_emptyString_004395ac_20260604);

    g_trailJournalEditHasSelection_0040f950_20260604 = 1;
    g_trailJournalEditSelectionDirty_0040f950_20260604 = 1;
    return 1;
}

#pragma optimize("", on)

void EditCaretState_0040f950::OtMoveEditCaretToEnd_0040feb0_20260604_Wip()
{
}

int WillametteArrivalPaintState_0040f950::
    OtRiverDialogDeviceContextPrompt_0040fb70_20260604_Wip()
{
    return 1;
}

#endif
