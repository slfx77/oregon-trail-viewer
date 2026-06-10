// Isolated semantic recovery WIP for FUN_00401000 / 0x00001000.
//
// The current manifest symbol name suggests a bootstrap INI/resource probe, but
// Ghidra and the original bytes show a two-argument numeric edit-control filter.
//
// Default-disabled; enable with
//   /DOTWIN_ENABLE_BOOTSTRAP_INI_RESOURCE_PROBE_20260605_WIP=1
// for focused local byte diffs.

#ifndef OTWIN_ENABLE_BOOTSTRAP_INI_RESOURCE_PROBE_20260605_WIP
#define OTWIN_ENABLE_BOOTSTRAP_INI_RESOURCE_PROBE_20260605_WIP 0
#endif

#if OTWIN_ENABLE_BOOTSTRAP_INI_RESOURCE_PROBE_20260605_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(strcpy, strcmp)

typedef void* HWND_00401000_20260605;
typedef long LPARAM_00401000_20260605;
typedef unsigned int UINT_00401000_20260605;
typedef unsigned int WPARAM_00401000_20260605;

extern "C" __declspec(dllimport) HWND_00401000_20260605 __stdcall GetDlgItem(
    HWND_00401000_20260605 dialog,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall GetWindowTextA(
    HWND_00401000_20260605 window,
    char* text,
    int max_chars);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    HWND_00401000_20260605 window,
    const char* text);
extern "C" __declspec(dllimport) int __stdcall PostMessageA(
    HWND_00401000_20260605 window,
    UINT_00401000_20260605 message,
    WPARAM_00401000_20260605 wparam,
    LPARAM_00401000_20260605 lparam);

struct NumericEditFilterScratch_00401000_20260605 {
    char filtered_text[10];
    char pad_0a[2];
    char original_text[9];
    char pad_15[3];
};

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtFilterNumericEditText_00001000_PostStructWip(
    HWND_00401000_20260605 dialog,
    int control_id)
{
    HWND_00401000_20260605 (__stdcall *get_dialog_item)(
        HWND_00401000_20260605,
        int);
    NumericEditFilterScratch_00401000_20260605 scratch;
    char* cursor;

    get_dialog_item = GetDlgItem;

    *(long*)&scratch.filtered_text[0] = 0;
    *(long*)&scratch.filtered_text[4] = 0;
    *(short*)&scratch.filtered_text[8] = 0;

    GetWindowTextA(
        get_dialog_item(dialog, control_id),
        scratch.original_text,
        9);
    strcpy(scratch.filtered_text, scratch.original_text);

    for (cursor = scratch.filtered_text; *cursor > '\0'; ++cursor) {
        if (*cursor > '9' || *cursor < '0') {
            strcpy(cursor, cursor + 1);
        }
    }

    if (strcmp(scratch.filtered_text, scratch.original_text) != 0) {
        SetWindowTextA(
            get_dialog_item(dialog, control_id),
            scratch.filtered_text);
        PostMessageA(
            get_dialog_item(dialog, control_id),
            0xb7,
            0,
            0);
    }
}

extern "C" void __cdecl OtFilterNumericEditText_00001000_RegisterDialogPostWip(
    HWND_00401000_20260605 dialog,
    int control_id)
{
    register HWND_00401000_20260605 dialog_window;
    HWND_00401000_20260605 (__stdcall *get_dialog_item)(
        HWND_00401000_20260605,
        int);
    NumericEditFilterScratch_00401000_20260605 scratch;
    char* cursor;

    dialog_window = dialog;
    get_dialog_item = GetDlgItem;

    *(long*)&scratch.filtered_text[0] = 0;
    *(long*)&scratch.filtered_text[4] = 0;
    *(short*)&scratch.filtered_text[8] = 0;

    GetWindowTextA(
        get_dialog_item(dialog_window, control_id),
        scratch.original_text,
        9);
    strcpy(scratch.filtered_text, scratch.original_text);

    for (cursor = scratch.filtered_text; *cursor > '\0'; ++cursor) {
        if (*cursor > '9' || *cursor < '0') {
            strcpy(cursor, cursor + 1);
        }
    }

    if (strcmp(scratch.filtered_text, scratch.original_text) != 0) {
        SetWindowTextA(
            get_dialog_item(dialog_window, control_id),
            scratch.filtered_text);
        PostMessageA(
            get_dialog_item(dialog_window, control_id),
            0xb7,
            0,
            0);
    }
}

