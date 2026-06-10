// 2026-06-05 reccmp-guided semantic recovery WIP for
// OtPaintHuntResultsText @ 0x004027b0.
//
// Default-disabled. Enable only for focused local diffs with:
//   /DOTWIN_ENABLE_PAINT_HUNT_RESULTS_TEXT_20260605_RECCMP_WIP=1

#ifndef OTWIN_ENABLE_PAINT_HUNT_RESULTS_TEXT_20260605_RECCMP_WIP
#define OTWIN_ENABLE_PAINT_HUNT_RESULTS_TEXT_20260605_RECCMP_WIP 0
#endif

#if OTWIN_ENABLE_PAINT_HUNT_RESULTS_TEXT_20260605_RECCMP_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <stdlib.h>
#include <string.h>

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma intrinsic(strlen, strcat, memset)

#pragma pack(push, 1)
struct OtRect_004027b0_20260605 {
    long left;
    long top;
    long right;
    long bottom;
};

struct OtTextMetricA_004027b0_20260605 {
    long tmHeight;
    unsigned char reserved[52];
};

struct OtPaintStruct_004027b0_20260605 {
    void* hdc;
    int erase;
    OtRect_004027b0_20260605 paint_rect;
    int restore;
    int inc_update;
    unsigned char rgb_reserved[32];
};

struct OtHuntResultsState_004027b0_20260605 {
    int shots_fired;
    int pounds_total;
    int carrying_capacity;
    int pounds_kept;
};
#pragma pack(pop)

typedef void* HINSTANCE_004027b0_20260605;

extern "C" __declspec(dllimport) void* __stdcall BeginPaint(
    void* window,
    OtPaintStruct_004027b0_20260605* paint);
extern "C" __declspec(dllimport) int __stdcall EndPaint(
    void* window,
    const OtPaintStruct_004027b0_20260605* paint);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(
    void* window,
    OtRect_004027b0_20260605* rect);
extern "C" __declspec(dllimport) int __stdcall GetTextMetricsA(
    void* dc,
    OtTextMetricA_004027b0_20260605* metrics);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(
    void* dc,
    int mode);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    HINSTANCE_004027b0_20260605 instance,
    unsigned int resource_id,
    char* buffer,
    int buffer_length);
extern "C" __declspec(dllimport) int __stdcall DrawTextA(
    void* dc,
    const char* text,
    int text_length,
    OtRect_004027b0_20260605* rect,
    unsigned int format);

extern "C" HINSTANCE_004027b0_20260605 DAT_004390a8 = 0;
extern "C" void* DAT_00439d58 = 0;
extern "C" const char DAT_0043919c_004027b0_20260605[] = "";

#define DAT_0043919c DAT_0043919c_004027b0_20260605

extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(
    const void* party);

#pragma optimize("s", off)
#pragma optimize("t", on)

#define OT_CLEAR_NUMBER_004027B0(buffer) \
    ((long*)(buffer))[0] = 0;            \
    ((long*)(buffer))[1] = 0;            \
    ((long*)(buffer))[2] = 0;            \
    ((long*)(buffer))[3] = 0;            \
    ((long*)(buffer))[4] = 0

#define OT_APPEND_RESOURCE_004027B0(buffer, resource_id) \
    LoadStringA(                                         \
        DAT_004390a8,                                    \
        (resource_id),                                   \
        (buffer) + strlen(buffer),                       \
        200 - strlen(buffer))

extern "C" void __cdecl
OtPaintHuntResultsText_000027b0_20260605_ReccmpWip(
    void* dialog,
    OtHuntResultsState_004027b0_20260605* results)
{
    void* dc;
    register OtHuntResultsState_004027b0_20260605* state;
    char number[20];
    OtRect_004027b0_20260605 rect;
    char text[200];
    OtTextMetricA_004027b0_20260605 metrics;
    OtPaintStruct_004027b0_20260605 paint;
    unsigned int kept_pounds;
    int shots_fired;
    unsigned int message_resource;
    int draw_height;

    dc = BeginPaint(dialog, &paint);
    GetClientRect(dialog, &rect);
    GetTextMetricsA(dc, &metrics);
    SetBkMode(dc, 1);

    state = results;

    if (state->pounds_total == 0) {
        LoadStringA(DAT_004390a8, 0x3b6, text, 200);
    } else {
        int pounds_total = state->pounds_total;
        message_resource = 0x3b9;
        OT_CLEAR_NUMBER_004027B0(number);
        _itoa(pounds_total, number, 10);
        if ((unsigned int)(pounds_total - 1) >= 1) {
            --message_resource;
        }
        LoadStringA(DAT_004390a8, 0x3b7, text, 200);
        strcat(text, number);
        OT_APPEND_RESOURCE_004027B0(
            text,
            message_resource);
    }

    kept_pounds = state->pounds_kept;
    if ((unsigned int)state->pounds_total == kept_pounds) {
        strcat(text, DAT_0043919c);
    } else if ((unsigned int)state->carrying_capacity > kept_pounds) {
        if (kept_pounds == 0) {
            OT_APPEND_RESOURCE_004027B0(text, 0x3be);
        } else {
            message_resource = 0x3c1;
            OT_CLEAR_NUMBER_004027B0(number);
            _itoa(kept_pounds, number, 10);
            if ((unsigned int)(state->pounds_kept - 1) >= 1) {
                --message_resource;
            }
            OT_APPEND_RESOURCE_004027B0(text, 0x3bf);
            strcat(text, number);
            OT_APPEND_RESOURCE_004027B0(
                text,
                message_resource);
        }
    } else {
        if ((unsigned int)state->pounds_total > kept_pounds) {
            OT_CLEAR_NUMBER_004027B0(number);
            _itoa(kept_pounds, number, 10);
            OT_APPEND_RESOURCE_004027B0(text, 0x3ba);
            strcat(text, number);
            OT_APPEND_RESOURCE_004027B0(text, 0x3bb);

            if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) > 1) {
                OT_APPEND_RESOURCE_004027B0(text, 0x3bc);
            } else {
                OT_APPEND_RESOURCE_004027B0(text, 0x3bd);
            }
        }
    }

    draw_height = DrawTextA(dc, text, strlen(text), &rect, 0x11);
    rect.top += metrics.tmHeight + draw_height;

    memset(text, 0, sizeof(text));

    shots_fired = state->shots_fired;
    if (shots_fired == 0) {
        LoadStringA(DAT_004390a8, 0x3c5, text, 200);
    } else {
        message_resource = 0x3c4;
        OT_CLEAR_NUMBER_004027B0(number);
        _itoa(shots_fired, number, 10);
        LoadStringA(DAT_004390a8, 0x3c2, text, 200);
        strcat(text, number);
        if ((unsigned int)(state->shots_fired - 1) >= 1) {
            --message_resource;
        }
        OT_APPEND_RESOURCE_004027B0(
            text,
            message_resource);
    }

    draw_height = DrawTextA(dc, text, strlen(text), &rect, 0x11);
    if (state->pounds_total != 0) {
        rect.top += metrics.tmHeight + draw_height;
        memset(text, 0, sizeof(text));
        LoadStringA(DAT_004390a8, 0x3c6, text, 200);
        DrawTextA(dc, text, strlen(text), &rect, 0x11);
    }

    EndPaint(dialog, &paint);
}

#pragma optimize("", on)

#endif
