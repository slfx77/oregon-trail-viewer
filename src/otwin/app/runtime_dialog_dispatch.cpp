// Product implementation of the shared message-dialog callback @ 0x00401570.
//
// The callback is still a byte-match WIP, but every path below has real C++
// behavior: Win32 calls are direct imports, bitmap resources are owned, and the
// launcher/callback state is shared with the product launcher.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
#endif

typedef void* OtHandle_00401570;

extern "C" __declspec(dllimport) OtHandle_00401570 __stdcall BeginPaint(
    OtHandle_00401570 window,
    void* paint);
extern "C" __declspec(dllimport) int __stdcall EndPaint(
    OtHandle_00401570 window,
    const void* paint);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(
    OtHandle_00401570 window,
    void* rect);
extern "C" __declspec(dllimport) int __stdcall GetWindowRect(
    OtHandle_00401570 window,
    void* rect);
extern "C" __declspec(dllimport) OtHandle_00401570 __stdcall GetParent(
    OtHandle_00401570 window);
extern "C" __declspec(dllimport) int __stdcall ClientToScreen(
    OtHandle_00401570 window,
    void* point);
extern "C" __declspec(dllimport) int __stdcall ScreenToClient(
    OtHandle_00401570 window,
    void* point);
extern "C" __declspec(dllimport) OtHandle_00401570 __stdcall GetDC(
    OtHandle_00401570 window);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(
    OtHandle_00401570 window,
    OtHandle_00401570 dc);
extern "C" __declspec(dllimport) long __stdcall GetWindowLongA(
    OtHandle_00401570 window,
    int index);
extern "C" __declspec(dllimport) long __stdcall SetWindowLongA(
    OtHandle_00401570 window,
    int index,
    long value);
extern "C" __declspec(dllimport) int __stdcall GetUpdateRect(
    OtHandle_00401570 window,
    void* rect,
    int erase);
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(
    OtHandle_00401570 window,
    OtHandle_00401570 insert_after,
    int x,
    int y,
    int width,
    int height,
    unsigned int flags);
extern "C" __declspec(dllimport) OtHandle_00401570 __stdcall GetDlgItem(
    OtHandle_00401570 dialog,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall IsWindow(
    OtHandle_00401570 window);
extern "C" __declspec(dllimport) OtHandle_00401570 __stdcall SetFocus(
    OtHandle_00401570 window);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(
    OtHandle_00401570 window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    OtHandle_00401570 window,
    const char* text);
extern "C" __declspec(dllimport) unsigned long __stdcall GetDialogBaseUnits();
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    OtHandle_00401570 window,
    const char* text,
    const char* caption,
    unsigned int type);
extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(int exit_code);
extern "C" __declspec(dllimport) int __stdcall EndDialog(
    OtHandle_00401570 dialog,
    int result);

extern "C" __declspec(dllimport) OtHandle_00401570 __stdcall SelectPalette(
    OtHandle_00401570 dc,
    OtHandle_00401570 palette,
    int force_background);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(
    OtHandle_00401570 dc);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(
    OtHandle_00401570 dc,
    int mode);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(
    OtHandle_00401570 dc,
    unsigned long color);
extern "C" __declspec(dllimport) int __stdcall DrawTextA(
    OtHandle_00401570 dc,
    const char* text,
    int text_length,
    void* rect,
    unsigned int format);
extern "C" __declspec(dllimport) int __stdcall GetTextMetricsA(
    OtHandle_00401570 dc,
    void* metrics);
extern "C" __declspec(dllimport) OtHandle_00401570 __stdcall SelectObject(
    OtHandle_00401570 dc,
    OtHandle_00401570 object);
extern "C" __declspec(dllimport) int __stdcall FillRect(
    OtHandle_00401570 dc,
    const void* rect,
    OtHandle_00401570 brush);

extern "C" __declspec(dllimport) OtHandle_00401570 __stdcall FindResourceA(
    OtHandle_00401570 module,
    const void* resource_name,
    const void* resource_type);
extern "C" __declspec(dllimport) OtHandle_00401570 __stdcall LoadResource(
    OtHandle_00401570 module,
    OtHandle_00401570 resource_info);
