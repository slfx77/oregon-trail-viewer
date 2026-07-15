// Isolated probe battery for OtPopulateTitleLeaderboard @ 0x0041c210.
// Baseline (populate_title_leaderboard_20260605_reccmp_wip.cpp) sits at
// 90/512 raw with exactly two non-maskable bytes: offsets 0x15a and 0x15e,
// the second populated loop's bottom count reload picking ecx where the
// original picks eax (mov eax,[esp+10h]; cmp [eax],ebp).
//
// Every variant below is byte-identical source except the second populated
// loop (classification strings, controls 0x406..0x40f). The battery attacks
// the allocator temp choice via node ordering, not the compare spelling
// (cond_order/volatile_bottom/indirect_score_list/count_pointer already
// failed; see docs/recovery/app/populate_title_leaderboard_2026_06_05_reccmp_notes.md).
//
// Default-disabled; enable with OTWIN_ENABLE_POPULATE_TITLE_LEADERBOARD_20260610_PROBES_WIP.

#ifndef OTWIN_ENABLE_POPULATE_TITLE_LEADERBOARD_20260610_PROBES_WIP
#define OTWIN_ENABLE_POPULATE_TITLE_LEADERBOARD_20260610_PROBES_WIP 0
#endif

#if OTWIN_ENABLE_POPULATE_TITLE_LEADERBOARD_20260610_PROBES_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(memset)

typedef void* HWND_0041c210_20260610P;
typedef void* HMODULE_0041c210_20260610P;

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char* buffer,
    const char* format,
    ...);
extern "C" __declspec(dllimport) HWND_0041c210_20260610P __stdcall GetDlgItem(
    HWND_0041c210_20260610P dialog,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    HWND_0041c210_20260610P window,
    const char* text);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    HMODULE_0041c210_20260610P instance,
    unsigned int string_id,
    char* buffer,
    int max_chars);

extern "C" char* __cdecl strncat(char* destination, const char* source, unsigned int count);
extern "C" long __cdecl atol(const char* text);

extern "C" void* g_resourceModule;
extern "C" const char g_titleLeaderboardRankFormat_0041c210_20260610P[] = "%2d. ";
extern "C" const char g_titleLeaderboardEmptyText_0041c210_20260610P[1] = {0};

struct TitleLeaderboardScratch_0041c210_20260610P {
    char rank_prefix[12];
    char text[88];
};

struct TrailGameListEntry_0041c210 {
    char primary[20];
    char secondary[11];
};

struct TrailGameScoreList_0042fc30 {
    int count;
    TrailGameListEntry_0041c210 entries[10];

    int LoadScoreListTrailMicro6();
};

struct TitleDialogState_0041c210_20260610P {
    char reserved_000[0xf0];
    TrailGameScoreList_0042fc30 score_list;
};

// Shared invariant blocks. Only the second populated loop varies per probe.
#define OTPTL_BLOCK_RANK_LOOP() \
    { \
        register const char* primary_text; \
        register int row; \
        row = 0; \
        if (score_list->count > row) { \
            register HWND_0041c210_20260610P owner = dialog; \
            primary_text = ((const char*)state) + 0xf4; \
            do { \
                int rank_number; \
                memset(&scratch, 0, sizeof(scratch)); \
                row += 0x3fc; \
                rank_number = row - 0x3fb; \
                wsprintfA( \
                    scratch.rank_prefix, \
                    g_titleLeaderboardRankFormat_0041c210_20260610P, \
                    rank_number); \
                strncat(scratch.rank_prefix, primary_text, 20); \
                SetWindowTextA( \
                    GetDlgItem(owner, row), \
                    scratch.rank_prefix); \
                row = rank_number; \
                primary_text += sizeof(TrailGameListEntry_0041c210); \
            } while (score_list->count > row); \
        } \
    }

#define OTPTL_BLOCK_EMPTY_FILL(base) \
    { \
        register HWND_0041c210_20260610P owner = dialog; \
        register int row = score_list->count; \
        while (row < 10) { \
            SetWindowTextA( \
                GetDlgItem(owner, row + (base)), \
                g_titleLeaderboardEmptyText_0041c210_20260610P); \
            ++row; \
        } \
    }

