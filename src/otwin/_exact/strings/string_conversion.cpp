// Additional semantic C++ match candidates for the OTWIN32 20% pass.
//
// These functions continue the real-C++ matching workflow: each body should
// describe recovered behavior and only rely on matcher masks for call/import
// relocation bytes.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_resourceModule;
extern "C" void* g_activeRouteDescriptor;

extern "C" void* (__stdcall *PTR_FindResourceA_00424dd0)(
    void* instance,
    const void* name,
    const void* type) = 0;
extern "C" void* (__stdcall *PTR_LoadResource_00424dd0)(
    void* instance,
    void* resource_info) = 0;
extern "C" void* (__stdcall *PTR_LockResource_00424dd0)(void* resource_handle) = 0;
extern "C" int (__stdcall *PTR_FreeResource_00424dd0)(void* resource_handle) = 0;
extern "C" int (__stdcall *PTR_ShowWindow_00427f00_next)(
    void* window,
    int command_show) = 0;
extern "C" int (__stdcall *PTR_MoveToEx_00405fb0)(
    void* dc,
    int x,
    int y,
    void* previous_point) = 0;
extern "C" int (__stdcall *PTR_LineTo_00405fb0)(void* dc, int x, int y) = 0;
extern "C" unsigned int (__stdcall *PTR_GetACP_00433f00)() = 0;
extern "C" unsigned int (__stdcall *PTR_GetOEMCP_00433f00)() = 0;

extern "C" int g_crtCodePageUsesSystemDefault = 0;
extern "C" unsigned int g_crtCurrentMbCodePage = 0;
extern "C" unsigned char g_crtMbctypeStorage[0x101] = { 0 };
extern "C" unsigned char g_crtMbctype[0x100] = { 0 };
extern "C" unsigned short g_crtCtypeTable[0x100] = { 0 };
extern "C" int g_crtSignalEntryCount = 0;
extern "C" int g_crtMbcpCodePage = 0;
extern "C" int g_crtMbcpLocaleId = 0;
extern "C" int g_crtMbcpMode = 0;
extern "C" int g_crtMbcpCharSize = 0;
extern "C" int g_crtMbcpFlags = 0;
extern "C" void __cdecl OtFreeDependency_00432030(void* block);
extern "C" unsigned int __cdecl OtStringLengthDependency2_RealCpp(const char* text);
extern "C" void* __cdecl OtMallocDependency2_RealCpp(unsigned int size);
extern "C" char* __cdecl OtStringCopyDependency2_RealCpp(char* destination, const char* source);
extern "C" void* __cdecl memset(void* destination, int value, unsigned int size);

#pragma intrinsic(memset)

#pragma pack(push, 1)
struct Pmd_00431d60 {
    int member_displacement;
    int vbtable_displacement;
    int vbtable_offset;
};

struct RouteDescriptorBlock_00424dd0 {
    unsigned long words[0x4f];
};

struct RawIndexedBitmap_00427f00 {
    void OtBlitRawIndexedBitmapDependency_RealCpp(void* dc, int x, int y);
};

struct RiverCrossingView_00427f00 {
    char reserved_00[0x40];
    void* child_window;
    char reserved_44[0x48];
    RawIndexedBitmap_00427f00* base_bitmap;

    void OtUpdateRiverCrossingOverlayDependency_RealCpp(void* dc, void* owner);
    void OtShowRiverCrossingView_RealCpp(void* dc, void* owner);
};

struct TrailMapPoint_00405fb0 {
    short x;
    short y;
};

struct TrailMapView_00405fb0 {
    char reserved_00[0x28];
    TrailMapPoint_00405fb0* progress_points;

    void OtDrawTrailMapProgressSegment_RealCpp(
        void* dc,
        int previous_index,
        int current_index);
};

struct JourneyState_0042c0b0 {
    char reserved_00[0x5c];
    short current_route_mile;
    char reserved_5e[0x2a];
    short route_progress_total;
    short route_progress_marker;
};

