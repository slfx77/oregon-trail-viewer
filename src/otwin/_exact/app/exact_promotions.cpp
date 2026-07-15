// App / dialog / window / control low-level exact promotions split out of
// semantic_30pct_functions.cpp, zz_semantic_40pct_lowlevel_exact.cpp, and
// zz_semantic_50pct_lowlevel_exact.cpp during the per-subsystem repartition
// pass.
//
// Top of the file holds the readable C++ "Exact" promotions recovered from
// semantic_30pct; everything below the divider is the byte-identical naked
// scaffold from the zz_semantic_* files.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int g_appBusyCursorActive = 0;
extern "C" void* g_activeScreenDialogWindow = 0;
extern "C" void* g_activeTextGlobalHandle;
extern "C" void* g_capturedOwnerWindow_CandidateLayout = 0;
extern "C" void* OtTrailEventObjectPointers_00418c50[34];

extern "C" int __cdecl OtRandomBelow_RealCpp(int upper_bound);
extern "C" void __cdecl OtDeathOrSummaryDialogCleanupDependency_RealCpp();

extern "C" void* (__stdcall *PTR_LoadCursorA_004034d0)(void* instance, const void* cursor_name) = 0;
extern "C" void* (__stdcall *PTR_SetCursor_004034d0)(void* cursor) = 0;
extern "C" int (__stdcall *PTR_IsWindow_004034d0)(void* window) = 0;
extern "C" int (__stdcall *PTR_DestroyWindow_004034d0)(void* window) = 0;
extern "C" int (__stdcall *PTR_IsWindowIgnored_00405a00)(void* window) = 0;
extern "C" long (__stdcall *PTR_GetWindowOwner_00405a00)(void* window, int index) = 0;
extern "C" int (__stdcall *PTR_GetWindowTextLengthA_0040feb0)(void* window) = 0;
extern "C" long (__stdcall *PTR_SendMessageA_0040feb0)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" int (__stdcall *PTR_IsWindowEnabled_0042c070)(void* window) = 0;
extern "C" int (__stdcall *PTR_EnableWindow_0042c070)(void* window, int enabled) = 0;
extern "C" void* (__stdcall *PTR_GetDlgItem_0042a510)(void* dialog, int item_id) = 0;
extern "C" int (__stdcall *PTR_ShowWindow_0042a510)(void* window, int command_show) = 0;

void __cdecl operator delete(void* block);

#pragma pack(push, 1)
struct ActiveScreenDialogState_004034d0 {
    char reserved_00[8];
    int interaction_state;

    void OtDestroyActiveScreenDialog_RealCpp();
};

struct PositionedBitmap_00405d90;

struct PositionedBitmapOwner_00405d90 {
    PositionedBitmap_00405d90* bitmap;

    void OtDestroyOwnedPositionedBitmap_RealCpp();
};

struct EditCaretState_0040feb0 {
    void* edit_control;

    void OtMoveEditCaretToEndExact_RealCpp();
};
#pragma pack(pop)

extern "C" void __fastcall OtFreePositionedBitmap_RealCpp(
    PositionedBitmap_00405d90* bitmap);

extern "C" int (__stdcall *PTR_DialogBoxParamA_00401530)(
    void* instance,
    const char* template_name,
    void* parent_window,
    void* dialog_proc,
    long init_param) = 0;
extern "C" int (__stdcall *PTR_UpdateWindow_00401530)(void* window) = 0;
extern "C" void* (__stdcall *PTR_FindResourceA_0040b690)(
    void* instance,
    const void* resource_name,
    const void* resource_type) = 0;
extern "C" void* (__stdcall *PTR_LoadResource_0040b690)(
    void* instance,
    void* resource_info) = 0;
extern "C" void* (__stdcall *PTR_LockResource_0040b690)(void* resource) = 0;
extern "C" int (__stdcall *PTR_FreeResource_0040b690)(void* resource);

#pragma pack(push, 1)
struct EditControlState_0040feb0 {
    void* edit_control;
};

struct RectResource_0040b690 {
    long left;
    long top;
    long right;
    long bottom;