extern "C" void __cdecl OtFilterNumericEditText_00001000_RegisterPtrPostWip(
    HWND_00401000_20260605 dialog,
    int control_id)
{
    HWND_00401000_20260605 dialog_window;
    register HWND_00401000_20260605 (__stdcall *get_dialog_item)(
        HWND_00401000_20260605,
        int);
    NumericEditFilterScratch_00401000_20260605 scratch;
    char* cursor;

    dialog_window = dialog;
    get_dialog_item = GetDlgItem;

    *(long*)&scratch.filtered_text[0] = 0;
    *(long*)&scratch.filtered_text[4] = 0;
    *(short*)&scratch.filtered_text[8] = 0;

    GetWindowTextA(
        get_dialog_item(dialog_window, control_id),
        scratch.original_text,
        9);
    strcpy(scratch.filtered_text, scratch.original_text);

    for (cursor = scratch.filtered_text; *cursor > '\0'; ++cursor) {
        if (*cursor > '9' || *cursor < '0') {
            strcpy(cursor, cursor + 1);
        }
    }

    if (strcmp(scratch.filtered_text, scratch.original_text) != 0) {
        SetWindowTextA(
            get_dialog_item(dialog_window, control_id),
            scratch.filtered_text);
        PostMessageA(
            get_dialog_item(dialog_window, control_id),
            0xb7,
            0,
            0);
    }
}

extern "C" void __cdecl OtFilterNumericEditText_00001000_CallInitPostWip(
    HWND_00401000_20260605 dialog,
    int control_id)
{
    HWND_00401000_20260605 (__stdcall *get_dialog_item)(
        HWND_00401000_20260605,
        int);
    NumericEditFilterScratch_00401000_20260605 scratch;
    char* cursor;

    *(long*)&scratch.filtered_text[0] = 0;
    *(long*)&scratch.filtered_text[4] = 0;
    *(short*)&scratch.filtered_text[8] = 0;

    GetWindowTextA(
        (get_dialog_item = GetDlgItem)(dialog, control_id),
        scratch.original_text,
        9);
    strcpy(scratch.filtered_text, scratch.original_text);

    for (cursor = scratch.filtered_text; *cursor > '\0'; ++cursor) {
        if (*cursor > '9' || *cursor < '0') {
            strcpy(cursor, cursor + 1);
        }
    }

    if (strcmp(scratch.filtered_text, scratch.original_text) != 0) {
        SetWindowTextA(
            get_dialog_item(dialog, control_id),
            scratch.filtered_text);
        PostMessageA(
            get_dialog_item(dialog, control_id),
            0xb7,
            0,
            0);
    }
}

extern "C" void __cdecl OtFilterNumericEditText_00001000_CommaZeroPostWip(
    HWND_00401000_20260605 dialog,
    int control_id)
{
    HWND_00401000_20260605 (__stdcall *get_dialog_item)(
        HWND_00401000_20260605,
        int);
    NumericEditFilterScratch_00401000_20260605 scratch;
    char* cursor;

    get_dialog_item = GetDlgItem;

    GetWindowTextA(
        (*(long*)&scratch.filtered_text[0] = 0,
         *(long*)&scratch.filtered_text[4] = 0,
         *(short*)&scratch.filtered_text[8] = 0,
         get_dialog_item(dialog, control_id)),
        scratch.original_text,
        9);
    strcpy(scratch.filtered_text, scratch.original_text);

    for (cursor = scratch.filtered_text; *cursor > '\0'; ++cursor) {
        if (*cursor > '9' || *cursor < '0') {
            strcpy(cursor, cursor + 1);
        }
    }

    if (strcmp(scratch.filtered_text, scratch.original_text) != 0) {
        SetWindowTextA(
            get_dialog_item(dialog, control_id),
            scratch.filtered_text);
        PostMessageA(
            get_dialog_item(dialog, control_id),
            0xb7,
            0,
            0);
    }
}

extern "C" void __cdecl OtFilterNumericEditText_00001000_CallInitCommaZeroPostWip(
    HWND_00401000_20260605 dialog,
    int control_id)
{
    HWND_00401000_20260605 (__stdcall *get_dialog_item)(
        HWND_00401000_20260605,
        int);
    NumericEditFilterScratch_00401000_20260605 scratch;
    char* cursor;

    GetWindowTextA(
        ((get_dialog_item = GetDlgItem),
         *(long*)&scratch.filtered_text[0] = 0,
         *(long*)&scratch.filtered_text[4] = 0,
         *(short*)&scratch.filtered_text[8] = 0,
         get_dialog_item(dialog, control_id)),
        scratch.original_text,
        9);
    strcpy(scratch.filtered_text, scratch.original_text);

    for (cursor = scratch.filtered_text; *cursor > '\0'; ++cursor) {
        if (*cursor > '9' || *cursor < '0') {
            strcpy(cursor, cursor + 1);
        }
    }

    if (strcmp(scratch.filtered_text, scratch.original_text) != 0) {
        SetWindowTextA(
            get_dialog_item(dialog, control_id),
            scratch.filtered_text);
        PostMessageA(
            get_dialog_item(dialog, control_id),
            0xb7,
            0,
            0);
    }
}

