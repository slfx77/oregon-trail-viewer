// Isolated semantic recovery WIP for FUN_00401000 / 0x00001000.
//
// Default-disabled; enable with
//   /DOTWIN_ENABLE_NUMERIC_EDIT_FILTER_00001000_20260604_WIP=1
// for focused local byte diffs.

#ifndef OTWIN_ENABLE_NUMERIC_EDIT_FILTER_00001000_20260604_WIP
#define OTWIN_ENABLE_NUMERIC_EDIT_FILTER_00001000_20260604_WIP 0
#endif

#if OTWIN_ENABLE_NUMERIC_EDIT_FILTER_00001000_20260604_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(strcpy, strcmp)

typedef void* HWND_00401000;
typedef long LPARAM_00401000;
typedef unsigned int UINT_00401000;
typedef unsigned int WPARAM_00401000;

extern "C" __declspec(dllimport) HWND_00401000 __stdcall GetDlgItem(
    HWND_00401000 dialog,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall GetWindowTextA(
    HWND_00401000 window,
    char* text,
    int max_chars);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    HWND_00401000 window,
    const char* text);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(
    HWND_00401000 window,
    UINT_00401000 message,
    WPARAM_00401000 wparam,
    LPARAM_00401000 lparam);

extern "C" HWND_00401000 (__stdcall *PTR_GetDlgItem_00401000_20260604)(
    HWND_00401000 dialog,
    int control_id) = 0;

struct NumericEditFilterScratch_00401000 {
    char filtered_text[10];
    char pad_0a[2];
    char original_text[9];
    char pad_15[3];
};

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtFilterNumericEditText_00001000_DirectWip(
    HWND_00401000 dialog,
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
        SendMessageA(GetDlgItem(dialog, control_id), 0xb7, 0, 0);
    }
}

extern "C" void __cdecl OtFilterNumericEditText_00001000_PtrWip(
    HWND_00401000 dialog,
    int control_id)
{
    HWND_00401000 (__stdcall *get_dialog_item)(HWND_00401000, int);
    char filtered_text[10] = "";
    char original_text[9];
    char* cursor;

    get_dialog_item = PTR_GetDlgItem_00401000_20260604;
    GetWindowTextA(get_dialog_item(dialog, control_id), original_text, 9);
    strcpy(filtered_text, original_text);

    for (cursor = filtered_text; *cursor > '\0'; ++cursor) {
        if (*cursor > '9' || *cursor < '0') {
            strcpy(cursor, cursor + 1);
        }
    }

    if (strcmp(filtered_text, original_text) != 0) {
        SetWindowTextA(get_dialog_item(dialog, control_id), filtered_text);
        SendMessageA(get_dialog_item(dialog, control_id), 0xb7, 0, 0);
    }
}

extern "C" void __cdecl OtFilterNumericEditText_00001000_ImportPtrStructWip(
    HWND_00401000 dialog,
    int control_id)
{
    HWND_00401000 (__stdcall *get_dialog_item)(HWND_00401000, int);
    NumericEditFilterScratch_00401000 scratch;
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
        SendMessageA(
            get_dialog_item(dialog, control_id),
            0xb7,
            0,
            0);
    }
}

extern "C" void __cdecl OtFilterNumericEditText_00001000_RegisterRoleStructWip(
    HWND_00401000 dialog,
    int control_id)
{
    register HWND_00401000 dialog_window;
    register HWND_00401000 (__stdcall *get_dialog_item)(HWND_00401000, int);
    NumericEditFilterScratch_00401000 scratch;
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
        SendMessageA(
            get_dialog_item(dialog_window, control_id),
            0xb7,
            0,
            0);
    }
}

extern "C" void __cdecl OtFilterNumericEditText_00001000_ArrayInitImportPtrWip(
    HWND_00401000 dialog,
    int control_id)
{
    register HWND_00401000 dialog_window;
    register HWND_00401000 (__stdcall *get_dialog_item)(HWND_00401000, int);
    char filtered_text[10] = {0};
    char original_text[9];
    char* cursor;

    dialog_window = dialog;
    get_dialog_item = GetDlgItem;

    GetWindowTextA(
        get_dialog_item(dialog_window, control_id),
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
            get_dialog_item(dialog_window, control_id),
            filtered_text);
        SendMessageA(
            get_dialog_item(dialog_window, control_id),
            0xb7,
            0,
            0);
    }
}

extern "C" void __cdecl OtFilterNumericEditText_00001000_CallInitStructWip(
    HWND_00401000 dialog,
    int control_id)
{
    HWND_00401000 (__stdcall *get_dialog_item)(HWND_00401000, int);
    NumericEditFilterScratch_00401000 scratch;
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
        SendMessageA(
            get_dialog_item(dialog, control_id),
            0xb7,
            0,
            0);
    }
}

#pragma optimize("", on)

#endif