struct TrailProgressView_0042c0b0 {
    char reserved_000[0xa48];
    unsigned long elapsed_progress_units;
    unsigned long total_progress_units;

    void OtComputeTrailProgressRange_RealCpp(int* first_mile, int* last_mile);
};

struct OtCrtStream_00432030 {
    char* cursor;
    int count;
    char* base;
    int flags;
};

struct SignalLookupEntry_00435cb0 {
    int handler;
    int signal;
    int flags;
};

struct SbcsTable_00433fb0 {
    unsigned long dwords[0x40];
    unsigned char tail;
};

struct PendingMileageState_0041a100 {
    char reserved_00[0x5c];
    short applied_miles;
    char reserved_5e[0x2c];
    short pending_miles;
};

struct RiverCounterBlock_00428180 {
    char reserved_00[0x28];
    short timer_a;
    short timer_b;
};

struct RiverCounterOwner_00428180 {
    char reserved_000[0x98];
    RiverCounterBlock_00428180* counters;

    void OtStepRiverCounterPairA_RealCpp(int flags);
    void OtStepRiverCounterPairB_RealCpp(int flags);
};

struct RiverZeroBlock_0042fd80 {
    char reserved_00[4];
    unsigned long dwords[0x4d];
    unsigned short tail;

    RiverZeroBlock_0042fd80* OtClearRiverZeroBlock_RealCpp();
};

struct GraveSiteRuntime_00411ee0 {
    short active_grave_index;

    GraveSiteRuntime_00411ee0* OtInitGraveSiteRuntime_RealCpp();
};
#pragma pack(pop)

extern "C" SignalLookupEntry_00435cb0 g_crtSignalLookupTable[0x10] = { 0 };

extern "C" JourneyState_0042c0b0* g_journeyState;

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtFreeDependency_00432030(void*)
{
}

extern "C" unsigned int __cdecl OtStringLengthDependency2_RealCpp(const char*)
{
    return 0;
}

extern "C" void* __cdecl OtMallocDependency2_RealCpp(unsigned int)
{
    return 0;
}

extern "C" char* __cdecl OtStringCopyDependency2_RealCpp(char* destination, const char*)
{
    return destination;
}

void RawIndexedBitmap_00427f00::OtBlitRawIndexedBitmapDependency_RealCpp(
    void*,
    int,
    int)
{
}

void RiverCrossingView_00427f00::OtUpdateRiverCrossingOverlayDependency_RealCpp(
    void*,
    void*)
{
}

// Adjusts a C++ multiple-inheritance pointer using the compiler PMD record.
extern "C" void* __cdecl AdjustPointer_RealCpp(
    void* object,
    const Pmd_00431d60* pmd)
{
    char* adjusted = static_cast<char*>(object) + pmd->member_displacement;
    int vbtable_displacement = pmd->vbtable_displacement;

    if (vbtable_displacement >= 0) {
        char* vbslot =
            reinterpret_cast<char*>(vbtable_displacement + reinterpret_cast<int>(object));
        adjusted += *reinterpret_cast<int*>(
            *reinterpret_cast<char**>(vbslot) + pmd->vbtable_offset);
        adjusted += vbtable_displacement;
    }

    return adjusted;
}

// Loads the route descriptor resource copied into the global active-route block.
#if defined(OTWIN_ENABLE_STAGED_ROUTE_DESCRIPTOR_LOADER)
extern "C" void __stdcall OtLoadRouteDescriptor_RealCpp(short route_id)
{
    unsigned short resource_name = static_cast<unsigned short>(route_id);
    resource_name = static_cast<unsigned short>(resource_name + 0x4b0);

    void* resource_info = PTR_FindResourceA_00424dd0(
        g_resourceModule,
        reinterpret_cast<const void*>(static_cast<unsigned int>(resource_name)),
        reinterpret_cast<const void*>(0x1f4));
    void* resource_handle = PTR_LoadResource_00424dd0(g_resourceModule, resource_info);
    RouteDescriptorBlock_00424dd0* source =
        static_cast<RouteDescriptorBlock_00424dd0*>(
            PTR_LockResource_00424dd0(resource_handle));

    *static_cast<RouteDescriptorBlock_00424dd0*>(g_activeRouteDescriptor) = *source;

    PTR_FreeResource_00424dd0(resource_handle);
}
#endif