#define OTPTL_BLOCK_SECONDARY_LOOP() \
    { \
        register const char* secondary_text; \
        register int row = 0; \
        if (score_list->count > row) { \
            register HWND_0041c210_20260610P owner = dialog; \
            secondary_text = ((const char*)state) + 0x108; \
            do { \
                SetWindowTextA( \
                    GetDlgItem(owner, row + 0x410), \
                    secondary_text); \
                secondary_text += sizeof(TrailGameListEntry_0041c210); \
                ++row; \
            } while (score_list->count > row); \
        } \
    }

#define OTPTL_BLOCK_CLASS_LOADSTRING() \
    memset(&scratch, 0, sizeof(scratch)); \
    if (atol(secondary_text) > 5999) { \
        LoadStringA( \
            (HMODULE_0041c210_20260610P)g_resourceModule, \
            0x20a, \
            scratch.rank_prefix, \
            100); \
    } else if (atol(secondary_text) > 3999) { \
        LoadStringA( \
            (HMODULE_0041c210_20260610P)g_resourceModule, \
            0x209, \
            scratch.rank_prefix, \
            100); \
    } else { \
        LoadStringA( \
            (HMODULE_0041c210_20260610P)g_resourceModule, \
            0x208, \
            scratch.rank_prefix, \
            100); \
    }

#pragma optimize("s", off)
#pragma optimize("t", on)

// V0: control copy of the 20260605 reccmp shape (expects 90/512 with the
// two hard bytes at 0x15a/0x15e).
extern "C" int __cdecl
OtPopulateTitleLeaderboard_0001c210_20260610_ProbeV0(
    HWND_0041c210_20260610P dialog,
    TitleDialogState_0041c210_20260610P* state)
{
    TrailGameScoreList_0042fc30* score_list;
    TitleLeaderboardScratch_0041c210_20260610P scratch;

    score_list = &state->score_list;
    score_list->LoadScoreListTrailMicro6();

    OTPTL_BLOCK_RANK_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x3fc)

    {
        register const char* secondary_text;
        register int row;

        row = 0;
        if (score_list->count > row) {
            secondary_text = ((const char*)state) + 0x108;
            do {
                OTPTL_BLOCK_CLASS_LOADSTRING()
                secondary_text += sizeof(TrailGameListEntry_0041c210);
                ++row;
                SetWindowTextA(
                    GetDlgItem(dialog, row + 0x405),
                    scratch.rank_prefix);
            } while (score_list->count > row);
        }
    }

    OTPTL_BLOCK_EMPTY_FILL(0x406)
    OTPTL_BLOCK_SECONDARY_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x410)

    return *(int*)scratch.rank_prefix;
}

// V1: second populated loop addresses the dialog through a register owner
// local, mirroring the first and third populated loops.
extern "C" int __cdecl
OtPopulateTitleLeaderboard_0001c210_20260610_ProbeV1(
    HWND_0041c210_20260610P dialog,
    TitleDialogState_0041c210_20260610P* state)
{
    TrailGameScoreList_0042fc30* score_list;
    TitleLeaderboardScratch_0041c210_20260610P scratch;

    score_list = &state->score_list;
    score_list->LoadScoreListTrailMicro6();

    OTPTL_BLOCK_RANK_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x3fc)

    {
        register const char* secondary_text;
        register int row;

        row = 0;
        if (score_list->count > row) {
            register HWND_0041c210_20260610P owner = dialog;
            secondary_text = ((const char*)state) + 0x108;
            do {
                OTPTL_BLOCK_CLASS_LOADSTRING()
                secondary_text += sizeof(TrailGameListEntry_0041c210);
                ++row;
                SetWindowTextA(
                    GetDlgItem(owner, row + 0x405),
                    scratch.rank_prefix);
            } while (score_list->count > row);
        }
    }

    OTPTL_BLOCK_EMPTY_FILL(0x406)
    OTPTL_BLOCK_SECONDARY_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x410)

    return *(int*)scratch.rank_prefix;
}

