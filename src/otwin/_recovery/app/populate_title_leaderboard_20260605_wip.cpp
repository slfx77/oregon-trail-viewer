// Isolated recovery source-shape trials for OtPopulateTitleLeaderboard @ 0x0041c210.
// Default-disabled; enable with OTWIN_ENABLE_POPULATE_TITLE_LEADERBOARD_20260605_WIP.

#ifndef OTWIN_ENABLE_POPULATE_TITLE_LEADERBOARD_20260605_WIP
#define OTWIN_ENABLE_POPULATE_TITLE_LEADERBOARD_20260605_WIP 0
#endif

#if OTWIN_ENABLE_POPULATE_TITLE_LEADERBOARD_20260605_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(memset)

typedef void* HWND_0041c210_20260605;
typedef void* HMODULE_0041c210_20260605;

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char* buffer,
    const char* format,
    ...);
extern "C" __declspec(dllimport) HWND_0041c210_20260605 __stdcall GetDlgItem(
    HWND_0041c210_20260605 dialog,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    HWND_0041c210_20260605 window,
    const char* text);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    HMODULE_0041c210_20260605 instance,
    unsigned int string_id,
    char* buffer,
    int max_chars);

extern "C" char* __cdecl strncat(char* destination, const char* source, unsigned int count);
extern "C" long __cdecl atol(const char* text);

extern "C" void* g_resourceModule;
extern "C" const char g_titleLeaderboardRankFormat_0041c210_20260605[] = "%2d. ";
extern "C" const char g_titleLeaderboardEmptyText_0041c210_20260605[1] = {0};

struct TitleLeaderboardScratch_0041c210_20260605 {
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

struct TitleDialogState_0041c210_20260605 {
    char reserved_000[0xf0];
    TrailGameScoreList_0042fc30 score_list;
};

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" int __cdecl
OtPopulateTitleLeaderboard_0001c210_20260605_Wip(
    HWND_0041c210_20260605 dialog,
    TitleDialogState_0041c210_20260605* state)
{
    TrailGameScoreList_0042fc30* score_list;
    TitleLeaderboardScratch_0041c210_20260605 scratch;

    score_list = &state->score_list;
    score_list->LoadScoreListTrailMicro6();

    {
        register const char* primary_text;
        register int row;

        row = 0;
        if (score_list->count > row) {
            register HWND_0041c210_20260605 owner = dialog;
            primary_text = ((const char*)state) + 0xf4;
            do {
                int rank_number;

                memset(&scratch, 0, sizeof(scratch));
                row += 0x3fc;
                rank_number = row - 0x3fb;
                wsprintfA(
                    scratch.rank_prefix,
                    g_titleLeaderboardRankFormat_0041c210_20260605,
                    rank_number);
                strncat(scratch.rank_prefix, primary_text, 20);
                SetWindowTextA(
                    GetDlgItem(owner, row),
                    scratch.rank_prefix);

                row = rank_number;
                primary_text += sizeof(TrailGameListEntry_0041c210);
            } while (score_list->count > row);
        }
    }

    {
        register HWND_0041c210_20260605 owner = dialog;
        register int row = score_list->count;
        while (row < 10) {
            SetWindowTextA(
                GetDlgItem(owner, row + 0x3fc),
                g_titleLeaderboardEmptyText_0041c210_20260605);
            ++row;
        }
    }

    {
        register const char* secondary_text;
        register int row;

        row = 0;
        if (score_list->count > row) {
            secondary_text = ((const char*)state) + 0x108;
            do {
                memset(&scratch, 0, sizeof(scratch));
                if (atol(secondary_text) > 5999) {
                    LoadStringA(
                        (HMODULE_0041c210_20260605)g_resourceModule,
                        0x20a,
                        scratch.rank_prefix,
                        100);
                } else if (atol(secondary_text) > 3999) {
                    LoadStringA(
                        (HMODULE_0041c210_20260605)g_resourceModule,
                        0x209,
                        scratch.rank_prefix,
                        100);
                } else {
                    LoadStringA(
                        (HMODULE_0041c210_20260605)g_resourceModule,
                        0x208,
                        scratch.rank_prefix,
                        100);
                }

                secondary_text += sizeof(TrailGameListEntry_0041c210);
                ++row;
                SetWindowTextA(
                    GetDlgItem(dialog, row + 0x405),
                    scratch.rank_prefix);
            } while (score_list->count > row);
        }
    }

    {
        register HWND_0041c210_20260605 owner = dialog;
        register int row = score_list->count;
        while (row < 10) {
            SetWindowTextA(
                GetDlgItem(owner, row + 0x406),
                g_titleLeaderboardEmptyText_0041c210_20260605);
            ++row;
        }
    }

    {
        register const char* secondary_text;
        register int row = 0;
        if (score_list->count > row) {
            register HWND_0041c210_20260605 owner = dialog;
            secondary_text = ((const char*)state) + 0x108;
            do {
                SetWindowTextA(
                    GetDlgItem(owner, row + 0x410),
                    secondary_text);
                secondary_text += sizeof(TrailGameListEntry_0041c210);
                ++row;
            } while (score_list->count > row);
        }
    }

    {
        register HWND_0041c210_20260605 owner = dialog;
        register int row = score_list->count;
        while (row < 10) {
            SetWindowTextA(
                GetDlgItem(owner, row + 0x410),
                g_titleLeaderboardEmptyText_0041c210_20260605);
            ++row;
        }
    }

    return *(int*)scratch.rank_prefix;
}

#pragma optimize("", on)

#endif
