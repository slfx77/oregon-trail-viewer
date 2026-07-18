// Product semantic WIP for OtTradeSelectionDialogProc @ 0x0040ded0.
//
// This is the real four-argument Win32 dialog-procedure shape recovered from
// the original.  It owns four button bitmaps, populates the eight inventory
// choices, validates quantity/item input, and returns the caller's result
// through the state pointer stored in the dialog extra bytes.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
#endif

#include <stdlib.h>

extern "C" void* g_applicationModule_00405a40_20260603;
extern "C" void* g_gamePalette;
extern "C" void* g_journeyState;
extern "C" void* g_sharedDialogBackgroundBrush_004390c0;
extern "C" int g_appBusyCursorActive_Product_004034d0;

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
extern "C" __declspec(dllimport) int __stdcall GetWindowTextA(
    void* window,
    char* text,
    int text_count);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    void* window,
    const char* text);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* instance,
    unsigned int resource_id,
    char* text,
    int text_count);
extern "C" __declspec(dllimport) char* __stdcall CharLowerA(char* text);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" __declspec(dllimport) int __stdcall PostMessageA(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" __declspec(dllimport) void* __stdcall SetFocus(void* window);
extern "C" __declspec(dllimport) int __stdcall EndDialog(
    void* dialog,
    int result);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    void* owner,
    const char* text,
    const char* caption,
    unsigned int type);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(
    void* dc,
    void* object);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(
    void* dc,
    int mode);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(
    void* dc,
    unsigned long color);

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

extern void* __cdecl operator new(unsigned int bytes);
extern void __cdecl operator delete(void* block);
extern "C" char* __cdecl _itoa(int value, char* buffer, int radix);

extern "C" void* __fastcall OtInitPositionedBitmap_RealCpp(void* bitmap);
extern "C" void __cdecl OtResizeControl_RealCpp(
    void* dialog,
    int control_id,
    int width,
    int height);
extern "C" int __cdecl OtSelectDialogCursor_0040d530_RealCpp(
    int force_busy_cursor,
    void* window);

#pragma pack(push, 1)
struct TradeRect_0040ded0 {
    int left;
    int top;
    int right;
    int bottom;
};

struct TradeDrawItem_0040ded0 {
    unsigned int control_type;
    unsigned int control_id;
    unsigned int item_id;
    unsigned int item_action;
    unsigned int item_state;
    void* item_window;
    void* dc;
    TradeRect_0040ded0 item_rect;
    unsigned long item_data;
};

struct PositionedBitmapDescriptorState_0040ba40 {
    char reserved_00[0x10];
    short left;
    short top;
    short width;
    short height;
    int left_int;
    int top_int;
    int right;
    int bottom;

    int OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        void* module,
        short descriptor_id);
};

struct PositionedBitmap_0040b7b0_Semantic {
    char data[0x28];

    int OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        void* dc,
        int source_x,
        int source_y);
};

struct PositionedBitmapFree_0040b760_42pct {
    unsigned long bitmap_info_handle;
    unsigned long indexed_pixels_handle;

    void OtFreePositionedBitmapAlt5_0040b760_42pct();
};

struct TradeSelectionDialogState_0040ded0 {
    PositionedBitmap_0040b7b0_Semantic okay_normal;
    PositionedBitmap_0040b7b0_Semantic okay_pressed;
    PositionedBitmap_0040b7b0_Semantic cancel_normal;
    PositionedBitmap_0040b7b0_Semantic cancel_pressed;
    int* accepted_result;
};

struct TradeJourneyView_0040ded0 {
    char reserved_000[0x96];
    short oxen;
    short reserved_098;
    short food;
    short clothing;
    short ammunition;
    short wagon_wheels;
    short wagon_axles;
    short wagon_tongues;
    short spare_parts;
    int cash_cents;
};
#pragma pack(pop)

