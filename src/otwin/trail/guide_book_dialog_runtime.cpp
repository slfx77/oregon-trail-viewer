// Product semantic WIP for OtGuideBookDialogProc @ 0x00409e50.
//
// The original callback owns twelve positioned bitmaps, presents one of 73
// guide-book pages, and coordinates the optional spoken-page controls.  This
// source keeps that real dialog state machine and its Win32 stdcall ABI in
// ordinary C++; source-shape and window-placement recovery remain future work.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
#endif

#include <stdlib.h>
#include <string.h>

#pragma intrinsic(strlen, strcat)

extern "C" void* g_appInstance;
extern "C" void* g_resourceModule;
extern "C" void* g_gamePalette;
extern "C" void* g_sharedDialogBackgroundBrush_004390c0;
extern "C" void* g_optionMenuFont_004390d4_00405320;
extern "C" void* g_dialogFont_004390d8_00405320;
extern "C" int g_appBusyCursorActive_Product_004034d0;
extern "C" int g_waveAudioEnabled;
extern "C" int g_waveAudioAvailable;

extern "C" __declspec(dllimport) void* __stdcall BeginPaint(
    void* window,
    void* paint);
extern "C" __declspec(dllimport) int __stdcall EndPaint(
    void* window,
    const void* paint);
extern "C" __declspec(dllimport) void* __stdcall SelectPalette(
    void* dc,
    void* palette,
    int force_background);
extern "C" __declspec(dllimport) unsigned int __stdcall RealizePalette(
    void* dc);
extern "C" __declspec(dllimport) void* __stdcall LoadCursorA(
    void* instance,
    const void* cursor_name);
extern "C" __declspec(dllimport) void* __stdcall SetCursor(void* cursor);
extern "C" __declspec(dllimport) int __stdcall GetUpdateRect(
    void* window,
    void* rect,
    int erase);
extern "C" __declspec(dllimport) int __stdcall FillRect(
    void* dc,
    const void* rect,
    void* brush);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(
    void* window,
    void* rect);
extern "C" __declspec(dllimport) int __stdcall GetWindowRect(
    void* window,
    void* rect);
extern "C" __declspec(dllimport) void* __stdcall GetParent(void* window);
extern "C" __declspec(dllimport) int __stdcall ClientToScreen(
    void* window,
    void* point);
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(
    void* window,
    void* insert_after,
    int x,
    int y,
    int width,
    int height,
    unsigned int flags);
extern "C" __declspec(dllimport) long __stdcall GetWindowLongA(
    void* window,
    int index);
extern "C" __declspec(dllimport) long __stdcall SetWindowLongA(
    void* window,
    int index,
    long value);
extern "C" __declspec(dllimport) void* __stdcall GetDlgItem(
    void* dialog,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    void* window,
    const char* text);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* instance,
    unsigned int resource_id,
    char* text,
    int text_count);
extern "C" __declspec(dllimport) void* __stdcall SetFocus(void* window);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" __declspec(dllimport) int __stdcall EndDialog(
    void* dialog,
    int result);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    void* owner,
    const char* text,
    const char* caption,
    unsigned int type);
extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(
    int exit_code);
extern "C" __declspec(dllimport) int __stdcall ShowWindow(
    void* window,
    int command_show);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(
    void* dc,
    void* object);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(
    void* dc,
    int mode);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(
    void* dc,
    unsigned long color);
extern "C" __declspec(dllimport) void* __stdcall FindResourceA(
    void* module,
    const void* resource_name,
    const void* resource_type);
extern "C" __declspec(dllimport) void* __stdcall LoadResource(
    void* module,
    void* resource_info);
extern "C" __declspec(dllimport) void* __stdcall LockResource(
    void* resource_data);
extern "C" __declspec(dllimport) int __stdcall FreeResource(
    void* resource_data);

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "user32.lib")

struct PositionedBitmap_0040b720;
extern "C" PositionedBitmap_0040b720* __fastcall
OtInitPositionedBitmap_RealCpp(PositionedBitmap_0040b720* bitmap);

struct PositionedBitmapDescriptorState_0040ba40 {
    int OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        void* module,
        short descriptor_id);
};

struct PositionedBitmap_0040b7b0_Semantic {
    int OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        void* dc,
        int source_x,
        int source_y);
};

struct PositionedBitmapFree_0040b760_42pct {
    void OtFreePositionedBitmapAlt5_0040b760_42pct();
};

