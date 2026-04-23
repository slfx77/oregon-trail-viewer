// Additional semantic C++ match trials for the OTWIN32 30% pass.
//
// These are ordinary VC4-compatible C++ functions. Rows are promoted to the
// manifest only after byte comparison against the original executable.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" char DAT_0043904c[1] = { 0 };
extern "C" char DAT_00439058[1] = { 0 };
extern "C" unsigned int DAT_004390dc = 0;

extern "C" int (__cdecl *PTR_wsprintfA_00401430)(
    char* buffer,
    const char* format,
    ...) = 0;
extern "C" int (__stdcall *PTR_MessageBoxA_00401430)(
    void* owner,
    const char* text,
    const char* caption,
    unsigned int type) = 0;
extern "C" int DAT_0043b57c;
extern "C" void* (__stdcall *PTR_GetDC_00403480)(void* window) = 0;
extern "C" int (__stdcall *PTR_GetDeviceCaps_00403480)(
    void* dc,
    int index) = 0;
extern "C" int (__stdcall *PTR_ReleaseDC_00403480)(
    void* window,
    void* dc) = 0;
extern "C" int (__stdcall *PTR_DeleteObject_00406240)(void* object) = 0;
extern "C" int (__stdcall *PTR_DeleteDC_00406240)(void* dc) = 0;
extern "C" void* (__stdcall *PTR_LoadCursorA_0040d530)(
    void* instance,
    const void* cursor_name) = 0;
extern "C" void* (__stdcall *PTR_SetCursor_0040d530)(void* cursor) = 0;
extern "C" long (__stdcall *PTR_GetClassLongA_0040d530)(
    void* window,
    int index) = 0;
extern "C" int DAT_004399d8 = 0;
extern "C" void* DAT_004399dc = 0;
extern "C" void* DAT_004399e0;
extern "C" int (__stdcall *PTR_GetWindowTextLengthA_0040c790)(void* window) = 0;
extern "C" void* (__stdcall *PTR_GlobalLock_0040c790)(void* handle) = 0;
extern "C" int (__stdcall *PTR_GlobalUnlock_0040c790)(void* handle) = 0;
extern "C" unsigned int __cdecl strlen(const char* text);
extern "C" char DAT_0043b650[];
extern "C" int DAT_0043b662;
extern "C" const char* DAT_0043b666;
extern "C" const char* DAT_0043b66a;
extern "C" const char DAT_0043b70c[];
extern "C" const char DAT_0043b89c[];

void __cdecl operator delete(void* block);

#pragma intrinsic(strlen)

#pragma pack(push, 1)
struct RuntimeErrorDescriptor_00401430 {
    int first;
    int second;
    int third;
    int fourth;
};

struct DisplayCapabilityState_00403480 {
    char reserved_00[4];
    void* window;

    void OtProbeIndexedDisplayCapability_00403480_RealCpp();
};

struct PositionedBitmapForOwner_00406240 {
    void OtFreePositionedBitmapDependency_RealCpp();
};

struct GraphicsResourceOwner_00406240 {
    PositionedBitmapForOwner_00406240* owned_bitmap;
    char reserved_04[0x14];
    void* gdi_object_18;
    void* gdi_object_1c;
    void* gdi_object_20;
    void* gdi_object_24;
    char reserved_28[0x14];
    void* memory_dc;

    void OtDestroyGraphicsResourceOwner_00406240_RealCpp();
};

struct JourneyStateForTrailEventContext_004163c0 {
    char reserved_00[0x50];
    unsigned short field_50;
    char reserved_52[4];
    unsigned short field_56;
};

struct TrailEventContextSource_004163c0 {
    char reserved_00[6];
    unsigned short message_count;
    char reserved_08[8];
    unsigned short variant_text_ids[4];
    char reserved_18[8];
    unsigned short field_20;
    unsigned short field_22;
    unsigned short field_24;
    unsigned short field_26;

    void OtPrimeActiveTrailEventContext_004163c0_RealCpp();
};
#pragma pack(pop)

extern "C" JourneyStateForTrailEventContext_004163c0* DAT_00439d58;

#pragma optimize("s", off)
#pragma optimize("t", on)

// 00401430
//
// Formats a four-field diagnostic descriptor and displays the result in a
// modal message box.
extern "C" void __cdecl OtShowFormattedRuntimeError_00401430_RealCpp(
    void* owner,
    RuntimeErrorDescriptor_00401430* descriptor)
{
    char formatted[40];

    PTR_wsprintfA_00401430(
        formatted,
        DAT_00439058,
        descriptor->first,
        descriptor->second,
        descriptor->third,
        descriptor->fourth);
    PTR_MessageBoxA_00401430(owner, DAT_0043904c, formatted, DAT_004390dc);
}

