// Isolated semantic recovery for OtWriteGraveRecordToIni @ 0x004120b0.
//
// Default-disabled so the accepted manifest row remains owned by the
// scaffold-drain WIP until this candidate byte-closes.

#ifndef OTWIN_ENABLE_WRITE_GRAVE_RECORD_TO_INI_20260602_WIP
#define OTWIN_ENABLE_WRITE_GRAVE_RECORD_TO_INI_20260602_WIP 0
#endif

#if OTWIN_ENABLE_WRITE_GRAVE_RECORD_TO_INI_20260602_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" char* __cdecl strcpy(char* destination, const char* source);
extern "C" char* __cdecl strncpy(
    char* destination,
    const char* source,
    unsigned int count);
#pragma intrinsic(strcpy)

typedef int (__cdecl *WsprintfAFn_004120b0)(
    char* buffer,
    const char* format,
    ...);

typedef int (__stdcall *WritePrivateProfileStringAFn_004120b0)(
    const char* section_name,
    const char* key_name,
    const char* string_value,
    const char* file_name);

extern "C" WsprintfAFn_004120b0 PTR_wsprintfA_0041ac20;
extern "C" WritePrivateProfileStringAFn_004120b0
    PTR_WritePrivateProfileStringA_00411ef0;

extern "C" const char* PTR_s_oregon_ini_004390dc;
extern "C" const char g_zoneFormat_00439c28[];
extern "C" const char g_graveLastLandmark_00439c14[];
extern "C" const char g_graveNextLandmark_00439c00[];
extern "C" const char g_graveMilesToNext_00439bec[];
extern "C" const char g_graveName_00439be0[];
extern "C" const char g_epitaph_00439bd8[];
extern "C" const char g_graveIntegerFormat_004120b0[] = "%d";

#pragma pack(push, 1)
struct RouteDescriptor_004120b0_20260602 {
    char reserved_000[6];
    short zone;
};

struct JourneyState_004120b0_20260602 {
    char reserved_000[0x5e];
    short landmark_history[0x16];
    short miles_to_next;
    short reserved_08c;
    short next_landmark;
    char reserved_090[0x30];
    char party_member_names[5][15];
};

struct GraveRecord_004120b0_20260602 {
    short zone;
    short last_landmark;
    short next_landmark;
    short miles_to_next;
    char name[15];
    char epitaph[45];

    void OtWriteGraveRecordToIni_20260602_Candidate(
        const char* epitaph_text);
};
#pragma pack(pop)

extern "C" RouteDescriptor_004120b0_20260602* DAT_0043a094;
extern "C" JourneyState_004120b0_20260602* g_journeyState;

#pragma optimize("s", off)
#pragma optimize("t", on)

void GraveRecord_004120b0_20260602::
    OtWriteGraveRecordToIni_20260602_Candidate(const char* epitaph_text)
{
    char value_text[12];
    char section[12];
    short last_landmark_value;
    register WritePrivateProfileStringAFn_004120b0 write_ini;
    WsprintfAFn_004120b0 format_text;

    zone = DAT_0043a094->zone;

    last_landmark_value = 0;
    if (g_journeyState->landmark_history[0] != last_landmark_value) {
        last_landmark_value =
            g_journeyState->landmark_history[
                g_journeyState->landmark_history[0]];
    }
    last_landmark = last_landmark_value;

    next_landmark = g_journeyState->next_landmark;
    miles_to_next = g_journeyState->miles_to_next;

    strcpy(name, g_journeyState->party_member_names[0]);
    strncpy(epitaph, epitaph_text, 0x2d);

    format_text = PTR_wsprintfA_0041ac20;
    format_text(section, g_zoneFormat_00439c28, static_cast<int>(zone));
    format_text(
        value_text,
        g_graveIntegerFormat_004120b0,
        static_cast<int>(last_landmark));

    write_ini = PTR_WritePrivateProfileStringA_00411ef0;
    write_ini(
        section,
        g_graveLastLandmark_00439c14,
        value_text,
        PTR_s_oregon_ini_004390dc);

    format_text(
        value_text,
        g_graveIntegerFormat_004120b0,
        static_cast<int>(next_landmark));
    write_ini(
        section,
        g_graveNextLandmark_00439c00,
        value_text,
        PTR_s_oregon_ini_004390dc);

    format_text(
        value_text,
        g_graveIntegerFormat_004120b0,
        static_cast<int>(miles_to_next));
    write_ini(
        section,
        g_graveMilesToNext_00439bec,
        value_text,
        PTR_s_oregon_ini_004390dc);

    write_ini(
        section,
        g_graveName_00439be0,
        name,
        PTR_s_oregon_ini_004390dc);
    write_ini(
        section,
        g_epitaph_00439bd8,
        epitaph,
        PTR_s_oregon_ini_004390dc);
}

#pragma optimize("", on)

#endif