// V2: row declared before secondary_text in the second populated loop.
extern "C" int __cdecl
OtPopulateTitleLeaderboard_0001c210_20260610_ProbeV2(
    HWND_0041c210_20260610P dialog,
    TitleDialogState_0041c210_20260610P* state)
{
    TrailGameScoreList_0042fc30* score_list;
    TitleLeaderboardScratch_0041c210_20260610P scratch;

    score_list = &state->score_list;
    score_list->LoadScoreListTrailMicro6();

    OTPTL_BLOCK_RANK_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x3fc)

    {
        register int row;
        register const char* secondary_text;

        row = 0;
        if (score_list->count > row) {
            secondary_text = ((const char*)state) + 0x108;
            do {
                OTPTL_BLOCK_CLASS_LOADSTRING()
                secondary_text += sizeof(TrailGameListEntry_0041c210);
                ++row;
                SetWindowTextA(
                    GetDlgItem(dialog, row + 0x405),
                    scratch.rank_prefix);
            } while (score_list->count > row);
        }
    }

    OTPTL_BLOCK_EMPTY_FILL(0x406)
    OTPTL_BLOCK_SECONDARY_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x410)

    return *(int*)scratch.rank_prefix;
}

// V3: control id for the second populated loop computed as a separate
// statement after the increment.
extern "C" int __cdecl
OtPopulateTitleLeaderboard_0001c210_20260610_ProbeV3(
    HWND_0041c210_20260610P dialog,
    TitleDialogState_0041c210_20260610P* state)
{
    TrailGameScoreList_0042fc30* score_list;
    TitleLeaderboardScratch_0041c210_20260610P scratch;

    score_list = &state->score_list;
    score_list->LoadScoreListTrailMicro6();

    OTPTL_BLOCK_RANK_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x3fc)

    {
        register const char* secondary_text;
        register int row;

        row = 0;
        if (score_list->count > row) {
            secondary_text = ((const char*)state) + 0x108;
            do {
                int control_id;
                OTPTL_BLOCK_CLASS_LOADSTRING()
                secondary_text += sizeof(TrailGameListEntry_0041c210);
                ++row;
                control_id = row + 0x405;
                SetWindowTextA(
                    GetDlgItem(dialog, control_id),
                    scratch.rank_prefix);
            } while (score_list->count > row);
        }
    }

    OTPTL_BLOCK_EMPTY_FILL(0x406)
    OTPTL_BLOCK_SECONDARY_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x410)

    return *(int*)scratch.rank_prefix;
}

// V4: increment moved after the call, control id spelled off the
// pre-increment row.
extern "C" int __cdecl
OtPopulateTitleLeaderboard_0001c210_20260610_ProbeV4(
    HWND_0041c210_20260610P dialog,
    TitleDialogState_0041c210_20260610P* state)
{
    TrailGameScoreList_0042fc30* score_list;
    TitleLeaderboardScratch_0041c210_20260610P scratch;

    score_list = &state->score_list;
    score_list->LoadScoreListTrailMicro6();

    OTPTL_BLOCK_RANK_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x3fc)

    {
        register const char* secondary_text;
        register int row;

        row = 0;
        if (score_list->count > row) {
            secondary_text = ((const char*)state) + 0x108;
            do {
                OTPTL_BLOCK_CLASS_LOADSTRING()
                secondary_text += sizeof(TrailGameListEntry_0041c210);
                SetWindowTextA(
                    GetDlgItem(dialog, row + 0x406),
                    scratch.rank_prefix);
                ++row;
            } while (score_list->count > row);
        }
    }

    OTPTL_BLOCK_EMPTY_FILL(0x406)
    OTPTL_BLOCK_SECONDARY_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x410)

    return *(int*)scratch.rank_prefix;
}

