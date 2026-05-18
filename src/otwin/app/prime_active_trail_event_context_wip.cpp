// Isolated semantic variants for OtPrimeActiveTrailEventContext @ 0x004163c0.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" char g_trailEventMessageBuffer[];
extern "C" const char g_trailEventPromptText[];
extern "C" const char g_trailEventFollowupText[];

#pragma pack(push, 1)
struct JourneyStateForTrailEventContext_004163c0_Wip {
    char reserved_00[0x50];
    unsigned short field_50;
    char reserved_52[4];
    unsigned short field_56;
};

struct TrailEventContextSource_004163c0_Wip {
    char reserved_00[6];
    unsigned short message_count;
    char reserved_08[8];
    unsigned short variant_text_ids[4];
    char reserved_18[8];
    unsigned short field_20;
    unsigned short field_22;
    unsigned short field_24;
    unsigned short field_26;

    void OtPrimeActiveTrailEventContextAlt1_004163c0_RealCpp();
    void OtPrimeActiveTrailEventContextAlt2_004163c0_RealCpp();
    void OtPrimeActiveTrailEventContextAlt3_004163c0_RealCpp();
    void OtPrimeActiveTrailEventContextAlt4_004163c0_RealCpp();
    void OtPrimeActiveTrailEventContextAlt5_004163c0_RealCpp();
    void OtPrimeActiveTrailEventContextAlt6_004163c0_RealCpp();
    void OtPrimeActiveTrailEventContextAlt7_004163c0_RealCpp();
    void OtPrimeActiveTrailEventContextAlt8_004163c0_RealCpp();
};
#pragma pack(pop)

extern "C" JourneyStateForTrailEventContext_004163c0_Wip* g_journeyState;

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailEventContextSource_004163c0_Wip::
OtPrimeActiveTrailEventContextAlt1_004163c0_RealCpp()
{
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer + 0x1e) = 0;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer) = message_count;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 2) = field_20;
    JourneyStateForTrailEventContext_004163c0_Wip* journey_for_weather =
        g_journeyState;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer + 0x20) = field_26;
    JourneyStateForTrailEventContext_004163c0_Wip* journey_for_route =
        g_journeyState;
    unsigned short variant =
        static_cast<unsigned short>(journey_for_weather->field_56 >= 1);
    if (journey_for_route->field_50 != 0) {
        variant = static_cast<unsigned short>(variant + 2);
    }

    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 6) =
        variant_text_ids[static_cast<short>(variant)];
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x0a) = field_22;
    *reinterpret_cast<volatile unsigned int*>(g_trailEventMessageBuffer + 0x0e) =
        field_24;
    *reinterpret_cast<const char**>(g_trailEventMessageBuffer + 0x16) =
        g_trailEventPromptText;
    *reinterpret_cast<const char**>(g_trailEventMessageBuffer + 0x1a) =
        g_trailEventFollowupText;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x12) =
        message_count + 0x258;
}

void TrailEventContextSource_004163c0_Wip::
OtPrimeActiveTrailEventContextAlt2_004163c0_RealCpp()
{
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer + 0x1e) = 0;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer) = message_count;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 2) = field_20;
    JourneyStateForTrailEventContext_004163c0_Wip* journey_for_weather =
        g_journeyState;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer + 0x20) = field_26;
    JourneyStateForTrailEventContext_004163c0_Wip* journey_for_route =
        g_journeyState;
    unsigned short variant =
        static_cast<unsigned short>(journey_for_weather->field_56 >= 1);
    if (journey_for_route->field_50 != 0) {
        variant = static_cast<unsigned short>(variant + 2);
    }

    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 6) =
        variant_text_ids[static_cast<short>(variant)];
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x0a) = field_22;
    unsigned short field_24_value = field_24;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x0e) =
        field_24_value;
    unsigned short message_count_value = message_count;
    *reinterpret_cast<const char**>(g_trailEventMessageBuffer + 0x16) =
        g_trailEventPromptText;
    *reinterpret_cast<const char**>(g_trailEventMessageBuffer + 0x1a) =
        g_trailEventFollowupText;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x12) =
        message_count_value + 0x258;
}