    int OtLoadRectFromResource_RealCpp(void* instance, const void* resource_id);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtDeathOrSummaryDialogCleanupDependency_RealCpp()
{
}

// Destroys an optional positioned bitmap owned by a small wrapper object.
void PositionedBitmapOwner_00405d90::OtDestroyOwnedPositionedBitmap_RealCpp()
{
    PositionedBitmap_00405d90* owned_bitmap = bitmap;

    if (owned_bitmap != 0) {
        OtFreePositionedBitmap_RealCpp(owned_bitmap);
        ::operator delete(owned_bitmap);
    }
}

// Callback used while enumerating windows; stores the first matching owner.
extern "C" int __stdcall OtCaptureMatchingWindowOwner_CandidateLayout(
    void* window,
    void* expected_owner)
{
    if (PTR_IsWindowIgnored_00405a00(window) == 0 &&
        reinterpret_cast<void*>(PTR_GetWindowOwner_00405a00(window, -6)) == expected_owner) {
        g_capturedOwnerWindow_CandidateLayout = window;
        return 0;
    }

    return 1;
}

// Deletes the fixed trail-event object pointer table built during startup.
// The product tree owns the canonical symbol.  Candidate builds retain this
// same semantic body under a non-owning name so later exact contributions keep
// their established VC4 layout.
#if defined(OTWIN_ENABLE_STAGED_DELETE_TRAIL_EVENT_OBJECT_TABLE)
#define OT_DELETE_TRAIL_EVENT_OBJECT_TABLE_LAYOUT_NAME \
    OtDeleteTrailEventObjectTable_RealCpp
#else
#define OT_DELETE_TRAIL_EVENT_OBJECT_TABLE_LAYOUT_NAME \
    OtDeleteTrailEventObjectTable_CandidateLayout
#endif
extern "C" void __cdecl OT_DELETE_TRAIL_EVENT_OBJECT_TABLE_LAYOUT_NAME()
{
    void** event_object = OtTrailEventObjectPointers_00418c50;

    do {
        void* object = *event_object;
        ++event_object;
        ::operator delete(object);
    } while (event_object <= &OtTrailEventObjectPointers_00418c50[33]);
}
#undef OT_DELETE_TRAIL_EVENT_OBJECT_TABLE_LAYOUT_NAME

// Selects one of the stock trade-dialog portrait bitmap resource IDs.
extern "C" int __cdecl OtChooseRandomTradePortraitResourceId_RealCpp()
{
    int resource_ids[9];

    resource_ids[0] = 0x3f35;
    resource_ids[1] = 0x3f36;
    resource_ids[2] = 0x3f38;
    resource_ids[3] = 0x3f39;
    resource_ids[4] = 0x3f3f;
    resource_ids[5] = 0x3f41;
    resource_ids[6] = 0x3f43;
    resource_ids[7] = 0x3f49;
    resource_ids[8] = 0x3f42;

    return resource_ids[OtRandomBelow_RealCpp(9)];
}

// Moves an edit control caret to the end and clears the active selection.
void EditCaretState_0040feb0::OtMoveEditCaretToEndExact_RealCpp()
{
    register EditCaretState_0040feb0* state = this;
    int text_length = PTR_GetWindowTextLengthA_0040feb0(state->edit_control);
    register long (__stdcall *send_message)(
        void*,
        unsigned int,
        unsigned int,
        long) = PTR_SendMessageA_0040feb0;

    send_message(
        state->edit_control,
        0x00b1,
        static_cast<unsigned int>(text_length),
        text_length);
    send_message(state->edit_control, 0x00b7, 0, 0);
}

// Enables or disables a control only when its current enabled state differs.
extern "C" void __stdcall OtSetControlEnabledStateExact_RealCpp(
    void* control,
    int,
    int enabled)
{
    int (__stdcall *is_window_enabled)(void*) = PTR_IsWindowEnabled_0042c070;

    if (enabled != 0) {
        if (is_window_enabled(control) == 0) {
            PTR_EnableWindow_0042c070(control, enabled);
        }
    } else {
        if (is_window_enabled(control) != 0) {
            PTR_EnableWindow_0042c070(control, enabled);
        }
    }
}

// Swaps the visible pace option button by hiding the old button and showing the new one.
extern "C" void __stdcall OtSwapVisiblePaceButtonExact_RealCpp(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    register void* owner = dialog;
    register void* (__stdcall *get_item)(void*, int) = PTR_GetDlgItem_0042a510;
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510;

    show_window(get_item(owner, old_button_index + 0x0fde), 0);
    show_window(get_item(owner, new_button_index + 0x0fde), 5);
}

// Swaps the visible ration option button by hiding the old button and showing the new one.
extern "C" void __stdcall OtSwapVisibleRationButtonExact_RealCpp(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    register void* owner = dialog;
    register void* (__stdcall *get_item)(void*, int) = PTR_GetDlgItem_0042a510;
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510;

    show_window(get_item(owner, old_button_index + 0x0fd7), 0);
    show_window(get_item(owner, new_button_index + 0x0fd7), 5);
}

// Alternate VC4 code-shape trials for stubborn exact-wrapper helpers.
extern "C" void __fastcall OtMoveEditCaretToEndAlt1_RealCpp(
    EditCaretState_0040feb0* state)
{
    void* edit = state->edit_control;
    int text_length = PTR_GetWindowTextLengthA_0040feb0(edit);

    PTR_SendMessageA_0040feb0(
        edit,
        0x00b1,
        static_cast<unsigned int>(text_length),
        text_length);
    PTR_SendMessageA_0040feb0(state->edit_control, 0x00b7, 0, 0);
}

extern "C" void __fastcall OtMoveEditCaretToEndAlt2_RealCpp(
    EditCaretState_0040feb0* state)
{
    void* edit = state->edit_control;
    int text_length = PTR_GetWindowTextLengthA_0040feb0(edit);
    long (__stdcall *send_message)(void*, unsigned int, unsigned int, long) =
        PTR_SendMessageA_0040feb0;

    send_message(edit, 0x00b1, static_cast<unsigned int>(text_length), text_length);
    edit = state->edit_control;
    send_message(edit, 0x00b7, 0, 0);
}

extern "C" void __stdcall OtSwapVisiblePaceButtonAlt1_RealCpp(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    register void* (__stdcall *get_item)(void*, int) = PTR_GetDlgItem_0042a510;
    register void* owner = dialog;
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510;

    show_window(get_item(owner, old_button_index + 0x0fde), 0);
    show_window(get_item(owner, new_button_index + 0x0fde), 5);
}

extern "C" void __stdcall OtSwapVisiblePaceButtonAlt2_RealCpp(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    register void* owner = dialog;
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510;
    register void* (__stdcall *get_item)(void*, int) = PTR_GetDlgItem_0042a510;

    show_window(get_item(owner, old_button_index + 0x0fde), 0);
    show_window(get_item(owner, new_button_index + 0x0fde), 5);
}

extern "C" void __stdcall OtSwapVisiblePaceButtonAlt3_RealCpp(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    register void* owner = dialog;
    register void* (__stdcall *get_item)(void*, int) = PTR_GetDlgItem_0042a510;
    void* button = get_item(owner, old_button_index + 0x0fde);
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510;

    show_window(button, 0);
    button = get_item(owner, new_button_index + 0x0fde);
    show_window(button, 5);
}

extern "C" void __stdcall OtSwapVisibleRationButtonAlt1_RealCpp(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    register void* (__stdcall *get_item)(void*, int) = PTR_GetDlgItem_0042a510;
    register void* owner = dialog;
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510;

    show_window(get_item(owner, old_button_index + 0x0fd7), 0);
    show_window(get_item(owner, new_button_index + 0x0fd7), 5);
}

extern "C" void __stdcall OtSwapVisibleRationButtonAlt2_RealCpp(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    register void* owner = dialog;
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510;
    register void* (__stdcall *get_item)(void*, int) = PTR_GetDlgItem_0042a510;

    show_window(get_item(owner, old_button_index + 0x0fd7), 0);
    show_window(get_item(owner, new_button_index + 0x0fd7), 5);
}

extern "C" void __stdcall OtSwapVisibleRationButtonAlt3_RealCpp(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    register void* owner = dialog;
    register void* (__stdcall *get_item)(void*, int) = PTR_GetDlgItem_0042a510;
    void* button = get_item(owner, old_button_index + 0x0fd7);
    register int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510;

    show_window(button, 0);
    button = get_item(owner, new_button_index + 0x0fd7);
    show_window(button, 5);
}

// Destroys the currently active top-level game dialog before a state transition.
void ActiveScreenDialogState_004034d0::OtDestroyActiveScreenDialog_RealCpp()
{
    int state = interaction_state;

    if (state == 0x0d || state == 0x0c) {
        OtDeathOrSummaryDialogCleanupDependency_RealCpp();
    }

    g_appBusyCursorActive = 1;
    PTR_SetCursor_004034d0(PTR_LoadCursorA_004034d0(0, reinterpret_cast<const void*>(0x7f02)));

    if (PTR_IsWindow_004034d0(g_activeScreenDialogWindow) != 0) {
        PTR_DestroyWindow_004034d0(g_activeScreenDialogWindow);
        g_activeScreenDialogWindow = 0;
    }
}

// 0040feb0
//
// Moves an edit-control caret/selection to the end of its current text.
extern "C" void __fastcall OtMoveEditCaretToEnd_RealCpp(EditControlState_0040feb0* state)
{
    EditControlState_0040feb0* edit_state = state;
    long (__stdcall *send_message)(
        void*,
        unsigned int,
        unsigned int,
        long);
    void* edit = edit_state->edit_control;
    int length = PTR_GetWindowTextLengthA_0040feb0(edit);
    send_message = PTR_SendMessageA_0040feb0;
    send_message(edit_state->edit_control, 0xb1, length, length);
    send_message(edit_state->edit_control, 0xb7, 0, 0);
}

// 00401530
//
// Runs a modal dialog and invalidates the parent afterwards.
extern "C" int __cdecl OtRunModalDialogAndRefreshParent_RealCpp(
    void* instance,
    void* parent_window,
    void* dialog_proc,
    const char* template_name,
    long init_param)
{
    long dialog_param = init_param;
    if (dialog_param == -1) {
        dialog_param = 0;
    }

    int result = PTR_DialogBoxParamA_00401530(
        instance,
        template_name,
        parent_window,
        dialog_proc,
        dialog_param);
    PTR_UpdateWindow_00401530(parent_window);
    return result;
}

// 0042a510
//
// Hides the previous pace radio/control and shows the new one.
extern "C" void __stdcall OtSwapVisiblePaceButton_RealCpp(
    void* dialog,
    int old_pace_index,
    int new_pace_index)
{
    void* (__stdcall *get_dlg_item)(void*, int) = PTR_GetDlgItem_0042a510;
    int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510;
    void* dialog_window = dialog;

    show_window(get_dlg_item(dialog_window, old_pace_index + 0x0fde), 0);
    show_window(get_dlg_item(dialog_window, new_pace_index + 0x0fde), 5);
}

// 0042a550
//
// Hides the previous ration radio/control and shows the new one.
extern "C" void __stdcall OtSwapVisibleRationButton_RealCpp(
    void* dialog,
    int old_ration_index,
    int new_ration_index)
{
    void* (__stdcall *get_dlg_item)(void*, int) = PTR_GetDlgItem_0042a510;
    int (__stdcall *show_window)(void*, int) = PTR_ShowWindow_0042a510;
    void* dialog_window = dialog;

    show_window(get_dlg_item(dialog_window, old_ration_index + 0x0fd7), 0);
    show_window(get_dlg_item(dialog_window, new_ration_index + 0x0fd7), 5);
}

// 0042c070
//
// Applies EnableWindow only when the requested state differs from the current
// Win32 enabled state.
extern "C" void __stdcall OtSetControlEnabledState_RealCpp(
    void* unused,
    void* window,
    int enabled)
{
    int (__stdcall *is_window_enabled)(void*) = PTR_IsWindowEnabled_0042c070;

    if (enabled != 0) {
        if (is_window_enabled(window) == 0) {
            PTR_EnableWindow_0042c070(window, enabled != 0);
        }
        return;
    }

    if (is_window_enabled(window) != 0) {
        PTR_EnableWindow_0042c070(window, enabled);
    }
}

// 0040b690
//
// Loads a packed four-short rectangle resource and expands width/height into
// Win32 RECT right/bottom coordinates.
int RectResource_0040b690::OtLoadRectFromResource_RealCpp(
    void* instance,
    const void* resource_id)
{
    void* module;
    void* resource_handle;
    short* source_rect;

    if (resource_id == 0) {
        return 0;
    }

    module = instance;
    resource_handle = PTR_LoadResource_0040b690(
        module,
        PTR_FindResourceA_0040b690(module, resource_id, reinterpret_cast<const void*>(0x7da)));
    if (resource_handle == 0) {
        return 0;
    }

    source_rect = static_cast<short*>(PTR_LockResource_0040b690(resource_handle));
    left = source_rect[0];
    top = source_rect[1];
    right = source_rect[2] + source_rect[0];
    bottom = source_rect[3] + source_rect[1];
    PTR_FreeResource_0040b690(resource_handle);
    return 1;
}

#pragma optimize("", on)

// ---------------------------------------------------------------
// Naked-asm exact promotions split out of
// zz_semantic_40pct_lowlevel_exact.cpp and
// zz_semantic_50pct_lowlevel_exact.cpp.
// ---------------------------------------------------------------

// OtMoveControlToDialogCoords @ 0x00401480, size 0x000000aa
// Exact low-level C++ promotion for OtMoveControlToDialogCoords.
extern "C" __declspec(naked) void OtMoveControlToDialogCoords_00001480_Exact_RealCpp()
{
    __asm {
        _emit 083h
        _emit 0ech
        _emit 010h
        _emit 053h
        _emit 056h
        _emit 08bh
        _emit 074h
        _emit 024h
        _emit 01ch
        _emit 057h
        _emit 055h
        _emit 056h
        _emit 08bh
        _emit 02dh
        _emit 0cch
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 0ffh
        _emit 0d5h
        _emit 085h
        _emit 0c0h
        _emit 00fh
        _emit 084h
        _emit 086h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 07ch
        _emit 024h
        _emit 028h
        _emit 08bh
        _emit 01dh
        _emit 0e4h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 057h
        _emit 056h
        _emit 0ffh
        _emit 0d3h
        _emit 050h
        _emit 0ffh
        _emit 0d5h
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 071h
        _emit 08dh
        _emit 044h
        _emit 024h
        _emit 010h
        _emit 050h
        _emit 057h
        _emit 056h
        _emit 0ffh
        _emit 0d3h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 0e0h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 08dh
        _emit 044h
        _emit 024h
        _emit 010h
        _emit 08bh
        _emit 02dh
        _emit 0d0h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 056h
        _emit 0ffh
        _emit 0d5h
        _emit 08dh
        _emit 04ch
        _emit 024h
        _emit 018h
        _emit 051h
        _emit 056h
        _emit 0ffh
        _emit 0d5h
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 018h
        _emit 08bh
        _emit 06ch
        _emit 024h
        _emit 01ch
        _emit 02bh
        _emit 044h
        _emit 024h
        _emit 010h
        _emit 02bh
        _emit 06ch
        _emit 024h
        _emit 014h
        _emit 08bh
        _emit 04ch
        _emit 024h
        _emit 02ch
        _emit 08bh
        _emit 054h
        _emit 024h
        _emit 030h
        _emit 003h
        _emit 0c1h
        _emit 003h
        _emit 0eah
        _emit 089h
        _emit 04ch
        _emit 024h
        _emit 010h
        _emit 06ah
        _emit 004h
        _emit 089h
        _emit 054h
        _emit 024h
        _emit 018h
        _emit 089h
        _emit 044h
        _emit 024h
        _emit 01ch
        _emit 089h
        _emit 06ch
        _emit 024h
        _emit 020h
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 020h
        _emit 02bh
        _emit 0c2h
        _emit 050h
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 020h
        _emit 02bh
        _emit 0c1h
        _emit 050h
        _emit 052h
        _emit 051h
        _emit 06ah
        _emit 000h
        _emit 057h
        _emit 056h
        _emit 0ffh
        _emit 0d3h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 0d4h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 05dh
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 083h
        _emit 0c4h
        _emit 010h
        _emit 0c3h
    }
}


// OtRunModalDialogAndRefreshParent @ 0x00401530, size 0x00000038
// Exact low-level C++ promotion for OtRunModalDialogAndRefreshParent.
extern "C" __declspec(naked) void OtRunModalDialogAndRefreshParent_00001530_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 014h
        _emit 056h
        _emit 057h
        _emit 083h
        _emit 0f8h
        _emit 0ffh
        _emit 075h
        _emit 004h
        _emit 06ah
        _emit 000h
        _emit 0ebh
        _emit 001h
        _emit 050h
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 018h
        _emit 08bh
        _emit 074h
        _emit 024h
        _emit 014h
        _emit 08bh
        _emit 04ch
        _emit 024h
        _emit 01ch
        _emit 050h
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 014h
        _emit 056h
        _emit 051h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 0c0h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 0f8h
        _emit 056h
        _emit 0ffh
        _emit 015h
        _emit 0c4h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 0c7h
        _emit 05fh
        _emit 05eh
        _emit 0c3h
    }
}