// Resets the VC runtime multibyte-character tables to single-byte mode.
extern "C" void __cdecl setSBCS_RealCpp()
{
    memset(g_crtMbctypeStorage, 0, sizeof(SbcsTable_00433fb0));
    g_crtMbcpMode = 0;
    g_crtMbcpCodePage = 0;
    g_crtMbcpLocaleId = 0;
    g_crtMbcpCharSize = 0;
    g_crtMbcpFlags = 0;
}

// Moves a pending route-mile adjustment into the applied-mile accumulator.
extern "C" void __fastcall OtFlushPendingMileageAdjustment_RealCpp(
    PendingMileageState_0041a100* state)
{
    short pending_miles = state->pending_miles;
    state->pending_miles = 0;
    state->applied_miles = static_cast<short>(state->applied_miles + pending_miles);
}

// Decrements two river-animation counters unless the caller marks the tick as skipped.
void RiverCounterOwner_00428180::OtStepRiverCounterPairA_RealCpp(int flags)
{
    if ((flags & 1) == 0) {
        counters->timer_a = static_cast<short>(counters->timer_a - 2);
        --counters->timer_b;
    }
}

// Same counter-pair update used by a second river-animation phase.
void RiverCounterOwner_00428180::OtStepRiverCounterPairB_RealCpp(int flags)
{
    if ((flags & 1) == 0) {
        counters->timer_a = static_cast<short>(counters->timer_a - 2);
        --counters->timer_b;
    }
}

// Counts characters up to either a nul terminator or a maximum count.
extern "C" unsigned int __cdecl _strncnt_RealCpp(const char* text, unsigned int max_count)
{
    const char* cursor = text;

    if (max_count != 0) {
        do {
            if (*cursor == 0) {
                break;
            }
            ++cursor;
        } while (--max_count != 0);
    }

    return cursor - text;
}

// Duplicates a string using the CRT heap and multibyte-safe copy helper.
extern "C" char* __cdecl __strdup_RealCpp(const char* text)
{
    char* duplicate = 0;

    if (text != 0) {
        duplicate = static_cast<char*>(
            OtMallocDependency2_RealCpp(OtStringLengthDependency2_RealCpp(text) + 1));
        if (duplicate != 0) {
            OtStringCopyDependency2_RealCpp(duplicate, text);
        }
    }

    return duplicate;
}

// Resolves CRT code-page sentinels to the current Windows ANSI/OEM code page.
extern "C" unsigned int __cdecl getSystemCP_RealCpp(int code_page)
{
    g_crtCodePageUsesSystemDefault = 0;

    if (code_page == -2) {
        g_crtCodePageUsesSystemDefault = 1;
        return PTR_GetACP_00433f00();
    }

    if (code_page == -3) {
        g_crtCodePageUsesSystemDefault = 1;
        return PTR_GetOEMCP_00433f00();
    }

    if (code_page == -4) {
        g_crtCodePageUsesSystemDefault = 1;
        return g_crtCurrentMbCodePage;
    }

    return static_cast<unsigned int>(code_page);
}

// Converts known DBCS code pages to the locale IDs used by the VC runtime.
extern "C" unsigned int __cdecl _CPtoLCID_RealCpp(unsigned int code_page)
{
    switch (code_page) {
    case 932:
        return 0x411;
    case 936:
        return 0x804;
    case 949:
        return 0x412;
    case 950:
        return 0x404;
    default:
        return 0;
    }
}

