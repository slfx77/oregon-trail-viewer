// Product semantic WIP for OtFormatGameMessageText @ 0x0041ac80.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
#endif

#include "trail_event_text_runtime.h"

extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);
extern "C" __declspec(dllimport) int __stdcall wvsprintfA(
    char* output,
    const char* format,
    char* arguments);
extern "C" __declspec(dllimport) unsigned long __stdcall CharUpperBuffA(
    char* buffer,
    unsigned long length);

extern "C" char* __cdecl _itoa(int value, char* buffer, int radix);
extern "C" char* __cdecl strcat(char* destination, const char* source);
extern "C" char* __cdecl strchr(char* text, int ch);
extern "C" unsigned int __cdecl strlen(const char* text);

extern "C" void* g_resourceModule;
extern "C" void* g_journeyState;
extern "C" short g_calendarMonthLengths[12];
extern "C" const char g_emptyString_004395ac[];

#pragma comment(lib, "user32.lib")
#pragma intrinsic(strcat)

#pragma pack(push, 1)
struct TrailEventDateText_0041ac80_20260603 {
    char formatted_date[0x14];
    short year;
    short month;
    short day;
};
#pragma pack(pop)

typedef char OtTrailEventDateTextSizeMustBe0x1a[
    (sizeof(TrailEventDateText_0041ac80_20260603) == 0x1a) ? 1 : -1];

#pragma code_seg(".otsem")
extern "C" __declspec(allocate(".otsem"))
const char g_dateMonthSeparator_0041ac80[] = " ";
extern "C" __declspec(allocate(".otsem"))
const char g_dateYearSeparator_0041ac80[] = ", ";
extern "C" __declspec(allocate(".otsem"))
const char g_deathDatePrefix_0041ac80[] = "On ";

static void __fastcall OtRefreshCopiedGameDateText_0041ac80(
    TrailEventDateText_0041ac80_20260603* date)
{
    char day_text[4];
    char year_text[8];

    LoadStringA(
        g_resourceModule,
        static_cast<unsigned int>(date->month),
        date->formatted_date,
        0x0f);
    strcat(date->formatted_date, g_dateMonthSeparator_0041ac80);
    strcat(date->formatted_date, _itoa(date->day, day_text, 10));
    strcat(date->formatted_date, g_dateYearSeparator_0041ac80);
    strcat(date->formatted_date, _itoa(date->year, year_text, 10));
}

static void __fastcall OtAdvanceCopiedGameDate_0041ac80(
    TrailEventDateText_0041ac80_20260603* date)
{
    short next_day = static_cast<short>(date->day + 1);
    short current_month = date->month;

    date->day = next_day;
    if (g_calendarMonthLengths[current_month] < next_day) {
        date->day = 1;
        current_month = static_cast<short>(current_month + 1);
        date->month = current_month;

        if (current_month > 0x0b) {
            date->month = 0;
            date->year = static_cast<short>(date->year + 1);
            g_calendarMonthLengths[1] =
                static_cast<short>((date->year % 4 == 0) ? 0x1d : 0x1c);
        }
    }

    OtRefreshCopiedGameDateText_0041ac80(date);
}

#pragma optimize("s", off)
#pragma optimize("t", on)

// Expands the game's @-placeholders into both narrative-voice buffers.  This
// remains a byte-shaping WIP, but it is the genuine formatter used by product
// callers rather than a matcher-only forwarding scaffold.
char* TrailEventTextRuntime_0041aac0_20260603::
    OtFormatGameMessageText_0001ac80_ProductWip(int string_id)
{
    volatile short pass;
    int format_arguments[6];
    char date_text[0x1b];
    char format_text[0x101];

    *reinterpret_cast<TrailEventDateText_0041ac80_20260603*>(date_text) =
        *reinterpret_cast<TrailEventDateText_0041ac80_20260603*>(
            static_cast<char*>(g_journeyState) + 0x124);

    pass = 0;
    do {
        char* template_cursor;
        char* marker;
        short argument_count;
        char* output;

        OtPrepareMessagePronounSet_0001aac0_Wip(pass);
        template_cursor = format_text + 1;

        if (death_prefix_pending == 1 && pass != 0) {
            OtAdvanceCopiedGameDate_0041ac80(
                reinterpret_cast<TrailEventDateText_0041ac80_20260603*>(
                    date_text));
            template_cursor += LoadStringA(
                g_resourceModule,
                0x340,
                template_cursor,
                0x100);
            strcat(template_cursor, g_deathDatePrefix_0041ac80);
            strcat(template_cursor, date_text);
            strcat(template_cursor, g_dateYearSeparator_0041ac80);
            template_cursor += strlen(template_cursor);
            death_prefix_pending = 0;
        }

        argument_count = 0;
        LoadStringA(g_resourceModule, string_id, template_cursor, 0x100);

        while ((marker = strchr(template_cursor, '@')) != 0 &&
               argument_count < 6) {
            int have_argument = 0;

            switch (marker[1]) {
            case '2':
                if (cached_pronoun_mode == 0) {
                    format_arguments[argument_count] =
                        reinterpret_cast<int>(g_emptyString_004395ac);
                    have_argument = 1;
                } else {
                    marker[0] = '\0';
                    marker = marker + 1;
                    goto unknown_marker;
                }
                break;

            case 'A':
                format_arguments[argument_count] =
                    reinterpret_cast<int>(possessive_noun_text);
                have_argument = 1;
                break;

            case 'D':
                format_arguments[argument_count] =
                    reinterpret_cast<int>(unknown_text);
                have_argument = 1;
                break;

            case 'H':
                format_arguments[argument_count] =
                    reinterpret_cast<int>(reflexive_text);
                have_argument = 1;
                break;

            case 'I':
                format_arguments[argument_count] =
                    reinterpret_cast<int>(capitalized_subject_text);
                have_argument = 1;
                break;

            case 'L':
                format_arguments[argument_count] =
                    reinterpret_cast<int>(verb_text);
                have_argument = 1;
                break;

            case 'M':
                format_arguments[argument_count] =
                    reinterpret_cast<int>(capitalized_verb_text);
                have_argument = 1;
                break;

            case 'N':
                format_arguments[argument_count] =
                    reinterpret_cast<int>(name_pointer);
                have_argument = 1;
                break;

            case 'O':
                format_arguments[argument_count] =
                    reinterpret_cast<int>(object_text);
                have_argument = 1;
                break;

            case 'S':
                format_arguments[argument_count] =
                    reinterpret_cast<int>(event_argument_pointer);
                have_argument = 1;
                break;

            case 'U':
                format_arguments[argument_count] =
                    reinterpret_cast<int>(possessive_text);
                have_argument = 1;
                break;

            case 'W':
                format_arguments[argument_count] =
                    reinterpret_cast<int>(subject_text);
                have_argument = 1;
                break;

            case 'n':
                format_arguments[argument_count] =
                    reinterpret_cast<int>(active_name_pointer);
                have_argument = 1;
                break;

            default:
unknown_marker:
                break;
            }

            if (have_argument) {
                ++argument_count;
            }
            marker[0] = '%';
            ++marker;
            marker[0] = 's';
            ++marker;
            template_cursor = marker;
        }

        if (pass == 0) {
            output = primary_text;
        } else {
            output = secondary_text;
        }

        wvsprintfA(
            output,
            format_text + 1,
            reinterpret_cast<char*>(format_arguments));
        CharUpperBuffA(output, 1);
        ++pass;
    } while (pass <= 1);

    return primary_text;
}

#pragma optimize("", on)
#pragma code_seg()