static const unsigned int kTradeLabelResources_0040ded0[7] = {
    0x385, 0x387, 0x389, 0x38b, 0x38d, 0x38f, 0x391
};
static const int kTradeLabelControls_0040ded0[8] = {
    0x64e1, 0x64e2, 0x64e3, 0x64e4,
    0x64e5, 0x64e6, 0x64e7, 0x64e8
};
static const int kTradeCountControls_0040ded0[8] = {
    0x64ef, 0x64e9, 0x64ea, 0x64eb,
    0x64ec, 0x64ed, 0x64ee, 0x64f0
};

#pragma code_seg(".otsem")
#pragma optimize("s", off)
#pragma optimize("t", on)

static void OtSetTradeDialogBusy_0040ded0(int busy)
{
    g_appBusyCursorActive_Product_004034d0 = busy;
    SetCursor(LoadCursorA(
        0,
        (const void*)(busy != 0 ? 0x7f02 : 0x7f00)));
}

static int OtGetTradeInventoryCount_0040ded0(
    const TradeJourneyView_0040ded0* journey,
    int item)
{
    if (journey == 0) {
        return 0;
    }

    switch (item) {
    case 0:
        return journey->oxen;
    case 1:
        return journey->food;
    case 2:
        return journey->clothing;
    case 3:
        return journey->ammunition;
    case 4:
        return journey->wagon_wheels;
    case 5:
        return journey->wagon_axles;
    case 6:
        return journey->wagon_tongues + journey->spare_parts;
    case 7:
        return journey->cash_cents / 100;
    }
    return 0;
}

static void OtDestroyTradeSelectionState_0040ded0(
    TradeSelectionDialogState_0040ded0* state)
{
    if (state == 0) {
        return;
    }

    reinterpret_cast<PositionedBitmapFree_0040b760_42pct*>(
        &state->cancel_pressed)->OtFreePositionedBitmapAlt5_0040b760_42pct();
    reinterpret_cast<PositionedBitmapFree_0040b760_42pct*>(
        &state->cancel_normal)->OtFreePositionedBitmapAlt5_0040b760_42pct();
    reinterpret_cast<PositionedBitmapFree_0040b760_42pct*>(
        &state->okay_pressed)->OtFreePositionedBitmapAlt5_0040b760_42pct();
    reinterpret_cast<PositionedBitmapFree_0040b760_42pct*>(
        &state->okay_normal)->OtFreePositionedBitmapAlt5_0040b760_42pct();
    operator delete(state);
}

static void OtPopulateTradeInventory_0040ded0(void* dialog)
{
    TradeJourneyView_0040ded0* journey =
        static_cast<TradeJourneyView_0040ded0*>(g_journeyState);
    char text[100];
    int item;

    for (item = 0; item < 7; ++item) {
        text[0] = '\0';
        LoadStringA(
            g_applicationModule_00405a40_20260603,
            kTradeLabelResources_0040ded0[item],
            text,
            sizeof(text));
        if (item == 2) {
            CharLowerA(text);
        }
        SetWindowTextA(
            GetDlgItem(dialog, kTradeLabelControls_0040ded0[item]),
            text);
    }
    SetWindowTextA(
        GetDlgItem(dialog, kTradeLabelControls_0040ded0[7]),
        "money (in dollars)");

    for (item = 0; item < 8; ++item) {
        _itoa(
            OtGetTradeInventoryCount_0040ded0(journey, item),
            text,
            10);
        SetWindowTextA(
            GetDlgItem(dialog, kTradeCountControls_0040ded0[item]),
            text);
    }
}