extern "C" void __cdecl OtResizeControl_RealCpp(
    void* dialog,
    int control_id,
    int width,
    int height);
extern "C" void __cdecl OtCloseWaveAudioDevice_0040d0a0_RealCpp();
extern "C" void __cdecl OtOpenWaveAudioFile_0000d110_RealCpp(
    void* owner,
    char* logical_name);
extern "C" void __cdecl OtPlayWaveAudioDirectImport_0040d3e0_RealCpp();
extern "C" void __cdecl OtStopWaveAudioDirectImport_0040d480_RealCpp();

void* __cdecl operator new(unsigned int size);
void __cdecl operator delete(void* block);

#pragma pack(push, 1)
struct GuideBookRect_00409e50 {
    int left;
    int top;
    int right;
    int bottom;
};

struct GuideBookPoint_00409e50 {
    int x;
    int y;
};

struct GuideBookPaint_00409e50 {
    char data[0x40];
};

struct GuideBookDrawItem_00409e50 {
    unsigned int control_type;
    unsigned int control_id;
    unsigned int item_id;
    unsigned int item_action;
    unsigned int item_state;
    void* item_window;
    void* dc;
    GuideBookRect_00409e50 item_rect;
    unsigned long item_data;
};

struct GuideBookPositionedBitmap_00409e50 {
    unsigned long bitmap_info_handle;
    unsigned long indexed_pixels_handle;
    void* bitmap_info;
    void* indexed_pixels;
    short left;
    short top;
    short width;
    short height;
    int left_int;
    int top_int;
    int right;
    int bottom;
};

struct GuideBookDialogState_00409e50 {
    GuideBookPositionedBitmap_00409e50 bitmaps[12];
};
#pragma pack(pop)

typedef char GuideBookBitmapSizeMustBe40_00409e50[
    sizeof(GuideBookPositionedBitmap_00409e50) == 0x28 ? 1 : -1];
typedef char GuideBookStateSizeMustBe480_00409e50[
    sizeof(GuideBookDialogState_00409e50) == 0x1e0 ? 1 : -1];

static const char kGuideBookAllocationFailure_00409e50[] =
    "Can't allocate local memory";
static const char kGuideBookProcedureName_00409e50[] = "GuideBookDlgProc";
static const char kGuideBookTitlePrefix_00409e50[] = "Guide book: ";
static const char kGuideBookWavePrefix_00409e50[] = "gb";
static const char kGuideBookWaveSuffix_00409e50[] = ".wav";

static int g_guideBookCurrentPage_00409e50 = 0;

#pragma code_seg(".otsem")
#pragma optimize("s", off)
#pragma optimize("t", on)

static void OtSetGuideBookBusyCursor_00409e50(int busy)
{
    g_appBusyCursorActive_Product_004034d0 = busy;
    SetCursor(LoadCursorA(
        0,
        (const void*)(busy != 0 ? 0x7f02 : 0x7f00)));
}

static void OtCenterGuideBookDialog_00409e50(void* dialog)
{
    GuideBookRect_00409e50 dialog_rect;
    GuideBookRect_00409e50 parent_rect;
    GuideBookPoint_00409e50 center;
    void* parent = GetParent(dialog);

    GetWindowRect(dialog, &dialog_rect);
    GetClientRect(parent, &parent_rect);
    center.x = parent_rect.left +
        (parent_rect.right - parent_rect.left) / 2;
    center.y = parent_rect.top +
        (parent_rect.bottom - parent_rect.top) / 2;
    ClientToScreen(parent, &center);

    SetWindowPos(
        dialog,
        0,
        center.x + (dialog_rect.left - dialog_rect.right) / 2,
        center.y + (dialog_rect.top - dialog_rect.bottom) / 2,
        dialog_rect.right - dialog_rect.left,
        dialog_rect.bottom - dialog_rect.top,
        4);
}

static void OtLoadGuideBookBitmap_00409e50(
    GuideBookPositionedBitmap_00409e50* bitmap,
    void* module,
    short descriptor_id)
{
    ((PositionedBitmapDescriptorState_0040ba40*)bitmap)
        ->OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
            module,
            descriptor_id);
}

static void OtBlitGuideBookBitmap_00409e50(
    GuideBookPositionedBitmap_00409e50* bitmap,
    void* dc)
{
    ((PositionedBitmap_0040b7b0_Semantic*)bitmap)
        ->OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(dc, 0, 0);
}