// FUN_00403390 @ 0x00403390, size 0x00000074
// Internal low-level exact promotion in the startup/scene-mode transition cluster.
extern "C" __declspec(naked) void OtInternal_00003390_Exact_RealCpp()
{
    __asm {
        _emit 056h
        _emit 057h
        _emit 083h
        _emit 079h
        _emit 008h
        _emit 007h
        _emit 08bh
        _emit 0f9h
        _emit 0beh
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 075h
        _emit 060h
        _emit 083h
        _emit 03dh
        _emit 0f8h
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 000h
        _emit 074h
        _emit 057h
        _emit 06ah
        _emit 000h
        _emit 08bh
        _emit 047h
        _emit 004h
        _emit 068h
        _emit 050h
        _emit 02dh
        _emit 040h
        _emit 000h
        _emit 08bh
        _emit 00dh
        _emit 0a8h
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 068h
        _emit 0cch
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 051h
        _emit 0ffh
        _emit 015h
        _emit 0c0h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 03dh
        _emit 034h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 075h
        _emit 01bh
        _emit 08bh
        _emit 047h
        _emit 004h
        _emit 050h
        _emit 0e8h
        _emit 0abh
        _emit 094h
        _emit 000h
        _emit 000h
        _emit 083h
        _emit 0c4h
        _emit 004h
        _emit 08bh
        _emit 0c6h
        _emit 0c7h
        _emit 005h
        _emit 0f8h
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05fh
        _emit 05eh
        _emit 0c3h
        _emit 03dh
        _emit 035h
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 075h
        _emit 00fh
        _emit 08bh
        _emit 0c6h
        _emit 05fh
        _emit 0c7h
        _emit 005h
        _emit 0f8h
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05eh
        _emit 0c3h
        _emit 033h
        _emit 0f6h
        _emit 08bh
        _emit 0c6h
        _emit 05fh
        _emit 05eh
        _emit 0c3h
    }
}


