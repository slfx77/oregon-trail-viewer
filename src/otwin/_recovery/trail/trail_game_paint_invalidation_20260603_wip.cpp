// Isolated source-shaping candidates for FUN_0042ff00_0002ff00.
//
// The current manifest name says paint invalidation, but the decompile and
// nearby score-list cluster show this helper saves the trail leaderboard to
// oregon.ini's "List of Legends" section.

#ifndef OTWIN_ENABLE_TRAIL_GAME_PAINT_INVALIDATION_20260603_WIP
#define OTWIN_ENABLE_TRAIL_GAME_PAINT_INVALIDATION_20260603_WIP 0
#endif

#if OTWIN_ENABLE_TRAIL_GAME_PAINT_INVALIDATION_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(memcpy, memset)

struct TrailGamePaintInvalidationEntry_0042ff00 {
    char name[20];
    char score[11];
};

struct TrailGamePaintInvalidationList_0042ff00 {
    int count;
    TrailGamePaintInvalidationEntry_0042ff00 entries[10];

    void SaveLeaderboardProfileBaseline();
    void SaveLeaderboardProfilePreZeroIndex();
    void SaveLeaderboardProfilePreZeroPostIncrement();
    void SaveLeaderboardProfilePreZeroNextIndex();
    void SaveLeaderboardProfileLateRegisterIndex();
    void SaveLeaderboardProfileLateRegisterPostIncrement();
    void SaveLeaderboardProfilePlainEntryPointer();
    void SaveLeaderboardProfileScopedRegisterIndex();
    void SaveLeaderboardProfileScopedRegisterPostIncrement();
    void SaveLeaderboardProfilePostIncrement();
    void SaveLeaderboardProfileRegisterOrder();
    void SaveLeaderboardProfileVolatileProfilePostIncrement();
    void SaveLeaderboardProfileRegisterFirstVolatilePostIncrement();
    void SaveLeaderboardProfileRegisterFirstVolatileEntryAfterWrite();
    void SaveLeaderboardProfilePostWriteRegisterIndex();
    void SaveLeaderboardProfileNoGlobalPreZeroPostIncrement();
    void SaveLeaderboardProfileEntryFirstPreZeroPostIncrement();
    void SaveLeaderboardProfileEntryFirstPostWriteRegisterIndex();
    void SaveLeaderboardProfileEntryFirstPostWriteScheduledIncrement();
};

extern "C" char* __cdecl _itoa(int value, char* buffer, int radix);
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(
    const char* section,
    const char* key,
    const char* value,
    const char* file_name);

extern "C" const char g_trailPaintInvalidationLegendSection_0042ff00_20260603[] =
    "List of Legends";
extern "C" const char g_trailPaintInvalidationLegendKey_0042ff00_20260603[] =
    "legend";
extern "C" const char g_trailPaintInvalidationScratchText_0042ff00_20260603[] =
    "name score";
extern "C" const char g_trailPaintInvalidationNumberKey_0042ff00_20260603[] =
    "number";
