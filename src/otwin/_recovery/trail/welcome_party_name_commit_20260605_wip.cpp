// Isolated recovery candidate for FUN_00416120 / welcome loss event setup.
//
// The old manifest WIP name calls this a welcome party-name commit, but the
// body allocates a 13-entry loss adjustment list, randomizes initial losses,
// applies and formats the loss text, and returns the shared event message
// buffer. Default-disabled until byte closed.

#ifndef OTWIN_ENABLE_WELCOME_PARTY_NAME_COMMIT_20260605_WIP
#define OTWIN_ENABLE_WELCOME_PARTY_NAME_COMMIT_20260605_WIP 0
#endif

#if OTWIN_ENABLE_WELCOME_PARTY_NAME_COMMIT_20260605_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);
extern "C" void* __cdecl OtAllocateNewBlock_RealCpp(unsigned int bytes);
extern "C" short* __fastcall OtClearEventAdjustmentList_RealCpp(
    short* adjustments);
extern "C" short __fastcall OtFormatEventAdjustmentList_0041a320_RealCpp(
    const char* person_event_text);
extern "C" int __fastcall OtHasEventAdjustmentEntries_RealCpp(
    const short* adjustments);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* instance,
    unsigned int resource_id,
    char* buffer,
    int buffer_count);

void __cdecl operator delete(void* block);

#pragma pack(push, 1)
struct JourneyState_00416120_20260605 {
    char reserved_000[0x96];
    short party_count;
    char reserved_098[2];
    short oxen_cap;
    short food_cap;
    short wheel_cap;
    short clothing_cap;
    short bullet_cap;
    short axle_cap;
    short tongue_cap;

    short OtShouldApplyOneMemberLossDependency_00416120();
};

struct WelcomeLossAdjustmentList_00416120 {
    short entries[13];

    static void* __cdecl operator new(unsigned int bytes);
    WelcomeLossAdjustmentList_00416120();
    void OtApplyLossEventAdjustmentListDependency_00416120();
    int OtHasEventAdjustmentEntriesDependency_00416120() const;
    short OtFormatEventAdjustmentListDependency_00416120(
        const char* person_event_text);
};

struct TrailMessageFormatter_00416120 {
    char reserved;

    void OtFormatGameMessageTextDependency_00416120(int string_id);
};

#pragma pack(pop)

extern "C" JourneyState_00416120_20260605* g_journeyState;
extern "C" void* g_appInstance;
extern "C" TrailMessageFormatter_00416120
    g_welcomeLossMessageFormatter_00416120 = {0};
extern "C" short g_welcomeLossFormattedAdjustmentCount_00416120 = 0;
extern "C" char g_welcomeLossMessageBuffer_00416120[1] = {0};

void* __cdecl WelcomeLossAdjustmentList_00416120::operator new(
    unsigned int bytes)
{
    return OtAllocateNewBlock_RealCpp(bytes);
}

WelcomeLossAdjustmentList_00416120::WelcomeLossAdjustmentList_00416120()
{
    OtClearEventAdjustmentList_RealCpp(entries);
}

void WelcomeLossAdjustmentList_00416120::
    OtApplyLossEventAdjustmentListDependency_00416120()
{
}

int WelcomeLossAdjustmentList_00416120::
    OtHasEventAdjustmentEntriesDependency_00416120() const
{
    return OtHasEventAdjustmentEntries_RealCpp(entries);
}

short WelcomeLossAdjustmentList_00416120::
    OtFormatEventAdjustmentListDependency_00416120(const char*)
{
    return 0;
}

void TrailMessageFormatter_00416120::
    OtFormatGameMessageTextDependency_00416120(int)
{
}

short JourneyState_00416120_20260605::
    OtShouldApplyOneMemberLossDependency_00416120()
{
    return 0;
}

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" char* __cdecl OtWelcomePartyNameCommit_20260605_Wip()
{
    WelcomeLossAdjustmentList_00416120* adjustments =
        new WelcomeLossAdjustmentList_00416120;

    short member_index = 0;
    while (member_index < g_journeyState->party_count) {
        if (OtRandomBelow_RealCpp(100) < 40) {
            ++adjustments->entries[0];
        }
        ++member_index;
    }

    adjustments->entries[3] =
        static_cast<short>(
            OtRandomBelow_RealCpp(g_journeyState->wheel_cap + 1));
    short spare_part_cap =
        static_cast<short>(
            g_journeyState->axle_cap + g_journeyState->tongue_cap);
    adjustments->entries[6] =
        static_cast<short>(
            OtRandomBelow_RealCpp(spare_part_cap + 1));
    adjustments->entries[4] =
        static_cast<short>(
            OtRandomBelow_RealCpp(g_journeyState->clothing_cap + 1));
    adjustments->entries[5] =
        static_cast<short>(
            OtRandomBelow_RealCpp(g_journeyState->bullet_cap + 1));
    adjustments->entries[2] =
        static_cast<short>(
            OtRandomBelow_RealCpp(g_journeyState->food_cap + 1));
    adjustments->entries[1] =
        static_cast<short>(
            OtRandomBelow_RealCpp(g_journeyState->oxen_cap + 1));

    if (g_journeyState->
            OtShouldApplyOneMemberLossDependency_00416120() == 1) {
        if (OtRandomBelow_RealCpp(100) < 40) {
            adjustments->entries[8] = 1;
        }
    } else {
        short loss_slot = 1;
        register int loss_value = loss_slot;
        do {
            if (OtRandomBelow_RealCpp(100) < 40) {
                adjustments->entries[8 + loss_slot] =
                    static_cast<short>(loss_value);
            }
            ++loss_slot;
        } while (loss_slot < 5);
    }

    adjustments->OtApplyLossEventAdjustmentListDependency_00416120();

    if (adjustments->OtHasEventAdjustmentEntriesDependency_00416120()) {
        char person_event_text[0x10];
        LoadStringA(g_appInstance, 0x3af, person_event_text, 0x0b);
        g_welcomeLossFormattedAdjustmentCount_00416120 =
            adjustments->OtFormatEventAdjustmentListDependency_00416120(
                person_event_text);
        g_welcomeLossMessageFormatter_00416120.
            OtFormatGameMessageTextDependency_00416120(0x3ac);
    } else {
        g_welcomeLossMessageFormatter_00416120.
            OtFormatGameMessageTextDependency_00416120(0x3ad);
    }

    delete adjustments;

    return g_welcomeLossMessageBuffer_00416120;
}

#pragma optimize("", on)

#endif