// V5: GetDlgItem result routed through a named local before SetWindowTextA.
extern "C" int __cdecl
OtPopulateTitleLeaderboard_0001c210_20260610_ProbeV5(
    HWND_0041c210_20260610P dialog,
    TitleDialogState_0041c210_20260610P* state)
{
    TrailGameScoreList_0042fc30* score_list;
    TitleLeaderboardScratch_0041c210_20260610P scratch;

    score_list = &state->score_list;
    score_list->LoadScoreListTrailMicro6();

    OTPTL_BLOCK_RANK_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x3fc)

    {
        register const char* secondary_text;
        register int row;

        row = 0;
        if (score_list->count > row) {
            secondary_text = ((const char*)state) + 0x108;
            do {
                HWND_0041c210_20260610P item;
                OTPTL_BLOCK_CLASS_LOADSTRING()
                secondary_text += sizeof(TrailGameListEntry_0041c210);
                ++row;
                item = GetDlgItem(dialog, row + 0x405);
                SetWindowTextA(item, scratch.rank_prefix);
            } while (score_list->count > row);
        }
    }

    OTPTL_BLOCK_EMPTY_FILL(0x406)
    OTPTL_BLOCK_SECONDARY_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x410)

    return *(int*)scratch.rank_prefix;
}

// V6: function-level declaration order swapped (scratch before score_list).
extern "C" int __cdecl
OtPopulateTitleLeaderboard_0001c210_20260610_ProbeV6(
    HWND_0041c210_20260610P dialog,
    TitleDialogState_0041c210_20260610P* state)
{
    TitleLeaderboardScratch_0041c210_20260610P scratch;
    TrailGameScoreList_0042fc30* score_list;

    score_list = &state->score_list;
    score_list->LoadScoreListTrailMicro6();

    OTPTL_BLOCK_RANK_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x3fc)

    {
        register const char* secondary_text;
        register int row;

        row = 0;
        if (score_list->count > row) {
            secondary_text = ((const char*)state) + 0x108;
            do {
                OTPTL_BLOCK_CLASS_LOADSTRING()
                secondary_text += sizeof(TrailGameListEntry_0041c210);
                ++row;
                SetWindowTextA(
                    GetDlgItem(dialog, row + 0x405),
                    scratch.rank_prefix);
            } while (score_list->count > row);
        }
    }

    OTPTL_BLOCK_EMPTY_FILL(0x406)
    OTPTL_BLOCK_SECONDARY_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x410)

    return *(int*)scratch.rank_prefix;
}

// W1: text operand routed through a pointer local, call still nested.
extern "C" int __cdecl
OtPopulateTitleLeaderboard_0001c210_20260610_ProbeW1(
    HWND_0041c210_20260610P dialog,
    TitleDialogState_0041c210_20260610P* state)
{
    TrailGameScoreList_0042fc30* score_list;
    TitleLeaderboardScratch_0041c210_20260610P scratch;

    score_list = &state->score_list;
    score_list->LoadScoreListTrailMicro6();

    OTPTL_BLOCK_RANK_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x3fc)

    {
        register const char* secondary_text;
        register int row;

        row = 0;
        if (score_list->count > row) {
            secondary_text = ((const char*)state) + 0x108;
            do {
                const char* label;
                OTPTL_BLOCK_CLASS_LOADSTRING()
                secondary_text += sizeof(TrailGameListEntry_0041c210);
                ++row;
                label = scratch.rank_prefix;
                SetWindowTextA(
                    GetDlgItem(dialog, row + 0x405),
                    label);
            } while (score_list->count > row);
        }
    }

    OTPTL_BLOCK_EMPTY_FILL(0x406)
    OTPTL_BLOCK_SECONDARY_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x410)

    return *(int*)scratch.rank_prefix;
}

// W2: secondary_text base derived through the entries array instead of a
// raw byte offset (same address, different IR node shape).
extern "C" int __cdecl
OtPopulateTitleLeaderboard_0001c210_20260610_ProbeW2(
    HWND_0041c210_20260610P dialog,
    TitleDialogState_0041c210_20260610P* state)
{
    TrailGameScoreList_0042fc30* score_list;
    TitleLeaderboardScratch_0041c210_20260610P scratch;

    score_list = &state->score_list;
    score_list->LoadScoreListTrailMicro6();

    OTPTL_BLOCK_RANK_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x3fc)

    {
        register const char* secondary_text;
        register int row;

        row = 0;
        if (score_list->count > row) {
            secondary_text = state->score_list.entries[0].secondary;
            do {
                OTPTL_BLOCK_CLASS_LOADSTRING()
                secondary_text += sizeof(TrailGameListEntry_0041c210);
                ++row;
                SetWindowTextA(
                    GetDlgItem(dialog, row + 0x405),
                    scratch.rank_prefix);
            } while (score_list->count > row);
        }
    }

    OTPTL_BLOCK_EMPTY_FILL(0x406)
    OTPTL_BLOCK_SECONDARY_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x410)

    return *(int*)scratch.rank_prefix;
}