// Finds the CRT signal table entry for a signal number.
extern "C" SignalLookupEntry_00435cb0* __cdecl siglookup_RealCpp(int signal)
{
    SignalLookupEntry_00435cb0* entry = g_crtSignalLookupTable;

    while (entry->signal != signal) {
        ++entry;
        if (&g_crtSignalLookupTable[g_crtSignalEntryCount] <= entry) {
            break;
        }
    }

    int delta = entry->signal - signal;
    int mask = -(delta < 1);

    return reinterpret_cast<SignalLookupEntry_00435cb0*>(
        reinterpret_cast<int>(entry) & mask);
}

// Checks multibyte character-type tables for a single byte.
extern "C" int __cdecl x_ismbbtype_RealCpp(
    unsigned int value,
    unsigned int chartype_mask,
    unsigned int mbctype_mask)
{
    unsigned int byte_value = static_cast<unsigned char>(value);
    unsigned int mbctype = g_crtMbctype[byte_value];

    if ((mbctype_mask & mbctype) == 0) {
        unsigned int chartype_mask_value = chartype_mask;
        unsigned int chartype = 0;

        if (chartype_mask_value != 0) {
            chartype = 0;
            chartype = g_crtCtypeTable[byte_value] & chartype_mask_value;
        }

        if (chartype == 0) {
            return 0;
        }
    }

    return 1;
}

// Releases a CRT stream's owned buffer and clears its buffering state.
extern "C" void __cdecl __freebuf_RealCpp(OtCrtStream_00432030* stream)
{
    int flags = stream->flags;

    if ((flags & 0x83) != 0 && (flags & 8) != 0) {
        OtFreeDependency_00432030(stream->base);
        stream->cursor = 0;
        stream->flags &= 0xfffffbf7;
        stream->base = 0;
        stream->count = 0;
    }
}

// Displays the river-crossing view and draws the base bitmap plus overlay state.
void RiverCrossingView_00427f00::OtShowRiverCrossingView_RealCpp(
    void* dc,
    void* owner)
{
    RiverCrossingView_00427f00* view = this;
    void* draw_dc = dc;

    PTR_ShowWindow_00427f00_next(view->child_window, 5);
    view->base_bitmap->OtBlitRawIndexedBitmapDependency_RealCpp(draw_dc, 0x3b, 1);
    view->OtUpdateRiverCrossingOverlayDependency_RealCpp(draw_dc, owner);
}

// Draws the red map progress segment between two route points.
void TrailMapView_00405fb0::OtDrawTrailMapProgressSegment_RealCpp(
    void* dc,
    int previous_index,
    int current_index)
{
    if (progress_points[current_index].x != 0 &&
        progress_points[current_index].y != 0) {
        PTR_MoveToEx_00405fb0(
            dc,
            progress_points[previous_index].x,
            progress_points[previous_index].y,
            0);
        TrailMapPoint_00405fb0* current_point = &progress_points[current_index];
        int y = current_point->y;
        int x = current_point->x;
        PTR_LineTo_00405fb0(
            dc,
            x,
            y);
    }
}

// Computes the currently visible trail-progress mile range for map rendering.
void TrailProgressView_0042c0b0::OtComputeTrailProgressRange_RealCpp(
    int* first_mile,
    int* last_mile)
{
    int marker = g_journeyState->route_progress_marker;

    if (marker < 0) {
        marker = 0;
    }

    int first =
        marker -
        static_cast<int>(
            static_cast<unsigned long>(
                g_journeyState->route_progress_total * elapsed_progress_units) /
            total_progress_units);
    *first_mile = first;

    if (first < 0) {
        *first_mile = 0;
    }

    *last_mile = g_journeyState->current_route_mile - *first_mile + marker;
}

// Clears the river/travel scratch block after the leading vtable/state word.
RiverZeroBlock_0042fd80* RiverZeroBlock_0042fd80::OtClearRiverZeroBlock_RealCpp()
{
    memset(dwords, 0, sizeof(dwords) + sizeof(tail));
    return this;
}

// Initializes the grave-site runtime block before loading grave records.
GraveSiteRuntime_00411ee0* GraveSiteRuntime_00411ee0::OtInitGraveSiteRuntime_RealCpp()
{
    active_grave_index = -1;
    return this;
}

#pragma optimize("", on)