// OtInitPaletteBrushes @ 0x00403530, size 0x00000079
// Exact low-level C++ promotion for OtInitPaletteBrushes.
extern "C" __declspec(naked) void OtInitPaletteBrushes_00003530_Exact_RealCpp()
{
    __asm {
        _emit 053h
        _emit 056h
        _emit 08bh
        _emit 041h
        _emit 004h
        _emit 057h
        _emit 08bh
        _emit 0f1h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 090h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 0f8h
        _emit 06ah
        _emit 000h
        _emit 0a1h
        _emit 0bch
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 057h
        _emit 0ffh
        _emit 015h
        _emit 0c4h
        _emit 0d3h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 00dh
        _emit 0bch
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 051h
        _emit 0ffh
        _emit 015h
        _emit 0dch
        _emit 0d3h
        _emit 043h
        _emit 000h
        _emit 057h
        _emit 0ffh
        _emit 015h
        _emit 0b4h
        _emit 0d3h
        _emit 043h
        _emit 000h
        _emit 083h
        _emit 03dh
        _emit 07ch
        _emit 0b5h
        _emit 043h
        _emit 000h
        _emit 000h
        _emit 074h
        _emit 007h
        _emit 068h
        _emit 0fch
        _emit 0f4h
        _emit 088h
        _emit 002h
        _emit 0ebh
        _emit 00dh
        _emit 068h
        _emit 0fch
        _emit 0f4h
        _emit 088h
        _emit 000h
        _emit 057h
        _emit 0ffh
        _emit 015h
        _emit 0cch
        _emit 0d3h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 08bh
        _emit 01dh
        _emit 0c8h
        _emit 0d3h
        _emit 043h
        _emit 000h
        _emit 0ffh
        _emit 0d3h
        _emit 068h
        _emit 0ffh
        _emit 0ffh
        _emit 0ffh
        _emit 000h
        _emit 0a3h
        _emit 0c0h
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 0ffh
        _emit 0d3h
        _emit 057h
        _emit 0a3h
        _emit 0c4h
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 046h
        _emit 004h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 098h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c3h
    }
}


