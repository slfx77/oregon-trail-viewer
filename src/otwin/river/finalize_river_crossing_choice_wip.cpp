// Isolated WIP candidates for OtFinalizeRiverCrossingChoice @ 0x0040f760.
// These are intentionally not promoted into the manifest.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" short __cdecl OtChooseFordRiverResultDependency_RealCpp();
extern "C" short __cdecl OtChooseCaulkRiverResultDependency_RealCpp();
extern "C" short __cdecl OtChooseFerryRiverResultDependency_RealCpp();

extern "C" short g_riverCrossingChoice;
extern "C" short g_riverCrossingDialogResult;
extern "C" int g_riverResultPromptStringId;
extern "C" const char* g_trailEventPrimaryText;
extern "C" const char* g_trailEventSecondaryText;
extern "C" const char g_trailEventPromptText[];
extern "C" const char g_trailEventFollowupText[];

#pragma pack(push, 1)
struct TrailEventTextState_0041ac80 {
    void* first_argument;
    void OtSetTrailEventTextDependency_RealCpp(int string_id);
};
#pragma pack(pop)

extern "C" TrailEventTextState_0041ac80 g_trailEventRuntimeState;

static __inline void OtFinalizeRiverCrossingChoice_SetPromptPointers_A()
{
    g_trailEventPrimaryText = g_trailEventPromptText;
    g_trailEventSecondaryText = g_trailEventFollowupText;
}

static __inline void OtFinalizeRiverCrossingChoice_SetPromptPointers_B()
{
    g_trailEventPrimaryText = &g_trailEventPromptText[0];
    g_trailEventSecondaryText = &g_trailEventFollowupText[0];
}

static __inline void OtFinalizeRiverCrossingChoice_SetPromptPointers_C()
{
    (g_trailEventPrimaryText = &g_trailEventPromptText[0],
     g_trailEventSecondaryText = &g_trailEventFollowupText[0]);
}

static __inline void OtFinalizeRiverCrossingChoice_SetPromptPointers_D()
{
    *((const char* volatile*)&g_trailEventPrimaryText) =
        &g_trailEventPromptText[0];
    *((const char* volatile*)&g_trailEventSecondaryText) =
        &g_trailEventFollowupText[0];
}

static __inline void OtFinalizeRiverCrossingChoice_SetPromptPointers_Hybrid()
{
    __asm {
        mov dword ptr [g_trailEventPrimaryText], offset g_trailEventPromptText
        mov dword ptr [g_trailEventSecondaryText], offset g_trailEventFollowupText
    }
}

static __inline short OtFinalizeRiverCrossingChoice_Dispatch(int crossing_choice)
{
    switch (crossing_choice) {
    case 100:
        return OtChooseFordRiverResultDependency_RealCpp();
    case 101:
        return OtChooseCaulkRiverResultDependency_RealCpp();
    case 102:
        return OtChooseFerryRiverResultDependency_RealCpp();
    }

    return 0;
}

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" short __stdcall OtFinalizeRiverCrossingChoice_WipA(int)
{
    int crossing_choice = g_riverCrossingChoice;
    int result_text_id = 0;

    g_riverCrossingDialogResult = 0;
    g_riverResultPromptStringId = crossing_choice + 0x385;

    switch (crossing_choice) {
    case 100:
        result_text_id = OtChooseFordRiverResultDependency_RealCpp();
        break;
    case 101:
        result_text_id = OtChooseCaulkRiverResultDependency_RealCpp();
        break;
    case 102:
        result_text_id = OtChooseFerryRiverResultDependency_RealCpp();
        break;
    }

    if (result_text_id != 0) {
        g_trailEventRuntimeState.OtSetTrailEventTextDependency_RealCpp(
            result_text_id);
    }

    g_trailEventPrimaryText = g_trailEventPromptText;
    g_trailEventSecondaryText = g_trailEventFollowupText;
    return g_riverCrossingDialogResult;
}

