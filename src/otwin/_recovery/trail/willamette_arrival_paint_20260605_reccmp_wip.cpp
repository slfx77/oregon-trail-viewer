// 2026-06-05 isolated source-shape attempts for manifest row
// FUN_0040f950_0000f950.
//
// This row appends pending Willamette arrival/status text to the trail journal
// edit control. All probes are default-disabled so normal match builds keep
// using the accepted manifest candidate until a byte-closed source shape is
// promoted deliberately.

#ifndef OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260605_RECCMP_BASE
#define OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260605_RECCMP_BASE 0
#endif

#ifndef OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260605_RECCMP_POST_INDEX
#define OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260605_RECCMP_POST_INDEX 0
#endif

#ifndef OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260605_RECCMP_PENDING_PROJECTED
#define OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260605_RECCMP_PENDING_PROJECTED 0
#endif

#if OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260605_RECCMP_BASE || \
    OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260605_RECCMP_POST_INDEX || \
    OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260605_RECCMP_PENDING_PROJECTED

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_0040f950_20260605;
typedef long LPARAM_0040f950_20260605;
typedef long LRESULT_0040f950_20260605;
typedef unsigned int UINT_0040f950_20260605;
typedef unsigned int WPARAM_0040f950_20260605;
typedef LRESULT_0040f950_20260605 (__stdcall *SendMessageFn_0040f950_20260605)(
    HWND_0040f950_20260605 window,
    UINT_0040f950_20260605 message,
    WPARAM_0040f950_20260605 wparam,
    LPARAM_0040f950_20260605 lparam);

extern "C" __declspec(dllimport) int __stdcall GetWindowTextLengthA(
    HWND_0040f950_20260605 window);
extern "C" __declspec(dllimport) LRESULT_0040f950_20260605 __stdcall
SendMessageA(
    HWND_0040f950_20260605 window,
    UINT_0040f950_20260605 message,
    WPARAM_0040f950_20260605 wparam,
    LPARAM_0040f950_20260605 lparam);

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

struct WillametteArrivalTextCache_0040f950_20260605 {
    char pad_0000[0x0124];
    char current_line[0x001a];
    char previous_line[0x001a];
};

struct EditCaretState_0040f950_20260605 {
    HWND_0040f950_20260605 edit_control;

    void OtMoveEditCaretToEnd_0040feb0_20260605_ReccmpWip();
};

struct WillametteArrivalPaintState_0040f950_20260605 {
    HWND_0040f950_20260605 edit_control;

#if OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260605_RECCMP_BASE
    int OtWillametteArrivalPaint_0040f950_20260605_ReccmpBase(
        char* pending_text);
#endif

#if OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260605_RECCMP_POST_INDEX
    int OtWillametteArrivalPaint_0040f950_20260605_ReccmpPostIndex(
        char* pending_text);
#endif

#if OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260605_RECCMP_PENDING_PROJECTED
    int OtWillametteArrivalPaint_0040f950_20260605_ReccmpPendingProjected(
        char* pending_text);
#endif

    int OtRiverDialogDeviceContextPrompt_0040fb70_20260605_ReccmpWip();
};

#if OTWIN_WILLAMETTE_ARRIVAL_PAINT_20260605_DEFINE_GLOBALS
extern "C" WillametteArrivalTextCache_0040f950_20260605*
    g_willametteArrivalTextCache_00439d58_20260605 = 0;
extern "C" char g_emptyString_004395ac_20260605[1] = {0};
extern "C" int g_trailJournalEditHasSelection_0040f950_20260605 = 0;
extern "C" int g_trailJournalEditSelectionDirty_0040f950_20260605 = 0;
#else
extern "C" WillametteArrivalTextCache_0040f950_20260605*
    g_willametteArrivalTextCache_00439d58_20260605;
extern "C" char g_emptyString_004395ac_20260605[1];
extern "C" int g_trailJournalEditHasSelection_0040f950_20260605;
extern "C" int g_trailJournalEditSelectionDirty_0040f950_20260605;
#endif

