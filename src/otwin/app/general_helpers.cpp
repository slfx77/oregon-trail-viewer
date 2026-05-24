// Additional semantic C++ match trials for the OTWIN32 30% pass.
//
// These are ordinary VC4-compatible C++ functions. Rows are promoted to the
// manifest only after byte comparison against the original executable.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include "app_runtime.h"

extern "C" char g_runtimeErrorMessageText[1] = { 0 };
extern "C" char g_runtimeErrorCaptionFormat[1] = { 0 };
extern "C" unsigned int g_runtimeErrorMessageBoxFlags = 0;

extern "C" int (__cdecl *PTR_wsprintfA_00401430)(
    char* buffer,
    const char* format,
    ...) = 0;
extern "C" int (__stdcall *PTR_MessageBoxA_00401430)(
    void* owner,
    const char* text,
    const char* caption,
    unsigned int type) = 0;
extern "C" int g_usesIndexedColorDisplay;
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
extern "C" int g_activeTextUsesEditControl = 0;
extern "C" void* g_activeTextEditWindow = 0;
extern "C" void* g_activeTextGlobalHandle;
extern "C" int (__stdcall *PTR_GetWindowTextLengthA_0040c790)(void* window) = 0;
extern "C" void* (__stdcall *PTR_GlobalLock_0040c790)(void* handle) = 0;
extern "C" int (__stdcall *PTR_GlobalUnlock_0040c790)(void* handle) = 0;
extern "C" char g_trailEventMessageBuffer[];
extern "C" int g_riverResultPromptStringId;
extern "C" const char* g_trailEventPrimaryText;
extern "C" const char* g_trailEventSecondaryText;
extern "C" const char g_trailEventPromptText[];
extern "C" const char g_trailEventFollowupText[];

void __cdecl operator delete(void* block);

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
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
    void OtProbeIndexedDisplayCapabilityNoAsm_00403480_RealCpp();
    void OtProbeIndexedDisplayCapabilityDirect_00403480_RealCpp();
    void OtProbeIndexedDisplayCapabilityDirectRegisterDc_00403480_RealCpp();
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
    void OtDestroyGraphicsResourceOwnerNoAsm_00406240_RealCpp();
    void OtDestroyGraphicsResourceOwnerDirect_00406240_RealCpp();
    void OtDestroyGraphicsResourceOwnerDirectCalls_00406240_RealCpp();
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

extern "C" JourneyStateForTrailEventContext_004163c0* g_journeyState;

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
        g_runtimeErrorCaptionFormat,
        descriptor->first,
        descriptor->second,
        descriptor->third,
        descriptor->fourth);
    PTR_MessageBoxA_00401430(owner, g_runtimeErrorMessageText, formatted, g_runtimeErrorMessageBoxFlags);
}

void DisplayCapabilityState_00403480::
    OtProbeIndexedDisplayCapabilityNoAsm_00403480_RealCpp()
{
    register DisplayCapabilityState_00403480* state = this;
    register int (__stdcall *get_device_caps)(void*, int);

    g_usesIndexedColorDisplay = 1;

    void* dc = PTR_GetDC_00403480(state->window);
    int bits_per_pixel = (get_device_caps = PTR_GetDeviceCaps_00403480)(dc, 0x0c);
    if (bits_per_pixel != 8 ||
        (get_device_caps(dc, 0x26) & 0x100) == 0) {
        g_usesIndexedColorDisplay = 0;
    }

    PTR_ReleaseDC_00403480(state->window, dc);
}

void DisplayCapabilityState_00403480::
    OtProbeIndexedDisplayCapabilityDirect_00403480_RealCpp()
{
    register DisplayCapabilityState_00403480* state = this;
    register int (__stdcall *get_device_caps)(void*, int);

    g_usesIndexedColorDisplay = 1;

    void* dc = GetDC(state->window);
    int bits_per_pixel = (get_device_caps = GetDeviceCaps)(dc, 0x0c);
    if (bits_per_pixel != 8 ||
        (get_device_caps(dc, 0x26) & 0x100) == 0) {
        g_usesIndexedColorDisplay = 0;
    }

    ReleaseDC(state->window, dc);
}

void DisplayCapabilityState_00403480::
    OtProbeIndexedDisplayCapabilityDirectRegisterDc_00403480_RealCpp()
{
    register DisplayCapabilityState_00403480* state = this;
    register void* dc;
    int (__stdcall *get_device_caps)(void*, int);

    g_usesIndexedColorDisplay = 1;

    dc = GetDC(state->window);
    if ((get_device_caps = GetDeviceCaps)(dc, 0x0c) != 8 ||
        (get_device_caps(dc, 0x26) & 0x100) == 0) {
        g_usesIndexedColorDisplay = 0;
    }

    ReleaseDC(state->window, dc);
}

void PositionedBitmapForOwner_00406240::OtFreePositionedBitmapDependency_RealCpp()
{
}

extern "C" void __fastcall OtFreePositionedBitmapDependencyCall_00406240(
    PositionedBitmapForOwner_00406240* bitmap)
{
    bitmap->OtFreePositionedBitmapDependency_RealCpp();
}

extern "C" void __stdcall OtDeleteOwnedBitmapBlock_00406240(void* block)
{
    operator delete(block);
}

