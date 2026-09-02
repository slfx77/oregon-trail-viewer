// Product semantic owner for OtWriteGraveRecordToIni @ 0x004120b0.

#include "grave_site_runtime.h"

extern "C" char* __cdecl strcpy(char* destination, const char* source);
extern "C" char* __cdecl strncpy(
    char* destination,
    const char* source,
    unsigned int count);
#pragma intrinsic(strcpy)

typedef int (__cdecl *OtGraveWsprintfAFn)(
    char* buffer,
    const char* format,
    ...);
typedef int (__stdcall *OtWritePrivateProfileStringAFn)(
    const char* section_name,
    const char* key_name,
    const char* string_value,
    const char* file_name);

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char* buffer,
    const char* format,
    ...);
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(
    const char* section_name,
    const char* key_name,
    const char* string_value,
    const char* file_name);

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "kernel32.lib")

extern "C" const char* PTR_s_oregon_ini_004390dc;
extern "C" const char g_zoneFormat_00439c28[];
extern "C" const char g_graveIntegerFormat_00439c30[];
extern "C" const char g_graveLastLandmark_00439c14[];
extern "C" const char g_graveNextLandmark_00439c00[];
extern "C" const char g_graveMilesToNext_00439bec[];
extern "C" const char g_graveName_00439be0[];
extern "C" const char g_epitaph_00439bd8[];

extern "C" void* g_activeRouteDescriptor;
extern "C" void* g_journeyState;

#pragma pack(push, 1)
struct GraveWriterRouteView_004120b0 {
    char reserved_000[6];
    short zone;
};

struct GraveWriterJourneyView_004120b0 {
    char reserved_000[0x5e];
    short landmark_history[0x16];
    short miles_to_next;
    short reserved_08c;
    short next_landmark;
    char reserved_090[0x30];
    char party_member_names[5][15];
};
#pragma pack(pop)

typedef char OtGraveWriterRouteZoneOffsetMustBe06[
    (unsigned int)&(((GraveWriterRouteView_004120b0*)0)->zone) == 0x06
        ? 1
        : -1];
typedef char OtGraveWriterJourneyMilesOffsetMustBe8A[
    (unsigned int)&(
        ((GraveWriterJourneyView_004120b0*)0)->miles_to_next) == 0x8a
        ? 1
        : -1];
typedef char OtGraveWriterJourneyNextOffsetMustBe8E[
    (unsigned int)&(
        ((GraveWriterJourneyView_004120b0*)0)->next_landmark) == 0x8e
        ? 1
        : -1];
typedef char OtGraveWriterJourneyNameOffsetMustBeC0[
    (unsigned int)&(
        ((GraveWriterJourneyView_004120b0*)0)->party_member_names) == 0xc0
        ? 1
        : -1];

#pragma optimize("s", off)
#pragma optimize("t", on)

void GraveSiteRuntime_00411ee0::
    OtWriteGraveRecordToIni_000120b0_Product(
        const char* epitaph_text)
{
    GraveWriterRouteView_004120b0* route =
        reinterpret_cast<GraveWriterRouteView_004120b0*>(
            g_activeRouteDescriptor);
    GraveWriterJourneyView_004120b0* journey =
        reinterpret_cast<GraveWriterJourneyView_004120b0*>(
            g_journeyState);
    char value_text[12];
    char section[12];
    short last_landmark_value;
    short landmark_count;
    register OtWritePrivateProfileStringAFn write_ini;
    register char* epitaph_destination;
    register OtGraveWsprintfAFn format_text;

    cached_zone = route->zone;

    last_landmark_value = 0;
    landmark_count = journey->landmark_history[0];
    if (last_landmark_value != landmark_count) {
        last_landmark_value =
            journey->landmark_history[landmark_count];
    }
    last_landmark = last_landmark_value;

    next_landmark = journey->next_landmark;
    miles_to_next = journey->miles_to_next;

    strcpy(grave_name, journey->party_member_names[0]);
    epitaph_destination = reinterpret_cast<char*>(this) + 0x17;
    strncpy(epitaph_destination, epitaph_text, 0x2d);

    format_text = wsprintfA;
    format_text(
        section,
        g_zoneFormat_00439c28,
        static_cast<int>(cached_zone));
    format_text(
        value_text,
        g_graveIntegerFormat_00439c30,
        static_cast<int>(last_landmark));

    write_ini = WritePrivateProfileStringA;
    write_ini(
        section,
        g_graveLastLandmark_00439c14,
        value_text,
        PTR_s_oregon_ini_004390dc);

    format_text(
        value_text,
        g_graveIntegerFormat_00439c30,
        static_cast<int>(next_landmark));
    write_ini(
        section,
        g_graveNextLandmark_00439c00,
        value_text,
        PTR_s_oregon_ini_004390dc);

    format_text(
        value_text,
        g_graveIntegerFormat_00439c30,
        static_cast<int>(miles_to_next));
    write_ini(
        section,
        g_graveMilesToNext_00439bec,
        value_text,
        PTR_s_oregon_ini_004390dc);

    write_ini(
        section,
        g_graveName_00439be0,
        grave_name,
        PTR_s_oregon_ini_004390dc);
    write_ini(
        section,
        g_epitaph_00439bd8,
        epitaph_destination,
        PTR_s_oregon_ini_004390dc);
}

#pragma optimize("", on)