static TradeSelectionDialogState_0040ded0*
OtInitializeTradeSelectionDialog_0040ded0(
    void* dialog,
    int* accepted_result)
{
    TradeSelectionDialogState_0040ded0* state =
        static_cast<TradeSelectionDialogState_0040ded0*>(
            operator new(sizeof(TradeSelectionDialogState_0040ded0)));

    if (accepted_result != 0) {
        *accepted_result = 0;
    }
    if (state == 0) {
        MessageBoxA(
            dialog,
            "Can't allocate local memory",
            "Trade Dialog",
            0);
        return 0;
    }

    OtInitPositionedBitmap_RealCpp(&state->okay_normal);
    OtInitPositionedBitmap_RealCpp(&state->okay_pressed);
    OtInitPositionedBitmap_RealCpp(&state->cancel_normal);
    OtInitPositionedBitmap_RealCpp(&state->cancel_pressed);
    reinterpret_cast<PositionedBitmapDescriptorState_0040ba40*>(
        &state->okay_normal)
        ->OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
            g_applicationModule_00405a40_20260603,
            0x2826);
    reinterpret_cast<PositionedBitmapDescriptorState_0040ba40*>(
        &state->okay_pressed)
        ->OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
            g_applicationModule_00405a40_20260603,
            0x2827);
    reinterpret_cast<PositionedBitmapDescriptorState_0040ba40*>(
        &state->cancel_normal)
        ->OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
            g_applicationModule_00405a40_20260603,
            0x2828);
    reinterpret_cast<PositionedBitmapDescriptorState_0040ba40*>(
        &state->cancel_pressed)
        ->OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
            g_applicationModule_00405a40_20260603,
            0x2829);
    state->accepted_result = accepted_result;
    SetWindowLongA(dialog, 8, reinterpret_cast<long>(state));

    OtPopulateTradeInventory_0040ded0(dialog);
    SetWindowTextA(GetDlgItem(dialog, 0x64dd), "1");
    SendMessageA(GetDlgItem(dialog, 0x64e1), 0xf1, 1, 0);
    PostMessageA(GetDlgItem(dialog, 0x64dd), 0xc5, 4, 0);
    OtResizeControl_RealCpp(
        dialog,
        0x12c,
        reinterpret_cast<PositionedBitmapDescriptorState_0040ba40*>(
            &state->okay_normal)->width,
        reinterpret_cast<PositionedBitmapDescriptorState_0040ba40*>(
            &state->okay_normal)->height);
    OtResizeControl_RealCpp(
        dialog,
        0x12d,
        reinterpret_cast<PositionedBitmapDescriptorState_0040ba40*>(
            &state->cancel_normal)->width,
        reinterpret_cast<PositionedBitmapDescriptorState_0040ba40*>(
            &state->cancel_normal)->height);
    SetFocus(GetDlgItem(dialog, 0x64dd));
    SendMessageA(dialog, 0x401, 0x12c, 0);
    return state;
}

static long OtDrawTradeSelectionButton_0040ded0(
    void* dialog,
    unsigned int control_id,
    TradeDrawItem_0040ded0* draw_item)
{
    TradeSelectionDialogState_0040ded0* state =
        reinterpret_cast<TradeSelectionDialogState_0040ded0*>(
            GetWindowLongA(dialog, 8));
    PositionedBitmap_0040b7b0_Semantic* bitmap;

    if (state == 0 || draw_item == 0) {
        return 1;
    }

    SelectPalette(draw_item->dc, g_gamePalette, 0);
    RealizePalette(draw_item->dc);
    if (control_id == 0x12c) {
        bitmap = &state->okay_normal;
        if (draw_item->control_type == 2 &&
            (draw_item->item_state & 1) != 0) {
            bitmap = &state->okay_pressed;
        }
    } else if (control_id == 0x12d) {
        bitmap = &state->cancel_normal;
        if (draw_item->control_type == 2 &&
            (draw_item->item_state & 1) != 0) {
            bitmap = &state->cancel_pressed;
        }
    } else {
        return 1;
    }

    bitmap->OtBlitWrappedPositionedBitmap_0040b7b0_Semantic(
        draw_item->dc,
        0,
        0);
    return 1;
}