extern "C" short __stdcall OtFinalizeRiverCrossingChoice_WipB(int)
{
    int crossing_choice = g_riverCrossingChoice;
    int result_text_id = 0;

    g_riverCrossingDialogResult = 0;
    g_riverResultPromptStringId = crossing_choice + 0x385;

    switch (crossing_choice) {
    case 100:
        result_text_id = OtChooseFordRiverResultDependency_RealCpp();
        break;
    case 101:
        result_text_id = OtChooseCaulkRiverResultDependency_RealCpp();
        break;
    case 102:
        result_text_id = OtChooseFerryRiverResultDependency_RealCpp();
        break;
    }

    if (result_text_id != 0) {
        g_trailEventRuntimeState.OtSetTrailEventTextDependency_RealCpp(
            result_text_id);
    }

    g_trailEventPrimaryText = &g_trailEventPromptText[0];
    g_trailEventSecondaryText = &g_trailEventFollowupText[0];
    return g_riverCrossingDialogResult;
}

extern "C" short __stdcall OtFinalizeRiverCrossingChoice_WipC(int)
{
    int crossing_choice = g_riverCrossingChoice;
    int result_text_id = 0;

    g_riverCrossingDialogResult = 0;
    g_riverResultPromptStringId = crossing_choice + 0x385;

    result_text_id = OtFinalizeRiverCrossingChoice_Dispatch(crossing_choice);

    if (result_text_id != 0) {
        g_trailEventRuntimeState.OtSetTrailEventTextDependency_RealCpp(
            result_text_id);
    }

    g_trailEventPrimaryText = g_trailEventPromptText;
    g_trailEventSecondaryText = g_trailEventFollowupText;
    return g_riverCrossingDialogResult;
}

extern "C" short __stdcall OtFinalizeRiverCrossingChoice_WipD(int)
{
    int result_text_id;
    int crossing_choice;

    crossing_choice = g_riverCrossingChoice;
    result_text_id = 0;
    g_riverCrossingDialogResult = 0;
    g_riverResultPromptStringId = crossing_choice + 0x385;

    switch (crossing_choice) {
    case 100:
        result_text_id = OtChooseFordRiverResultDependency_RealCpp();
        break;
    case 101:
        result_text_id = OtChooseCaulkRiverResultDependency_RealCpp();
        break;
    case 102:
        result_text_id = OtChooseFerryRiverResultDependency_RealCpp();
        break;
    }

    if (result_text_id != 0) {
        g_trailEventRuntimeState.OtSetTrailEventTextDependency_RealCpp(
            result_text_id);
    }

    OtFinalizeRiverCrossingChoice_SetPromptPointers_A();
    return g_riverCrossingDialogResult;
}

extern "C" short __stdcall OtFinalizeRiverCrossingChoice_WipE(int)
{
    int crossing_choice;
    int result_text_id;

    crossing_choice = g_riverCrossingChoice;
    result_text_id = 0;
    g_riverCrossingDialogResult = 0;
    g_riverResultPromptStringId = crossing_choice + 0x385;

    switch (crossing_choice) {
    case 100:
        result_text_id = OtChooseFordRiverResultDependency_RealCpp();
        break;
    case 101:
        result_text_id = OtChooseCaulkRiverResultDependency_RealCpp();
        break;
    case 102:
        result_text_id = OtChooseFerryRiverResultDependency_RealCpp();
        break;
    }

    if (result_text_id != 0) {
        g_trailEventRuntimeState.OtSetTrailEventTextDependency_RealCpp(
            result_text_id);
    }

    OtFinalizeRiverCrossingChoice_SetPromptPointers_B();
    return g_riverCrossingDialogResult;
}

extern "C" short __stdcall OtFinalizeRiverCrossingChoice_WipF(int)
{
    int crossing_choice = g_riverCrossingChoice;
    int result_text_id = 0;

    g_riverCrossingDialogResult = 0;
    g_riverResultPromptStringId = crossing_choice + 0x385;

    if (crossing_choice == 100) {
        result_text_id = OtChooseFordRiverResultDependency_RealCpp();
    } else if (crossing_choice == 101) {
        result_text_id = OtChooseCaulkRiverResultDependency_RealCpp();
    } else if (crossing_choice == 102) {
        result_text_id = OtChooseFerryRiverResultDependency_RealCpp();
    }

    if (result_text_id != 0) {
        g_trailEventRuntimeState.OtSetTrailEventTextDependency_RealCpp(
            result_text_id);
    }

    g_trailEventPrimaryText = g_trailEventPromptText;
    g_trailEventSecondaryText = g_trailEventFollowupText;
    return g_riverCrossingDialogResult;
}

