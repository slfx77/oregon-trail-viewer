// Isolated attempt2 probes for OtCommitWhoAmISelections @ 0x004294a0.
// Default-disabled; enable with
// OTWIN_ENABLE_COMMIT_WHO_AM_I_SELECTIONS_20260603_ATTEMPT2_WIP.

#ifndef OTWIN_ENABLE_COMMIT_WHO_AM_I_SELECTIONS_20260603_ATTEMPT2_WIP
#define OTWIN_ENABLE_COMMIT_WHO_AM_I_SELECTIONS_20260603_ATTEMPT2_WIP 0
#endif

#if OTWIN_ENABLE_COMMIT_WHO_AM_I_SELECTIONS_20260603_ATTEMPT2_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <string.h>

#pragma intrinsic(strcmp, strcpy, strlen)

typedef void* HWND_004294a0_A2;
typedef long LRESULT_004294a0_A2;

extern "C" __declspec(dllimport) HWND_004294a0_A2 __stdcall GetDlgItem(
    HWND_004294a0_A2 dialog,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall GetWindowTextA(
    HWND_004294a0_A2 window,
    char* text,
    int max_count);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    HWND_004294a0_A2 window,
    const char* text);
extern "C" __declspec(dllimport) LRESULT_004294a0_A2 __stdcall SendMessageA(
    HWND_004294a0_A2 window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

typedef LRESULT_004294a0_A2 (__stdcall *SendMessageFn_004294a0_A2)(
    HWND_004294a0_A2 window,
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

struct WhoAmIJourneyState_004294a0_A2 {
    char reserved_000[0xc0];
    char party_member_names[5][15];
    char reserved_10b[0x0b];
    short party_member_state[5];
};
#pragma pack(pop)

extern "C" WhoAmIJourneyState_004294a0_A2* g_journeyState;
extern "C" char g_whoAmIEmptyString_004294a0_A2[] = "";
extern "C" char g_whoAmILeaderMinimum_004294a0_A2[] = " ";

extern "C" void __cdecl OtCoverageFn_00430c50(
    char* destination,
    const char* source,
    int max_count);

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl
OtCommitWhoAmISelections_000294a0_A2_DirectParam_Wip(HWND_004294a0_A2 dialog)
{
    char edit_text[16];
    char* trimmed_text;
    int source_index;
    int compact_index;
    SendMessageFn_004294a0_A2 send_message;
    int occupation_index;

    GetWindowTextA(GetDlgItem(dialog, 0x528), edit_text, 0x0f);

    trimmed_text = edit_text;
    while (*trimmed_text == ' ') {
        ++trimmed_text;
    }

    if (strcmp(trimmed_text, g_whoAmILeaderMinimum_004294a0_A2) < 0) {
        strcpy(edit_text, g_whoAmIEmptyString_004294a0_A2);
        SetWindowTextA(GetDlgItem(dialog, 0x528), edit_text);
    }

    compact_index = 1;
    source_index = 1;
    OtCoverageFn_00430c50(
        g_journeyState->party_member_names[0],
        trimmed_text,
        0x0f);

    do {
        GetWindowTextA(
            GetDlgItem(dialog, source_index + 0x528),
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
            g_whoAmIEmptyString_004294a0_A2,
            0x0f);
        g_journeyState->party_member_state[(short)compact_index] = 0x0f;
        ++compact_index;
    }

    send_message = SendMessageA;
    occupation_index = 0;
    do {
        if (send_message(
                GetDlgItem(dialog, occupation_index + 0x51f),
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

extern "C" void __cdecl
OtCommitWhoAmISelections_000294a0_A2_RegisterOwnerLate_Wip(
    HWND_004294a0_A2 dialog)
{
    char edit_text[16];
    char* trimmed_text;
    int source_index;
    int compact_index;
    int occupation_index;
    SendMessageFn_004294a0_A2 send_message;
    register HWND_004294a0_A2 owner;

    owner = dialog;
    GetWindowTextA(GetDlgItem(owner, 0x528), edit_text, 0x0f);

    trimmed_text = edit_text;
    while (*trimmed_text == ' ') {
        ++trimmed_text;
    }

    if (strcmp(trimmed_text, g_whoAmILeaderMinimum_004294a0_A2) < 0) {
        strcpy(edit_text, g_whoAmIEmptyString_004294a0_A2);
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
            g_whoAmIEmptyString_004294a0_A2,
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

extern "C" void __cdecl
OtCommitWhoAmISelections_000294a0_A2_RegisterIndexes_Wip(
    HWND_004294a0_A2 dialog)
{
    char edit_text[16];
    register HWND_004294a0_A2 owner = dialog;
    register char* trimmed_text;
    register int compact_index;
    register int source_index;
    SendMessageFn_004294a0_A2 send_message;
    register int occupation_index;

    GetWindowTextA(GetDlgItem(owner, 0x528), edit_text, 0x0f);

    trimmed_text = edit_text;
    while (*trimmed_text == ' ') {
        ++trimmed_text;
    }

    if (strcmp(trimmed_text, g_whoAmILeaderMinimum_004294a0_A2) < 0) {
        strcpy(edit_text, g_whoAmIEmptyString_004294a0_A2);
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
            g_whoAmIEmptyString_004294a0_A2,
            0x0f);
        g_journeyState->party_member_state[(short)compact_index] = 0x0f;
        ++compact_index;
    }

    send_message = SendMessageA;
    occupation_index = 0;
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

extern "C" void __cdecl
OtCommitWhoAmISelections_000294a0_A2_RegisterParam_Wip(
    register HWND_004294a0_A2 dialog)
{
    char edit_text[16];
    char* trimmed_text;
    int source_index;
    int compact_index;
    SendMessageFn_004294a0_A2 send_message;
    int occupation_index;

    GetWindowTextA(GetDlgItem(dialog, 0x528), edit_text, 0x0f);

    trimmed_text = edit_text;
    while (*trimmed_text == ' ') {
        ++trimmed_text;
    }

    if (strcmp(trimmed_text, g_whoAmILeaderMinimum_004294a0_A2) < 0) {
        strcpy(edit_text, g_whoAmIEmptyString_004294a0_A2);
        SetWindowTextA(GetDlgItem(dialog, 0x528), edit_text);
    }

    compact_index = 1;
    source_index = 1;
    OtCoverageFn_00430c50(
        g_journeyState->party_member_names[0],
        trimmed_text,
        0x0f);

    do {
        GetWindowTextA(
            GetDlgItem(dialog, source_index + 0x528),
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
            g_whoAmIEmptyString_004294a0_A2,
            0x0f);
        g_journeyState->party_member_state[(short)compact_index] = 0x0f;
        ++compact_index;
    }

    send_message = SendMessageA;
    occupation_index = 0;
    do {
        if (send_message(
                GetDlgItem(dialog, occupation_index + 0x51f),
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

extern "C" void __cdecl
OtCommitWhoAmISelections_000294a0_A2_OwnerFirst_Wip(HWND_004294a0_A2 dialog)
{
    register HWND_004294a0_A2 owner = dialog;
    char edit_text[16];
    char* trimmed_text;
    int source_index;
    int compact_index;
    SendMessageFn_004294a0_A2 send_message;
    int occupation_index;

    GetWindowTextA(GetDlgItem(owner, 0x528), edit_text, 0x0f);

    trimmed_text = edit_text;
    while (*trimmed_text == ' ') {
        ++trimmed_text;
    }

    if (strcmp(trimmed_text, g_whoAmILeaderMinimum_004294a0_A2) < 0) {
        strcpy(edit_text, g_whoAmIEmptyString_004294a0_A2);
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
            g_whoAmIEmptyString_004294a0_A2,
            0x0f);
        g_journeyState->party_member_state[(short)compact_index] = 0x0f;
        ++compact_index;
    }

    send_message = SendMessageA;
    occupation_index = 0;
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

extern "C" void __cdecl
OtCommitWhoAmISelections_000294a0_A2_OwnerFirstRegisterTrim_Wip(
    HWND_004294a0_A2 dialog)
{
    register HWND_004294a0_A2 owner = dialog;
    char edit_text[16];
    register char* trimmed_text;
    int source_index;
    int compact_index;
    SendMessageFn_004294a0_A2 send_message;
    int occupation_index;

    GetWindowTextA(GetDlgItem(owner, 0x528), edit_text, 0x0f);

    trimmed_text = edit_text;
    while (*trimmed_text == ' ') {
        ++trimmed_text;
    }

    if (strcmp(trimmed_text, g_whoAmILeaderMinimum_004294a0_A2) < 0) {
        strcpy(edit_text, g_whoAmIEmptyString_004294a0_A2);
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
            g_whoAmIEmptyString_004294a0_A2,
            0x0f);
        g_journeyState->party_member_state[(short)compact_index] = 0x0f;
        ++compact_index;
    }

    send_message = SendMessageA;
    occupation_index = 0;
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

extern "C" void __cdecl
OtCommitWhoAmISelections_000294a0_A2_SplitBuffer_Wip(
    HWND_004294a0_A2 dialog)
{
    char edit_text_first;
    char edit_text_tail[15];
    char* edit_text;
    char* trimmed_text;
    int source_index;
    int compact_index;
    SendMessageFn_004294a0_A2 send_message;
    int occupation_index;

    edit_text = &edit_text_first;
    GetWindowTextA(GetDlgItem(dialog, 0x528), edit_text, 0x0f);

    trimmed_text = edit_text;
    while (*trimmed_text == ' ') {
        ++trimmed_text;
    }

    if (strcmp(trimmed_text, g_whoAmILeaderMinimum_004294a0_A2) < 0) {
        strcpy(edit_text, g_whoAmIEmptyString_004294a0_A2);
        SetWindowTextA(GetDlgItem(dialog, 0x528), edit_text);
    }

    compact_index = 1;
    source_index = 1;
    OtCoverageFn_00430c50(
        g_journeyState->party_member_names[0],
        trimmed_text,
        0x0f);

    do {
        GetWindowTextA(
            GetDlgItem(dialog, source_index + 0x528),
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
            g_whoAmIEmptyString_004294a0_A2,
            0x0f);
        g_journeyState->party_member_state[(short)compact_index] = 0x0f;
        ++compact_index;
    }

    send_message = SendMessageA;
    occupation_index = 0;
    do {
        if (send_message(
                GetDlgItem(dialog, occupation_index + 0x51f),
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

extern "C" void __cdecl
OtCommitWhoAmISelections_000294a0_A2_OwnerBits_Wip(HWND_004294a0_A2 dialog)
{
    register unsigned long owner_bits = (unsigned long)dialog;
    char edit_text[16];
    char* trimmed_text;
    int source_index;
    int compact_index;
    SendMessageFn_004294a0_A2 send_message;
    int occupation_index;

    GetWindowTextA(
        GetDlgItem((HWND_004294a0_A2)owner_bits, 0x528),
        edit_text,
        0x0f);

    trimmed_text = edit_text;
    while (*trimmed_text == ' ') {
        ++trimmed_text;
    }

    if (strcmp(trimmed_text, g_whoAmILeaderMinimum_004294a0_A2) < 0) {
        strcpy(edit_text, g_whoAmIEmptyString_004294a0_A2);
        SetWindowTextA(
            GetDlgItem((HWND_004294a0_A2)owner_bits, 0x528),
            edit_text);
    }

    compact_index = 1;
    source_index = 1;
    OtCoverageFn_00430c50(
        g_journeyState->party_member_names[0],
        trimmed_text,
        0x0f);

    do {
        GetWindowTextA(
            GetDlgItem(
                (HWND_004294a0_A2)owner_bits,
                source_index + 0x528),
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
            g_whoAmIEmptyString_004294a0_A2,
            0x0f);
        g_journeyState->party_member_state[(short)compact_index] = 0x0f;
        ++compact_index;
    }

    send_message = SendMessageA;
    occupation_index = 0;
    do {
        if (send_message(
                GetDlgItem(
                    (HWND_004294a0_A2)owner_bits,
                    occupation_index + 0x51f),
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
