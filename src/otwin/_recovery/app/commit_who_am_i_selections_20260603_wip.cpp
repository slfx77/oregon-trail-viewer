// Isolated semantic recovery candidate for OtCommitWhoAmISelections
// @ Oregon32.exe RVA 0x000294a0.
//
// Keep disabled by default. Enable only for focused otmatch probes with
// OTWIN_ENABLE_COMMIT_WHO_AM_I_SELECTIONS_20260603_WIP.

#ifndef OTWIN_ENABLE_COMMIT_WHO_AM_I_SELECTIONS_20260603_WIP
#define OTWIN_ENABLE_COMMIT_WHO_AM_I_SELECTIONS_20260603_WIP 0
#endif

#if OTWIN_ENABLE_COMMIT_WHO_AM_I_SELECTIONS_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(strcmp, strcpy, strlen)

typedef void* HWND_004294a0;
typedef long LRESULT_004294a0;

extern "C" __declspec(dllimport) HWND_004294a0 __stdcall GetDlgItem(
    HWND_004294a0 dialog,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall GetWindowTextA(
    HWND_004294a0 window,
    char* text,
    int max_count);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    HWND_004294a0 window,
    const char* text);
extern "C" __declspec(dllimport) LRESULT_004294a0 __stdcall SendMessageA(
    HWND_004294a0 window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

typedef LRESULT_004294a0 (__stdcall *SendMessageFn_004294a0)(
    HWND_004294a0 window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

#pragma pack(push, 1)
struct JourneyOccupationState_00419760 {
    char reserved_000[0xa8];
    int cash_cents;
    short occupation;
    char occupation_name[15];

    void OtSetOccupationAndStartingCash_00419760_RealCpp(short occupation_id);
};

struct WhoAmIJourneyState_004294a0 {
    char reserved_000[0xc0];
    char party_member_names[5][15];
    char reserved_10b[0x0b];
    short party_member_state[5];
};
#pragma pack(pop)

extern "C" WhoAmIJourneyState_004294a0* g_journeyState;
extern "C" char g_whoAmIEmptyString_004294a0[] = "";
extern "C" char g_whoAmILeaderMinimum_004294a0[] = " ";

extern "C" void __cdecl OtCoverageFn_00430c50(
    char* destination,
    const char* source,
    int max_count);

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl
OtCommitWhoAmISelections_000294a0_20260603_Wip(HWND_004294a0 dialog)
{
    char edit_text[16];
    register HWND_004294a0 owner = dialog;
    char* trimmed_text;
    int source_index;
    int compact_index;
    int occupation_index;
    SendMessageFn_004294a0 send_message;

    GetWindowTextA(GetDlgItem(owner, 0x528), edit_text, 0x0f);

    trimmed_text = edit_text;
    while (*trimmed_text == ' ') {
        ++trimmed_text;
    }

    if (strcmp(trimmed_text, g_whoAmILeaderMinimum_004294a0) < 0) {
        strcpy(edit_text, g_whoAmIEmptyString_004294a0);
        SetWindowTextA(GetDlgItem(owner, 0x528), edit_text);
    }

    compact_index = 1;
    source_index = 1;
    OtCoverageFn_00430c50(
        g_journeyState->party_member_names[0],
        trimmed_text,
        0x0f);

    do {
        GetWindowTextA(
            GetDlgItem(owner, source_index + 0x528),
            edit_text,
            0x0f);

        trimmed_text = edit_text;
        while (*trimmed_text == ' ') {
            ++trimmed_text;
        }

        if (strlen(trimmed_text) != 0) {
            OtCoverageFn_00430c50(
                g_journeyState->party_member_names[(short)compact_index],
                trimmed_text,
                0x0f);
            ++compact_index;
        }

        ++source_index;
    } while (source_index < 5);

    while (compact_index < 5) {
        OtCoverageFn_00430c50(
            g_journeyState->party_member_names[(short)compact_index],
            g_whoAmIEmptyString_004294a0,
            0x0f);
        g_journeyState->party_member_state[(short)compact_index] = 0x0f;
        ++compact_index;
    }

    occupation_index = 0;
    send_message = SendMessageA;
    do {
        if (send_message(
                GetDlgItem(owner, occupation_index + 0x51f),
                0x00f0,
                0,
                0) != 0) {
            ((JourneyOccupationState_00419760*)g_journeyState)->
                OtSetOccupationAndStartingCash_00419760_RealCpp(
                    (short)occupation_index);
        }
        ++occupation_index;
    } while (occupation_index < 8);
}

#pragma optimize("", on)

#endif
