// Isolated recovery candidate for OtRecordHuntOutcomeMessage @ 0x00402fc0.
//
// Default-disabled while source shaping is in progress.

#ifndef OTWIN_ENABLE_RECORD_HUNT_OUTCOME_MESSAGE_20260605_WIP
#define OTWIN_ENABLE_RECORD_HUNT_OUTCOME_MESSAGE_20260605_WIP 0
#endif

#if OTWIN_ENABLE_RECORD_HUNT_OUTCOME_MESSAGE_20260605_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <stdlib.h>
#include <string.h>

#pragma comment(lib, "user32.lib")
#pragma intrinsic(strlen, memset)

typedef void* HINSTANCE_00402fc0;

extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    HINSTANCE_00402fc0 instance,
    unsigned int resource_id,
    char* buffer,
    int buffer_length);

extern "C" HINSTANCE_00402fc0 DAT_004390a8 = 0;
extern "C" void* DAT_00439d58 = 0;

#pragma pack(push, 1)
struct HuntOutcomeMessageState_00402fc0 {
    int reserved_00;
    int primary_pounds;
    int kept_pounds;
    int secondary_pounds;
};

struct HuntMessageFormatter_00402fc0 {
    char* second_text;
    char* reserved_04;
    char* first_text;

    void OtFormatGameMessageTextDependency_00402fc0(int string_id);
};
#pragma pack(pop)

extern "C" HuntMessageFormatter_00402fc0 DAT_0043b6a0 = {0, 0, 0};
extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(const void* party);

#pragma optimize("s", off)
#pragma optimize("t", on)

void HuntMessageFormatter_00402fc0::
OtFormatGameMessageTextDependency_00402fc0(int)
{
}

#define OT_CLEAR_200_BYTE_BUFFER(buffer) memset((buffer), 0, 200)

extern "C" void __cdecl
OtRecordHuntOutcomeMessage_00002fc0_20260605_Wip(
    HuntOutcomeMessageState_00402fc0* outcome)
{
    char first_text[200];
    char second_text[200];
    int primary_pounds;
    int secondary_pounds;
    int message_id;

    primary_pounds = outcome->primary_pounds;
    if (primary_pounds == 0) {
        if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) <= 1) {
            message_id = 0x3c9;
        } else {
            message_id = 0x3c8;
        }
    } else {
        secondary_pounds = outcome->secondary_pounds;
        if (primary_pounds == secondary_pounds) {
            OT_CLEAR_200_BYTE_BUFFER(first_text);
            _itoa(secondary_pounds, first_text, 10);
            LoadStringA(
                DAT_004390a8,
                (outcome->secondary_pounds == 1) + 0x3b8,
                first_text + strlen(first_text),
                200 - strlen(first_text));
            DAT_0043b6a0.first_text = first_text;
            message_id = 0x3cb;
        } else if (outcome->kept_pounds == secondary_pounds) {
            OT_CLEAR_200_BYTE_BUFFER(first_text);
            _itoa(primary_pounds, first_text, 10);
            LoadStringA(
                DAT_004390a8,
                0x3b8,
                first_text + strlen(first_text),
                200 - strlen(first_text));
            DAT_0043b6a0.first_text = first_text;

            OT_CLEAR_200_BYTE_BUFFER(second_text);
            _itoa(outcome->secondary_pounds, second_text, 10);
            LoadStringA(
                DAT_004390a8,
                0x3b8,
                second_text + strlen(second_text),
                200 - strlen(second_text));
            DAT_0043b6a0.second_text = second_text;

            if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) <= 1) {
                message_id = 0x3ce;
            } else {
                message_id = 0x3cd;
            }
        } else if (secondary_pounds == 0) {
            OT_CLEAR_200_BYTE_BUFFER(first_text);
            _itoa(primary_pounds, first_text, 10);
            LoadStringA(
                DAT_004390a8,
                0x3b8,
                first_text + strlen(first_text),
                200 - strlen(first_text));
            DAT_0043b6a0.first_text = first_text;
            message_id = 0x3cf;
        } else {
            OT_CLEAR_200_BYTE_BUFFER(first_text);
            _itoa(primary_pounds, first_text, 10);
            LoadStringA(
                DAT_004390a8,
                0x3b8,
                first_text + strlen(first_text),
                200 - strlen(first_text));
            DAT_0043b6a0.first_text = first_text;

            OT_CLEAR_200_BYTE_BUFFER(second_text);
            secondary_pounds = outcome->secondary_pounds;
            _itoa(secondary_pounds, second_text, 10);
            LoadStringA(
                DAT_004390a8,
                (secondary_pounds == 1) + 0x3b8,
                second_text + strlen(second_text),
                200 - strlen(second_text));
            DAT_0043b6a0.second_text = second_text;

            if (OtCountLivingPartyMembers_RealCpp(DAT_00439d58) <= 1) {
                message_id = 0x3d1;
            } else {
                message_id = 0x3d0;
            }
        }
    }

    DAT_0043b6a0.OtFormatGameMessageTextDependency_00402fc0(message_id);
}

#pragma optimize("", on)

#endif
