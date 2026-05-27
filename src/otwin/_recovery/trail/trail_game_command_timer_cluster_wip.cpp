// Isolated source-shaping candidates for the trail game command/timer cluster.
//
// These deliberately use alternate symbols so the existing manifest WIP rows
// remain owned by src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp while
// this file explores byte-closeable readable C++ for the real trail listbox
// helpers.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(memcmp, memcpy, memset, strcmp)

typedef void* HWND_0042fc30;
typedef void* HDC_0042fc30;
typedef void* HBRUSH_0042fc30;
typedef void* HGDIOBJ_0042fc30;
typedef unsigned long COLORREF_0042fc30;
typedef unsigned int UINT_0042fc30;
typedef unsigned int WPARAM_0042fc30;
typedef long LPARAM_0042fc30;
typedef long LRESULT_0042fc30;
typedef long LONG_0042fc30;

struct Rect_0042fc30 {
    long left;
    long top;
    long right;
    long bottom;
};

struct Point_0042fc30 {
    long x;
    long y;
};

struct TextMetricA_0042fc30 {
    long tmHeight;
    long tmAscent;
    long tmDescent;
    long tmInternalLeading;
    long tmExternalLeading;
    long tmAveCharWidth;
    long tmMaxCharWidth;
    long tmWeight;
    unsigned char tmItalic;
    unsigned char tmUnderlined;
    unsigned char tmStruckOut;
    unsigned char tmFirstChar;
    unsigned char tmLastChar;
    unsigned char tmDefaultChar;
    unsigned char tmBreakChar;
    unsigned char tmPitchAndFamily;
    unsigned char tmCharSet;
    long tmOverhang;
    long tmDigitizedAspectX;
    long tmDigitizedAspectY;
};

struct TrailGameListEntry_0042fc30 {
    char primary[20];
    char secondary[11];
};

struct TrailGameScoreList_0042fc30 {
    int count;
    TrailGameListEntry_0042fc30 entries[10];

    int InsertRankedScore_Wip(int primary_value, int secondary_value);
    int InsertRankedScoreTrailMicro1(int primary_value, int secondary_value);
    int InsertRankedScoreTrailMicro2(int primary_value, int secondary_value);
    int InsertRankedScoreTrailMicro3(int primary_value, int secondary_value);
    int InsertRankedScoreTrailMicro4(int primary_value, int secondary_value);
    int InsertRankedScoreTrailMicro5(int primary_value, int secondary_value);
    int InsertRankedScoreTrailMicro6(int primary_value, int secondary_value);
    int InsertRankedScoreTrailMicro7(int primary_value, int secondary_value);
    int InsertRankedScoreTrailMicro8(int primary_value, int secondary_value);
    int InsertRankedScoreTrailMicro9(int primary_value, int secondary_value);
    void OtTrailGameRemoveScoreAt_0042fc30(int index);
    void OtTrailGameClearScores_Wip();
    int LoadScoreList_Wip();
    int LoadScoreListTrailMicro1();
    int LoadScoreListTrailMicro2();
    int LoadScoreListTrailMicro3();
    int LoadScoreListTrailMicro4();
    int LoadScoreListTrailMicro5();
    int LoadScoreListTrailMicro6();
    int LoadScoreListTrailMicro7();
    int LoadScoreListTrailMicro8();
    void RepaintScoreList_Wip();
    void SaveScoreListTrailMicro1();
    void SaveScoreListTrailMicro2();
};

struct TrailGameDrawItem_00430000 {
    unsigned int control_type;
    unsigned int control_id;
    unsigned int item_id;
    unsigned int item_action;
    unsigned int item_state;
    HWND_0042fc30 item_window;
    HDC_0042fc30 dc;
    Rect_0042fc30 item_rect;
    long item_data;
};

extern "C" int __cdecl OtParseTrailScoreText_0042fc30(const char* text)
{
    int value = 0;
    while (*text >= '0' && *text <= '9') {
        value = value * 10 + (*text - '0');
        ++text;
    }
    return value;
}

extern "C" int __cdecl wsprintfA(char* buffer, const char* format, ...);
extern "C" int (__cdecl *PTR_wsprintfA_0042fc30)(
    char* buffer,
    const char* format,
    ...) = 0;
extern "C" char* __cdecl _itoa(int value, char* buffer, int radix);
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(
    const char* section,
    const char* key,
    const char* value,
    const char* file_name);
extern "C" int (__stdcall *PTR_GetPrivateProfileStringA_0042fc30)(
    const char* section,
    const char* key,
    const char* default_value,
    char* buffer,
    int buffer_size,
    const char* file_name) = 0;
extern "C" HDC_0042fc30 g_trailScoreProfilePath_0042fc30 = 0;

extern "C" LONG_0042fc30 (__stdcall *PTR_GetWindowLongA_0042fc30)(
    HWND_0042fc30 window,
    int index) = 0;
extern "C" COLORREF_0042fc30 (__stdcall *PTR_GetTextColor_0042fc30)(
    HDC_0042fc30 dc) = 0;
extern "C" COLORREF_0042fc30 (__stdcall *PTR_GetBkColor_0042fc30)(
    HDC_0042fc30 dc) = 0;
extern "C" COLORREF_0042fc30 (__stdcall *PTR_GetSysColor_0042fc30)(
    int index) = 0;