#pragma optimize("s", off)
#pragma optimize("t", on)

#if OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260605_RECCMP_BASE

int WillametteArrivalPaintState_0040f950_20260605::
    OtWillametteArrivalPaint_0040f950_20260605_ReccmpBase(
        char* pending_text)
{
    register WillametteArrivalPaintState_0040f950_20260605* state = this;
    register char* text = pending_text;
    SendMessageFn_0040f950_20260605 send_message;
    unsigned int text_length;
    unsigned int index;

    if (strlen(text) == 0) {
        return 0;
    }

    reinterpret_cast<EditCaretState_0040f950_20260605*>(state)->
        OtMoveEditCaretToEnd_0040feb0_20260605_ReccmpWip();

    if (strcmp(
            g_willametteArrivalTextCache_00439d58_20260605->previous_line,
            g_willametteArrivalTextCache_00439d58_20260605->current_line) != 0) {
        char* previous_line;
        unsigned int previous_length;
        register unsigned int projected_length;

        memcpy(
            g_willametteArrivalTextCache_00439d58_20260605->previous_line,
            g_willametteArrivalTextCache_00439d58_20260605->current_line,
            0x001a);

        previous_line =
            g_willametteArrivalTextCache_00439d58_20260605->previous_line;
        previous_length = strlen(previous_line);

        projected_length =
            previous_length + GetWindowTextLengthA(state->edit_control) + 2;
        if (projected_length >= 0x00007d00) {
            if (state->
                    OtRiverDialogDeviceContextPrompt_0040fb70_20260605_ReccmpWip()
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
                    (WPARAM_0040f950_20260605)(signed char)previous_line[index],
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
        if (state->
                OtRiverDialogDeviceContextPrompt_0040fb70_20260605_ReccmpWip()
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
                (WPARAM_0040f950_20260605)(signed char)text[index - 1],
                0);
        } while (text_length > index);
    }

    send_message(state->edit_control, 0x0102, 0x000d, 0);
    SendMessageA(state->edit_control, 0x00cd, 0, 0);

    strcpy(text, g_emptyString_004395ac_20260605);

    g_trailJournalEditHasSelection_0040f950_20260605 = 1;
    g_trailJournalEditSelectionDirty_0040f950_20260605 = 1;
    return 1;
}

#endif

#if OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260605_RECCMP_POST_INDEX

int WillametteArrivalPaintState_0040f950_20260605::
    OtWillametteArrivalPaint_0040f950_20260605_ReccmpPostIndex(
        char* pending_text)
{
    register WillametteArrivalPaintState_0040f950_20260605* state = this;
    register char* text = pending_text;
    SendMessageFn_0040f950_20260605 send_message;
    unsigned int text_length;
    unsigned int index;

    if (strlen(text) == 0) {
        return 0;
    }

    reinterpret_cast<EditCaretState_0040f950_20260605*>(state)->
        OtMoveEditCaretToEnd_0040feb0_20260605_ReccmpWip();

    if (strcmp(
            g_willametteArrivalTextCache_00439d58_20260605->previous_line,
            g_willametteArrivalTextCache_00439d58_20260605->current_line) != 0) {
        char* previous_line;
        unsigned int previous_length;
        register unsigned int projected_length;

        memcpy(
            g_willametteArrivalTextCache_00439d58_20260605->previous_line,
            g_willametteArrivalTextCache_00439d58_20260605->current_line,
            0x001a);

        previous_line =
            g_willametteArrivalTextCache_00439d58_20260605->previous_line;
        previous_length = strlen(previous_line);

        projected_length =
            previous_length + GetWindowTextLengthA(state->edit_control) + 2;
        if (projected_length >= 0x00007d00) {
            if (state->
                    OtRiverDialogDeviceContextPrompt_0040fb70_20260605_ReccmpWip()
                    == 0) {
                return 0;
            }
        }

        send_message = SendMessageA;
        send_message(state->edit_control, 0x0102, 0x000d, 0);
        index = 0;

        if (previous_length != 0) {
            do {
                send_message(
                    state->edit_control,
                    0x0102,
                    (WPARAM_0040f950_20260605)(signed char)previous_line[index],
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
        if (state->
                OtRiverDialogDeviceContextPrompt_0040fb70_20260605_ReccmpWip()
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
                (WPARAM_0040f950_20260605)(signed char)text[index - 1],
                0);
        } while (text_length > index);
    }

    send_message(state->edit_control, 0x0102, 0x000d, 0);
    SendMessageA(state->edit_control, 0x00cd, 0, 0);

    strcpy(text, g_emptyString_004395ac_20260605);

    g_trailJournalEditHasSelection_0040f950_20260605 = 1;
    g_trailJournalEditSelectionDirty_0040f950_20260605 = 1;
    return 1;
}

#endif

#if OTWIN_ENABLE_WILLAMETTE_ARRIVAL_PAINT_20260605_RECCMP_PENDING_PROJECTED

int WillametteArrivalPaintState_0040f950_20260605::
    OtWillametteArrivalPaint_0040f950_20260605_ReccmpPendingProjected(
        char* pending_text)
{
    register WillametteArrivalPaintState_0040f950_20260605* state = this;
    register char* text = pending_text;
    SendMessageFn_0040f950_20260605 send_message;
    unsigned int text_length;
    unsigned int index;

    if (strlen(text) == 0) {
        return 0;
    }

    reinterpret_cast<EditCaretState_0040f950_20260605*>(state)->
        OtMoveEditCaretToEnd_0040feb0_20260605_ReccmpWip();

    if (strcmp(
            g_willametteArrivalTextCache_00439d58_20260605->previous_line,
            g_willametteArrivalTextCache_00439d58_20260605->current_line) != 0) {
        char* previous_line;
        unsigned int previous_length;
        register unsigned int projected_length;

        memcpy(
            g_willametteArrivalTextCache_00439d58_20260605->previous_line,
            g_willametteArrivalTextCache_00439d58_20260605->current_line,
            0x001a);

        previous_line =
            g_willametteArrivalTextCache_00439d58_20260605->previous_line;
        previous_length = strlen(previous_line);

        projected_length =
            previous_length + GetWindowTextLengthA(state->edit_control) + 2;
        if (projected_length >= 0x00007d00) {
            if (state->
                    OtRiverDialogDeviceContextPrompt_0040fb70_20260605_ReccmpWip()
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
                    (WPARAM_0040f950_20260605)(signed char)previous_line[index],
                    0);
                ++index;
            } while (previous_length > index);
        }

        send_message(state->edit_control, 0x0102, 0x000d, 0);
    } else {
        send_message = SendMessageA;
    }

    {
        register unsigned int pending_projected_length;

        text_length = strlen(text);
        pending_projected_length =
            text_length + GetWindowTextLengthA(state->edit_control) + 5;
        if (pending_projected_length >= 0x00007d00) {
            if (state->
                    OtRiverDialogDeviceContextPrompt_0040fb70_20260605_ReccmpWip()
                    == 0) {
                return 0;
            }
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
                (WPARAM_0040f950_20260605)(signed char)text[index - 1],
                0);
        } while (text_length > index);
    }

    send_message(state->edit_control, 0x0102, 0x000d, 0);
    SendMessageA(state->edit_control, 0x00cd, 0, 0);

    strcpy(text, g_emptyString_004395ac_20260605);

    g_trailJournalEditHasSelection_0040f950_20260605 = 1;
    g_trailJournalEditSelectionDirty_0040f950_20260605 = 1;
    return 1;
}

#endif

#pragma optimize("", on)

void EditCaretState_0040f950_20260605::
    OtMoveEditCaretToEnd_0040feb0_20260605_ReccmpWip()
{
}

int WillametteArrivalPaintState_0040f950_20260605::
    OtRiverDialogDeviceContextPrompt_0040fb70_20260605_ReccmpWip()
{
    return 1;
}

#endif