extern "C" __declspec(dllimport) void* __stdcall LockResource(
    OtHandle_00401570 resource);
extern "C" __declspec(dllimport) unsigned long __stdcall SizeofResource(
    OtHandle_00401570 module,
    OtHandle_00401570 resource_info);
extern "C" __declspec(dllimport) int __stdcall FreeResource(
    OtHandle_00401570 resource);
extern "C" __declspec(dllimport) OtHandle_00401570 __stdcall GlobalAlloc(
    unsigned int flags,
    unsigned long bytes);
extern "C" __declspec(dllimport) void* __stdcall GlobalLock(
    OtHandle_00401570 memory);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(
    OtHandle_00401570 memory);
extern "C" __declspec(dllimport) OtHandle_00401570 __stdcall GlobalFree(
    OtHandle_00401570 memory);

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "user32.lib")

extern "C" void* __cdecl memcpy(
    void* destination,
    const void* source,
    unsigned int bytes);
#pragma intrinsic(memcpy)

extern void* __cdecl operator new(unsigned int bytes);
extern void __cdecl operator delete(void* block);

extern "C" void* g_appInstance;
extern "C" void* g_gamePalette;
extern "C" void* g_optionMenuFont_004390d4_00405320;
extern "C" int g_sharedMessageDialogResult;
extern "C" void* g_sharedMessageDialogCaption;
extern "C" void* g_sharedMessageDialogText;
extern "C" int g_sharedMessageDialogUseAlternateTemplate;

// Canonical owner for the palette-derived dialog background brush at the
// original DAT_004390c0 slot. Palette initialization will supply its writer.
extern "C" void* g_sharedDialogBackgroundBrush_004390c0 = 0;

#pragma code_seg(".otsem")
extern "C" __declspec(allocate(".otsem"))
const char g_runtimeDialogAllocMessage_00401570[] =
    "Can't allocate local memory";
extern "C" __declspec(allocate(".otsem"))
const char g_runtimeDialogAllocCaption_00401570[] = "OTMsgInfo";

#pragma pack(push, 1)
struct OtRect_00401570 {
    int left;
    int top;
    int right;
    int bottom;
};

struct OtPoint_00401570 {
    int x;
    int y;
};

struct OtPaintStruct_00401570 {
    char bytes[0x40];
};

struct OtTextMetricA_00401570 {
    int height;
    char bytes[0x34];
};

struct OtBitmapInfoHeader_00401570 {
    unsigned long size;
    int width;
    int height;
    unsigned short planes;
    unsigned short bit_count;
    unsigned long compression;
    unsigned long image_size;
    int x_pixels_per_meter;
    int y_pixels_per_meter;
    unsigned long colors_used;
    unsigned long colors_important;
};

// This name intentionally matches the product blit implementation's owning
// type, allowing a normal C++ member call without a linker alias or wrapper.
struct PositionedBitmap_0040b7b0_Semantic {
    OtHandle_00401570 bitmap_info_handle;
    OtHandle_00401570 indexed_pixels_handle;
    OtBitmapInfoHeader_00401570* bitmap_info;
    unsigned char* indexed_pixels;
    short x;
    short y;
    short width;
    short height;
    int x_mirror;
    int y_mirror;
    int right;
    int bottom;

    int OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        OtHandle_00401570 dc,
        int source_x,
        int source_y);
};

struct PositionedBitmapDescriptorState_00401570 {
    OtHandle_00401570 bitmap_info_handle;
    OtHandle_00401570 indexed_pixels_handle;
    OtBitmapInfoHeader_00401570* bitmap_info;
    unsigned char* indexed_pixels;
    short x;
    short y;
    short width;
    short height;
    int x_mirror;
    int y_mirror;
    int right;
    int bottom;

    int LoadIndexedBitmap(
        OtHandle_00401570 module,
        unsigned short bitmap_resource_id,
        short x_value,
        short y_value,
        short width_value,
        short height_value);
    int LoadDescriptor(
        OtHandle_00401570 module,
        unsigned short descriptor_id);
};

