// Isolated recovery candidates for FUN_0041f8f0_0001f8f0.
//
// Ghidra and byte inspection show this row is a talk-dialog response/message
// string builder, despite the legacy WIP manifest symbol naming it as paint.

#ifndef OTWIN_ENABLE_TALK_DIALOG_RESPONSE_PAINT_20260603_WIP
#define OTWIN_ENABLE_TALK_DIALOG_RESPONSE_PAINT_20260603_WIP 0
#endif

#if OTWIN_ENABLE_TALK_DIALOG_RESPONSE_PAINT_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(strcpy, strcat, strlen)

typedef void* HINSTANCE_0041f8f0_TdrWip;
typedef void* HWND_0041f8f0_TdrWip;
typedef unsigned int (__stdcall *StrlenFn_0041f8f0_TdrWip)(const char* text);

extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    HINSTANCE_0041f8f0_TdrWip instance,
    unsigned int resource_id,
    char* buffer,
    int buffer_count);

extern "C" unsigned int __cdecl strlen(const char* text);

extern "C" HINSTANCE_0041f8f0_TdrWip g_appInstance;

extern "C" char g_talkDialogResponsePrefix_00439fb0[] = "";
extern "C" char g_talkDialogResponseSuffix_0043919c[] = "";
extern "C" char g_talkDialogCaption_00439f98[] = "";
extern "C" StrlenFn_0041f8f0_TdrWip PTR_strlen_0041f8f0_TdrWip = 0;

extern "C" int __cdecl OtRunSharedMessageDialog_00401e70_RealCpp(
    HWND_0041f8f0_TdrWip parent_window,
    void* message_text,
    void* caption_text,
    int use_alternate_template);

#pragma optimize("s", off)
#pragma optimize("t", on)

// 0041f8f0
//
// Builds a talk response message from a fixed prefix, resource string
// (response_id + 0x1f4), and fixed suffix, then shows it in the shared message
// dialog.
extern "C" int __cdecl OtTalkDialogResponsePaint_0001f8f0_TrailWip(
    int response_id,
    HWND_0041f8f0_TdrWip parent_window)
{
    char text[100];
    char* cursor;
    char* suffix;
    int remaining;

    strcpy(text, g_talkDialogResponsePrefix_00439fb0);
    cursor = text + strlen(text);
    remaining = sizeof(text) - strlen(text);
    suffix = g_talkDialogResponseSuffix_0043919c;

    LoadStringA(
        g_appInstance,
        response_id + 0x1f4,
        cursor,
        remaining);

    PTR_strlen_0041f8f0_TdrWip(cursor);
    strcat(text, suffix);

    return OtRunSharedMessageDialog_00401e70_RealCpp(
        parent_window,
        text,
        const_cast<char*>(g_talkDialogCaption_00439f98),
        0);
}

#pragma optimize("", on)

#endif
