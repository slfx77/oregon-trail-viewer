// No-grass-for-oxen trail event recovered from Oregon32.exe.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This source must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *LoadStringAFn_004177e0)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);

#pragma pack(push, 1)
struct JourneyState_004177e0 {
    char reserved_000[0x96];
    short oxen_count;
};

struct TrailEventTextRuntime_0041aac0_20260603 {
    void* first_argument;

    void OtSetTrailEventTextDependency_RealCpp(int string_id);
};

struct TrailEventRunner_00416c50 {
    char reserved_00[6];
    short message_count;

    void OtPrimeActiveTrailEventContextDependency_RealCpp();
    void OtRunNoGrassForOxenEvent_RealCpp();
};
#pragma pack(pop)

extern "C" JourneyState_004177e0* g_journeyState;
extern "C" void* g_appInstance;
extern "C" void* g_trailEventTextArgument;
extern "C" void* g_trailEventDialogWindow;
extern "C" char g_trailEventMessageBuffer[];
extern "C" const LoadStringAFn_004177e0 PTR_LoadStringA_004177e0;
extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(
    const void* party);
extern "C" unsigned long (__stdcall *PTR_SendMessageA_0040feb0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" TrailEventTextRuntime_0041aac0_20260603
    g_trailEventRuntimeState;

#pragma optimize("s", off)
#pragma optimize("t", on)

// Formats the current ox count as "ox" or "oxen", then posts the event text.
void TrailEventRunner_00416c50::OtRunNoGrassForOxenEvent_RealCpp()
{
    char ox_text[12];
    TrailEventRunner_00416c50* event = this;

    if (g_journeyState->oxen_count != 0) {
        event->OtPrimeActiveTrailEventContextDependency_RealCpp();

        PTR_LoadStringA_004177e0(
            g_appInstance,
            (g_journeyState->oxen_count > 1) + 0x384,
            ox_text,
            9);

        g_trailEventTextArgument = ox_text;
        g_trailEventRuntimeState.OtSetTrailEventTextDependency_RealCpp(0x320);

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