struct RuntimeDialogBitmapState_00401570 {
    PositionedBitmapDescriptorState_00401570 ok_default;
    PositionedBitmapDescriptorState_00401570 ok_pressed;
    PositionedBitmapDescriptorState_00401570 yes_default;
    PositionedBitmapDescriptorState_00401570 yes_pressed;
    PositionedBitmapDescriptorState_00401570 no_default;
    PositionedBitmapDescriptorState_00401570 no_pressed;
};

struct PositionedBitmapDescriptorResource_00401570 {
    short x;
    short y;
    short width;
    short height;
    short bitmap_resource_id;
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma code_seg(".otsem")

static __inline void OtInitRuntimeDialogBitmap_00401570(
    PositionedBitmapDescriptorState_00401570* bitmap)
{
    bitmap->bitmap_info_handle = 0;
    bitmap->indexed_pixels_handle = 0;
    bitmap->indexed_pixels = 0;
    bitmap->bitmap_info = 0;
}

static __inline void OtFreeRuntimeDialogBitmap_00401570(
    PositionedBitmapDescriptorState_00401570* bitmap)
{
    if (bitmap->bitmap_info_handle != 0) {
        GlobalUnlock(bitmap->bitmap_info_handle);
        GlobalFree(bitmap->bitmap_info_handle);
        bitmap->bitmap_info_handle = 0;
        bitmap->bitmap_info = 0;
    }

    if (bitmap->indexed_pixels_handle != 0) {
        GlobalUnlock(bitmap->indexed_pixels_handle);
        GlobalFree(bitmap->indexed_pixels_handle);
        bitmap->indexed_pixels_handle = 0;
        bitmap->indexed_pixels = 0;
    }
}

static __inline void OtInitRuntimeDialogBitmapState_00401570(
    RuntimeDialogBitmapState_00401570* state)
{
    OtInitRuntimeDialogBitmap_00401570(&state->ok_default);
    OtInitRuntimeDialogBitmap_00401570(&state->ok_pressed);
    OtInitRuntimeDialogBitmap_00401570(&state->yes_default);
    OtInitRuntimeDialogBitmap_00401570(&state->yes_pressed);
    OtInitRuntimeDialogBitmap_00401570(&state->no_default);
    OtInitRuntimeDialogBitmap_00401570(&state->no_pressed);
}

static __inline void OtFreeRuntimeDialogBitmapState_00401570(
    RuntimeDialogBitmapState_00401570* state)
{
    OtFreeRuntimeDialogBitmap_00401570(&state->no_pressed);
    OtFreeRuntimeDialogBitmap_00401570(&state->no_default);
    OtFreeRuntimeDialogBitmap_00401570(&state->yes_pressed);
    OtFreeRuntimeDialogBitmap_00401570(&state->yes_default);
    OtFreeRuntimeDialogBitmap_00401570(&state->ok_pressed);
    OtFreeRuntimeDialogBitmap_00401570(&state->ok_default);
}

int PositionedBitmapDescriptorState_00401570::LoadIndexedBitmap(
    OtHandle_00401570 module,
    unsigned short bitmap_resource_id,
    short x_value,
    short y_value,
    short width_value,
    short height_value)
{
    OtHandle_00401570 resource_info;
    OtHandle_00401570 resource_handle;
    const void* resource_bytes;
    unsigned long resource_size;
    OtHandle_00401570 owned_pixels_handle;
    void* owned_pixels;
    short palette_index;
    unsigned short* palette_cursor;

    if (width_value != 0 && height_value != 0) {
        x = x_value;
        y = y_value;
        width = width_value;
        height = height_value;
        x_mirror = x_value;
        y_mirror = y_value;
        right = x_value + width_value;
        bottom = y_value + height_value;
    }

    if (bitmap_info_handle != 0) {
        GlobalUnlock(bitmap_info_handle);
        GlobalFree(bitmap_info_handle);
        bitmap_info_handle = 0;
        bitmap_info = 0;
    }
    if (indexed_pixels_handle != 0) {
        GlobalUnlock(indexed_pixels_handle);
        GlobalFree(indexed_pixels_handle);
        indexed_pixels_handle = 0;
        indexed_pixels = 0;
    }

    bitmap_info_handle = GlobalAlloc(0, 0x228);
    if (bitmap_info_handle == 0) {
        return 0;
    }

    bitmap_info =
        (OtBitmapInfoHeader_00401570*)GlobalLock(bitmap_info_handle);
    if (bitmap_info == 0) {
        GlobalFree(bitmap_info_handle);
        bitmap_info_handle = 0;
        return 0;
    }

    bitmap_info->size = 0x28;
    bitmap_info->width = width;
    bitmap_info->height = height;
    bitmap_info->planes = 1;
    bitmap_info->bit_count = 8;
    bitmap_info->compression = 0;
    bitmap_info->image_size = 0;
    bitmap_info->x_pixels_per_meter = 0;
    bitmap_info->y_pixels_per_meter = 0;
    bitmap_info->colors_used = 0;
    bitmap_info->colors_important = 0;

    palette_index = 0;
    palette_cursor =
        (unsigned short*)((char*)bitmap_info + bitmap_info->size);
    do {
        *palette_cursor = (unsigned short)palette_index;
        ++palette_cursor;
        ++palette_index;
    } while (palette_index < 0x100);

    if (bitmap_resource_id == 0) {
        return 0;
    }

    resource_info = FindResourceA(
        module,
        (const void*)(unsigned int)bitmap_resource_id,
        (const void*)0x000a);
    if (resource_info == 0) {
        return 0;
    }

    resource_handle = LoadResource(module, resource_info);
    if (resource_handle == 0) {
        return 0;
    }
    resource_bytes = LockResource(resource_handle);
    if (resource_bytes == 0) {
        FreeResource(resource_handle);
        return 0;
    }

    resource_size = SizeofResource(module, resource_info);
    owned_pixels_handle = GlobalAlloc(0, resource_size);
    if (owned_pixels_handle == 0) {
        FreeResource(resource_handle);
        return 0;
    }
    owned_pixels = GlobalLock(owned_pixels_handle);
    if (owned_pixels == 0) {
        GlobalFree(owned_pixels_handle);
        FreeResource(resource_handle);
        return 0;
    }

    memcpy(owned_pixels, resource_bytes, resource_size);
    FreeResource(resource_handle);
    indexed_pixels_handle = owned_pixels_handle;
    indexed_pixels = (unsigned char*)owned_pixels;
    return 1;
}

int PositionedBitmapDescriptorState_00401570::LoadDescriptor(
    OtHandle_00401570 module,
    unsigned short descriptor_id)
{
    OtHandle_00401570 resource_info;
    OtHandle_00401570 resource_handle;
    PositionedBitmapDescriptorResource_00401570* descriptor;

    if (descriptor_id == 0) {
        return 0;
    }

    resource_info = FindResourceA(
        module,
        (const void*)(unsigned int)descriptor_id,
        (const void*)0x07d2);
    if (resource_info == 0) {
        return 0;
    }
    resource_handle = LoadResource(module, resource_info);
    if (resource_handle == 0) {
        return 0;
    }
    descriptor = (PositionedBitmapDescriptorResource_00401570*)
        LockResource(resource_handle);
    if (descriptor == 0) {
        FreeResource(resource_handle);
        return 0;
    }

    x = descriptor->x;
    y = descriptor->y;
    width = descriptor->width;
    height = descriptor->height;
    x_mirror = descriptor->x;
    y_mirror = descriptor->y;
    right = descriptor->x + descriptor->width;
    bottom = descriptor->y + descriptor->height;

    if (descriptor->bitmap_resource_id > 0) {
        LoadIndexedBitmap(
            module,
            (unsigned short)descriptor->bitmap_resource_id,
            descriptor->x,
            descriptor->y,
            descriptor->width,
            descriptor->height);
    }

    FreeResource(resource_handle);
    return 1;
}

#pragma inline_depth(255)

static __inline void OtScaleDialogChild_00401570(
    OtHandle_00401570 dialog,
    int control_id,
    int dialog_unit_width,
    int dialog_unit_height)
{
    OtRect_00401570 rect;
    OtHandle_00401570 child;

    if (IsWindow(dialog) != 0) {
        child = GetDlgItem(dialog, control_id);
        if (IsWindow(child) != 0) {
            GetWindowRect(child, &rect);
            ScreenToClient(dialog, &rect.left);
            ScreenToClient(dialog, &rect.right);
            rect.left = (rect.left * 10) / dialog_unit_width;
            rect.right = (rect.right * 10) / dialog_unit_width;
            rect.top = (rect.top * 20) / dialog_unit_height;
            rect.bottom = (rect.bottom * 20) / dialog_unit_height;
            SetWindowPos(
                child,
                0,
                rect.left,
                rect.top,
                rect.right - rect.left,
                rect.bottom - rect.top,
                4);
        }
    }
}

static __inline void OtResizeControl_00401570(
    OtHandle_00401570 dialog,
    int control_id,
    int width,
    int height)
{
    OtHandle_00401570 control = GetDlgItem(dialog, control_id);
    if (control != 0) {
        SetWindowPos(control, 0, 0, 0, width, height, 6);
    }
}

static __inline void OtRuntimeDialogBlitButton_00401570(
    PositionedBitmapDescriptorState_00401570* bitmap,
    OtHandle_00401570 dc)
{
    ((PositionedBitmap_0040b7b0_Semantic*)bitmap)->
        OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);
}