// 00403480
//
// Checks whether the current dialog DC supports the indexed-color capability
// expected by the game's palette rendering paths.
void DisplayCapabilityState_00403480::OtProbeIndexedDisplayCapability_00403480_RealCpp()
{
    register int (__stdcall *get_caps)(void*, int);
    register DisplayCapabilityState_00403480* state = this;

    DAT_0043b57c = 1;

    void* dc = PTR_GetDC_00403480(state->window);
    get_caps = PTR_GetDeviceCaps_00403480;

    if (get_caps(dc, 0x0c) != 8 ||
        (get_caps(dc, 0x26) & 0x0100) == 0) {
        DAT_0043b57c = 0;
    }

    PTR_ReleaseDC_00403480(state->window, dc);
}

void PositionedBitmapForOwner_00406240::OtFreePositionedBitmapDependency_RealCpp()
{
}

// 00406240
//
// Deletes the GDI handles and optional positioned bitmap owned by a graphics
// resource aggregate.
void GraphicsResourceOwner_00406240::OtDestroyGraphicsResourceOwner_00406240_RealCpp()
{
    int (__stdcall *delete_object)(void*) = PTR_DeleteObject_00406240;

    delete_object(gdi_object_18);
    delete_object(gdi_object_1c);
    delete_object(gdi_object_20);
    delete_object(gdi_object_24);

    if (memory_dc != 0) {
        PTR_DeleteDC_00406240(memory_dc);
    }

    PositionedBitmapForOwner_00406240* bitmap = owned_bitmap;
    if (bitmap != 0) {
        bitmap->OtFreePositionedBitmapDependency_RealCpp();
        operator delete(bitmap);
    }
}

// 0040d530
//
// Selects the busy cursor during state transitions, otherwise restores the
// dialog class cursor and reports whether a valid cursor was available.
extern "C" int __cdecl OtSelectDialogCursor_0040d530_RealCpp(
    int force_busy_cursor,
    void* window)
{
    if (force_busy_cursor != 0) {
        PTR_SetCursor_0040d530(
            PTR_LoadCursorA_0040d530(0, reinterpret_cast<const void*>(0x7f02)));
        return 1;
    }

    long cursor = PTR_GetClassLongA_0040d530(window, -12);
    if (cursor != 0) {
        PTR_SetCursor_0040d530(reinterpret_cast<void*>(cursor));
    }

    return static_cast<unsigned long>(cursor) >= 1;
}

// 0040c790
//
// Reports the active text length, using the edit control length when present or
// the locked global text buffer length including its trailing NUL otherwise.
extern "C" unsigned int __cdecl OtGetActiveTextLength_0040c790_RealCpp()
{
    unsigned int length = 0;

    if (DAT_004399d8 != 0) {
        length = PTR_GetWindowTextLengthA_0040c790(DAT_004399dc);
    } else if (DAT_004399e0 != 0) {
        const char* text = static_cast<const char*>(PTR_GlobalLock_0040c790(DAT_004399e0));
        length = strlen(text) + 1;
        PTR_GlobalUnlock_0040c790(DAT_004399e0);
    }

    return length;
}

// 004163c0
//
// Copies the active trail-event descriptor fields into the global text context
// consumed by the event dialog.
void TrailEventContextSource_004163c0::OtPrimeActiveTrailEventContext_004163c0_RealCpp()
{
    *reinterpret_cast<unsigned short*>(DAT_0043b650 + 0x1e) = 0;
    *reinterpret_cast<unsigned short*>(DAT_0043b650) = message_count;
    *reinterpret_cast<unsigned int*>(DAT_0043b650 + 2) = field_20;

    JourneyStateForTrailEventContext_004163c0* journey_for_weather = DAT_00439d58;
    *reinterpret_cast<unsigned short*>(DAT_0043b650 + 0x20) = field_26;

    JourneyStateForTrailEventContext_004163c0* journey_for_route = DAT_00439d58;
    unsigned short variant = static_cast<unsigned short>(journey_for_weather->field_56 >= 1);
    if (journey_for_route->field_50 != 0) {
        variant = static_cast<unsigned short>(variant + 2);
    }

    *reinterpret_cast<unsigned int*>(DAT_0043b650 + 6) =
        variant_text_ids[static_cast<short>(variant)];
    *reinterpret_cast<unsigned int*>(DAT_0043b650 + 0x0a) = field_22;
    *reinterpret_cast<volatile unsigned int*>(DAT_0043b650 + 0x0e) = field_24;
    *reinterpret_cast<const char**>(DAT_0043b650 + 0x16) = DAT_0043b70c;
    *reinterpret_cast<const char**>(DAT_0043b650 + 0x1a) = DAT_0043b89c;
    *reinterpret_cast<unsigned int*>(DAT_0043b650 + 0x12) = message_count + 0x258;
}

#pragma optimize("", on)