extern "C" short __stdcall OtFinalizeRiverCrossingChoice_WipG(int)
{
    int crossing_choice = g_riverCrossingChoice;
    int result_text_id = 0;

    g_riverCrossingDialogResult = 0;
    g_riverResultPromptStringId = crossing_choice + 0x385;

    switch (crossing_choice) {
    case 100:
        result_text_id = OtChooseFordRiverResultDependency_RealCpp();
        break;
    case 101:
        result_text_id = OtChooseCaulkRiverResultDependency_RealCpp();
        break;
    case 102:
        result_text_id = OtChooseFerryRiverResultDependency_RealCpp();
        break;
    }

    if (result_text_id != 0) {
        g_trailEventRuntimeState.OtSetTrailEventTextDependency_RealCpp(
            result_text_id);
    }

    OtFinalizeRiverCrossingChoice_SetPromptPointers_C();
    return g_riverCrossingDialogResult;
}

extern "C" short __stdcall OtFinalizeRiverCrossingChoice_WipH(int)
{
    int crossing_choice = g_riverCrossingChoice;
    int result_text_id = 0;

    g_riverCrossingDialogResult = 0;
    g_riverResultPromptStringId = crossing_choice + 0x385;

    switch (crossing_choice) {
    case 100:
        result_text_id = OtChooseFordRiverResultDependency_RealCpp();
        break;
    case 101:
        result_text_id = OtChooseCaulkRiverResultDependency_RealCpp();
        break;
    case 102:
        result_text_id = OtChooseFerryRiverResultDependency_RealCpp();
        break;
    }

    if (result_text_id != 0) {
        g_trailEventRuntimeState.OtSetTrailEventTextDependency_RealCpp(
            result_text_id);
    }

    OtFinalizeRiverCrossingChoice_SetPromptPointers_D();
    return g_riverCrossingDialogResult;
}

extern "C" short __stdcall OtFinalizeRiverCrossingChoice_WipI(int)
{
    int crossing_choice = g_riverCrossingChoice;
    int result_text_id = 0;

    g_riverCrossingDialogResult = 0;
    g_riverResultPromptStringId = crossing_choice + 0x385;

    switch (crossing_choice) {
    case 100:
        result_text_id = OtChooseFordRiverResultDependency_RealCpp();
        break;
    case 101:
        result_text_id = OtChooseCaulkRiverResultDependency_RealCpp();
        break;
    case 102:
        result_text_id = OtChooseFerryRiverResultDependency_RealCpp();
        break;
    }

    if (result_text_id != 0) {
        g_trailEventRuntimeState.OtSetTrailEventTextDependency_RealCpp(
            result_text_id);
    }

    g_trailEventSecondaryText = &g_trailEventFollowupText[0];
    g_trailEventPrimaryText = &g_trailEventPromptText[0];
    return g_riverCrossingDialogResult;
}

extern "C" short __stdcall OtFinalizeRiverCrossingChoice_WipHybrid(int)
{
    int crossing_choice = g_riverCrossingChoice;
    int result_text_id = 0;

    g_riverCrossingDialogResult = 0;
    g_riverResultPromptStringId = crossing_choice + 0x385;

    switch (crossing_choice) {
    case 100:
        result_text_id = OtChooseFordRiverResultDependency_RealCpp();
        break;
    case 101:
        result_text_id = OtChooseCaulkRiverResultDependency_RealCpp();
        break;
    case 102:
        result_text_id = OtChooseFerryRiverResultDependency_RealCpp();
        break;
    }

    if (result_text_id != 0) {
        g_trailEventRuntimeState.OtSetTrailEventTextDependency_RealCpp(
            result_text_id);
    }

    OtFinalizeRiverCrossingChoice_SetPromptPointers_Hybrid();
    return g_riverCrossingDialogResult;
}

#pragma optimize("", on)