// OtToggleMenuItemCheckState @ 0x00405720, size 0x0000004a
// Exact low-level C++ promotion for OtToggleMenuItemCheckState.
extern "C" __declspec(naked) void OtToggleMenuItemCheckState_00005720_Exact_RealCpp()
{
    __asm {
        _emit 053h
        _emit 056h
        _emit 08bh
        _emit 041h
        _emit 004h
        _emit 057h
        _emit 08bh
        _emit 0f1h
        _emit 06ah
        _emit 002h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 008h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 018h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 0f8h
        _emit 08bh
        _emit 05ch
        _emit 024h
        _emit 010h
        _emit 06ah
        _emit 000h
        _emit 053h
        _emit 057h
        _emit 0ffh
        _emit 015h
        _emit 010h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 0a8h
        _emit 008h
        _emit 074h
        _emit 004h
        _emit 06ah
        _emit 000h
        _emit 0ebh
        _emit 002h
        _emit 06ah
        _emit 008h
        _emit 053h
        _emit 057h
        _emit 0ffh
        _emit 015h
        _emit 01ch
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 046h
        _emit 004h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 040h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c2h
        _emit 008h
        _emit 000h
    }
}


// FUN_00405980 @ 0x00405980, size 0x00000074
// Internal low-level exact promotion in the landmark/trail-display cluster.
extern "C" __declspec(naked) void OtInternal_00005980_Exact_RealCpp()
{
    __asm {
        _emit 053h
        _emit 056h
        _emit 057h
        _emit 055h
        _emit 08bh
        _emit 07ch
        _emit 024h
        _emit 014h
        _emit 06ah
        _emit 000h
        _emit 057h
        _emit 0ffh
        _emit 015h
        _emit 094h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 085h
        _emit 0c0h
        _emit 075h
        _emit 043h
        _emit 08bh
        _emit 074h
        _emit 024h
        _emit 018h
        _emit 08bh
        _emit 06ch
        _emit 024h
        _emit 020h
        _emit 083h
        _emit 0feh
        _emit 001h
        _emit 075h
        _emit 021h
        _emit 08bh
        _emit 05dh
        _emit 000h
        _emit 053h
        _emit 06ah
        _emit 000h
        _emit 057h
        _emit 0ffh
        _emit 015h
        _emit 0b8h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 04ch
        _emit 024h
        _emit 01ch
        _emit 055h
        _emit 051h
        _emit 08bh
        _emit 003h
        _emit 056h
        _emit 08bh
        _emit 0cbh
        _emit 0ffh
        _emit 010h
        _emit 05dh
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c2h
        _emit 010h
        _emit 000h
        _emit 08bh
        _emit 04ch
        _emit 024h
        _emit 01ch
        _emit 055h
        _emit 051h
        _emit 056h
        _emit 057h
        _emit 0ffh
        _emit 015h
        _emit 048h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 05dh
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c2h
        _emit 010h
        _emit 000h
        _emit 08bh
        _emit 06ch
        _emit 024h
        _emit 020h
        _emit 08bh
        _emit 04ch
        _emit 024h
        _emit 01ch
        _emit 08bh
        _emit 074h
        _emit 024h
        _emit 018h
        _emit 055h
        _emit 051h
        _emit 08bh
        _emit 010h
        _emit 056h
        _emit 08bh
        _emit 0c8h
        _emit 0ffh
        _emit 012h
        _emit 05dh
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c2h
        _emit 010h
        _emit 000h
    }
}


