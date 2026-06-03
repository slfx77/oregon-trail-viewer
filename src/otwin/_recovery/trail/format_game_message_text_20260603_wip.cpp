// Isolated readable WIP for OtFormatGameMessageText @ 0x0041ac80.
//
// Default-disabled so ordinary match-candidate builds keep using the current
// manifest symbol. Enable only for focused byte-shaping experiments:
// /DOTWIN_ENABLE_FORMAT_GAME_MESSAGE_TEXT_20260603_WIP

#if defined(OTWIN_ENABLE_FORMAT_GAME_MESSAGE_TEXT_20260603_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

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

extern "C" char* __cdecl strcat(char* destination, const char* source);
extern "C" char* __cdecl strchr(char* text, int ch);
extern "C" unsigned int __cdecl strlen(const char* text);

extern "C" void* g_resourceModule;
extern "C" char g_trailEventTempText[0x1d];
extern "C" const char g_trailEventFollowupText[];
extern "C" const char g_spaceText_0041ac80[] = " ";
extern "C" const char g_emptyString_0041ac80[] = "";

#pragma pack(push, 1)
struct TrailDateState_00419280 {
    void OtAdvanceGameDate_RealCpp();
};

struct TrailEventTextRuntime_0041aac0_20260603 {
    char* name_pointer;                 // +0x00
    char* active_name_pointer;          // +0x04
    char* event_argument_pointer;       // +0x08
    char reserved_0c[0x04];
    short cached_pronoun_mode;          // +0x10
    char unknown_text[0x0a];            // +0x12
    char subject_text[0x0a];            // +0x1c
    char capitalized_subject_text[0x0a];// +0x26
    char object_text[0x0a];             // +0x30
    char possessive_text[0x0a];         // +0x3a
    char verb_text[0x0a];               // +0x44
    char capitalized_verb_text[0x0a];   // +0x4e
    char possessive_noun_text[0x0a];    // +0x58
    char reflexive_text[0x0a];          // +0x62
    char primary_text[0x190];           // +0x6c
    char secondary_text[0x190];         // +0x1fc
    int death_prefix_pending;           // +0x38c

    char* OtFormatGameMessageText_0001ac80_Wip(int string_id);
    void OtPrepareMessagePronounSet_0001aac0_Wip(short requested_mode);
};

struct TrailEventDateText_0041ac80_20260603 {
    char bytes[0x1a];
};
#pragma pack(pop)

extern "C" TrailEventTextRuntime_0041aac0_20260603 g_trailEventRuntimeState;
extern "C" void* g_journeyState;

#pragma optimize("s", off)
#pragma optimize("t", on)

char* TrailEventTextRuntime_0041aac0_20260603::
    OtFormatGameMessageText_0001ac80_Wip(int string_id)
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
            reinterpret_cast<TrailDateState_00419280*>(date_text)->
                OtAdvanceGameDate_RealCpp();
            template_cursor += LoadStringA(
                g_resourceModule,
                0x340,
                template_cursor,
                0x100);
            strcat(template_cursor, g_trailEventFollowupText);
            strcat(template_cursor, date_text);
            strcat(template_cursor, g_spaceText_0041ac80);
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
                        reinterpret_cast<int>(g_emptyString_0041ac80);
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

        wvsprintfA(output, format_text + 1, reinterpret_cast<char*>(format_arguments));
        CharUpperBuffA(output, 1);
        ++pass;
    } while (pass <= 1);

    return primary_text;
}

#pragma optimize("", on)

#endif
