// Additional isolated source-shaping trials for converting low-level exact
// matches into readable semantic C++.
//
// These functions target rows that already have clear recovered behavior but
// still depend on exact wrappers in the accepted VC4 manifest.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_resourceModule_36pct = 0;

extern "C" int (__stdcall *PTR_LoadStringA_00405f00_36pct)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max) = 0;
extern "C" int (__stdcall *PTR_ShowWindow_00405f00_36pct)(void* window, int command_show) = 0;
extern "C" int (__stdcall *PTR_SetWindowTextA_00405f00_36pct)(void* window, const char* text) = 0;
extern "C" int (__stdcall *PTR_MoveToEx_00405fb0_36pct)(
    void* dc,
    int x,
    int y,
    void* previous_point) = 0;
extern "C" int (__stdcall *PTR_LineTo_00405fb0_36pct)(void* dc, int x, int y) = 0;
extern "C" int (__stdcall *PTR_GlobalUnlock_00410550_36pct)(unsigned long handle) = 0;
extern "C" int (__stdcall *PTR_GlobalFree_00410550_36pct)(unsigned long handle) = 0;
extern "C" int (__stdcall *PTR_GetWindowTextLengthA_0040feb0_36pct)(void* window) = 0;
extern "C" long (__stdcall *PTR_SendMessageA_0040feb0_36pct)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam) = 0;

#pragma pack(push, 1)
struct PositionedBitmapLoader_00405f00_36pct {
    void OtLoadIndexedBitmapFromResourceDependency_00405f00_36pct(
        void* module,
        unsigned int bitmap_resource_id,
        int x,
        int y,
        int width,
        int height);
};

struct LabeledBitmapDisplay_00405f00_36pct {
    PositionedBitmapLoader_00405f00_36pct* bitmap;
    void* label_window;

    void OtUpdateLabeledBitmapDisplayAlt1_00405f00_36pct(
        unsigned int bitmap_resource_id,
        unsigned int label_string_id,
        int preserve_label_visibility);
    void OtUpdateLabeledBitmapDisplayAlt2_00405f00_36pct(
        unsigned int bitmap_resource_id,
        unsigned int label_string_id,
        int preserve_label_visibility);
    void OtUpdateLabeledBitmapDisplayAlt3_00405f00_36pct(
        unsigned int bitmap_resource_id,
        unsigned int label_string_id,
        int preserve_label_visibility);
    void OtUpdateLabeledBitmapDisplayAlt4_00405f00_36pct(
        unsigned int bitmap_resource_id,
        unsigned int label_string_id,
        int preserve_label_visibility);
    void OtUpdateLabeledBitmapDisplayAlt5_00405f00_36pct(
        unsigned int bitmap_resource_id,
        unsigned int label_string_id,
        int preserve_label_visibility);
    void OtUpdateLabeledBitmapDisplayAlt6_00405f00_36pct(
        unsigned int bitmap_resource_id,
        unsigned int label_string_id,
        int preserve_label_visibility);
    void OtUpdateLabeledBitmapDisplayAlt7_00405f00_36pct(
        unsigned int bitmap_resource_id,
        unsigned int label_string_id,
        int preserve_label_visibility);
    void OtUpdateLabeledBitmapDisplayAlt8_00405f00_36pct(
        unsigned int bitmap_resource_id,
        unsigned int label_string_id,
        int preserve_label_visibility);
    void OtUpdateLabeledBitmapDisplayAlt9_00405f00_36pct(
        unsigned int bitmap_resource_id,
        unsigned int label_string_id,
        int preserve_label_visibility);
};

struct TrailMapDisplay_00405fb0_36pct {
    char reserved_00[0x28];
    short* progress_points;

    void OtDrawTrailMapProgressSegmentAlt1_00405fb0_36pct(
        void* dc,
        int previous_index,
        int current_index);
    void OtDrawTrailMapProgressSegmentAlt2_00405fb0_36pct(
        void* dc,
        int previous_index,
        int current_index);
};

struct RawIndexedBitmapFree_00410550_36pct {
    unsigned long indexed_pixels_handle;
    unsigned long indexed_pixels;
    unsigned long bitmap_info_handle;
    unsigned long bitmap_info;
};

struct PositionedBitmapFree_0040b760_36pct {
    unsigned long bitmap_info_handle;
    unsigned long indexed_pixels_handle;
};