// 00406240
//
// Deletes the GDI handles and optional positioned bitmap owned by a graphics
// resource aggregate.
void GraphicsResourceOwner_00406240::
    OtDestroyGraphicsResourceOwnerNoAsm_00406240_RealCpp()
{
    register GraphicsResourceOwner_00406240* owner = this;
    register int (__stdcall *delete_object)(void*);

    (delete_object = PTR_DeleteObject_00406240)(owner->gdi_object_18);
    {
        register void* object_1c = owner->gdi_object_1c;
        delete_object(object_1c);
    }
    delete_object(owner->gdi_object_20);
    delete_object(owner->gdi_object_24);

    if (owner->memory_dc != 0) {
        PTR_DeleteDC_00406240(owner->memory_dc);
    }

    PositionedBitmapForOwner_00406240* bitmap = owner->owned_bitmap;
    if (bitmap != 0) {
        bitmap->OtFreePositionedBitmapDependency_RealCpp();
        operator delete(bitmap);
    }
}

void GraphicsResourceOwner_00406240::
    OtDestroyGraphicsResourceOwnerDirect_00406240_RealCpp()
{
    register GraphicsResourceOwner_00406240* owner = this;
    register int (__stdcall *delete_object)(void*);

    (delete_object = DeleteObject)(owner->gdi_object_18);
    {
        register void* object_1c = owner->gdi_object_1c;
        delete_object(object_1c);
    }
    delete_object(owner->gdi_object_20);
    delete_object(owner->gdi_object_24);

    if (owner->memory_dc != 0) {
        DeleteDC(owner->memory_dc);
    }

    PositionedBitmapForOwner_00406240* bitmap = owner->owned_bitmap;
    if (bitmap != 0) {
        bitmap->OtFreePositionedBitmapDependency_RealCpp();
        operator delete(bitmap);
    }
}

void GraphicsResourceOwner_00406240::
    OtDestroyGraphicsResourceOwnerDirectCalls_00406240_RealCpp()
{
    register GraphicsResourceOwner_00406240* owner = this;

    DeleteObject(owner->gdi_object_18);
    DeleteObject(owner->gdi_object_1c);
    DeleteObject(owner->gdi_object_20);
    DeleteObject(owner->gdi_object_24);

    if (owner->memory_dc != 0) {
        DeleteDC(owner->memory_dc);
    }

    PositionedBitmapForOwner_00406240* bitmap = owner->owned_bitmap;
    if (bitmap != 0) {
        bitmap->OtFreePositionedBitmapDependency_RealCpp();
        operator delete(bitmap);
    }
}

void GraphicsResourceOwner_00406240::OtDestroyGraphicsResourceOwner_00406240_RealCpp()
{
    OtDestroyGraphicsResourceOwnerDirectCalls_00406240_RealCpp();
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

    if (g_activeTextUsesEditControl != 0) {
        length = PTR_GetWindowTextLengthA_0040c790(g_activeTextEditWindow);
    } else if (g_activeTextGlobalHandle != 0) {
        const char* text = static_cast<const char*>(PTR_GlobalLock_0040c790(g_activeTextGlobalHandle));
        length = strlen(text) + 1;
        PTR_GlobalUnlock_0040c790(g_activeTextGlobalHandle);
    }

    return length;
}

// 004163c0
//
// Copies the active trail-event descriptor fields into the global text context
// consumed by the event dialog.
void TrailEventContextSource_004163c0::OtPrimeActiveTrailEventContext_004163c0_RealCpp()
{
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer + 0x1e) = 0;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer) = message_count;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 2) = field_20;

    JourneyStateForTrailEventContext_004163c0* journey_for_weather = g_journeyState;
    *reinterpret_cast<unsigned short*>(g_trailEventMessageBuffer + 0x20) = field_26;

    JourneyStateForTrailEventContext_004163c0* journey_for_route = g_journeyState;
    unsigned short variant = static_cast<unsigned short>(journey_for_weather->field_56 >= 1);
    if (journey_for_route->field_50 != 0) {
        variant = static_cast<unsigned short>(variant + 2);
    }

    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 6) =
        variant_text_ids[static_cast<short>(variant)];
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x0a) = field_22;
    *reinterpret_cast<volatile unsigned int*>(g_trailEventMessageBuffer + 0x0e) = field_24;
    *reinterpret_cast<const char**>(g_trailEventMessageBuffer + 0x16) = g_trailEventPromptText;
    *reinterpret_cast<const char**>(g_trailEventMessageBuffer + 0x1a) = g_trailEventFollowupText;
    *reinterpret_cast<unsigned int*>(g_trailEventMessageBuffer + 0x12) = message_count + 0x258;
}

// 00427cf0
//
// Picks a random string-id for the offered trade item. The original chooses
// uniformly among 9 hand-listed RT_STRING ids and returns the selected id to
// the trade dialog formatter. Restored from the pre-split semantic_30pct file.
extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);

extern "C" int __cdecl OtChooseRandomTradeItemStringId_RealCpp()
{
    int string_ids[9];

    string_ids[0] = 0x3f35;
    string_ids[1] = 0x3f36;
    string_ids[2] = 0x3f38;
    string_ids[3] = 0x3f39;
    string_ids[4] = 0x3f3f;
    string_ids[5] = 0x3f41;
    string_ids[6] = 0x3f43;
    string_ids[7] = 0x3f49;
    string_ids[8] = 0x3f42;

    return string_ids[OtRandomBelow_RealCpp(9)];
}

#pragma optimize("", on)