extern "C" const char* g_trailPaintInvalidationProfilePath_0042ff00_20260603 = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfileBaseline()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    char legend_key[8];
    char score_text[32];
    char section[16];

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    WritePrivateProfileStringA(
        section,
        g_trailPaintInvalidationNumberKey_0042ff00_20260603,
        score_text,
        g_trailPaintInvalidationProfilePath_0042ff00_20260603);

    if (list->count > 0) {
        register char* entry = list->entries[0].name;
        int index = 0;
        do {
            _itoa(index, legend_key + 6, 10);
            memset(score_text, 0, 30);
            strncpy(score_text, entry, 20);
            entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
            strncat(score_text, entry - 11, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                g_trailPaintInvalidationProfilePath_0042ff00_20260603);
            ++index;
        } while (index < list->count);
    }
}

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfilePreZeroIndex()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    char legend_key[8];
    char score_text[32];
    char section[16];
    int index;

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    index = 0;
    WritePrivateProfileStringA(
        section,
        g_trailPaintInvalidationNumberKey_0042ff00_20260603,
        score_text,
        g_trailPaintInvalidationProfilePath_0042ff00_20260603);

    if (list->count > index) {
        register char* entry = list->entries[0].name;
        do {
            _itoa(index, legend_key + 6, 10);
            memset(score_text, 0, 30);
            strncpy(score_text, entry, 20);
            entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
            strncat(score_text, entry - 11, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                g_trailPaintInvalidationProfilePath_0042ff00_20260603);
            ++index;
        } while (index < list->count);
    }
}

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfilePreZeroPostIncrement()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    char legend_key[8];
    char score_text[32];
    char section[16];
    int index;

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    index = 0;
    WritePrivateProfileStringA(
        section,
        g_trailPaintInvalidationNumberKey_0042ff00_20260603,
        score_text,
        g_trailPaintInvalidationProfilePath_0042ff00_20260603);

    if (list->count > index) {
        register char* entry = list->entries[0].name;
        do {
            _itoa(index++, legend_key + 6, 10);
            memset(score_text, 0, 30);
            strncpy(score_text, entry, 20);
            entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
            strncat(score_text, entry - 11, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                g_trailPaintInvalidationProfilePath_0042ff00_20260603);
        } while (index < list->count);
    }
}

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfilePreZeroNextIndex()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    char legend_key[8];
    char score_text[32];
    char section[16];
    int index;

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    index = 0;
    WritePrivateProfileStringA(
        section,
        g_trailPaintInvalidationNumberKey_0042ff00_20260603,
        score_text,
        g_trailPaintInvalidationProfilePath_0042ff00_20260603);

    if (list->count > index) {
        register char* entry = list->entries[0].name;
        do {
            int next_index = index + 1;
            _itoa(index, legend_key + 6, 10);
            memset(score_text, 0, 30);
            strncpy(score_text, entry, 20);
            entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
            strncat(score_text, entry - 11, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                g_trailPaintInvalidationProfilePath_0042ff00_20260603);
            index = next_index;
        } while (index < list->count);
    }
}

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfileLateRegisterIndex()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    char legend_key[8];
    char score_text[32];
    char section[16];
    register int index;

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    index = 0;
    WritePrivateProfileStringA(
        section,
        g_trailPaintInvalidationNumberKey_0042ff00_20260603,
        score_text,
        g_trailPaintInvalidationProfilePath_0042ff00_20260603);

    if (list->count > index) {
        register char* entry = list->entries[0].name;
        do {
            _itoa(index, legend_key + 6, 10);
            memset(score_text, 0, 30);
            strncpy(score_text, entry, 20);
            entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
            strncat(score_text, entry - 11, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                g_trailPaintInvalidationProfilePath_0042ff00_20260603);
            ++index;
        } while (index < list->count);
    }
}

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfileLateRegisterPostIncrement()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    char legend_key[8];
    char score_text[32];
    char section[16];
    register int index;

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    index = 0;
    WritePrivateProfileStringA(
        section,
        g_trailPaintInvalidationNumberKey_0042ff00_20260603,
        score_text,
        g_trailPaintInvalidationProfilePath_0042ff00_20260603);

    if (list->count > index) {
        register char* entry = list->entries[0].name;
        do {
            _itoa(index++, legend_key + 6, 10);
            memset(score_text, 0, 30);
            strncpy(score_text, entry, 20);
            entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
            strncat(score_text, entry - 11, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                g_trailPaintInvalidationProfilePath_0042ff00_20260603);
        } while (index < list->count);
    }
}

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfilePlainEntryPointer()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    char legend_key[8];
    char score_text[32];
    char section[16];
    int index;

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    index = 0;
    WritePrivateProfileStringA(
        section,
        g_trailPaintInvalidationNumberKey_0042ff00_20260603,
        score_text,
        g_trailPaintInvalidationProfilePath_0042ff00_20260603);

    if (list->count > index) {
        char* entry = list->entries[0].name;
        do {
            _itoa(index, legend_key + 6, 10);
            memset(score_text, 0, 30);
            strncpy(score_text, entry, 20);
            entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
            strncat(score_text, entry - 11, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                g_trailPaintInvalidationProfilePath_0042ff00_20260603);
            ++index;
        } while (index < list->count);
    }
}

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfileScopedRegisterIndex()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    char legend_key[8];
    char score_text[32];
    char section[16];

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    {
        register int index = 0;
        WritePrivateProfileStringA(
            section,
            g_trailPaintInvalidationNumberKey_0042ff00_20260603,
            score_text,
            g_trailPaintInvalidationProfilePath_0042ff00_20260603);

        if (list->count > index) {
            register char* entry = list->entries[0].name;
            do {
                _itoa(index, legend_key + 6, 10);
                memset(score_text, 0, 30);
                strncpy(score_text, entry, 20);
                entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
                strncat(score_text, entry - 11, 10);
                WritePrivateProfileStringA(
                    section,
                    legend_key,
                    score_text,
                    g_trailPaintInvalidationProfilePath_0042ff00_20260603);
                ++index;
            } while (index < list->count);
        }
    }
}

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfileScopedRegisterPostIncrement()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    char legend_key[8];
    char score_text[32];
    char section[16];

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    {
        register int index = 0;
        WritePrivateProfileStringA(
            section,
            g_trailPaintInvalidationNumberKey_0042ff00_20260603,
            score_text,
            g_trailPaintInvalidationProfilePath_0042ff00_20260603);

        if (list->count > index) {
            register char* entry = list->entries[0].name;
            do {
                _itoa(index++, legend_key + 6, 10);
                memset(score_text, 0, 30);
                strncpy(score_text, entry, 20);
                entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
                strncat(score_text, entry - 11, 10);
                WritePrivateProfileStringA(
                    section,
                    legend_key,
                    score_text,
                    g_trailPaintInvalidationProfilePath_0042ff00_20260603);
            } while (index < list->count);
        }
    }
}

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfilePostIncrement()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    char legend_key[8];
    char score_text[32];
    char section[16];
    register int index = 0;

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    WritePrivateProfileStringA(
        section,
        g_trailPaintInvalidationNumberKey_0042ff00_20260603,
        score_text,
        g_trailPaintInvalidationProfilePath_0042ff00_20260603);

    if (list->count > 0) {
        register char* entry = list->entries[0].name;
        do {
            _itoa(index++, legend_key + 6, 10);
            memset(score_text, 0, 30);
            strncpy(score_text, entry, 20);
            entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
            strncat(score_text, entry - 11, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                g_trailPaintInvalidationProfilePath_0042ff00_20260603);
        } while (index < list->count);
    }
}

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfileRegisterOrder()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    register char* entry;
    register int index = 0;
    char legend_key[8];
    char score_text[32];
    char section[16];

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    WritePrivateProfileStringA(
        section,
        g_trailPaintInvalidationNumberKey_0042ff00_20260603,
        score_text,
        g_trailPaintInvalidationProfilePath_0042ff00_20260603);

    if (list->count > 0) {
        entry = list->entries[0].name;
        do {
            _itoa(index++, legend_key + 6, 10);
            memset(score_text, 0, 30);
            strncpy(score_text, entry, 20);
            entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
            strncat(score_text, entry - 11, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                g_trailPaintInvalidationProfilePath_0042ff00_20260603);
        } while (index < list->count);
    }
}

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfileVolatileProfilePostIncrement()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    char legend_key[8];
    char score_text[32];
    char section[16];
    register int index;

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    {
        const char* profile_path =
            *(const char* volatile*)&g_trailPaintInvalidationProfilePath_0042ff00_20260603;
        index = 0;
        WritePrivateProfileStringA(
            section,
            g_trailPaintInvalidationNumberKey_0042ff00_20260603,
            score_text,
            profile_path);
    }

    if (list->count > index) {
        register char* entry = list->entries[0].name;
        do {
            _itoa(index++, legend_key + 6, 10);
            memset(score_text, 0, 30);
            strncpy(score_text, entry, 20);
            entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
            strncat(score_text, entry - 11, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                *(const char* volatile*)&g_trailPaintInvalidationProfilePath_0042ff00_20260603);
        } while (index < list->count);
    }
}

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfileRegisterFirstVolatilePostIncrement()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    register int index;
    char legend_key[8];
    char score_text[32];
    char section[16];

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    {
        const char* profile_path =
            *(const char* volatile*)&g_trailPaintInvalidationProfilePath_0042ff00_20260603;
        index = 0;
        WritePrivateProfileStringA(
            section,
            g_trailPaintInvalidationNumberKey_0042ff00_20260603,
            score_text,
            profile_path);
    }

    if (list->count > index) {
        register char* entry = list->entries[0].name;
        do {
            _itoa(index++, legend_key + 6, 10);
            memset(score_text, 0, 30);
            strncpy(score_text, entry, 20);
            entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
            strncat(score_text, entry - 11, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                *(const char* volatile*)&g_trailPaintInvalidationProfilePath_0042ff00_20260603);
        } while (index < list->count);
    }
}

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfileRegisterFirstVolatileEntryAfterWrite()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    register int index;
    register char* entry;
    char legend_key[8];
    char score_text[32];
    char section[16];

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    {
        const char* profile_path =
            *(const char* volatile*)&g_trailPaintInvalidationProfilePath_0042ff00_20260603;
        index = 0;
        WritePrivateProfileStringA(
            section,
            g_trailPaintInvalidationNumberKey_0042ff00_20260603,
            score_text,
            profile_path);
    }

    if (list->count > index) {
        entry = list->entries[0].name;
        do {
            _itoa(index++, legend_key + 6, 10);
            memset(score_text, 0, 30);
            strncpy(score_text, entry, 20);
            entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
            strncat(score_text, entry - 11, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                *(const char* volatile*)&g_trailPaintInvalidationProfilePath_0042ff00_20260603);
        } while (index < list->count);
    }
}

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfilePostWriteRegisterIndex()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    char legend_key[8];
    char score_text[32];
    char section[16];

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    WritePrivateProfileStringA(
        section,
        g_trailPaintInvalidationNumberKey_0042ff00_20260603,
        score_text,
        g_trailPaintInvalidationProfilePath_0042ff00_20260603);

    {
        register int index = 0;
        if (list->count > index) {
            register char* entry = list->entries[0].name;
            do {
                _itoa(index++, legend_key + 6, 10);
                memset(score_text, 0, 30);
                strncpy(score_text, entry, 20);
                entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
                strncat(score_text, entry - 11, 10);
                WritePrivateProfileStringA(
                    section,
                    legend_key,
                    score_text,
                    g_trailPaintInvalidationProfilePath_0042ff00_20260603);
            } while (index < list->count);
        }
    }
}