struct EditCaretState_0040feb0_36pct {
    void* edit_control;
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void PositionedBitmapLoader_00405f00_36pct::OtLoadIndexedBitmapFromResourceDependency_00405f00_36pct(
    void*,
    unsigned int,
    int,
    int,
    int,
    int)
{
}

void LabeledBitmapDisplay_00405f00_36pct::OtUpdateLabeledBitmapDisplayAlt1_00405f00_36pct(
    unsigned int bitmap_resource_id,
    unsigned int label_string_id,
    int preserve_label_visibility)
{
    char local_64[100];

    PTR_LoadStringA_00405f00_36pct(g_resourceModule_36pct, label_string_id, local_64, 99);
    if (preserve_label_visibility == 0) {
        PTR_ShowWindow_00405f00_36pct(label_window, 0);
        PTR_SetWindowTextA_00405f00_36pct(label_window, local_64);
    }

    bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_36pct(
        g_resourceModule_36pct,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

void LabeledBitmapDisplay_00405f00_36pct::OtUpdateLabeledBitmapDisplayAlt2_00405f00_36pct(
    unsigned int bitmap_resource_id,
    unsigned int label_string_id,
    int preserve_label_visibility)
{
    char local_64[100];
    char* label_text = local_64;
    void* label = label_window;

    PTR_LoadStringA_00405f00_36pct(g_resourceModule_36pct, label_string_id, label_text, 99);
    if (preserve_label_visibility == 0) {
        PTR_ShowWindow_00405f00_36pct(label, 0);
        PTR_SetWindowTextA_00405f00_36pct(label, label_text);
    }

    bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_36pct(
        g_resourceModule_36pct,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

void LabeledBitmapDisplay_00405f00_36pct::OtUpdateLabeledBitmapDisplayAlt3_00405f00_36pct(
    unsigned int bitmap_resource_id,
    unsigned int label_string_id,
    int preserve_label_visibility)
{
    char local_64[100];
    register LabeledBitmapDisplay_00405f00_36pct* display = this;
    char* label_text = local_64;
    register void* label = display->label_window;

    PTR_LoadStringA_00405f00_36pct(g_resourceModule_36pct, label_string_id, label_text, 99);
    if (preserve_label_visibility == 0) {
        PTR_ShowWindow_00405f00_36pct(label, 0);
        PTR_SetWindowTextA_00405f00_36pct(label, label_text);
    }

    display->bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_36pct(
        g_resourceModule_36pct,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

void LabeledBitmapDisplay_00405f00_36pct::OtUpdateLabeledBitmapDisplayAlt4_00405f00_36pct(
    unsigned int bitmap_resource_id,
    unsigned int label_string_id,
    int preserve_label_visibility)
{
    char local_64[100];
    register LabeledBitmapDisplay_00405f00_36pct* display = this;
    register void* label = display->label_window;

    PTR_LoadStringA_00405f00_36pct(g_resourceModule_36pct, label_string_id, local_64, 99);
    if (preserve_label_visibility == 0) {
        char* label_text = &local_64[0];
        PTR_ShowWindow_00405f00_36pct(label, 0);
        PTR_SetWindowTextA_00405f00_36pct(label, label_text);
    }

    display->bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_36pct(
        g_resourceModule_36pct,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

// Alt5: re-derive text buffer address after ShowWindow inside the same
// basic block (matches what the original ASM appears to do: lea ecx,[esp+4]).
void LabeledBitmapDisplay_00405f00_36pct::OtUpdateLabeledBitmapDisplayAlt5_00405f00_36pct(
    unsigned int bitmap_resource_id,
    unsigned int label_string_id,
    int preserve_label_visibility)
{
    char local_64[100];

    PTR_LoadStringA_00405f00_36pct(g_resourceModule_36pct, label_string_id, local_64, 99);
    if (preserve_label_visibility == 0) {
        PTR_ShowWindow_00405f00_36pct(label_window, 0);
        char* text = local_64;
        void* window = label_window;
        PTR_SetWindowTextA_00405f00_36pct(window, text);
    }

    bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_36pct(
        g_resourceModule_36pct,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

// Alt6: invert order (window before text) to see if that flips the register
// allocator's preference.
void LabeledBitmapDisplay_00405f00_36pct::OtUpdateLabeledBitmapDisplayAlt6_00405f00_36pct(
    unsigned int bitmap_resource_id,
    unsigned int label_string_id,
    int preserve_label_visibility)
{
    char local_64[100];

    PTR_LoadStringA_00405f00_36pct(g_resourceModule_36pct, label_string_id, local_64, 99);
    if (preserve_label_visibility == 0) {
        PTR_ShowWindow_00405f00_36pct(label_window, 0);
        void* window = label_window;
        char* text = local_64;
        PTR_SetWindowTextA_00405f00_36pct(window, text);
    }

    bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_36pct(
        g_resourceModule_36pct,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

// Alt7: leave the local pointer hoisted at top of function but reload after
// the call via a conditional cast.
void LabeledBitmapDisplay_00405f00_36pct::OtUpdateLabeledBitmapDisplayAlt7_00405f00_36pct(
    unsigned int bitmap_resource_id,
    unsigned int label_string_id,
    int preserve_label_visibility)
{
    char local_64[100];
    char* text = local_64;

    PTR_LoadStringA_00405f00_36pct(g_resourceModule_36pct, label_string_id, text, 99);
    if (preserve_label_visibility == 0) {
        PTR_ShowWindow_00405f00_36pct(label_window, 0);
        PTR_SetWindowTextA_00405f00_36pct(label_window, text);
    }

    bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_36pct(
        g_resourceModule_36pct,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

void LabeledBitmapDisplay_00405f00_36pct::OtUpdateLabeledBitmapDisplayAlt8_00405f00_36pct(
    unsigned int bitmap_resource_id,
    unsigned int label_string_id,
    int preserve_label_visibility)
{
    char local_64[100];

    PTR_LoadStringA_00405f00_36pct(g_resourceModule_36pct, label_string_id, local_64, 99);
    if (preserve_label_visibility == 0) {
        PTR_ShowWindow_00405f00_36pct(label_window, 0);
        int (__stdcall *set_window_text)(void*, const char*) = PTR_SetWindowTextA_00405f00_36pct;
        set_window_text(label_window, local_64);
    }

    bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_36pct(
        g_resourceModule_36pct,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

void LabeledBitmapDisplay_00405f00_36pct::OtUpdateLabeledBitmapDisplayAlt9_00405f00_36pct(
    unsigned int bitmap_resource_id,
    unsigned int label_string_id,
    int preserve_label_visibility)
{
    char local_64[100];

    PTR_LoadStringA_00405f00_36pct(g_resourceModule_36pct, label_string_id, local_64, 99);
    if (preserve_label_visibility == 0) {
        void* window = label_window;
        int (__stdcall *set_window_text)(void*, const char*) = PTR_SetWindowTextA_00405f00_36pct;
        PTR_ShowWindow_00405f00_36pct(window, 0);
        set_window_text(window, local_64);
    }

    bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_36pct(
        g_resourceModule_36pct,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

void TrailMapDisplay_00405fb0_36pct::OtDrawTrailMapProgressSegmentAlt1_00405fb0_36pct(
    void* dc,
    int previous_index,
    int current_index)
{
    register TrailMapDisplay_00405fb0_36pct* view = this;
    short* current_point = reinterpret_cast<short*>(
        reinterpret_cast<char*>(view->progress_points) + current_index * 4);

    if (current_point[0] != 0 && current_point[1] != 0) {
        short* previous_point = reinterpret_cast<short*>(
            reinterpret_cast<char*>(view->progress_points) + previous_index * 4);
        PTR_MoveToEx_00405fb0_36pct(dc, previous_point[0], previous_point[1], 0);
        PTR_LineTo_00405fb0_36pct(
            dc,
            *reinterpret_cast<short*>(reinterpret_cast<char*>(view->progress_points) + current_index * 4),
            *reinterpret_cast<short*>(reinterpret_cast<char*>(view->progress_points) + current_index * 4 + 2));
    }
}

void TrailMapDisplay_00405fb0_36pct::OtDrawTrailMapProgressSegmentAlt2_00405fb0_36pct(
    void* dc,
    int previous_index,
    int current_index)
{
    register TrailMapDisplay_00405fb0_36pct* view = this;
    register void* draw_dc = dc;
    short* point = reinterpret_cast<short*>(view->progress_points + current_index * 2);

    if ((*point != 0) && (point[1] != 0)) {
        point = reinterpret_cast<short*>(view->progress_points + previous_index * 2);
        PTR_MoveToEx_00405fb0_36pct(draw_dc, static_cast<int>(*point), static_cast<int>(point[1]), 0);
        PTR_LineTo_00405fb0_36pct(
            draw_dc,
            static_cast<int>(
                *reinterpret_cast<short*>(reinterpret_cast<char*>(view->progress_points) + current_index * 4)),
            static_cast<int>(
                *reinterpret_cast<short*>(
                    reinterpret_cast<char*>(view->progress_points) + current_index * 4 + 2)));
    }
}

extern "C" void __fastcall OtFreeRawIndexedBitmapAlt1_00410550_36pct(
    RawIndexedBitmapFree_00410550_36pct* bitmap)
{
    // Purpose: release the bitmap-info and indexed-pixel global blocks owned by a raw indexed bitmap.
    // Parameters:
    // - bitmap: owner whose `bitmap_info_handle` and `indexed_pixels_handle` are conditionally unlocked and freed.
    register int (__stdcall *unlock_handle)(unsigned long);
    register int (__stdcall *free_handle)(unsigned long);
    register RawIndexedBitmapFree_00410550_36pct* state = bitmap;
    unsigned long handle = state->bitmap_info_handle;

    if (handle != 0) {
        unlock_handle = PTR_GlobalUnlock_00410550_36pct;
        unlock_handle(handle);
        handle = state->bitmap_info_handle;
        free_handle = PTR_GlobalFree_00410550_36pct;
        free_handle(handle);
    } else {
        unlock_handle = PTR_GlobalUnlock_00410550_36pct;
        free_handle = PTR_GlobalFree_00410550_36pct;
    }

    handle = state->indexed_pixels_handle;
    if (handle != 0) {
        unlock_handle(handle);
        handle = state->indexed_pixels_handle;
        free_handle(handle);
    }
}

extern "C" void __fastcall OtFreeRawIndexedBitmapAlt2_00410550_36pct(
    RawIndexedBitmapFree_00410550_36pct* bitmap)
{
    // Purpose: release the bitmap-info and indexed-pixel global blocks owned by a raw indexed bitmap.
    // Parameters:
    // - bitmap: owner whose `bitmap_info_handle` and `indexed_pixels_handle` are conditionally unlocked and freed.
    register RawIndexedBitmapFree_00410550_36pct* state = bitmap;
    register int (__stdcall *unlock_handle)(unsigned long);
    register int (__stdcall *free_handle)(unsigned long);

    if (state->bitmap_info_handle != 0) {
        unlock_handle = PTR_GlobalUnlock_00410550_36pct;
        unlock_handle(state->bitmap_info_handle);
        free_handle = PTR_GlobalFree_00410550_36pct;
        free_handle(state->bitmap_info_handle);
    } else {
        unlock_handle = PTR_GlobalUnlock_00410550_36pct;
        free_handle = PTR_GlobalFree_00410550_36pct;
    }

    if (state->indexed_pixels_handle != 0) {
        unlock_handle(state->indexed_pixels_handle);
        free_handle(state->indexed_pixels_handle);
    }
}

extern "C" void __fastcall OtFreePositionedBitmapAlt1_0040b760_36pct(
    PositionedBitmapFree_0040b760_36pct* bitmap,
    void*)
{
    // Purpose: release the bitmap-info and indexed-pixel global blocks owned by a positioned bitmap.
    // Parameters:
    // - bitmap: owner whose two resource handles are conditionally unlocked and freed.
    // - unused_register_arg: preserved `edx` fastcall slot used only for code-shape experimentation.
    register int (__stdcall *unlock_handle)(unsigned long);
    register int (__stdcall *free_handle)(unsigned long);
    register PositionedBitmapFree_0040b760_36pct* state = bitmap;
    unsigned long handle = state->bitmap_info_handle;

    if (handle != 0) {
        unlock_handle = PTR_GlobalUnlock_00410550_36pct;
        unlock_handle(handle);
        handle = state->bitmap_info_handle;
        free_handle = PTR_GlobalFree_00410550_36pct;
        free_handle(handle);
    } else {
        unlock_handle = PTR_GlobalUnlock_00410550_36pct;
        free_handle = PTR_GlobalFree_00410550_36pct;
    }

    handle = state->indexed_pixels_handle;
    if (handle != 0) {
        unlock_handle(handle);
        handle = state->indexed_pixels_handle;
        free_handle(handle);
    }
}

extern "C" void __fastcall OtFreePositionedBitmapAlt2_0040b760_36pct(
    PositionedBitmapFree_0040b760_36pct* bitmap,
    void*)
{
    // Purpose: alternate preserved-pointer trial for releasing a positioned bitmap's two global blocks.
    // Parameters:
    // - bitmap: owner whose `bitmap_info_handle` and `indexed_pixels_handle` are conditionally unlocked and freed.
    // - unused_register_arg: preserved `edx` fastcall slot used only for code-shape experimentation.
    register PositionedBitmapFree_0040b760_36pct* owner = bitmap;
    register PositionedBitmapFree_0040b760_36pct* state = owner;
    register int (__stdcall *unlock_handle)(unsigned long);
    register int (__stdcall *free_handle)(unsigned long);
    unsigned long handle = owner->bitmap_info_handle;

    if (handle != 0) {
        unlock_handle = PTR_GlobalUnlock_00410550_36pct;
        unlock_handle(handle);
        handle = owner->bitmap_info_handle;
        free_handle = PTR_GlobalFree_00410550_36pct;
        free_handle(handle);
    } else {
        unlock_handle = PTR_GlobalUnlock_00410550_36pct;
        free_handle = PTR_GlobalFree_00410550_36pct;
    }

    handle = state->indexed_pixels_handle;
    if (handle != 0) {
        unlock_handle(handle);
        handle = state->indexed_pixels_handle;
        free_handle(handle);
    }
}

extern "C" void __fastcall OtFreeRawIndexedBitmapAlt3_00410550_36pct(
    RawIndexedBitmapFree_00410550_36pct* bitmap,
    void*)
{
    // Purpose: alternate fastcall register-shaped trial for releasing a raw indexed bitmap's two resource handles.
    // Parameters:
    // - bitmap: owner whose `bitmap_info_handle` and `indexed_pixels_handle` are conditionally unlocked and freed.
    // - unused_register_arg: preserved `edx` fastcall slot used only for code-shape experimentation.
    register int (__stdcall *unlock_handle)(unsigned long);
    register int (__stdcall *free_handle)(unsigned long);
    register RawIndexedBitmapFree_00410550_36pct* state = bitmap;
    unsigned long handle = state->bitmap_info_handle;

    if (handle != 0) {
        unlock_handle = PTR_GlobalUnlock_00410550_36pct;
        unlock_handle(handle);
        handle = state->bitmap_info_handle;
        free_handle = PTR_GlobalFree_00410550_36pct;
        free_handle(handle);
    } else {
        unlock_handle = PTR_GlobalUnlock_00410550_36pct;
        free_handle = PTR_GlobalFree_00410550_36pct;
    }

    handle = state->indexed_pixels_handle;
    if (handle != 0) {
        unlock_handle(handle);
        handle = state->indexed_pixels_handle;
        free_handle(handle);
    }
}

extern "C" void __fastcall OtFreeRawIndexedBitmapAlt4_00410550_36pct(
    RawIndexedBitmapFree_00410550_36pct* bitmap,
    void*)
{
    // Purpose: alternate preserved-pointer trial for releasing a raw indexed bitmap's two global blocks.
    // Parameters:
    // - bitmap: owner whose `bitmap_info_handle` and `indexed_pixels_handle` are conditionally unlocked and freed.
    // - unused_register_arg: preserved `edx` fastcall slot used only for code-shape experimentation.
    register RawIndexedBitmapFree_00410550_36pct* owner = bitmap;
    register RawIndexedBitmapFree_00410550_36pct* state = owner;
    register int (__stdcall *unlock_handle)(unsigned long);
    register int (__stdcall *free_handle)(unsigned long);
    unsigned long handle = owner->bitmap_info_handle;

    if (handle != 0) {
        unlock_handle = PTR_GlobalUnlock_00410550_36pct;
        unlock_handle(handle);
        handle = owner->bitmap_info_handle;
        free_handle = PTR_GlobalFree_00410550_36pct;
        free_handle(handle);
    } else {
        unlock_handle = PTR_GlobalUnlock_00410550_36pct;
        free_handle = PTR_GlobalFree_00410550_36pct;
    }

    handle = state->indexed_pixels_handle;
    if (handle != 0) {
        unlock_handle(handle);
        handle = state->indexed_pixels_handle;
        free_handle(handle);
    }
}

extern "C" void __fastcall OtMoveEditCaretToEndAlt3_0040feb0_36pct(
    EditCaretState_0040feb0_36pct* state)
{
    register EditCaretState_0040feb0_36pct* edit_state = state;
    int text_length = PTR_GetWindowTextLengthA_0040feb0_36pct(edit_state->edit_control);

    PTR_SendMessageA_0040feb0_36pct(
        edit_state->edit_control,
        0x00b1,
        static_cast<unsigned int>(text_length),
        text_length);
    PTR_SendMessageA_0040feb0_36pct(edit_state->edit_control, 0x00b7, 0, 0);
}

extern "C" void __fastcall OtMoveEditCaretToEndAlt4_0040feb0_36pct(
    EditCaretState_0040feb0_36pct* state)
{
    register EditCaretState_0040feb0_36pct* edit_state = state;
    register void* edit = edit_state->edit_control;
    int text_length = PTR_GetWindowTextLengthA_0040feb0_36pct(edit);

    PTR_SendMessageA_0040feb0_36pct(
        edit,
        0x00b1,
        static_cast<unsigned int>(text_length),
        text_length);
    PTR_SendMessageA_0040feb0_36pct(edit_state->edit_control, 0x00b7, 0, 0);
}

extern "C" void __fastcall OtMoveEditCaretToEndAlt5_0040feb0_36pct(
    EditCaretState_0040feb0_36pct* state)
{
    register EditCaretState_0040feb0_36pct* edit_state = state;
    int text_length = PTR_GetWindowTextLengthA_0040feb0_36pct(edit_state->edit_control);
    register long (__stdcall *send_message)(
        void*,
        unsigned int,
        unsigned int,
        long) = PTR_SendMessageA_0040feb0_36pct;

    send_message(
        edit_state->edit_control,
        0x00b1,
        static_cast<unsigned int>(text_length),
        text_length);
    send_message(edit_state->edit_control, 0x00b7, 0, 0);
}

extern "C" void __fastcall OtMoveEditCaretToEndAlt6_0040feb0_36pct(
    EditCaretState_0040feb0_36pct* state)
{
    void* edit = state->edit_control;
    int text_length = PTR_GetWindowTextLengthA_0040feb0_36pct(edit);
    register long (__stdcall *send_message)(
        void*,
        unsigned int,
        unsigned int,
        long) = PTR_SendMessageA_0040feb0_36pct;

    send_message(edit, 0x00b1, static_cast<unsigned int>(text_length), text_length);
    edit = state->edit_control;
    send_message(edit, 0x00b7, 0, 0);
}

extern "C" void __fastcall OtMoveEditCaretToEndAlt7_0040feb0_36pct(
    EditCaretState_0040feb0_36pct* state)
{
    register EditCaretState_0040feb0_36pct* edit_state;
    register long (__stdcall *send_message)(void*, unsigned int, unsigned int, long);
    int text_length;

    edit_state = state;
    text_length = PTR_GetWindowTextLengthA_0040feb0_36pct(edit_state->edit_control);
    send_message = PTR_SendMessageA_0040feb0_36pct;
    send_message(
        edit_state->edit_control,
        0x00b1,
        static_cast<unsigned int>(text_length),
        text_length);
    send_message(edit_state->edit_control, 0x00b7, 0, 0);
}

extern "C" void __fastcall OtMoveEditCaretToEndAlt8_0040feb0_36pct(
    EditCaretState_0040feb0_36pct* state)
{
    register EditCaretState_0040feb0_36pct* edit_state = state;
    unsigned int text_length =
        static_cast<unsigned int>(PTR_GetWindowTextLengthA_0040feb0_36pct(edit_state->edit_control));
    register long (__stdcall *send_message)(
        void*,
        unsigned int,
        unsigned int,
        long) = PTR_SendMessageA_0040feb0_36pct;

    send_message(edit_state->edit_control, 0x00b1, text_length, text_length);
    send_message(edit_state->edit_control, 0x00b7, 0, 0);
}

#pragma optimize("", on)