static int OtValidateTradeSelection_0040ded0(
    void* dialog,
    TradeSelectionDialogState_0040ded0* state)
{
    TradeJourneyView_0040ded0* journey =
        static_cast<TradeJourneyView_0040ded0*>(g_journeyState);
    char quantity_text[8];
    int quantity;
    int selected_item;

    quantity_text[0] = '\0';
    GetWindowTextA(
        GetDlgItem(dialog, 0x64dd),
        quantity_text,
        5);
    quantity = atoi(quantity_text);
    selected_item = 0;
    while (selected_item < 8 &&
           SendMessageA(
               GetDlgItem(dialog, selected_item + 0x64e1),
               0xf0,
               0,
               0) == 0) {
        ++selected_item;
    }

    if (quantity <= 0) {
        if (state != 0 && state->accepted_result != 0) {
            *state->accepted_result = 0;
        }
        return 1;
    }
    if (selected_item >= 8) {
        MessageBoxA(
            dialog,
            "You must select an item to trade.",
            "Trading Error",
            0);
        return 0;
    }
    if (quantity > OtGetTradeInventoryCount_0040ded0(
                       journey,
                       selected_item)) {
        MessageBoxA(
            dialog,
            "You do not have that many items to trade.",
            "Trading Error",
            0);
        return 0;
    }

    if (state != 0 && state->accepted_result != 0) {
        *state->accepted_result = 1;
    }
    return 1;
}

extern "C" long __stdcall
OtTradeSelectionDialogProc_0040ded0_ProductWip(
    void* dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam)
{
    switch (message) {
    case 0x0002:
        OtDestroyTradeSelectionState_0040ded0(
            reinterpret_cast<TradeSelectionDialogState_0040ded0*>(
                GetWindowLongA(dialog, 8)));
        SetWindowLongA(dialog, 8, 0);
        OtSetTradeDialogBusy_0040ded0(0);
        return 1;

    case 0x0014: {
        TradeRect_0040ded0 rect;
        void* dc = reinterpret_cast<void*>(wparam);

        OtSetTradeDialogBusy_0040ded0(1);
        SelectPalette(dc, g_gamePalette, 0);
        RealizePalette(dc);
        if (GetUpdateRect(dialog, &rect, 0) != 0) {
            FillRect(dc, &rect, g_sharedDialogBackgroundBrush_004390c0);
        }
        OtSetTradeDialogBusy_0040ded0(0);
        return 1;
    }

    case 0x0020:
        return OtSelectDialogCursor_0040d530_RealCpp(
            g_appBusyCursorActive_Product_004034d0,
            reinterpret_cast<void*>(wparam));

    case 0x002b:
        return OtDrawTradeSelectionButton_0040ded0(
            dialog,
            wparam,
            reinterpret_cast<TradeDrawItem_0040ded0*>(lparam));

    case 0x0110:
        OtSetTradeDialogBusy_0040ded0(1);
        SetWindowLongA(dialog, 8, lparam);
        OtInitializeTradeSelectionDialog_0040ded0(
            dialog,
            reinterpret_cast<int*>(lparam));
        OtSetTradeDialogBusy_0040ded0(0);
        return 0;

    case 0x0111: {
        unsigned int control_id = wparam & 0xffff;
        TradeSelectionDialogState_0040ded0* state =
            reinterpret_cast<TradeSelectionDialogState_0040ded0*>(
                GetWindowLongA(dialog, 8));

        if (control_id == 0x12c) {
            if (OtValidateTradeSelection_0040ded0(dialog, state) != 0) {
                EndDialog(dialog, 1);
            }
            return 1;
        }
        if (control_id == 0x12d) {
            if (state != 0 && state->accepted_result != 0) {
                *state->accepted_result = 0;
            }
            EndDialog(dialog, 1);
            return 1;
        }
        if (control_id == 0x64dd && (wparam >> 16) == 0x400) {
            SendMessageA(GetDlgItem(dialog, 0x64dd), 0xb1, 0, -1);
            return 1;
        }
        if (control_id >= 0x64e1 && control_id <= 0x64e8) {
            SetFocus(GetDlgItem(dialog, 0x64dd));
            return 1;
        }
        return 1;
    }

    case 0x0133:
        return 1;

    case 0x0135:
    case 0x0138: {
        void* dc = reinterpret_cast<void*>(wparam);
        SelectPalette(dc, g_gamePalette, 0);
        RealizePalette(dc);
        SetBkMode(dc, 1);
        SetTextColor(dc, 0);
        return reinterpret_cast<long>(
            g_sharedDialogBackgroundBrush_004390c0);
    }
    }

    return 0;
}

#pragma optimize("", on)
#pragma code_seg()