extern "C" COLORREF_0042fc30 (__stdcall *PTR_SetTextColor_0042fc30)(
    HDC_0042fc30 dc,
    COLORREF_0042fc30 color) = 0;
extern "C" COLORREF_0042fc30 (__stdcall *PTR_SetBkColor_0042fc30)(
    HDC_0042fc30 dc,
    COLORREF_0042fc30 color) = 0;
extern "C" HBRUSH_0042fc30 (__stdcall *PTR_CreateSolidBrush_0042fc30)(
    COLORREF_0042fc30 color) = 0;
extern "C" int (__stdcall *PTR_FillRect_0042fc30)(
    HDC_0042fc30 dc,
    const Rect_0042fc30* rect,
    HBRUSH_0042fc30 brush) = 0;
extern "C" int (__stdcall *PTR_DeleteObject_0042fc30)(HGDIOBJ_0042fc30 object) = 0;
extern "C" int (__stdcall *PTR_DrawTextA_0042fc30)(
    HDC_0042fc30 dc,
    const char* text,
    int count,
    Rect_0042fc30* rect,
    unsigned int format) = 0;
extern "C" LRESULT_0042fc30 (__stdcall *PTR_SendMessageA_0042fc30)(
    HWND_0042fc30 window,
    unsigned int message,
    WPARAM_0042fc30 wparam,
    LPARAM_0042fc30 lparam) = 0;
extern "C" HWND_0042fc30 (__stdcall *PTR_GetDlgItem_0042fc30)(
    HWND_0042fc30 window,
    int control_id) = 0;
extern "C" int (__stdcall *PTR_EnableWindow_0042fc30)(
    HWND_0042fc30 window,
    int enabled) = 0;

extern "C" int (__stdcall *PTR_GetWindowRect_00430180)(
    HWND_0042fc30 window,
    Rect_0042fc30* rect) = 0;
extern "C" HWND_0042fc30 (__stdcall *PTR_GetParent_00430180)(HWND_0042fc30 window) = 0;
extern "C" int (__stdcall *PTR_GetClientRect_00430180)(
    HWND_0042fc30 window,
    Rect_0042fc30* rect) = 0;
extern "C" int (__stdcall *PTR_ClientToScreen_00430180)(
    HWND_0042fc30 window,
    Point_0042fc30* point) = 0;
extern "C" int (__stdcall *PTR_SetWindowPos_00430180)(
    HWND_0042fc30 window,
    HWND_0042fc30 after,
    int x,
    int y,
    int cx,
    int cy,
    unsigned int flags) = 0;
extern "C" int __cdecl OtLoadTrailGameScoreResource_00430180(int resource_id)
{
    return resource_id != 0;
}

extern "C" TrailGameScoreList_0042fc30* __cdecl OtAllocTrailGameScoreList_00430180()
{
    return 0;
}

extern "C" int (__stdcall *PTR_MessageBoxA_00430180)(
    HWND_0042fc30 window,
    const char* text,
    const char* caption,
    unsigned int type) = 0;
extern "C" LONG_0042fc30 (__stdcall *PTR_SetWindowLongA_00430180)(
    HWND_0042fc30 window,
    int index,
    LONG_0042fc30 new_long) = 0;
extern "C" HDC_0042fc30 (__stdcall *PTR_GetDC_00430180)(HWND_0042fc30 window) = 0;
extern "C" int (__stdcall *PTR_GetTextMetricsA_00430180)(
    HDC_0042fc30 dc,
    TextMetricA_0042fc30* metrics) = 0;
extern "C" int (__stdcall *PTR_ReleaseDC_00430180)(
    HWND_0042fc30 window,
    HDC_0042fc30 dc) = 0;
extern "C" int (__stdcall *PTR_GetSystemMetrics_00430180)(int index) = 0;
extern "C" HWND_0042fc30 (__stdcall *PTR_CreateWindowExA_00430180)(
    unsigned long extended_style,
    const char* class_name,
    const char* window_name,
    unsigned long style,
    int x,
    int y,
    int width,
    int height,
    HWND_0042fc30 parent,
    void* menu,
    void* instance,
    void* param) = 0;

extern "C" const char g_trailScoreIniSection_0042fc30[] = "OTWIN";
extern "C" const char g_trailScoreLegendSection_0042ff00[] = "List of Legends";
extern "C" const char g_trailScoreLegendKeyPrefix_0042ff00[] = "legend";
extern "C" const char g_trailScoreLegendScratchText_0042ff00[] = "name score";
extern "C" const char g_trailScoreNumberKey_0042ff00[] = "number";
extern "C" const char g_trailScoreCountKey_0042fc30[] = "Count";
extern "C" const char g_trailScoreDefaultCount_0042fc30[] = "0";
extern "C" const char g_trailScoreNameFormat_0042fc30[] = "%d";
extern "C" const char g_trailScoreScoreFormat_0042fc30[] = "%d";
extern "C" const char g_trailScoreKeyBuffer_0042fc30[] = "";
extern "C" const char g_trailScoreEmptyText_0042fc30[] = "";
extern "C" const char g_trailGameListBoxClass_00430180[] = "LISTBOX";
extern "C" const char g_trailGameMemoryErrorText_00430180[] =
    "Can't allocate memory for the list box.";
extern "C" const char g_trailGameDialogCaption_00430180[] = "";
extern "C" void* g_appInstance;

#pragma optimize("s", off)
#pragma optimize("t", on)

