// Semantic recovery candidate for OtRunNoGrassForOxenEvent @ 0x004177e0.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *LoadStringAFn_004177e0)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);

extern "C" void* g_appInstance;
extern "C" void* g_trailEventTextArgument;
extern "C" void* g_trailEventDialogWindow;
extern "C" char g_trailEventMessageBuffer[];
extern "C" LoadStringAFn_004177e0 PTR_LoadStringA_004177e0;
extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(const void* party);
extern "C" unsigned long (__stdcall *PTR_SendMessageA_0040feb0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

#pragma pack(push, 1)
struct JourneyState_004177e0 {
    char reserved_000[0x96];
    short oxen_count;
};

struct TrailEventTextState_004177e0 {
    void* first_argument;

    void OtSetTrailEventTextDependency_004177e0(int string_id);
};

struct TrailEventRunner_004177e0 {
    char reserved_00[6];
    short message_count;

    void OtPrimeActiveTrailEventContextDependency_004177e0();
    void OtRunNoGrassForOxenEvent_000177e0_SemanticCandidate();
};
#pragma pack(pop)

extern "C" JourneyState_004177e0* g_journeyState;
extern "C" TrailEventTextState_004177e0 g_trailEventRuntimeState;

void TrailEventRunner_004177e0::OtPrimeActiveTrailEventContextDependency_004177e0()
{
}

void TrailEventTextState_004177e0::OtSetTrailEventTextDependency_004177e0(int)
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

// Formats the current ox count as "ox"/"oxen" and posts the no-grass event.
void TrailEventRunner_004177e0::OtRunNoGrassForOxenEvent_000177e0_SemanticCandidate()
{
    char ox_text[12];
    TrailEventRunner_004177e0* event = this;
    register LoadStringAFn_004177e0 load_string;

    if (g_journeyState->oxen_count != 0) {
        event->OtPrimeActiveTrailEventContextDependency_004177e0();

        load_string = PTR_LoadStringA_004177e0;
        load_string(
            g_appInstance,
            (g_journeyState->oxen_count > 1) + 0x384,
            ox_text,
            9);

        g_trailEventTextArgument = ox_text;
        g_trailEventRuntimeState.OtSetTrailEventTextDependency_004177e0(0x320);

        if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 0 ||
            event->message_count == 1) {
            PTR_SendMessageA_0040feb0(
                g_trailEventDialogWindow,
                0x477,
                static_cast<unsigned short>(event->message_count),
                reinterpret_cast<long>(g_trailEventMessageBuffer));
        }
    }
}

#pragma optimize("", on)