#pragma optimize("g", off)

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfileNoGlobalPreZeroPostIncrement()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    char legend_key[8];
    char score_text[32];
    char section[16];
    register int index;

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    index = 0;
    WritePrivateProfileStringA(
        section,
        g_trailPaintInvalidationNumberKey_0042ff00_20260603,
        score_text,
        g_trailPaintInvalidationProfilePath_0042ff00_20260603);

    if (list->count > index) {
        register char* entry = list->entries[0].name;
        do {
            _itoa(index++, legend_key + 6, 10);
            memset(score_text, 0, 30);
            strncpy(score_text, entry, 20);
            entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
            strncat(score_text, entry - 11, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                g_trailPaintInvalidationProfilePath_0042ff00_20260603);
        } while (index < list->count);
    }
}

#pragma optimize("g", on)

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfileEntryFirstPreZeroPostIncrement()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    register char* entry;
    register int index;
    char legend_key[8];
    char score_text[32];
    char section[16];

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    index = 0;
    WritePrivateProfileStringA(
        section,
        g_trailPaintInvalidationNumberKey_0042ff00_20260603,
        score_text,
        g_trailPaintInvalidationProfilePath_0042ff00_20260603);

    if (list->count > index) {
        entry = list->entries[0].name;
        do {
            _itoa(index++, legend_key + 6, 10);
            memset(score_text, 0, 30);
            strncpy(score_text, entry, 20);
            entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
            strncat(score_text, entry - 11, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                g_trailPaintInvalidationProfilePath_0042ff00_20260603);
        } while (index < list->count);
    }
}

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfileEntryFirstPostWriteRegisterIndex()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    register char* entry;
    register int index;
    char legend_key[8];
    char score_text[32];
    char section[16];

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    WritePrivateProfileStringA(
        section,
        g_trailPaintInvalidationNumberKey_0042ff00_20260603,
        score_text,
        g_trailPaintInvalidationProfilePath_0042ff00_20260603);

    index = 0;
    if (list->count > index) {
        entry = list->entries[0].name;
        do {
            _itoa(index++, legend_key + 6, 10);
            memset(score_text, 0, 30);
            strncpy(score_text, entry, 20);
            entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
            strncat(score_text, entry - 11, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                g_trailPaintInvalidationProfilePath_0042ff00_20260603);
        } while (index < list->count);
    }
}