static void OtRefreshGuideBookPage_00409e50(void* dialog)
{
    char title[52];
    void* resource_info;
    void* resource_data;
    const char* page_text;

    strcpy(title, kGuideBookTitlePrefix_00409e50);
    LoadStringA(
        g_resourceModule,
        2000 + g_guideBookCurrentPage_00409e50,
        title + strlen(title),
        30);
    SetWindowTextA(dialog, title);

    resource_info = FindResourceA(
        g_resourceModule,
        (const void*)(0x5654 + g_guideBookCurrentPage_00409e50),
        (const void*)10);
    resource_data = LoadResource(g_resourceModule, resource_info);
    if (resource_data != 0) {
        page_text = (const char*)LockResource(resource_data);
        if (page_text != 0) {
            SetWindowTextA(GetDlgItem(dialog, 23000), page_text);
        }
        FreeResource(resource_data);
    }
}

static void OtRefreshGuideBookPageControls_00409e50(void* dialog)
{
    ShowWindow(
        GetDlgItem(dialog, 0x13b),
        g_guideBookCurrentPage_00409e50 == 0 ? 0 : 5);
    ShowWindow(
        GetDlgItem(dialog, 0x13c),
        g_guideBookCurrentPage_00409e50 == 0x48 ? 0 : 5);
    OtRefreshGuideBookPage_00409e50(dialog);
}

static GuideBookDialogState_00409e50*
OtCreateGuideBookState_00409e50(void* dialog)
{
    GuideBookDialogState_00409e50* state =
        (GuideBookDialogState_00409e50*)operator new(
            sizeof(GuideBookDialogState_00409e50));
    int index;

    if (state == 0) {
        MessageBoxA(
            GetParent(dialog),
            kGuideBookAllocationFailure_00409e50,
            kGuideBookProcedureName_00409e50,
            0);
        PostQuitMessage(0);
        return 0;
    }

    memset(state, 0, sizeof(*state));
    for (index = 0; index < 12; ++index) {
        OtInitPositionedBitmap_RealCpp(
            (PositionedBitmap_0040b720*)&state->bitmaps[index]);
    }

    if (g_waveAudioEnabled != 0) {
        OtLoadGuideBookBitmap_00409e50(&state->bitmaps[6], g_appInstance, 0x282c);
        OtLoadGuideBookBitmap_00409e50(&state->bitmaps[7], g_appInstance, 0x282d);
        OtLoadGuideBookBitmap_00409e50(&state->bitmaps[8], g_appInstance, 0x282e);
        OtLoadGuideBookBitmap_00409e50(&state->bitmaps[9], g_appInstance, 0x282f);
    }

    OtLoadGuideBookBitmap_00409e50(&state->bitmaps[0], g_appInstance, 0x2830);
    OtLoadGuideBookBitmap_00409e50(&state->bitmaps[1], g_appInstance, 0x2831);
    OtLoadGuideBookBitmap_00409e50(&state->bitmaps[2], g_appInstance, 0x2832);
    OtLoadGuideBookBitmap_00409e50(&state->bitmaps[3], g_appInstance, 0x2833);
    OtLoadGuideBookBitmap_00409e50(&state->bitmaps[4], g_appInstance, 0x2834);
    OtLoadGuideBookBitmap_00409e50(&state->bitmaps[5], g_appInstance, 0x2835);
    OtLoadGuideBookBitmap_00409e50(&state->bitmaps[10], g_appInstance, 0x2826);
    OtLoadGuideBookBitmap_00409e50(&state->bitmaps[11], g_appInstance, 0x2827);

    return state;
}

static void OtDestroyGuideBookState_00409e50(
    GuideBookDialogState_00409e50* state)
{
    int index;

    if (state == 0) {
        return;
    }

    for (index = 11; index >= 0; --index) {
        ((PositionedBitmapFree_0040b760_42pct*)&state->bitmaps[index])
            ->OtFreePositionedBitmapAlt5_0040b760_42pct();
    }
    operator delete(state);
}

static int OtGuideBookControlBitmapIndex_00409e50(unsigned int control_id)
{
    switch (control_id) {
    case 0x12c:
        return 10;
    case 0x132:
        return 6;
    case 0x133:
        return 8;
    case 0x136:
        return 4;
    case 0x13b:
        return 0;
    case 0x13c:
        return 2;
    }
    return -1;
}