int TrailGameScoreList_0042fc30::InsertRankedScore_Wip(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreList_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    while (index < list->count && inserted == 0) {
        if (secondary_value > OtParseTrailScoreText_0042fc30(cursor)) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        }
    }

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->OtTrailGameRemoveScoreAt_0042fc30(9);
        }

        int old_count = list->count++;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        memset(&list->entries[index], 0, sizeof(TrailGameListEntry_0042fc30));
        wsprintfA(
            list->entries[index].primary,
            g_trailScoreNameFormat_0042fc30,
            primary_value);
        wsprintfA(
            list->entries[index].secondary,
            g_trailScoreScoreFormat_0042fc30,
            secondary_value);
        list->RepaintScoreList_Wip();
    }

    return inserted;
}

int TrailGameScoreList_0042fc30::InsertRankedScoreTrailMicro1(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreList_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        if (secondary_value <= OtParseTrailScoreText_0042fc30(cursor)) {
            cursor += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        } else {
            inserted = 1;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->OtTrailGameRemoveScoreAt_0042fc30(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        if (old_count <= index) {
            goto shifted_scores_micro4;
        }
        do {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        } while (old_count != index);

shifted_scores_micro4:
        memset(&list->entries[index], 0, sizeof(TrailGameListEntry_0042fc30));
        int (__cdecl *format_score)(char*, const char*, ...) =
            PTR_wsprintfA_0042fc30;
        format_score(
            list->entries[index].primary,
            g_trailScoreNameFormat_0042fc30,
            primary_value);
        format_score(
            list->entries[index].secondary,
            g_trailScoreScoreFormat_0042fc30,
            secondary_value);
        list->RepaintScoreList_Wip();
    }

    return inserted;
}

int TrailGameScoreList_0042fc30::InsertRankedScoreTrailMicro2(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreList_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        if (secondary_value > OtParseTrailScoreText_0042fc30(cursor)) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->OtTrailGameRemoveScoreAt_0042fc30(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        memset(&list->entries[index], 0, sizeof(TrailGameListEntry_0042fc30));
        int first_value = primary_value;
        int (__cdecl *format_score)(char*, const char*, ...) =
            PTR_wsprintfA_0042fc30;
        format_score(
            list->entries[index].primary,
            g_trailScoreNameFormat_0042fc30,
            first_value);
        int second_value = secondary_value;
        format_score(
            list->entries[index].secondary,
            g_trailScoreScoreFormat_0042fc30,
            second_value);
        list->RepaintScoreList_Wip();
    }

    return inserted;
}

int TrailGameScoreList_0042fc30::InsertRankedScoreTrailMicro3(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreList_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        int parsed_score = OtParseTrailScoreText_0042fc30(cursor);
        if (secondary_value <= parsed_score) {
            cursor += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        } else {
            inserted = 1;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->OtTrailGameRemoveScoreAt_0042fc30(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        memset(&list->entries[index], 0, sizeof(TrailGameListEntry_0042fc30));
        int first_value = primary_value;
        int (__cdecl *format_score)(char*, const char*, ...) =
            PTR_wsprintfA_0042fc30;
        format_score(
            list->entries[index].primary,
            g_trailScoreNameFormat_0042fc30,
            first_value);
        int second_value = secondary_value;
        format_score(
            list->entries[index].secondary,
            g_trailScoreScoreFormat_0042fc30,
            second_value);
        list->RepaintScoreList_Wip();
    }

    return inserted;
}

int TrailGameScoreList_0042fc30::InsertRankedScoreTrailMicro4(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreList_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        int parsed_score = OtParseTrailScoreText_0042fc30(cursor);
        if (secondary_value > parsed_score) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->OtTrailGameRemoveScoreAt_0042fc30(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        memset(&list->entries[index], 0, sizeof(TrailGameListEntry_0042fc30));
        int first_value = primary_value;
        int (__cdecl *format_score)(char*, const char*, ...) =
            PTR_wsprintfA_0042fc30;
        format_score(
            list->entries[index].primary,
            g_trailScoreNameFormat_0042fc30,
            first_value);
        int second_value = secondary_value;
        format_score(
            list->entries[index].secondary,
            g_trailScoreScoreFormat_0042fc30,
            second_value);
        list->RepaintScoreList_Wip();
    }

    return inserted;
}

int TrailGameScoreList_0042fc30::InsertRankedScoreTrailMicro5(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreList_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;
    int* secondary_value_slot = &secondary_value;

    do {
        int parsed_score = OtParseTrailScoreText_0042fc30(cursor);
        if (*secondary_value_slot <= parsed_score) {
            cursor += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        } else {
            inserted = 1;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->OtTrailGameRemoveScoreAt_0042fc30(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (index < old_count) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        memset(&list->entries[index], 0, sizeof(TrailGameListEntry_0042fc30));
        register int first_value = primary_value;
        int (__cdecl *format_score)(char*, const char*, ...);
        format_score = PTR_wsprintfA_0042fc30;
        format_score(
            list->entries[index].primary,
            g_trailScoreNameFormat_0042fc30,
            first_value);
        register int second_value = secondary_value;
        format_score(
            list->entries[index].secondary,
            g_trailScoreScoreFormat_0042fc30,
            second_value);
        list->RepaintScoreList_Wip();
    }

    return inserted;
}

int TrailGameScoreList_0042fc30::InsertRankedScoreTrailMicro6(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreList_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;
    int* secondary_value_slot = &secondary_value;

    do {
        int parsed_score = OtParseTrailScoreText_0042fc30(cursor);
        if (*secondary_value_slot <= parsed_score) {
            cursor += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        } else {
            inserted = 1;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->OtTrailGameRemoveScoreAt_0042fc30(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (index < old_count) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        memset(&list->entries[index], 0, sizeof(TrailGameListEntry_0042fc30));
        int first_value = primary_value;
        int (__cdecl *format_score)(char*, const char*, ...);
        format_score = PTR_wsprintfA_0042fc30;
        format_score(
            list->entries[index].primary,
            g_trailScoreNameFormat_0042fc30,
            first_value);
        int second_value = secondary_value;
        format_score(
            list->entries[index].secondary,
            g_trailScoreScoreFormat_0042fc30,
            second_value);
        list->RepaintScoreList_Wip();
    }

    return inserted;
}

int TrailGameScoreList_0042fc30::InsertRankedScoreTrailMicro7(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreList_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        int parsed_score = OtParseTrailScoreText_0042fc30(cursor);
        if (secondary_value > parsed_score) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->OtTrailGameRemoveScoreAt_0042fc30(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        memset(&list->entries[index], 0, sizeof(TrailGameListEntry_0042fc30));
        register int first_value = primary_value;
        int (__cdecl *format_score)(char*, const char*, ...) =
            PTR_wsprintfA_0042fc30;
        format_score(
            list->entries[index].primary,
            g_trailScoreNameFormat_0042fc30,
            first_value);
        register int second_value = secondary_value;
        format_score(
            list->entries[index].secondary,
            g_trailScoreScoreFormat_0042fc30,
            second_value);
        list->RepaintScoreList_Wip();
    }

    return inserted;
}

int TrailGameScoreList_0042fc30::InsertRankedScoreTrailMicro8(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreList_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        int parsed_score = OtParseTrailScoreText_0042fc30(cursor);
        if (secondary_value > parsed_score) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->OtTrailGameRemoveScoreAt_0042fc30(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        memset(&list->entries[index], 0, sizeof(TrailGameListEntry_0042fc30));
        int first_value = primary_value;
        int (__cdecl *format_score)(char*, const char*, ...) =
            PTR_wsprintfA_0042fc30;
        format_score(
            list->entries[index].primary,
            g_trailScoreNameFormat_0042fc30,
            first_value);
        register int second_value = secondary_value;
        format_score(
            list->entries[index].secondary,
            g_trailScoreScoreFormat_0042fc30,
            second_value);
        list->RepaintScoreList_Wip();
    }

    return inserted;
}

int TrailGameScoreList_0042fc30::InsertRankedScoreTrailMicro9(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreList_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        int parsed_score = OtParseTrailScoreText_0042fc30(cursor);
        if (secondary_value > parsed_score) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->OtTrailGameRemoveScoreAt_0042fc30(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        memset(&list->entries[index], 0, sizeof(TrailGameListEntry_0042fc30));
        register int first_value = primary_value;
        int (__cdecl *format_score)(char*, const char*, ...);
        format_score = PTR_wsprintfA_0042fc30;
        format_score(
            list->entries[index].primary,
            g_trailScoreNameFormat_0042fc30,
            first_value);
        int second_value = secondary_value;
        format_score(
            list->entries[index].secondary,
            g_trailScoreScoreFormat_0042fc30,
            second_value);
        list->RepaintScoreList_Wip();
    }

    return inserted;
}

void TrailGameScoreList_0042fc30::OtTrailGameRemoveScoreAt_0042fc30(int index)
{
    register TrailGameScoreList_0042fc30* list = this;

    if (index < list->count) {
        while (index + 1 < list->count) {
            list->entries[index] = list->entries[index + 1];
            ++index;
        }
        --list->count;
        memset(
            &list->entries[list->count],
            0,
            sizeof(TrailGameListEntry_0042fc30));
    }
}

void TrailGameScoreList_0042fc30::OtTrailGameClearScores_Wip()
{
    register TrailGameScoreList_0042fc30* list = this;
    register TrailGameListEntry_0042fc30* entry = list->entries;
    int index = 0;

    list->count = 0;
    do {
        memset(entry, 0, sizeof(TrailGameListEntry_0042fc30));
        ++entry;
        ++index;
    } while (index < 10);
}

int TrailGameScoreList_0042fc30::LoadScoreList_Wip()
{
    register TrailGameScoreList_0042fc30* list = this;
    int loaded = 1;
    char count_text[4];

    PTR_GetPrivateProfileStringA_0042fc30(
        g_trailScoreIniSection_0042fc30,
        g_trailScoreCountKey_0042fc30,
        g_trailScoreDefaultCount_0042fc30,
        count_text,
        3,
        (const char*)g_trailScoreProfilePath_0042fc30);

    if (strcmp(count_text, g_trailScoreDefaultCount_0042fc30) == 0) {
        list->OtTrailGameClearScores_Wip();
        list->RepaintScoreList_Wip();
        return loaded;
    }

    list->count = OtParseTrailScoreText_0042fc30(count_text);
    if (list->count > 10) {
        list->count = 10;
    }

    int index = 0;
    if (list->count > 0) {
        register char* entry = list->entries[0].primary;
        do {
            _itoa(index, (char*)g_trailScoreKeyBuffer_0042fc30, 10);
            if (PTR_GetPrivateProfileStringA_0042fc30(
                    g_trailScoreIniSection_0042fc30,
                    g_trailScoreKeyBuffer_0042fc30,
                    g_trailScoreEmptyText_0042fc30,
                    entry,
                    sizeof(TrailGameListEntry_0042fc30),
                    (const char*)g_trailScoreProfilePath_0042fc30) == 0) {
                loaded = 0;
            }
            entry += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        } while (index < list->count);
    }

    return loaded;
}

int TrailGameScoreList_0042fc30::LoadScoreListTrailMicro1()
{
    register TrailGameScoreList_0042fc30* list = this;
    register int loaded = 1;
    char count_text[4];

    PTR_GetPrivateProfileStringA_0042fc30(
        g_trailScoreIniSection_0042fc30,
        g_trailScoreCountKey_0042fc30,
        g_trailScoreDefaultCount_0042fc30,
        count_text,
        3,
        (const char*)g_trailScoreProfilePath_0042fc30);

    if (strcmp(count_text, g_trailScoreDefaultCount_0042fc30) == 0) {
        list->OtTrailGameClearScores_Wip();
        list->RepaintScoreList_Wip();
        return loaded;
    }

    list->count = OtParseTrailScoreText_0042fc30(count_text);
    if (list->count > 10) {
        list->count = 10;
    }

    int index = 0;
    if (list->count > 0) {
        register char* entry = list->entries[0].primary;
        do {
            _itoa(index, (char*)g_trailScoreKeyBuffer_0042fc30, 10);
            if (PTR_GetPrivateProfileStringA_0042fc30(
                    g_trailScoreIniSection_0042fc30,
                    g_trailScoreKeyBuffer_0042fc30,
                    g_trailScoreEmptyText_0042fc30,
                    entry,
                    sizeof(TrailGameListEntry_0042fc30),
                    (const char*)g_trailScoreProfilePath_0042fc30) == 0) {
                loaded = 0;
            }
            entry += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        } while (index < list->count);
    }

    return loaded;
}

int TrailGameScoreList_0042fc30::LoadScoreListTrailMicro2()
{
    register TrailGameScoreList_0042fc30* list = this;
    register int loaded = 1;
    char count_text[4];

    PTR_GetPrivateProfileStringA_0042fc30(
        g_trailScoreIniSection_0042fc30,
        g_trailScoreCountKey_0042fc30,
        g_trailScoreDefaultCount_0042fc30,
        count_text,
        3,
        (const char*)g_trailScoreProfilePath_0042fc30);

    if (strcmp(count_text, g_trailScoreDefaultCount_0042fc30) == 0) {
        list->OtTrailGameClearScores_Wip();
        list->RepaintScoreList_Wip();
        return loaded;
    }

    list->count = OtParseTrailScoreText_0042fc30(count_text);
    if (list->count > 10) {
        list->count = 10;
    }

    register int index = 0;
    if (list->count > 0) {
        char* entry = list->entries[0].primary;
        do {
            _itoa(index, (char*)g_trailScoreKeyBuffer_0042fc30, 10);
            if (PTR_GetPrivateProfileStringA_0042fc30(
                    g_trailScoreIniSection_0042fc30,
                    g_trailScoreKeyBuffer_0042fc30,
                    g_trailScoreEmptyText_0042fc30,
                    entry,
                    sizeof(TrailGameListEntry_0042fc30),
                    (const char*)g_trailScoreProfilePath_0042fc30) == 0) {
                loaded = 0;
            }
            entry += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        } while (index < list->count);
    }

    return loaded;
}

int TrailGameScoreList_0042fc30::LoadScoreListTrailMicro3()
{
    register TrailGameScoreList_0042fc30* list = this;
    register int loaded = 1;
    char count_text[4];
    int index;
    register char* entry;

    PTR_GetPrivateProfileStringA_0042fc30(
        g_trailScoreIniSection_0042fc30,
        g_trailScoreCountKey_0042fc30,
        g_trailScoreDefaultCount_0042fc30,
        count_text,
        3,
        (const char*)g_trailScoreProfilePath_0042fc30);

    if (strcmp(count_text, g_trailScoreDefaultCount_0042fc30) == 0) {
        list->OtTrailGameClearScores_Wip();
        list->RepaintScoreList_Wip();
        goto done;
    }

    list->count = OtParseTrailScoreText_0042fc30(count_text);
    if (list->count > 10) {
        list->count = 10;
    }

    index = 0;
    if (list->count > 0) {
        entry = list->entries[0].primary;
        do {
            _itoa(index, (char*)g_trailScoreKeyBuffer_0042fc30, 10);
            if (PTR_GetPrivateProfileStringA_0042fc30(
                    g_trailScoreIniSection_0042fc30,
                    g_trailScoreKeyBuffer_0042fc30,
                    g_trailScoreEmptyText_0042fc30,
                    entry,
                    sizeof(TrailGameListEntry_0042fc30),
                    (const char*)g_trailScoreProfilePath_0042fc30) == 0) {
                loaded = 0;
            }
            entry += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        } while (index < list->count);
    }

done:
    return loaded;
}

int TrailGameScoreList_0042fc30::LoadScoreListTrailMicro4()
{
    register TrailGameScoreList_0042fc30* list = this;
    register int loaded = 1;
    char count_text[4];
    register int index;
    char* entry;

    PTR_GetPrivateProfileStringA_0042fc30(
        g_trailScoreIniSection_0042fc30,
        g_trailScoreCountKey_0042fc30,
        g_trailScoreDefaultCount_0042fc30,
        count_text,
        3,
        (const char*)g_trailScoreProfilePath_0042fc30);

    if (strcmp(count_text, g_trailScoreDefaultCount_0042fc30) == 0) {
        list->OtTrailGameClearScores_Wip();
        list->RepaintScoreList_Wip();
        goto done;
    }

    list->count = OtParseTrailScoreText_0042fc30(count_text);
    if (list->count > 10) {
        list->count = 10;
    }

    index = 0;
    if (list->count > 0) {
        entry = list->entries[0].primary;
        do {
            _itoa(index, (char*)g_trailScoreKeyBuffer_0042fc30, 10);
            if (PTR_GetPrivateProfileStringA_0042fc30(
                    g_trailScoreIniSection_0042fc30,
                    g_trailScoreKeyBuffer_0042fc30,
                    g_trailScoreEmptyText_0042fc30,
                    entry,
                    sizeof(TrailGameListEntry_0042fc30),
                    (const char*)g_trailScoreProfilePath_0042fc30) == 0) {
                loaded = 0;
            }
            entry += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        } while (index < list->count);
    }

done:
    return loaded;
}

int TrailGameScoreList_0042fc30::LoadScoreListTrailMicro5()
{
    register TrailGameScoreList_0042fc30* list = this;
    register int loaded = 1;
    char count_text[4];
    char* entry;
    int index;

    PTR_GetPrivateProfileStringA_0042fc30(
        g_trailScoreIniSection_0042fc30,
        g_trailScoreCountKey_0042fc30,
        g_trailScoreDefaultCount_0042fc30,
        count_text,
        3,
        (const char*)g_trailScoreProfilePath_0042fc30);

    if (strcmp(count_text, g_trailScoreDefaultCount_0042fc30) == 0) {
        list->OtTrailGameClearScores_Wip();
        list->RepaintScoreList_Wip();
        goto done;
    }

    list->count = OtParseTrailScoreText_0042fc30(count_text);
    if (list->count > 10) {
        list->count = 10;
    }

    index = 0;
    if (list->count > 0) {
        entry = list->entries[0].primary;
        do {
            _itoa(index, (char*)g_trailScoreKeyBuffer_0042fc30, 10);
            if (PTR_GetPrivateProfileStringA_0042fc30(
                    g_trailScoreIniSection_0042fc30,
                    g_trailScoreKeyBuffer_0042fc30,
                    g_trailScoreEmptyText_0042fc30,
                    entry,
                    sizeof(TrailGameListEntry_0042fc30),
                    (const char*)g_trailScoreProfilePath_0042fc30) == 0) {
                loaded = 0;
            }
            entry += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        } while (index < list->count);
    }

done:
    return loaded;
}

int TrailGameScoreList_0042fc30::LoadScoreListTrailMicro6()
{
    register TrailGameScoreList_0042fc30* list = this;
    register int loaded = 1;
    char count_text[4];
    register char* entry;
    register int index;

    PTR_GetPrivateProfileStringA_0042fc30(
        g_trailScoreIniSection_0042fc30,
        g_trailScoreCountKey_0042fc30,
        g_trailScoreDefaultCount_0042fc30,
        count_text,
        3,
        (const char*)g_trailScoreProfilePath_0042fc30);

    if (strcmp(count_text, g_trailScoreDefaultCount_0042fc30) == 0) {
        list->OtTrailGameClearScores_Wip();
        list->RepaintScoreList_Wip();
        goto done;
    }

    list->count = OtParseTrailScoreText_0042fc30(count_text);
    if (list->count > 10) {
        list->count = 10;
    }

    index = 0;
    if (list->count > 0) {
        entry = list->entries[0].primary;
        do {
            _itoa(index, (char*)g_trailScoreKeyBuffer_0042fc30, 10);
            if (PTR_GetPrivateProfileStringA_0042fc30(
                    g_trailScoreIniSection_0042fc30,
                    g_trailScoreKeyBuffer_0042fc30,
                    g_trailScoreEmptyText_0042fc30,
                    entry,
                    sizeof(TrailGameListEntry_0042fc30),
                    (const char*)g_trailScoreProfilePath_0042fc30) == 0) {
                loaded = 0;
            }
            entry += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        } while (index < list->count);
    }

done:
    return loaded;
}

int TrailGameScoreList_0042fc30::LoadScoreListTrailMicro7()
{
    register TrailGameScoreList_0042fc30* list = this;
    register int loaded = 1;
    char count_text[4];
    char* entry;
    int index;

    PTR_GetPrivateProfileStringA_0042fc30(
        g_trailScoreIniSection_0042fc30,
        g_trailScoreCountKey_0042fc30,
        g_trailScoreDefaultCount_0042fc30,
        count_text,
        3,
        (const char*)g_trailScoreProfilePath_0042fc30);

    if (strcmp(count_text, g_trailScoreDefaultCount_0042fc30) == 0) {
        list->OtTrailGameClearScores_Wip();
        list->RepaintScoreList_Wip();
        goto done;
    }

    list->count = OtParseTrailScoreText_0042fc30(count_text);
    if (list->count > 10) {
        list->count = 10;
    }

    entry = list->entries[0].primary;
    index = 0;
    if (list->count > 0) {
        do {
            _itoa(index, (char*)g_trailScoreKeyBuffer_0042fc30, 10);
            if (PTR_GetPrivateProfileStringA_0042fc30(
                    g_trailScoreIniSection_0042fc30,
                    g_trailScoreKeyBuffer_0042fc30,
                    g_trailScoreEmptyText_0042fc30,
                    entry,
                    sizeof(TrailGameListEntry_0042fc30),
                    (const char*)g_trailScoreProfilePath_0042fc30) == 0) {
                loaded = 0;
            }
            entry += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        } while (index < list->count);
    }

done:
    return loaded;
}

int TrailGameScoreList_0042fc30::LoadScoreListTrailMicro8()
{
    register TrailGameScoreList_0042fc30* list = this;
    register int loaded = 1;
    char count_text[4];
    register char* entry;
    int index;

    PTR_GetPrivateProfileStringA_0042fc30(
        g_trailScoreIniSection_0042fc30,
        g_trailScoreCountKey_0042fc30,
        g_trailScoreDefaultCount_0042fc30,
        count_text,
        3,
        (const char*)g_trailScoreProfilePath_0042fc30);

    if (strcmp(count_text, g_trailScoreDefaultCount_0042fc30) == 0) {
        list->OtTrailGameClearScores_Wip();
        list->RepaintScoreList_Wip();
        goto done;
    }

    list->count = OtParseTrailScoreText_0042fc30(count_text);
    if (list->count > 10) {
        list->count = 10;
    }

    entry = list->entries[0].primary;
    index = 0;
    if (list->count > 0) {
        do {
            _itoa(index, (char*)g_trailScoreKeyBuffer_0042fc30, 10);
            if (PTR_GetPrivateProfileStringA_0042fc30(
                    g_trailScoreIniSection_0042fc30,
                    g_trailScoreKeyBuffer_0042fc30,
                    g_trailScoreEmptyText_0042fc30,
                    entry,
                    sizeof(TrailGameListEntry_0042fc30),
                    (const char*)g_trailScoreProfilePath_0042fc30) == 0) {
                loaded = 0;
            }
            entry += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        } while (index < list->count);
    }

done:
    return loaded;
}

void TrailGameScoreList_0042fc30::RepaintScoreList_Wip()
{
    register TrailGameScoreList_0042fc30* list = this;
    char line_text[32];
    char index_text[12];
    Rect_0042fc30 header_rect;
    Rect_0042fc30 value_rect;
    Rect_0042fc30 name_rect;
    Rect_0042fc30 score_rect;

    header_rect.left = 0;
    header_rect.top = 0;
    header_rect.right = 0;
    header_rect.bottom = 0;
    value_rect.left = 0;
    value_rect.top = 0;
    value_rect.right = 0;
    value_rect.bottom = 0;
    memcpy(&name_rect, &header_rect, sizeof(Rect_0042fc30));
    memcpy(&score_rect, &value_rect, sizeof(Rect_0042fc30));

    _itoa(list->count, index_text, 10);
    PTR_DrawTextA_0042fc30(
        g_trailScoreProfilePath_0042fc30,
        index_text,
        -1,
        &name_rect,
        0);

    int index = 0;
    if (list->count > 0) {
        register char* entry = list->entries[0].primary;
        do {
            _itoa(index, index_text, 10);
            memset(line_text, 0, sizeof(line_text) - 1);
            memcpy(line_text, entry, 20);
            memcpy(index_text, entry + 20, 10);
            PTR_DrawTextA_0042fc30(
                g_trailScoreProfilePath_0042fc30,
                line_text,
                -1,
                &score_rect,
                0);
            entry += sizeof(TrailGameListEntry_0042fc30);
            ++index;
        } while (index < list->count);
    }
}

void TrailGameScoreList_0042fc30::SaveScoreListTrailMicro1()
{
    register TrailGameScoreList_0042fc30* list = this;
    char legend_key[8];
    char score_text[30];
    char section[16];

    strcpy(section, g_trailScoreLegendSection_0042ff00);
    strcpy(legend_key, g_trailScoreLegendKeyPrefix_0042ff00);
    strcpy(score_text, g_trailScoreLegendScratchText_0042ff00);

    _itoa(list->count, score_text, 10);
    WritePrivateProfileStringA(
        section,
        g_trailScoreNumberKey_0042ff00,
        score_text,
        (const char*)g_trailScoreProfilePath_0042fc30);

    if (list->count > 0) {
        register char* entry = list->entries[0].primary;
        int index = 0;
        do {
            int next_index = index + 1;
            _itoa(index, legend_key + 6, 10);
            memset(score_text, 0, sizeof(score_text));
            strncpy(score_text, entry, 20);
            strncat(score_text, entry + 20, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                (const char*)g_trailScoreProfilePath_0042fc30);
            index = next_index;
            entry += sizeof(TrailGameListEntry_0042fc30);
        } while (index < list->count);
    }
}

void TrailGameScoreList_0042fc30::SaveScoreListTrailMicro2()
{
    register TrailGameScoreList_0042fc30* list = this;
    char legend_key[8];
    char score_text[30];
    char section[16];

    memcpy(section, g_trailScoreLegendSection_0042ff00, sizeof(section));
    memcpy(legend_key, g_trailScoreLegendKeyPrefix_0042ff00, 6);
    memcpy(score_text, g_trailScoreLegendScratchText_0042ff00, 29);

    _itoa(list->count, score_text, 10);
    WritePrivateProfileStringA(
        section,
        g_trailScoreNumberKey_0042ff00,
        score_text,
        (const char*)g_trailScoreProfilePath_0042fc30);

    if (list->count > 0) {
        int index = 0;
        register char* entry = list->entries[0].primary;
        do {
            int next_index = index + 1;
            _itoa(index, legend_key + 6, 10);
            memset(score_text, 0, sizeof(score_text));
            strncpy(score_text, entry, 20);
            strncat(score_text, entry + 20, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                (const char*)g_trailScoreProfilePath_0042fc30);
            index = next_index;
            entry += sizeof(TrailGameListEntry_0042fc30);
        } while (index < list->count);
    }
}

extern "C" void __cdecl OtTrailGameDrawItemCandidate_00030000(
    HWND_0042fc30 window,
    TrailGameDrawItem_00430000* draw_item)
{
    TrailGameScoreList_0042fc30* list =
        (TrailGameScoreList_0042fc30*)PTR_GetWindowLongA_0042fc30(window, 8);
    if (list == 0) {
        return;
    }

    HDC_0042fc30 dc = draw_item->dc;
    COLORREF_0042fc30 text_color = PTR_GetTextColor_0042fc30(dc);
    COLORREF_0042fc30 bk_color = PTR_GetBkColor_0042fc30(dc);
    COLORREF_0042fc30 fill_color = bk_color;

    if ((draw_item->item_state & 1) != 0) {
        PTR_SetTextColor_0042fc30(dc, PTR_GetSysColor_0042fc30(14));
        fill_color = PTR_GetSysColor_0042fc30(13);
        PTR_SetBkColor_0042fc30(dc, fill_color);
    }

    HBRUSH_0042fc30 brush = PTR_CreateSolidBrush_0042fc30(fill_color);
    PTR_FillRect_0042fc30(dc, &draw_item->item_rect, brush);
    PTR_DeleteObject_0042fc30(brush);

    TrailGameListEntry_0042fc30* entry = &list->entries[draw_item->item_id];
    int primary_length = (strlen(entry->primary) < 20) ? -1 : 20;
    PTR_DrawTextA_0042fc30(dc, entry->primary, primary_length, &draw_item->item_rect, 0);

    int secondary_length = (strlen(entry->secondary) < 10) ? -1 : 10;
    PTR_DrawTextA_0042fc30(dc, entry->secondary, secondary_length, &draw_item->item_rect, 2);

    PTR_SetTextColor_0042fc30(dc, text_color);
    PTR_SetBkColor_0042fc30(dc, bk_color);

    LRESULT_0042fc30 selected_count =
        PTR_SendMessageA_0042fc30(draw_item->item_window, 400, 0, 0);
    PTR_EnableWindow_0042fc30(
        PTR_GetDlgItem_0042fc30(window, 0x130),
        selected_count > 0);
}

extern "C" void __cdecl OtTrailGameModalTransitionCandidate_00030180(
    HWND_0042fc30 window)
{
    Rect_0042fc30 window_rect;
    Rect_0042fc30 parent_rect;
    Point_0042fc30 center;
    TextMetricA_0042fc30 metrics;

    PTR_GetWindowRect_00430180(window, &window_rect);
    HWND_0042fc30 parent = PTR_GetParent_00430180(window);
    PTR_GetClientRect_00430180(parent, &parent_rect);

    center.x = parent_rect.left + (parent_rect.right - parent_rect.left) / 2;
    center.y = parent_rect.top + (parent_rect.bottom - parent_rect.top) / 2;

    parent = PTR_GetParent_00430180(window);
    PTR_ClientToScreen_00430180(parent, &center);
    PTR_SetWindowPos_00430180(
        window,
        0,
        center.x + (window_rect.left - window_rect.right) / 2,
        center.y + (window_rect.top - window_rect.bottom) / 2,
        window_rect.right - window_rect.left,
        window_rect.bottom - window_rect.top,
        4);

    TrailGameScoreList_0042fc30* score_list = 0;
    if (OtLoadTrailGameScoreResource_00430180(0x13a) != 0) {
        score_list = OtAllocTrailGameScoreList_00430180();
    }

    if (score_list == 0) {
        PTR_MessageBoxA_00430180(
            PTR_GetParent_00430180(window),
            g_trailGameMemoryErrorText_00430180,
            g_trailGameDialogCaption_00430180,
            0);
    } else {
        score_list->LoadScoreList_Wip();
    }

    PTR_SetWindowLongA_00430180(window, 8, (LONG_0042fc30)score_list);

    HDC_0042fc30 dc = PTR_GetDC_00430180(window);
    PTR_GetTextMetricsA_00430180(dc, &metrics);
    PTR_ReleaseDC_00430180(window, dc);

    int scroll_width = PTR_GetSystemMetrics_00430180(7);
    HWND_0042fc30 listbox = PTR_CreateWindowExA_00430180(
        0,
        g_trailGameListBoxClass_00430180,
        g_trailGameDialogCaption_00430180,
        0x50a00018,
        10,
        10,
        ((-10 - scroll_width) * 2 - window_rect.left) + window_rect.right,
        metrics.tmHeight * 10,
        window,
        (void*)0x1f4,
        g_appInstance,
        0);

    int index = 0;
    if (score_list != 0 && score_list->count > 0) {
        do {
            ++index;
            PTR_SendMessageA_0042fc30(listbox, 0x180, 0, 0);
        } while (index < score_list->count);
    }
}

#pragma optimize("", on)