void TrailGamePaintInvalidationList_0042ff00::SaveLeaderboardProfileEntryFirstPostWriteScheduledIncrement()
{
    register TrailGamePaintInvalidationList_0042ff00* list = this;
    register char* entry;
    register int index;
    char legend_key[8];
    char score_text[32];
    char section[16];

    memcpy(section, g_trailPaintInvalidationLegendSection_0042ff00_20260603, sizeof(section));
    memcpy(legend_key, g_trailPaintInvalidationLegendKey_0042ff00_20260603, sizeof(legend_key));
    memcpy(score_text, g_trailPaintInvalidationScratchText_0042ff00_20260603, 31);

    _itoa(list->count, score_text, 10);
    WritePrivateProfileStringA(
        section,
        g_trailPaintInvalidationNumberKey_0042ff00_20260603,
        score_text,
        g_trailPaintInvalidationProfilePath_0042ff00_20260603);

    index = 0;
    if (list->count > index) {
        entry = list->entries[0].name;
        do {
            _itoa(index, legend_key + 6, 10);
            memset(score_text, 0, 30);
            strncpy(score_text, entry, 20);
            entry += sizeof(TrailGamePaintInvalidationEntry_0042ff00);
            strncat(score_text, entry - 11, 10);
            WritePrivateProfileStringA(
                section,
                legend_key,
                score_text,
                g_trailPaintInvalidationProfilePath_0042ff00_20260603);
            ++index;
        } while (index < list->count);
    }
}

#pragma optimize("", on)

#endif