void TrailEventContextSource_004163c0_Wip::
OtPrimeActiveTrailEventContextAlt3_004163c0_RealCpp()
{
    JourneyStateForTrailEventContext_004163c0_Wip* journey_for_weather =
        g_journeyState;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer + 0x1e) = 0;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer) = message_count;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 2) = field_20;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer + 0x20) = field_26;
    JourneyStateForTrailEventContext_004163c0_Wip* journey_for_route =
        g_journeyState;
    unsigned short variant =
        static_cast<unsigned short>(journey_for_weather->field_56 >= 1);
    if (journey_for_route->field_50 != 0) {
        variant = static_cast<unsigned short>(variant + 2);
    }

    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 6) =
        variant_text_ids[static_cast<short>(variant)];
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x0a) = field_22;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x0e) = field_24;
    register unsigned short message_count_value = message_count;
    *reinterpret_cast<const char**>(g_trailEventMessageBuffer + 0x16) =
        g_trailEventPromptText;
    *reinterpret_cast<const char**>(g_trailEventMessageBuffer + 0x1a) =
        g_trailEventFollowupText;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x12) =
        message_count_value + 0x258;
}

#pragma optimize("a", on)
void TrailEventContextSource_004163c0_Wip::
OtPrimeActiveTrailEventContextAlt4_004163c0_RealCpp()
{
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer + 0x1e) = 0;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer) = message_count;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 2) = field_20;
    JourneyStateForTrailEventContext_004163c0_Wip* journey_for_weather =
        g_journeyState;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer + 0x20) = field_26;
    JourneyStateForTrailEventContext_004163c0_Wip* journey_for_route =
        g_journeyState;
    unsigned short variant =
        static_cast<unsigned short>(journey_for_weather->field_56 >= 1);
    unsigned short field_24_value = field_24;
    register unsigned short message_count_value = message_count;

    if (journey_for_route->field_50 != 0) {
        variant = static_cast<unsigned short>(variant + 2);
    }

    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 6) =
        variant_text_ids[static_cast<short>(variant)];
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x0a) = field_22;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x0e) =
        field_24_value;
    *reinterpret_cast<const char**>(g_trailEventMessageBuffer + 0x16) =
        g_trailEventPromptText;
    *reinterpret_cast<const char**>(g_trailEventMessageBuffer + 0x1a) =
        g_trailEventFollowupText;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x12) =
        message_count_value + 0x258;
}

void TrailEventContextSource_004163c0_Wip::
OtPrimeActiveTrailEventContextAlt5_004163c0_RealCpp()
{
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer + 0x1e) = 0;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer) = message_count;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 2) = field_20;
    JourneyStateForTrailEventContext_004163c0_Wip* journey_for_weather =
        g_journeyState;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer + 0x20) = field_26;
    JourneyStateForTrailEventContext_004163c0_Wip* journey_for_route =
        g_journeyState;
    unsigned short variant =
        static_cast<unsigned short>(journey_for_weather->field_56 >= 1);
    if (journey_for_route->field_50 != 0) {
        variant = static_cast<unsigned short>(variant + 2);
    }

    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 6) =
        variant_text_ids[static_cast<short>(variant)];
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x0a) = field_22;
    unsigned short field_24_value = field_24;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x0e) =
        field_24_value;
    unsigned int message_count_value = message_count;
    *reinterpret_cast<const char**>(g_trailEventMessageBuffer + 0x16) =
        g_trailEventPromptText;
    *reinterpret_cast<const char**>(g_trailEventMessageBuffer + 0x1a) =
        g_trailEventFollowupText;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x12) =
        message_count_value + 0x258;
}