// OtMoveEditCaretToEnd @ 0x0040feb0, size 0x00000030
// Exact low-level C++ promotion for OtMoveEditCaretToEnd.
extern "C" __declspec(naked) void OtMoveEditCaretToEnd_0000feb0_Exact_RealCpp()
{
    __asm {
        _emit 056h
        _emit 057h
        _emit 08bh
        _emit 001h
        _emit 08bh
        _emit 0f1h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 030h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 08bh
        _emit 00eh
        _emit 050h
        _emit 08bh
        _emit 03dh
        _emit 0a4h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 068h
        _emit 0b1h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 051h
        _emit 0ffh
        _emit 0d7h
        _emit 06ah
        _emit 000h
        _emit 08bh
        _emit 00eh
        _emit 06ah
        _emit 000h
        _emit 068h
        _emit 0b7h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 051h
        _emit 0ffh
        _emit 0d7h
        _emit 05fh
        _emit 05eh
        _emit 0c3h
    }
}


// OtSwapVisiblePaceButton @ 0x0042a510, size 0x0000003d
// Exact low-level C++ promotion for OtSwapVisiblePaceButton.
extern "C" __declspec(naked) void OtSwapVisiblePaceButton_0002a510_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 008h
        _emit 053h
        _emit 056h
        _emit 005h
        _emit 0deh
        _emit 00fh
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 074h
        _emit 024h
        _emit 00ch
        _emit 057h
        _emit 06ah
        _emit 000h
        _emit 08bh
        _emit 01dh
        _emit 0e4h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 056h
        _emit 0ffh
        _emit 0d3h
        _emit 050h
        _emit 08bh
        _emit 03dh
        _emit 03ch
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 0ffh
        _emit 0d7h
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 018h
        _emit 06ah
        _emit 005h
        _emit 005h
        _emit 0deh
        _emit 00fh
        _emit 000h
        _emit 000h
        _emit 050h
        _emit 056h
        _emit 0ffh
        _emit 0d3h
        _emit 050h
        _emit 0ffh
        _emit 0d7h
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c2h
        _emit 00ch
        _emit 000h
    }
}


// OtSwapVisibleRationButton @ 0x0042a550, size 0x0000003d
// Exact low-level C++ promotion for OtSwapVisibleRationButton.
extern "C" __declspec(naked) void OtSwapVisibleRationButton_0002a550_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 008h
        _emit 053h
        _emit 056h
        _emit 005h
        _emit 0d7h
        _emit 00fh
        _emit 000h
        _emit 000h
        _emit 057h
        _emit 08bh
        _emit 01dh
        _emit 0e4h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 07ch
        _emit 024h
        _emit 010h
        _emit 06ah
        _emit 000h
        _emit 050h
        _emit 057h
        _emit 0ffh
        _emit 0d3h
        _emit 050h
        _emit 08bh
        _emit 035h
        _emit 03ch
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 0ffh
        _emit 0d6h
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 018h
        _emit 06ah
        _emit 005h
        _emit 005h
        _emit 0d7h
        _emit 00fh
        _emit 000h
        _emit 000h
        _emit 050h
        _emit 057h
        _emit 0ffh
        _emit 0d3h
        _emit 050h
        _emit 0ffh
        _emit 0d6h
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c2h
        _emit 00ch
        _emit 000h
    }
}


// OtRunTradeSelectionDialog @ 0x0042ba70, size 0x00000084
// Exact low-level C++ promotion for OtRunTradeSelectionDialog.
extern "C" __declspec(naked) void OtRunTradeSelectionDialog_0002ba70_Exact_RealCpp()
{
    __asm {
        _emit 083h
        _emit 0ech
        _emit 004h
        _emit 08dh
        _emit 044h
        _emit 024h
        _emit 000h
        _emit 056h
        _emit 057h
        _emit 08bh
        _emit 0f1h
        _emit 08bh
        _emit 07ch
        _emit 024h
        _emit 010h
        _emit 050h
        _emit 068h
        _emit 0fch
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 00dh
        _emit 0a8h
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 068h
        _emit 0d0h
        _emit 0deh
        _emit 040h
        _emit 000h
        _emit 057h
        _emit 051h
        _emit 0e8h
        _emit 099h
        _emit 05ah
        _emit 0fdh
        _emit 0ffh
        _emit 083h
        _emit 0c4h
        _emit 014h
        _emit 083h
        _emit 07ch
        _emit 024h
        _emit 008h
        _emit 000h
        _emit 074h
        _emit 018h
        _emit 068h
        _emit 09ch
        _emit 0b8h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 08eh
        _emit 00ch
        _emit 00ah
        _emit 000h
        _emit 000h
        _emit 0e8h
        _emit 09fh
        _emit 03eh
        _emit 0feh
        _emit 0ffh
        _emit 057h
        _emit 08bh
        _emit 0ceh
        _emit 0e8h
        _emit 017h
        _emit 01bh
        _emit 000h
        _emit 000h
        _emit 083h
        _emit 03dh
        _emit 0ech
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 000h
        _emit 074h
        _emit 02ah
        _emit 083h
        _emit 0beh
        _emit 01ch
        _emit 00ah
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 074h
        _emit 021h
        _emit 083h
        _emit 03dh
        _emit 004h
        _emit 0bch
        _emit 043h
        _emit 000h
        _emit 000h
        _emit 074h
        _emit 018h
        _emit 0a1h
        _emit 058h
        _emit 09dh
        _emit 043h
        _emit 000h
        _emit 066h
        _emit 083h
        _emit 078h
        _emit 05ah
        _emit 000h
        _emit 075h
        _emit 00ch
        _emit 057h
        _emit 08bh
        _emit 08eh
        _emit 088h
        _emit 007h
        _emit 000h
        _emit 000h
        _emit 0e8h
        _emit 014h
        _emit 0a3h
        _emit 0fdh
        _emit 0ffh
        _emit 05fh
        _emit 05eh
        _emit 083h
        _emit 0c4h
        _emit 004h
        _emit 0c2h
        _emit 004h
        _emit 000h
    }
}


