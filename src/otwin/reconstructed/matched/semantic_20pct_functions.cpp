// Additional semantic C++ match candidates for the OTWIN32 20% pass.
//
// These functions continue the real-C++ matching workflow: each body should
// describe recovered behavior and only rely on matcher masks for call/import
// relocation bytes.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* DAT_004390ac;
extern "C" void* DAT_0043a094;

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

extern "C" int DAT_0043ad34 = 0;
extern "C" unsigned int DAT_0043b3f0 = 0;
extern "C" unsigned char DAT_0043ac19[0x100] = { 0 };
extern "C" unsigned short DAT_0043a6a2[0x100] = { 0 };
extern "C" int DAT_0043ac00 = 0;
extern "C" void __cdecl OtFreeDependency_00432030(void* block);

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
#pragma pack(pop)

extern "C" SignalLookupEntry_00435cb0 DAT_0043ab80[0x10] = { 0 };

extern "C" JourneyState_0042c0b0* DAT_00439d58;

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtFreeDependency_00432030(void*)
{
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
extern "C" void __stdcall OtLoadRouteDescriptor_RealCpp(short route_id)
{
    unsigned short resource_name = static_cast<unsigned short>(route_id);
    resource_name = static_cast<unsigned short>(resource_name + 0x4b0);

    void* resource_info = PTR_FindResourceA_00424dd0(
        DAT_004390ac,
        reinterpret_cast<const void*>(static_cast<unsigned int>(resource_name)),
        reinterpret_cast<const void*>(0x1f4));
    void* resource_handle = PTR_LoadResource_00424dd0(DAT_004390ac, resource_info);
    RouteDescriptorBlock_00424dd0* source =
        static_cast<RouteDescriptorBlock_00424dd0*>(
            PTR_LockResource_00424dd0(resource_handle));

    *static_cast<RouteDescriptorBlock_00424dd0*>(DAT_0043a094) = *source;

    PTR_FreeResource_00424dd0(resource_handle);
}

// Resolves CRT code-page sentinels to the current Windows ANSI/OEM code page.
extern "C" unsigned int __cdecl getSystemCP_RealCpp(int code_page)
{
    DAT_0043ad34 = 0;

    if (code_page == -2) {
        DAT_0043ad34 = 1;
        return PTR_GetACP_00433f00();
    }

    if (code_page == -3) {
        DAT_0043ad34 = 1;
        return PTR_GetOEMCP_00433f00();
    }

    if (code_page == -4) {
        DAT_0043ad34 = 1;
        return DAT_0043b3f0;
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
    SignalLookupEntry_00435cb0* entry = DAT_0043ab80;

    while (entry->signal != signal) {
        ++entry;
        if (&DAT_0043ab80[DAT_0043ac00] <= entry) {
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
    unsigned int mbctype = DAT_0043ac19[byte_value];

    if ((mbctype_mask & mbctype) == 0) {
        unsigned int chartype_mask_value = chartype_mask;
        unsigned int chartype = 0;

        if (chartype_mask_value != 0) {
            chartype = 0;
            chartype = DAT_0043a6a2[byte_value] & chartype_mask_value;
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
    register void* draw_dc = dc;
    register RiverCrossingView_00427f00* view = this;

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
        int y = progress_points[current_index].y;
        int x = progress_points[current_index].x;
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
    int marker = DAT_00439d58->route_progress_marker;

    if (marker < 0) {
        marker = 0;
    }

    int first =
        marker -
        static_cast<int>(
            static_cast<unsigned long>(
                DAT_00439d58->route_progress_total * elapsed_progress_units) /
            total_progress_units);
    *first_mile = first;

    if (first < 0) {
        *first_mile = 0;
    }

    *last_mile = DAT_00439d58->current_route_mile - *first_mile + marker;
}

#pragma optimize("", on)