void TrailEventContextSource_004163c0_Wip::
OtPrimeActiveTrailEventContextAlt6_004163c0_RealCpp()
{
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer + 0x1e) = 0;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer) = message_count;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 2) = field_20;
    JourneyStateForTrailEventContext_004163c0_Wip* journey_for_weather =
        g_journeyState;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer + 0x20) = field_26;
    JourneyStateForTrailEventContext_004163c0_Wip* journey_for_route =
        g_journeyState;
    unsigned short variant =
        static_cast<unsigned short>(journey_for_weather->field_56 >= 1);
    if (journey_for_route->field_50 != 0) {
        variant = static_cast<unsigned short>(variant + 2);
    }

    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 6) =
        variant_text_ids[static_cast<short>(variant)];
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x0a) = field_22;
    unsigned short field_24_value = field_24;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x0e) =
        field_24_value;
    register unsigned int message_count_value = message_count;
    *reinterpret_cast<const char**>(g_trailEventMessageBuffer + 0x16) =
        g_trailEventPromptText;
    *reinterpret_cast<const char**>(g_trailEventMessageBuffer + 0x1a) =
        g_trailEventFollowupText;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x12) =
        message_count_value + 0x258;
}

void TrailEventContextSource_004163c0_Wip::
OtPrimeActiveTrailEventContextAlt7_004163c0_RealCpp()
{
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer + 0x1e) = 0;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer) = message_count;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 2) = field_20;

    JourneyStateForTrailEventContext_004163c0_Wip* journey_for_weather =
        g_journeyState;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer + 0x20) = field_26;
    JourneyStateForTrailEventContext_004163c0_Wip* journey_for_route =
        g_journeyState;
    unsigned short variant =
        static_cast<unsigned short>(journey_for_weather->field_56 >= 1);
    if (journey_for_route->field_50 != 0) {
        variant = static_cast<unsigned short>(variant + 2);
    }

    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 6) =
        variant_text_ids[static_cast<short>(variant)];
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x0a) = field_22;

    __asm {
        xor eax, eax
        mov ax, word ptr [ecx+24h]
        mov dword ptr [g_trailEventMessageBuffer+0Eh], eax
        xor eax, eax
        mov ax, word ptr [ecx+6]
        mov dword ptr [g_trailEventMessageBuffer+16h], OFFSET g_trailEventPromptText
        mov dword ptr [g_trailEventMessageBuffer+1Ah], OFFSET g_trailEventFollowupText
        add eax, 258h
        mov dword ptr [g_trailEventMessageBuffer+12h], eax
    }
}

void TrailEventContextSource_004163c0_Wip::
OtPrimeActiveTrailEventContextAlt8_004163c0_RealCpp()
{
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer + 0x1e) = 0;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer) = message_count;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 2) = field_20;

    __asm {
        mov eax, dword ptr [g_journeyState]
        mov dx, word ptr [ecx+26h]
        mov word ptr [g_trailEventMessageBuffer+20h], dx
        mov edx, dword ptr [g_journeyState]
        cmp word ptr [eax+56h], 1
        sbb eax, eax
        inc ax
        cmp word ptr [edx+50h], 0
        je variant_ready
        add ax, 2
variant_ready:
        xor edx, edx
        movsx eax, ax
        mov dx, word ptr [ecx+eax*2+10h]
        xor eax, eax
        mov dword ptr [g_trailEventMessageBuffer+6], edx
        mov ax, word ptr [ecx+22h]
        mov dword ptr [g_trailEventMessageBuffer+0Ah], eax
        xor eax, eax
        mov ax, word ptr [ecx+24h]
        mov dword ptr [g_trailEventMessageBuffer+0Eh], eax
        xor eax, eax
        mov ax, word ptr [ecx+6]
        mov dword ptr [g_trailEventMessageBuffer+16h], OFFSET g_trailEventPromptText
        mov dword ptr [g_trailEventMessageBuffer+1Ah], OFFSET g_trailEventFollowupText
        add eax, 258h
        mov dword ptr [g_trailEventMessageBuffer+12h], eax
    }
}
#pragma optimize("a", off)

#pragma optimize("", on)