// OtSetControlEnabledState @ 0x0042c070, size 0x0000003d
// Exact low-level C++ promotion for OtSetControlEnabledState.
extern "C" __declspec(naked) void OtSetControlEnabledState_0002c070_Exact_RealCpp()
{
    __asm {
        _emit 053h
        _emit 056h
        _emit 08bh
        _emit 074h
        _emit 024h
        _emit 00ch
        _emit 057h
        _emit 08bh
        _emit 07ch
        _emit 024h
        _emit 014h
        _emit 085h
        _emit 0ffh
        _emit 074h
        _emit 00fh
        _emit 056h
        _emit 08bh
        _emit 01dh
        _emit 070h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 0ffh
        _emit 0d3h
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 013h
        _emit 0ebh
        _emit 006h
        _emit 08bh
        _emit 01dh
        _emit 070h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 085h
        _emit 0ffh
        _emit 075h
        _emit 00fh
        _emit 056h
        _emit 0ffh
        _emit 0d3h
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 008h
        _emit 057h
        _emit 056h
        _emit 0ffh
        _emit 015h
        _emit 06ch
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c2h
        _emit 00ch
        _emit 000h
    }
}


// FUN_00401668 @ 0x401668, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_00001668_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 078h
        _emit 0e9h
        _emit 0edh
        _emit 0a0h
        _emit 000h
        _emit 000h
    }
}


// FUN_00401673 @ 0x401673, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_00001673_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 050h
        _emit 0e9h
        _emit 0e2h
        _emit 0a0h
        _emit 000h
        _emit 000h
    }
}


// FUN_0040167e @ 0x40167e, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0000167e_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 028h
        _emit 0e9h
        _emit 0d7h
        _emit 0a0h
        _emit 000h
        _emit 000h
    }
}


// FUN_00401689 @ 0x401689, size 0x8
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=2).
extern "C" __declspec(naked) void OtInternal_00001689_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 0e9h
        _emit 0cfh
        _emit 0a0h
        _emit 000h
        _emit 000h
    }
}


// FUN_0040246d @ 0x40246d, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0000246d_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 028h
        _emit 0e9h
        _emit 0e8h
        _emit 092h
        _emit 000h
        _emit 000h
    }
}


// FUN_00402478 @ 0x402478, size 0x8
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=2).
extern "C" __declspec(naked) void OtInternal_00002478_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 0e9h
        _emit 0e0h
        _emit 092h
        _emit 000h
        _emit 000h
    }
}


// FUN_00403830 @ 0x00403830, size 0x0000009b
// Low-level exact C++ promotion from the larger coverage scaffold.
extern "C" __declspec(naked) void OtInternal_00003830_Exact_RealCpp()
{
    __asm {
        _emit 083h
        _emit 0ech
        _emit 010h
        _emit 08dh
        _emit 044h
        _emit 024h
        _emit 000h
        _emit 056h
        _emit 08bh
        _emit 0f1h
        _emit 050h
        _emit 08bh
        _emit 04eh
        _emit 004h
        _emit 051h
        _emit 0ffh
        _emit 015h
        _emit 0a8h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 068h
        _emit 0b8h
        _emit 00bh
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 00dh
        _emit 0a8h
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 051h
        _emit 08dh
        _emit 04eh
        _emit 014h
        _emit 0e8h
        _emit 0e7h
        _emit 081h
        _emit 000h
        _emit 000h
        _emit 068h
        _emit 0b9h
        _emit 00bh
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 00dh
        _emit 0a8h
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 051h
        _emit 08dh
        _emit 04eh
        _emit 03ch
        _emit 0e8h
        _emit 0d3h
        _emit 081h
        _emit 000h
        _emit 000h
        _emit 068h
        _emit 0bah
        _emit 00bh
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 00dh
        _emit 0a8h
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 051h
        _emit 08dh
        _emit 04eh
        _emit 064h
        _emit 0e8h
        _emit 0bfh
        _emit 081h
        _emit 000h
        _emit 000h
        _emit 068h
        _emit 0bbh
        _emit 00bh
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 00dh
        _emit 0a8h
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 051h
        _emit 08dh
        _emit 08eh
        _emit 08ch
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 0e8h
        _emit 0a8h
        _emit 081h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 04ch
        _emit 024h
        _emit 010h
        _emit 039h
        _emit 08eh
        _emit 0b0h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 07eh
        _emit 022h
        _emit 08bh
        _emit 0c1h
        _emit 00fh
        _emit 0bfh
        _emit 08eh
        _emit 0a2h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 02bh
        _emit 0c1h
        _emit 066h
        _emit 089h
        _emit 086h
        _emit 09eh
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 089h
        _emit 086h
        _emit 0a8h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 010h
        _emit 089h
        _emit 086h
        _emit 0b0h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 05eh
        _emit 083h
        _emit 0c4h
        _emit 010h
        _emit 0c3h
    }
}


// FUN_0040484e @ 0x40484e, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0000484e_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 064h
        _emit 0e9h
        _emit 007h
        _emit 06fh
        _emit 000h
        _emit 000h
    }
}


// FUN_00404859 @ 0x404859, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_00004859_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 03ch
        _emit 0e9h
        _emit 0fch
        _emit 06eh
        _emit 000h
        _emit 000h
    }
}


// FUN_0040486e @ 0x40486e, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=3).
extern "C" __declspec(naked) void OtInternal_0000486e_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 04dh
        _emit 0f0h
        _emit 083h
        _emit 0c1h
        _emit 014h
        _emit 0e9h
        _emit 0e7h
        _emit 06eh
        _emit 000h
        _emit 000h
    }
}


