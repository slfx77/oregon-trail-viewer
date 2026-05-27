// Extra semantic recovery probes for OtSetOccupationAndStartingCash @ 0x00419760.
// These are recovery-only candidates; the accepted product candidate lives in
// src/otwin/trail/occupation_starting_cash.cpp.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#if defined(OTWIN_ENABLE_OCCUPATION_STARTING_CASH_EXTRA_WIP)

extern "C" void* g_resourceModule_00419760;
extern "C" const char g_undefinedOccupationError_00419760[];

extern "C" int (__stdcall *PTR_LoadStringA_00419760)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);

extern "C" int __cdecl OtPrintUndefinedOccupationError_00419760(const char*);

#pragma pack(push, 1)
struct JourneyOccupationState_00419760_Extra {
    char reserved_000[0xa8];
    int cash_cents;
    short occupation;
    char occupation_name[15];

    void OtSetOccupationAndStartingCash_00419760_AltExplicit(short occupation_id);
    void OtSetOccupationAndStartingCash_00419760_AltAllTemps(short occupation_id);
    void OtSetOccupationAndStartingCash_00419760_AltGotoBlocks(short occupation_id);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void JourneyOccupationState_00419760_Extra::
    OtSetOccupationAndStartingCash_00419760_AltExplicit(short occupation_id)
{
    register JourneyOccupationState_00419760_Extra* journey = this;

    journey->occupation = occupation_id;

    switch (occupation_id) {
    case 0:
        journey->cash_cents = 160000;
        break;
    case 1:
        {
            int starting_cash = 80000;
            journey->cash_cents = starting_cash;
        }
        break;
    case 2:
        journey->cash_cents = 80000;
        break;
    case 3:
        journey->cash_cents = 120000;
        break;
    case 4:
        {
            int starting_cash = 120000;
            journey->cash_cents = starting_cash;
        }
        break;
    case 5:
        {
            int starting_cash = 80000;
            journey->cash_cents = starting_cash;
        }
        break;
    case 6:
    case 7:
        journey->cash_cents = 40000;
        break;
    default:
        OtPrintUndefinedOccupationError_00419760(
            g_undefinedOccupationError_00419760);
        break;
    }

    PTR_LoadStringA_00419760(
        g_resourceModule_00419760,
        occupation_id + 0xa0,
        journey->occupation_name,
        0x0f);
}

void JourneyOccupationState_00419760_Extra::
    OtSetOccupationAndStartingCash_00419760_AltAllTemps(short occupation_id)
{
    register JourneyOccupationState_00419760_Extra* journey = this;

    journey->occupation = occupation_id;

    switch (occupation_id) {
    case 0:
        {
            int starting_cash = 160000;
            journey->cash_cents = starting_cash;
        }
        break;
    case 1:
        {
            int starting_cash = 80000;
            journey->cash_cents = starting_cash;
        }
        break;
    case 2:
        {
            int starting_cash = 80000;
            journey->cash_cents = starting_cash;
        }
        break;
    case 3:
        {
            int starting_cash = 120000;
            journey->cash_cents = starting_cash;
        }
        break;
    case 4:
        {
            int starting_cash = 120000;
            journey->cash_cents = starting_cash;
        }
        break;
    case 5:
        {
            int starting_cash = 80000;
            journey->cash_cents = starting_cash;
        }
        break;
    case 6:
    case 7:
        {
            int starting_cash = 40000;
            journey->cash_cents = starting_cash;
        }
        break;
    default:
        OtPrintUndefinedOccupationError_00419760(
            g_undefinedOccupationError_00419760);
        break;
    }

    PTR_LoadStringA_00419760(
        g_resourceModule_00419760,
        occupation_id + 0xa0,
        journey->occupation_name,
        0x0f);
}

void JourneyOccupationState_00419760_Extra::
    OtSetOccupationAndStartingCash_00419760_AltGotoBlocks(short occupation_id)
{
    register JourneyOccupationState_00419760_Extra* journey = this;

    journey->occupation = occupation_id;

    switch (occupation_id) {
    case 0:
        goto set_banker_cash;
    case 1:
        goto set_carpenter_cash;
    case 2:
        goto set_farmer_cash;
    case 3:
        goto set_physician_cash;
    case 4:
        goto set_merchant_cash;
    case 5:
        goto set_blacksmith_cash;
    case 6:
    case 7:
        goto set_other_cash;
    default:
        OtPrintUndefinedOccupationError_00419760(
            g_undefinedOccupationError_00419760);
        goto load_occupation_name;
    }

set_banker_cash:
    journey->cash_cents = 160000;
    goto load_occupation_name;
set_carpenter_cash:
    journey->cash_cents = 80000;
    goto load_occupation_name;
set_farmer_cash:
    journey->cash_cents = 80000;
    goto load_occupation_name;
set_physician_cash:
    journey->cash_cents = 120000;
    goto load_occupation_name;
set_merchant_cash:
    journey->cash_cents = 120000;
    goto load_occupation_name;
set_blacksmith_cash:
    journey->cash_cents = 80000;
    goto load_occupation_name;
set_other_cash:
    journey->cash_cents = 40000;

load_occupation_name:
    PTR_LoadStringA_00419760(
        g_resourceModule_00419760,
        occupation_id + 0xa0,
        journey->occupation_name,
        0x0f);
}

#pragma optimize("", on)

#endif