static __inline long OtRuntimeDialogPaint_00401570(
    OtHandle_00401570 dialog)
{
    OtHandle_00401570 dc;
    OtPaintStruct_00401570 paint;
    OtRect_00401570 client_rect;

    dc = BeginPaint(dialog, &paint);
    GetClientRect(dialog, &client_rect);
    client_rect.left += 0x0c;
    client_rect.top += 0x0c;
    client_rect.right -= 0x0c;
    SetBkMode(dc, 1);
    SetTextColor(dc, 0);
    DrawTextA(
        dc,
        (const char*)g_sharedMessageDialogText,
        -1,
        &client_rect,
        g_sharedMessageDialogUseAlternateTemplate | 0x0110);
    EndPaint(dialog, &paint);
    return 1;
}

static __inline long OtRuntimeDialogErase_00401570(
    OtHandle_00401570 dialog,
    OtHandle_00401570 dc)
{
    OtRect_00401570 rect;

    SelectPalette(dc, g_gamePalette, 0);
    RealizePalette(dc);
    if (GetUpdateRect(dialog, &rect, 0) != 0) {
        FillRect(dc, &rect, g_sharedDialogBackgroundBrush_004390c0);
    }
    return 1;
}

static __inline long OtRuntimeDialogDrawButton_00401570(
    OtHandle_00401570 dialog,
    unsigned int control_id,
    long draw_item)
{
    RuntimeDialogBitmapState_00401570* state;
    OtHandle_00401570 dc;

    state = (RuntimeDialogBitmapState_00401570*)
        GetWindowLongA(dialog, 8);
    if (state == 0) {
        return 1;
    }

    dc = *(OtHandle_00401570*)(draw_item + 0x18);
    SelectPalette(dc, g_gamePalette, 0);

    if (*(int*)(draw_item + 0x0c) == 1) {
        if (control_id == 0x012c) {
            OtRuntimeDialogBlitButton_00401570(&state->ok_default, dc);
        } else if (control_id == 0x0134) {
            OtRuntimeDialogBlitButton_00401570(&state->yes_default, dc);
        } else if (control_id == 0x0135) {
            OtRuntimeDialogBlitButton_00401570(&state->no_default, dc);
        }
        return 1;
    }

    if (*(int*)(draw_item + 0x0c) != 2) {
        return 1;
    }

    if ((*(unsigned char*)(draw_item + 0x10) & 1) != 0) {
        if (control_id == 0x012c) {
            OtRuntimeDialogBlitButton_00401570(&state->ok_pressed, dc);
        } else if (control_id == 0x0134) {
            OtRuntimeDialogBlitButton_00401570(&state->yes_pressed, dc);
        } else if (control_id == 0x0135) {
            OtRuntimeDialogBlitButton_00401570(&state->no_pressed, dc);
        }
        return 1;
    }

    if (control_id == 0x012c) {
        OtRuntimeDialogBlitButton_00401570(&state->ok_default, dc);
    } else if (control_id == 0x0134) {
        OtRuntimeDialogBlitButton_00401570(&state->yes_default, dc);
    } else if (control_id == 0x0135) {
        OtRuntimeDialogBlitButton_00401570(&state->no_default, dc);
    }
    return 1;
}