// W3: register hints removed from the second populated loop locals.
extern "C" int __cdecl
OtPopulateTitleLeaderboard_0001c210_20260610_ProbeW3(
    HWND_0041c210_20260610P dialog,
    TitleDialogState_0041c210_20260610P* state)
{
    TrailGameScoreList_0042fc30* score_list;
    TitleLeaderboardScratch_0041c210_20260610P scratch;

    score_list = &state->score_list;
    score_list->LoadScoreListTrailMicro6();

    OTPTL_BLOCK_RANK_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x3fc)

    {
        const char* secondary_text;
        int row;

        row = 0;
        if (score_list->count > row) {
            secondary_text = ((const char*)state) + 0x108;
            do {
                OTPTL_BLOCK_CLASS_LOADSTRING()
                secondary_text += sizeof(TrailGameListEntry_0041c210);
                ++row;
                SetWindowTextA(
                    GetDlgItem(dialog, row + 0x405),
                    scratch.rank_prefix);
            } while (score_list->count > row);
        }
    }

    OTPTL_BLOCK_EMPTY_FILL(0x406)
    OTPTL_BLOCK_SECONDARY_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x410)

    return *(int*)scratch.rank_prefix;
}

// W4: register hint removed from row only.
extern "C" int __cdecl
OtPopulateTitleLeaderboard_0001c210_20260610_ProbeW4(
    HWND_0041c210_20260610P dialog,
    TitleDialogState_0041c210_20260610P* state)
{
    TrailGameScoreList_0042fc30* score_list;
    TitleLeaderboardScratch_0041c210_20260610P scratch;

    score_list = &state->score_list;
    score_list->LoadScoreListTrailMicro6();

    OTPTL_BLOCK_RANK_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x3fc)

    {
        register const char* secondary_text;
        int row;

        row = 0;
        if (score_list->count > row) {
            secondary_text = ((const char*)state) + 0x108;
            do {
                OTPTL_BLOCK_CLASS_LOADSTRING()
                secondary_text += sizeof(TrailGameListEntry_0041c210);
                ++row;
                SetWindowTextA(
                    GetDlgItem(dialog, row + 0x405),
                    scratch.rank_prefix);
            } while (score_list->count > row);
        }
    }

    OTPTL_BLOCK_EMPTY_FILL(0x406)
    OTPTL_BLOCK_SECONDARY_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x410)

    return *(int*)scratch.rank_prefix;
}

// W5: SetWindowTextA text operand spelled as the scratch struct address.
extern "C" int __cdecl
OtPopulateTitleLeaderboard_0001c210_20260610_ProbeW5(
    HWND_0041c210_20260610P dialog,
    TitleDialogState_0041c210_20260610P* state)
{
    TrailGameScoreList_0042fc30* score_list;
    TitleLeaderboardScratch_0041c210_20260610P scratch;

    score_list = &state->score_list;
    score_list->LoadScoreListTrailMicro6();

    OTPTL_BLOCK_RANK_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x3fc)

    {
        register const char* secondary_text;
        register int row;

        row = 0;
        if (score_list->count > row) {
            secondary_text = ((const char*)state) + 0x108;
            do {
                OTPTL_BLOCK_CLASS_LOADSTRING()
                secondary_text += sizeof(TrailGameListEntry_0041c210);
                ++row;
                SetWindowTextA(
                    GetDlgItem(dialog, row + 0x405),
                    (const char*)&scratch);
            } while (score_list->count > row);
        }
    }

    OTPTL_BLOCK_EMPTY_FILL(0x406)
    OTPTL_BLOCK_SECONDARY_LOOP()
    OTPTL_BLOCK_EMPTY_FILL(0x410)

    return *(int*)scratch.rank_prefix;
}

#pragma optimize("", on)

#endif