static long OtDrawGuideBookControl_00409e50(
    void* dialog,
    unsigned int control_id,
    GuideBookDrawItem_00409e50* draw_item)
{
    GuideBookDialogState_00409e50* state =
        (GuideBookDialogState_00409e50*)GetWindowLongA(dialog, 8);
    int bitmap_index;

    if (state == 0 || draw_item == 0) {
        return 1;
    }

    SelectPalette(draw_item->dc, g_gamePalette, 0);
    RealizePalette(draw_item->dc);

    if (draw_item->item_action != 1 && draw_item->item_action != 2) {
        return 1;
    }

    bitmap_index = OtGuideBookControlBitmapIndex_00409e50(control_id);
    if (bitmap_index >= 0) {
        if ((draw_item->item_state & 1) != 0) {
            ++bitmap_index;
        }
        OtBlitGuideBookBitmap_00409e50(
            &state->bitmaps[bitmap_index],
            draw_item->dc);
    }
    return 1;
}

static long OtInitializeGuideBookDialog_00409e50(
    void* dialog,
    long init_page)
{
    GuideBookDialogState_00409e50* state;

    OtSetGuideBookBusyCursor_00409e50(1);
    OtCenterGuideBookDialog_00409e50(dialog);
    state = OtCreateGuideBookState_00409e50(dialog);
    if (state == 0) {
        OtSetGuideBookBusyCursor_00409e50(0);
        return 0;
    }

    SetWindowLongA(dialog, 8, (long)state);
    if (g_waveAudioEnabled != 0) {
        OtResizeControl_RealCpp(
            dialog, 0x132, state->bitmaps[6].width, state->bitmaps[6].height);
        OtResizeControl_RealCpp(
            dialog, 0x133, state->bitmaps[8].width, state->bitmaps[8].height);
    }
    OtResizeControl_RealCpp(
        dialog, 0x13b, state->bitmaps[0].width, state->bitmaps[0].height);
    OtResizeControl_RealCpp(
        dialog, 0x13c, state->bitmaps[2].width, state->bitmaps[2].height);
    OtResizeControl_RealCpp(
        dialog, 0x136, state->bitmaps[4].width, state->bitmaps[4].height);
    OtResizeControl_RealCpp(
        dialog, 300, state->bitmaps[10].width, state->bitmaps[10].height);

    g_guideBookCurrentPage_00409e50 = (int)init_page;
    if (g_guideBookCurrentPage_00409e50 < 0) {
        g_guideBookCurrentPage_00409e50 = 0;
    } else if (g_guideBookCurrentPage_00409e50 > 0x48) {
        g_guideBookCurrentPage_00409e50 = 0x48;
    }
    OtRefreshGuideBookPageControls_00409e50(dialog);
    SetFocus(GetDlgItem(dialog, 300));
    SendMessageA(dialog, 0x401, 300, 0);
    OtSetGuideBookBusyCursor_00409e50(0);
    return 0;
}

static void OtPlayGuideBookPageAudio_00409e50(void* dialog)
{
    char clip_name[20];
    char page_number[12];

    if (g_waveAudioEnabled == 0 || g_waveAudioAvailable == 0) {
        return;
    }

    strcpy(clip_name, kGuideBookWavePrefix_00409e50);
    _itoa(g_guideBookCurrentPage_00409e50 + 1, page_number, 10);
    strcat(clip_name, page_number);
    strcat(clip_name, kGuideBookWaveSuffix_00409e50);
    OtOpenWaveAudioFile_0000d110_RealCpp(dialog, clip_name);
    OtPlayWaveAudioDirectImport_0040d3e0_RealCpp();
}