static __inline long OtRuntimeDialogCommand_00401570(
    OtHandle_00401570 dialog,
    unsigned int command)
{
    switch (command & 0xffff) {
    case 0x012c:
        EndDialog(dialog, 0);
        g_sharedMessageDialogResult = 1;
        return 1;
    case 0x0134:
        EndDialog(dialog, 0);
        g_sharedMessageDialogResult = 6;
        return 1;
    case 0x0135:
        EndDialog(dialog, 0);
        g_sharedMessageDialogResult = 7;
        return 1;
    default:
        return 0;
    }
}

static __inline long OtRuntimeDialogColor_00401570(
    OtHandle_00401570 dc)
{
    SelectPalette(dc, g_gamePalette, 0);
    RealizePalette(dc);
    SetBkMode(dc, 1);
    SetTextColor(dc, 0);
    SelectObject(dc, g_optionMenuFont_004390d4_00405320);
    return (long)g_sharedDialogBackgroundBrush_004390c0;
}

extern "C" long __stdcall OtSharedMessageDialogProcDependency_00401570(
    OtHandle_00401570 dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam)
{
    RuntimeDialogBitmapState_00401570* state;

    switch (message) {
    case 0x0002:
        state = (RuntimeDialogBitmapState_00401570*)
            GetWindowLongA(dialog, 8);
        if (state != 0) {
            SetWindowLongA(dialog, 8, 0);
            OtFreeRuntimeDialogBitmapState_00401570(state);
            ::operator delete(state);
        }
        return 1;

    case 0x000f:
        return OtRuntimeDialogPaint_00401570(dialog);

    case 0x0014:
        return OtRuntimeDialogErase_00401570(
            dialog,
            (OtHandle_00401570)wparam);

    case 0x002b:
        return OtRuntimeDialogDrawButton_00401570(
            dialog,
            wparam,
            lparam);

    case 0x0110: {
        OtHandle_00401570 dc;
        OtHandle_00401570 control;
        unsigned long dialog_units;
        int dialog_unit_width;
        int dialog_unit_height;
        int text_height;
        RuntimeDialogBitmapState_00401570* init_state;
        OtRect_00401570 window_rect;
        OtRect_00401570 parent_rect;
        OtRect_00401570 client_rect;
        OtRect_00401570 draw_rect;
        OtRect_00401570 control_rect;
        OtPoint_00401570 center;
        OtTextMetricA_00401570 metrics;

        GetWindowRect(dialog, &window_rect);
        control = GetParent(dialog);
        GetClientRect(control, &parent_rect);
        center.x = parent_rect.left +
            (parent_rect.right - parent_rect.left) / 2;
        center.y = parent_rect.top +
            (parent_rect.bottom - parent_rect.top) / 2;
        ClientToScreen(control, &center);

        dc = GetDC(dialog);
        GetClientRect(dialog, &client_rect);
        draw_rect.left = 0x0c;
        draw_rect.top = 0x0c;
        draw_rect.right = client_rect.right - 0x0c;
        text_height = DrawTextA(
            dc,
            (const char*)g_sharedMessageDialogText,
            -1,
            &draw_rect,
            0x0411);
        GetTextMetricsA(dc, &metrics);
        g_sharedMessageDialogUseAlternateTemplate =
            (text_height <= metrics.height * 3);
        window_rect.bottom += text_height + 0x0c;
        ReleaseDC(dialog, dc);

        SetWindowPos(
            dialog,
            0,
            center.x + (window_rect.left - window_rect.right) / 2,
            center.y + (window_rect.top - window_rect.bottom) / 2,
            window_rect.right - window_rect.left,
            window_rect.bottom - window_rect.top,
            4);

        GetClientRect(dialog, &client_rect);
        SetWindowTextA(dialog, (const char*)g_sharedMessageDialogCaption);
        dialog_units = GetDialogBaseUnits();
        dialog_unit_width = (unsigned short)dialog_units;
        dialog_unit_height = (unsigned short)(GetDialogBaseUnits() >> 16);

        OtScaleDialogChild_00401570(
            dialog,
            0x012c,
            dialog_unit_width,
            dialog_unit_height);
        control = GetDlgItem(dialog, 0x012c);
        if (IsWindow(control) != 0) {
            GetClientRect(control, &control_rect);
            SetWindowPos(
                control,
                0,
                (client_rect.right - control_rect.right) / 2,
                client_rect.bottom - control_rect.bottom - 0x0c,
                0,
                0,
                1);
            SetFocus(GetDlgItem(dialog, 0x012c));
            SendMessageA(dialog, 0x0401, 0x012c, 0);
        }

        OtScaleDialogChild_00401570(
            dialog,
            0x0134,
            dialog_unit_width,
            dialog_unit_height);
        control = GetDlgItem(dialog, 0x0134);
        if (IsWindow(control) != 0) {
            GetClientRect(control, &control_rect);
            SetWindowPos(
                control,
                0,
                (client_rect.right / 2) -
                    ((control_rect.right +
                        ((control_rect.right >> 31) & 3)) >> 2) -
                    control_rect.right,
                client_rect.bottom - control_rect.bottom - 0x0c,
                0,
                0,
                1);
        }

        OtScaleDialogChild_00401570(
            dialog,
            0x0135,
            dialog_unit_width,
            dialog_unit_height);
        control = GetDlgItem(dialog, 0x0135);
        if (IsWindow(control) != 0) {
            GetClientRect(control, &control_rect);
            SetWindowPos(
                control,
                0,
                ((control_rect.right +
                    ((control_rect.right >> 31) & 3)) >> 2) +
                    client_rect.right / 2,
                client_rect.bottom - control_rect.bottom - 0x0c,
                0,
                0,
                1);
        }

        init_state = (RuntimeDialogBitmapState_00401570*)
            ::operator new(sizeof(RuntimeDialogBitmapState_00401570));
        if (init_state == 0) {
            MessageBoxA(
                GetParent(dialog),
                g_runtimeDialogAllocMessage_00401570,
                g_runtimeDialogAllocCaption_00401570,
                0);
            PostQuitMessage(0);
            return 0;
        }
        OtInitRuntimeDialogBitmapState_00401570(init_state);

        init_state->yes_default.LoadDescriptor(g_appInstance, 0x2849);
        init_state->yes_pressed.LoadDescriptor(g_appInstance, 0x284a);
        init_state->no_default.LoadDescriptor(g_appInstance, 0x284b);
        init_state->no_pressed.LoadDescriptor(g_appInstance, 0x284c);
        init_state->ok_default.LoadDescriptor(g_appInstance, 0x2826);
        init_state->ok_pressed.LoadDescriptor(g_appInstance, 0x2827);

        SetWindowLongA(dialog, 8, (long)init_state);
        OtResizeControl_00401570(
            dialog,
            0x012c,
            init_state->ok_default.width,
            init_state->ok_default.height);
        OtResizeControl_00401570(
            dialog,
            0x0135,
            init_state->no_default.width,
            init_state->no_default.height);
        OtResizeControl_00401570(
            dialog,
            0x0134,
            init_state->yes_default.width,
            init_state->yes_default.height);
        return 0;
    }

    case 0x0111:
        return OtRuntimeDialogCommand_00401570(dialog, wparam);

    case 0x0136:
    case 0x0138:
        return OtRuntimeDialogColor_00401570(
            (OtHandle_00401570)wparam);

    default:
        return 0;
    }
}

#pragma code_seg()
#pragma optimize("", on)