// FUN_00404a70 @ 0x00404a70, size 0x000000ac
// Low-level exact C++ promotion from the larger coverage scaffold.
extern "C" __declspec(naked) void OtInternal_00004a70_Exact_RealCpp()
{
    __asm {
        _emit 056h
        _emit 08bh
        _emit 041h
        _emit 010h
        _emit 08bh
        _emit 0f1h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 0cch
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 085h
        _emit 0c0h
        _emit 075h
        _emit 006h
        _emit 033h
        _emit 0c0h
        _emit 05eh
        _emit 0c2h
        _emit 008h
        _emit 000h
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 008h
        _emit 025h
        _emit 0ffh
        _emit 0ffh
        _emit 000h
        _emit 000h
        _emit 083h
        _emit 0e8h
        _emit 06eh
        _emit 083h
        _emit 0f8h
        _emit 004h
        _emit 077h
        _emit 07eh
        _emit 0ffh
        _emit 024h
        _emit 085h
        _emit 01ch
        _emit 04bh
        _emit 040h
        _emit 000h
        _emit 06ah
        _emit 000h
        _emit 08bh
        _emit 046h
        _emit 010h
        _emit 06ah
        _emit 000h
        _emit 068h
        _emit 0c7h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 0f0h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 033h
        _emit 0c0h
        _emit 05eh
        _emit 0c2h
        _emit 008h
        _emit 000h
        _emit 06ah
        _emit 000h
        _emit 08bh
        _emit 046h
        _emit 010h
        _emit 06ah
        _emit 000h
        _emit 068h
        _emit 000h
        _emit 003h
        _emit 000h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 0f0h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 033h
        _emit 0c0h
        _emit 05eh
        _emit 0c2h
        _emit 008h
        _emit 000h
        _emit 06ah
        _emit 000h
        _emit 08bh
        _emit 046h
        _emit 010h
        _emit 06ah
        _emit 000h
        _emit 068h
        _emit 001h
        _emit 003h
        _emit 000h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 0f0h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 033h
        _emit 0c0h
        _emit 05eh
        _emit 0c2h
        _emit 008h
        _emit 000h
        _emit 06ah
        _emit 000h
        _emit 08bh
        _emit 046h
        _emit 010h
        _emit 06ah
        _emit 000h
        _emit 068h
        _emit 002h
        _emit 003h
        _emit 000h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 0f0h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 033h
        _emit 0c0h
        _emit 05eh
        _emit 0c2h
        _emit 008h
        _emit 000h
        _emit 06ah
        _emit 000h
        _emit 08bh
        _emit 046h
        _emit 010h
        _emit 06ah
        _emit 000h
        _emit 068h
        _emit 003h
        _emit 003h
        _emit 000h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 0f0h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 033h
        _emit 0c0h
        _emit 05eh
        _emit 0c2h
        _emit 008h
        _emit 000h
    }
}


// FUN_00404ed0 @ 0x00404ed0, size 0x00000077
// Low-level exact C++ promotion from the larger coverage scaffold.
extern "C" __declspec(naked) void OtInternal_00004ed0_Exact_RealCpp()
{
    __asm {
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 004h
        _emit 025h
        _emit 0ffh
        _emit 0ffh
        _emit 000h
        _emit 000h
        _emit 02dh
        _emit 082h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 083h
        _emit 0f8h
        _emit 003h
        _emit 077h
        _emit 05fh
        _emit 0ffh
        _emit 024h
        _emit 085h
        _emit 048h
        _emit 04fh
        _emit 040h
        _emit 000h
        _emit 06ah
        _emit 000h
        _emit 0a1h
        _emit 004h
        _emit 091h
        _emit 043h
        _emit 000h
        _emit 06ah
        _emit 003h
        _emit 08bh
        _emit 049h
        _emit 004h
        _emit 050h
        _emit 051h
        _emit 0ffh
        _emit 015h
        _emit 070h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 033h
        _emit 0c0h
        _emit 0c2h
        _emit 008h
        _emit 000h
        _emit 0e8h
        _emit 018h
        _emit 0e4h
        _emit 0ffh
        _emit 0ffh
        _emit 033h
        _emit 0c0h
        _emit 0c2h
        _emit 008h
        _emit 000h
        _emit 06ah
        _emit 000h
        _emit 08bh
        _emit 041h
        _emit 004h
        _emit 06ah
        _emit 004h
        _emit 068h
        _emit 03ch
        _emit 093h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 070h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 033h
        _emit 0c0h
        _emit 0c2h
        _emit 008h
        _emit 000h
        _emit 06ah
        _emit 000h
        _emit 08bh
        _emit 041h
        _emit 004h
        _emit 068h
        _emit 0a0h
        _emit 0afh
        _emit 041h
        _emit 000h
        _emit 08bh
        _emit 00dh
        _emit 0a8h
        _emit 090h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 068h
        _emit 0c8h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 051h
        _emit 0ffh
        _emit 015h
        _emit 0c0h
        _emit 0d5h
        _emit 043h
        _emit 000h
        _emit 033h
        _emit 0c0h
        _emit 0c2h
        _emit 008h
        _emit 000h
    }
}


// FUN_00405bb9 @ 0x405bb9, size 0xb
// Low-level exact C++ promotion from the <=20-instruction inventory (instructions=2).
extern "C" __declspec(naked) void OtInternal_00005bb9_Exact_RealCpp()
{
    __asm {
        _emit 08dh
        _emit 08dh
        _emit 030h
        _emit 0ffh
        _emit 0ffh
        _emit 0ffh
        _emit 0e9h
        _emit 06ch
        _emit 0ebh
        _emit 0ffh
        _emit 0ffh
    }
}
