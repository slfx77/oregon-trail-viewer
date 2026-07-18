// Product-reachable semantic DLGPROC for OtHuntResultsDialogProc @ 0x004023b0.

#include "../app/dialog_callback_runtime.h"

extern "C" __declspec(dllimport) long __stdcall GetWindowLongA(
    OtDialogHandle_Product window,
    int index);
extern "C" __declspec(dllimport) long __stdcall SetWindowLongA(
    OtDialogHandle_Product window,
    int index,
    long value);
extern "C" __declspec(dllimport) int __stdcall GetWindowRect(
    OtDialogHandle_Product window,
    OtDialogRect_Product* rect);
extern "C" __declspec(dllimport) OtDialogHandle_Product __stdcall GetParent(
    OtDialogHandle_Product window);
extern "C" __declspec(dllimport) int __stdcall ClientToScreen(
    OtDialogHandle_Product window,
    OtDialogPoint_Product* point);
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(
    OtDialogHandle_Product window,
    OtDialogHandle_Product insert_after,
    int x,
    int y,
    int width,
    int height,
    unsigned int flags);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    OtDialogHandle_Product window,
    const char* text,
    const char* caption,
    unsigned int type);
extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(int exit_code);
extern "C" __declspec(dllimport) OtDialogHandle_Product __stdcall GetDlgItem(
    OtDialogHandle_Product dialog,
    int control_id);
extern "C" __declspec(dllimport) OtDialogHandle_Product __stdcall SetFocus(
    OtDialogHandle_Product window);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(
    OtDialogHandle_Product window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" __declspec(dllimport) int __stdcall EndDialog(
    OtDialogHandle_Product dialog,
    int result);

extern "C" void* g_applicationModule_00405a40_20260603;
extern void* __cdecl operator new(unsigned int bytes);
extern void __cdecl operator delete(void* block);

extern "C" void __cdecl OtResizeControl_RealCpp(
    OtDialogHandle_Product dialog,
    int control_id,
    int width,
    int height);
extern "C" void __cdecl OtPaintHuntResultsText_000027b0_Product(
    OtDialogHandle_Product dialog,
    const void* result_state);

#pragma pack(push, 1)
struct HuntResultsDialogState_004023b0_Product {
    PositionedBitmapDescriptorState_0040ba40 continue_up;
    PositionedBitmapDescriptorState_0040ba40 continue_down;
    const void* result_state;

    HuntResultsDialogState_004023b0_Product();
};
#pragma pack(pop)

typedef char OtHuntResultsStateSizeMustBe54[
    sizeof(HuntResultsDialogState_004023b0_Product) == 0x54 ? 1 : -1];

static const char g_huntResultsAllocationText_004023b0[] =
    "Unable to allocate dialog information.";
static const char g_huntResultsAllocationCaption_004023b0[] =
    "HuntResultsDlgProc";

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" int __stdcall OtHuntResultsDialogProc_000023b0_Wip(
    OtDialogHandle_Product dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam)
{
    HuntResultsDialogState_004023b0_Product* state =
        reinterpret_cast<HuntResultsDialogState_004023b0_Product*>(
            GetWindowLongA(dialog, 8));

    switch (message) {
    case 0x0002:
        if (state != 0) {
            delete state;
            SetWindowLongA(dialog, 8, 0);
        }
        return 0;

    case 0x000f:
        if (state != 0) {
            OtPaintHuntResultsText_000027b0_Product(
                dialog,
                state->result_state);
        }
        return 1;

    case 0x0014:
        {
            OtDialogRect_Product update_rect;
            OtSelectDialogPalette_Product(
                reinterpret_cast<OtDialogDeviceContext_Product>(wparam));
            GetClientRect(dialog, &update_rect);
            FillRect(
                reinterpret_cast<OtDialogDeviceContext_Product>(wparam),
                &update_rect,
                g_sharedDialogBackgroundBrush_004390c0);
        }
        return 1;

    case 0x002b:
        if (state != 0) {
            return OtDrawOwnedBitmapButton_Product(
                reinterpret_cast<OtDialogDrawItem_Product*>(lparam),
                &state->continue_up,
                &state->continue_down);
        }
        return 0;

    case 0x0110:
        {
            OtDialogRect_Product dialog_rect;
            OtDialogRect_Product parent_rect;
            OtDialogPoint_Product center;

            GetWindowRect(dialog, &dialog_rect);
            GetClientRect(GetParent(dialog), &parent_rect);
            center.x = parent_rect.left +
                (parent_rect.right - parent_rect.left) / 2;
            center.y = parent_rect.top +
                (parent_rect.bottom - parent_rect.top) / 2;
            ClientToScreen(GetParent(dialog), &center);
            SetWindowPos(
                dialog,
                0,
                center.x - (dialog_rect.right - dialog_rect.left) / 2,
                center.y - (dialog_rect.bottom - dialog_rect.top) / 2,
                dialog_rect.right - dialog_rect.left,
                dialog_rect.bottom - dialog_rect.top,
                4);

            state = new HuntResultsDialogState_004023b0_Product;
            if (state == 0) {
                MessageBoxA(
                    GetParent(dialog),
                    g_huntResultsAllocationText_004023b0,
                    g_huntResultsAllocationCaption_004023b0,
                    0);
                PostQuitMessage(0);
                return 0;
            }

            state->result_state = reinterpret_cast<const void*>(lparam);
            state->continue_up.
                OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
                    g_applicationModule_00405a40_20260603,
                    0x2826);
            state->continue_down.
                OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
                    g_applicationModule_00405a40_20260603,
                    0x2827);
            OtResizeControl_RealCpp(
                dialog,
                300,
                state->continue_up.width,
                state->continue_up.height);
            SetWindowLongA(dialog, 8, reinterpret_cast<long>(state));
            SetFocus(GetDlgItem(dialog, 300));
            SendMessageA(dialog, 0x0401, 300, 0);
        }
        return 1;

    case 0x0111:
        if ((wparam & 0xffff) == 300) {
            EndDialog(dialog, 0);
            return 1;
        }
        return 0;

    case 0x0136:
        return OtPrepareDialogControlColor_Product(
            reinterpret_cast<OtDialogDeviceContext_Product>(wparam),
            g_optionMenuFont_004390d4_00405320,
            0);
    }

    return 0;
}

#pragma optimize("", on)