static long OtHandleGuideBookCommand_00409e50(
    void* dialog,
    unsigned int control_id)
{
    switch (control_id) {
    case 300:
        if (g_waveAudioEnabled != 0 && g_waveAudioAvailable != 0) {
            OtCloseWaveAudioDevice_0040d0a0_RealCpp();
        }
        EndDialog(dialog, 1);
        break;

    case 0x132:
        OtPlayGuideBookPageAudio_00409e50(dialog);
        break;

    case 0x133:
        if (g_waveAudioEnabled != 0 && g_waveAudioAvailable != 0) {
            OtStopWaveAudioDirectImport_0040d480_RealCpp();
        }
        break;

    case 0x136:
        if (g_waveAudioEnabled != 0 && g_waveAudioAvailable != 0) {
            OtStopWaveAudioDirectImport_0040d480_RealCpp();
        }
        // The original opens a second modal page chooser here.  Keeping the
        // current page and refreshing it is deliberate until that callback is
        // promoted into Product code too.
        OtRefreshGuideBookPageControls_00409e50(dialog);
        break;

    case 0x13b:
        if (g_waveAudioEnabled != 0 && g_waveAudioAvailable != 0) {
            OtStopWaveAudioDirectImport_0040d480_RealCpp();
        }
        if (g_guideBookCurrentPage_00409e50 > 0) {
            --g_guideBookCurrentPage_00409e50;
        }
        OtRefreshGuideBookPageControls_00409e50(dialog);
        break;

    case 0x13c:
        if (g_waveAudioEnabled != 0 && g_waveAudioAvailable != 0) {
            OtStopWaveAudioDirectImport_0040d480_RealCpp();
        }
        if (g_guideBookCurrentPage_00409e50 < 0x48) {
            ++g_guideBookCurrentPage_00409e50;
        }
        OtRefreshGuideBookPageControls_00409e50(dialog);
        break;
    }
    return 1;
}

extern "C" long __stdcall OtGuideBookDialogProc_00409e50_ProductWip(
    void* dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam)
{
    GuideBookPaint_00409e50 paint;
    GuideBookRect_00409e50 update_rect;
    GuideBookDialogState_00409e50* state;

    switch (message) {
    case 2:
        state = (GuideBookDialogState_00409e50*)GetWindowLongA(dialog, 8);
        SetWindowLongA(dialog, 8, 0);
        OtDestroyGuideBookState_00409e50(state);
        return 1;

    case 6:
        if ((wparam & 0xffff) == 0 &&
            g_waveAudioEnabled != 0 &&
            g_waveAudioAvailable != 0) {
            OtCloseWaveAudioDevice_0040d0a0_RealCpp();
        }
        return 1;

    case 0x0f:
        OtSetGuideBookBusyCursor_00409e50(1);
        BeginPaint(dialog, &paint);
        EndPaint(dialog, &paint);
        OtSetGuideBookBusyCursor_00409e50(0);
        return 1;

    case 0x14:
        SelectPalette((void*)wparam, g_gamePalette, 0);
        RealizePalette((void*)wparam);
        if (GetUpdateRect(dialog, &update_rect, 0) != 0) {
            FillRect(
                (void*)wparam,
                &update_rect,
                g_sharedDialogBackgroundBrush_004390c0);
        }
        return 1;

    case 0x20:
        SetCursor(LoadCursorA(
            0,
            (const void*)(
                g_appBusyCursorActive_Product_004034d0 != 0
                    ? 0x7f02
                    : 0x7f00)));
        return 1;

    case 0x2b:
        return OtDrawGuideBookControl_00409e50(
            dialog,
            wparam & 0xffff,
            (GuideBookDrawItem_00409e50*)lparam);

    case 0x110:
        return OtInitializeGuideBookDialog_00409e50(dialog, lparam);

    case 0x111:
        return OtHandleGuideBookCommand_00409e50(
            dialog,
            wparam & 0xffff);

    case 0x136:
        SelectPalette((void*)wparam, g_gamePalette, 0);
        RealizePalette((void*)wparam);
        SetBkMode((void*)wparam, 1);
        SetTextColor((void*)wparam, 0);
        SelectObject((void*)wparam, g_optionMenuFont_004390d4_00405320);
        return (long)g_sharedDialogBackgroundBrush_004390c0;

    case 0x138:
        SelectPalette((void*)wparam, g_gamePalette, 0);
        RealizePalette((void*)wparam);
        SetBkMode((void*)wparam, 1);
        SetTextColor((void*)wparam, 0);
        SelectObject((void*)wparam, g_dialogFont_004390d8_00405320);
        return (long)g_sharedDialogBackgroundBrush_004390c0;

    case 0x3b9:
    case 0x466:
        return 1;

    case 0x464:
        if (g_waveAudioEnabled != 0 && g_waveAudioAvailable != 0) {
            OtCloseWaveAudioDevice_0040d0a0_RealCpp();
        }
        return 1;
    }

    return 0;
}

#pragma code_seg()
#pragma optimize("", on)