extern "C" void __cdecl OtFilterNumericEditText_00001000_CommaZeroCursorSeedPostWip(
    HWND_00401000_20260605 dialog,
    int control_id)
{
    HWND_00401000_20260605 (__stdcall *get_dialog_item)(
        HWND_00401000_20260605,
        int);
    NumericEditFilterScratch_00401000_20260605 scratch;
    char* cursor;

    get_dialog_item = GetDlgItem;

    GetWindowTextA(
        (*(long*)&scratch.filtered_text[0] = 0,
         *(long*)&scratch.filtered_text[4] = 0,
         *(short*)&scratch.filtered_text[8] = 0,
         get_dialog_item(dialog, control_id)),
        scratch.original_text,
        9);

    cursor = scratch.filtered_text;
    strcpy(cursor, scratch.original_text);

    for (; *cursor > '\0'; ++cursor) {
        if (*cursor > '9' || *cursor < '0') {
            strcpy(cursor, cursor + 1);
        }
    }

    if (strcmp(scratch.filtered_text, scratch.original_text) != 0) {
        SetWindowTextA(
            get_dialog_item(dialog, control_id),
            scratch.filtered_text);
        PostMessageA(
            get_dialog_item(dialog, control_id),
            0xb7,
            0,
            0);
    }
}

extern "C" void __cdecl OtFilterNumericEditText_00001000_DialogArgZeroPostWip(
    HWND_00401000_20260605 dialog,
    int control_id)
{
    HWND_00401000_20260605 (__stdcall *get_dialog_item)(
        HWND_00401000_20260605,
        int);
    NumericEditFilterScratch_00401000_20260605 scratch;
    char* cursor;

    get_dialog_item = GetDlgItem;

    GetWindowTextA(
        get_dialog_item(
            (*(long*)&scratch.filtered_text[0] = 0,
             *(long*)&scratch.filtered_text[4] = 0,
             *(short*)&scratch.filtered_text[8] = 0,
             dialog),
            control_id),
        scratch.original_text,
        9);
    strcpy(scratch.filtered_text, scratch.original_text);

    for (cursor = scratch.filtered_text; *cursor > '\0'; ++cursor) {
        if (*cursor > '9' || *cursor < '0') {
            strcpy(cursor, cursor + 1);
        }
    }

    if (strcmp(scratch.filtered_text, scratch.original_text) != 0) {
        SetWindowTextA(
            get_dialog_item(dialog, control_id),
            scratch.filtered_text);
        PostMessageA(
            get_dialog_item(dialog, control_id),
            0xb7,
            0,
            0);
    }
}

extern "C" void __cdecl OtFilterNumericEditText_00001000_LocalArraysPostWip(
    HWND_00401000_20260605 dialog,
    int control_id)
{
    HWND_00401000_20260605 (__stdcall *get_dialog_item)(
        HWND_00401000_20260605,
        int);
    char filtered_text[10] = {0};
    char original_text[12];
    char* cursor;

    get_dialog_item = GetDlgItem;

    GetWindowTextA(
        get_dialog_item(dialog, control_id),
        original_text,
        9);
    strcpy(filtered_text, original_text);

    for (cursor = filtered_text; *cursor > '\0'; ++cursor) {
        if (*cursor > '9' || *cursor < '0') {
            strcpy(cursor, cursor + 1);
        }
    }

    if (strcmp(filtered_text, original_text) != 0) {
        SetWindowTextA(
            get_dialog_item(dialog, control_id),
            filtered_text);
        PostMessageA(
            get_dialog_item(dialog, control_id),
            0xb7,
            0,
            0);
    }
}

extern "C" void __cdecl OtFilterNumericEditText_00001000_LocalArraysCommaZeroPostWip(
    HWND_00401000_20260605 dialog,
    int control_id)
{
    HWND_00401000_20260605 (__stdcall *get_dialog_item)(
        HWND_00401000_20260605,
        int);
    char filtered_text[10];
    char original_text[12];
    char* cursor;

    get_dialog_item = GetDlgItem;

    GetWindowTextA(
        (*(long*)&filtered_text[0] = 0,
         *(long*)&filtered_text[4] = 0,
         *(short*)&filtered_text[8] = 0,
         get_dialog_item(dialog, control_id)),
        original_text,
        9);
    strcpy(filtered_text, original_text);

    for (cursor = filtered_text; *cursor > '\0'; ++cursor) {
        if (*cursor > '9' || *cursor < '0') {
            strcpy(cursor, cursor + 1);
        }
    }

    if (strcmp(filtered_text, original_text) != 0) {
        SetWindowTextA(
            get_dialog_item(dialog, control_id),
            filtered_text);
        PostMessageA(
            get_dialog_item(dialog, control_id),
            0xb7,
            0,
            0);
    }
}

extern "C" void __cdecl OtFilterNumericEditText_00001000_DirectPostWip(
    HWND_00401000_20260605 dialog,
    int control_id)
{
    char filtered_text[10] = "";
    char original_text[9];
    char* cursor;

    GetWindowTextA(GetDlgItem(dialog, control_id), original_text, 9);
    strcpy(filtered_text, original_text);

    for (cursor = filtered_text; *cursor > '\0'; ++cursor) {
        if (*cursor > '9' || *cursor < '0') {
            strcpy(cursor, cursor + 1);
        }
    }

    if (strcmp(filtered_text, original_text) != 0) {
        SetWindowTextA(GetDlgItem(dialog, control_id), filtered_text);
        PostMessageA(GetDlgItem(dialog, control_id), 0xb7, 0, 0);
    }
}

#pragma optimize("", on)

#endif
