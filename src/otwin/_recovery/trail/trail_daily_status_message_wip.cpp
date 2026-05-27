// Source-shaping candidates for FUN_00419660.
//
// The function initializes two embedded game-date slots and prepares the
// per-day trail status thresholds. It is kept in recovery until the VC4 output
// matches the original without exact-byte scaffolding.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

struct GameDateState_00419410 {
    void OtInitializeGameDate_RealCpp(short day_value);
};

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);
extern "C" int (__stdcall *PTR_ShowTrailStatusError_00419660)(
    void* owner,
    const char* text) = 0;
extern "C" const char g_trailDailyStatusBadStateText_00419660[] = "";

#pragma pack(push, 1)
struct TrailDailyStatusState_00419660 {
    char reserved_000[0x50];
    short status_message_id;
    short random_percent;
    short travel_threshold;
    short bonus_threshold;
    char reserved_058[0xcc];
    GameDateState_00419410 primary_date;
    char reserved_125[0x19];
    GameDateState_00419410 secondary_date;

    void OtTrailDailyStatusMessageAlt1_00419660_RealCpp(short status_code);
    void OtTrailDailyStatusMessageAlt2_00419660_RealCpp(short status_code);
    void OtTrailDailyStatusMessageAlt3_00419660_RealCpp(short status_code);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailDailyStatusState_00419660::
    OtTrailDailyStatusMessageAlt1_00419660_RealCpp(short status_code)
{
    register TrailDailyStatusState_00419660* state = this;
    register short message_id = status_code;

    state->primary_date.OtInitializeGameDate_RealCpp(message_id);
    state->secondary_date.OtInitializeGameDate_RealCpp(0);
    state->status_message_id = 0;
    state->bonus_threshold = 0;

    switch (message_id) {
    case 2:
        message_id = 0x21;
        state->travel_threshold = 0x1f4;
        state->bonus_threshold =
            static_cast<short>(OtRandomBelow_RealCpp(0x4b0));
        break;
    case 3:
        state->travel_threshold = 0x190;
        message_id = 0x2e;
        break;
    case 4:
        state->travel_threshold = 0x12c;
        message_id = 0x37;
        break;
    case 5:
        state->travel_threshold = 0xc8;
        message_id = 0x41;
        break;
    case 6:
        state->travel_threshold = 0x64;
        message_id = 0x46;
        break;
    case 7:
        state->travel_threshold = 0;
        message_id = 0x44;
        break;
    default:
        PTR_ShowTrailStatusError_00419660(
            0,
            g_trailDailyStatusBadStateText_00419660);
        break;
    }

    state->random_percent = static_cast<short>(
        (OtRandomBelow_RealCpp(0x28) + message_id) / 0x14);
    state->travel_threshold = static_cast<short>(
        state->travel_threshold + OtRandomBelow_RealCpp(0x64));
}

void TrailDailyStatusState_00419660::
    OtTrailDailyStatusMessageAlt2_00419660_RealCpp(short status_code)
{
    register TrailDailyStatusState_00419660* state = this;
    register short message_id = status_code;
    short fallback_message_id = status_code;

    state->primary_date.OtInitializeGameDate_RealCpp(message_id);
    state->secondary_date.OtInitializeGameDate_RealCpp(0);
    state->status_message_id = 0;
    state->bonus_threshold = 0;

    switch (message_id) {
    case 2:
        message_id = 0x21;
        state->travel_threshold = 0x1f4;
        state->bonus_threshold =
            static_cast<short>(OtRandomBelow_RealCpp(0x4b0));
        break;
    case 3:
        state->travel_threshold = 0x190;
        message_id = 0x2e;
        break;
    case 4:
        state->travel_threshold = 0x12c;
        message_id = 0x37;
        break;
    case 5:
        state->travel_threshold = 0xc8;
        message_id = 0x41;
        break;
    case 6:
        state->travel_threshold = 0x64;
        message_id = 0x46;
        break;
    case 7:
        state->travel_threshold = 0;
        message_id = 0x44;
        break;
    default:
        PTR_ShowTrailStatusError_00419660(
            0,
            g_trailDailyStatusBadStateText_00419660);
        message_id = fallback_message_id;
        break;
    }

    state->random_percent = static_cast<short>(
        (OtRandomBelow_RealCpp(0x28) + message_id) / 0x14);
    state->travel_threshold = static_cast<short>(
        state->travel_threshold + OtRandomBelow_RealCpp(0x64));
}

void TrailDailyStatusState_00419660::
    OtTrailDailyStatusMessageAlt3_00419660_RealCpp(short status_code)
{
    register TrailDailyStatusState_00419660* state = this;
    register short message_id = status_code;
    volatile short fallback_message_id;

    state->primary_date.OtInitializeGameDate_RealCpp(message_id);
    state->secondary_date.OtInitializeGameDate_RealCpp(0);
    state->status_message_id = 0;
    state->bonus_threshold = 0;

    switch (message_id) {
    case 2:
        message_id = 0x21;
        state->travel_threshold = 0x1f4;
        state->bonus_threshold =
            static_cast<short>(OtRandomBelow_RealCpp(0x4b0));
        break;
    case 3:
        state->travel_threshold = 0x190;
        message_id = 0x2e;
        break;
    case 4:
        state->travel_threshold = 0x12c;
        message_id = 0x37;
        break;
    case 5:
        state->travel_threshold = 0xc8;
        message_id = 0x41;
        break;
    case 6:
        state->travel_threshold = 0x64;
        message_id = 0x46;
        break;
    case 7:
        state->travel_threshold = 0;
        message_id = 0x44;
        break;
    default:
        PTR_ShowTrailStatusError_00419660(
            0,
            g_trailDailyStatusBadStateText_00419660);
        message_id = fallback_message_id;
        break;
    }

    state->random_percent = static_cast<short>(
        (OtRandomBelow_RealCpp(0x28) + message_id) / 0x14);
    state->travel_threshold = static_cast<short>(
        state->travel_threshold + OtRandomBelow_RealCpp(0x64));
}

#pragma optimize("", on)
