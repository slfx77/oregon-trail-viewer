// Product-reachable semantic DLGPROC for the Willamette arrival screen at
// 0x0040fee0.

#include "../app/dialog_callback_runtime.h"

extern "C" __declspec(dllimport) long __stdcall GetWindowLongA(
    OtDialogHandle_Product window,
    int index);
extern "C" __declspec(dllimport) long __stdcall SetWindowLongA(
    OtDialogHandle_Product window,
    int index,
    long value);
extern "C" __declspec(dllimport) OtDialogHandle_Product __stdcall GetParent(
    OtDialogHandle_Product window);
extern "C" __declspec(dllimport) unsigned int __stdcall GetDialogBaseUnits();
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
extern "C" __declspec(dllimport) int __stdcall PostMessageA(
    OtDialogHandle_Product window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" __declspec(dllimport) int __stdcall DestroyWindow(
    OtDialogHandle_Product window);

extern "C" void* g_applicationModule_00405a40_20260603;
extern "C" int g_cdMediaMode_00439108;
extern "C" int g_titleThemeEnabled_004390ec;

extern "C" void __cdecl
OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
    OtDialogHandle_Product dialog,
    int control_id,
    int dialog_unit_width,
    int dialog_unit_height);
extern "C" void __cdecl OtResizeControl_RealCpp(
    OtDialogHandle_Product dialog,
    int control_id,
    int width,
    int height);
extern "C" int __cdecl OtSelectDialogCursor_0040d530_RealCpp(
    int busy,
    OtDialogHandle_Product window);
extern "C" void __cdecl OtOpenMidiAudioFileMaskClosed_0000cd60_RealCpp(
    OtDialogHandle_Product owner,
    const char* path);
extern "C" void __cdecl OtPlayMidiAudio_0000ced0_RealCpp(int restart);
extern "C" void __cdecl OtOpenWaveAudioFile_0000d110_RealCpp(
    OtDialogHandle_Product owner,
    const char* path);
extern "C" void __cdecl OtPlayWaveAudioDirectImport_0040d3e0_RealCpp();
extern "C" void __cdecl OtCloseMidiAudioDeviceNoAsm_0040ccf0_RealCpp();
extern "C" void __cdecl OtCloseWaveAudioDevice_0040d0a0_RealCpp();
extern "C" void __cdecl OtStopMidiAudioDirectImport_0040d010_RealCpp();
extern "C" void __cdecl OtStopWaveAudioDirectImport_0040d480_RealCpp();

#pragma pack(push, 1)
struct WillametteValleyArrivalDialogState_0040fee0_Product {
    PositionedBitmapDescriptorState_0040ba40 continue_up;
    PositionedBitmapDescriptorState_0040ba40 continue_down;
    PositionedBitmapDescriptorState_0040ba40 arrival_background;

    WillametteValleyArrivalDialogState_0040fee0_Product();
};
#pragma pack(pop)

typedef char OtWillametteArrivalStateSizeMustBe78[
    sizeof(WillametteValleyArrivalDialogState_0040fee0_Product) == 0x78
        ? 1
        : -1];

static const char g_willametteArrivalMidi_0040fee0[] = "land18.mid";
static const char g_willametteArrivalWave_0040fee0[] = "land18.wav";
static const char g_willametteArrivalAllocationText_0040fee0[] =
    "Unable to allocate dialog information.";
static const char g_willametteArrivalAllocationCaption_0040fee0[] =
    "WillVallDlgProc";

static void OtInitWillametteArrivalDialog_0040fee0(
    OtDialogHandle_Product dialog)
{
    OtDialogRect_Product parent_rect;
    unsigned int base_units;
    WillametteValleyArrivalDialogState_0040fee0_Product* state;

    GetClientRect(GetParent(dialog), &parent_rect);
    base_units = GetDialogBaseUnits();
    SetWindowPos(
        dialog,
        0,
        parent_rect.left + 10,
        parent_rect.top + 10,
        parent_rect.right - parent_rect.left - 20,
        parent_rect.bottom - parent_rect.top - 20,
        4);
    OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
        dialog,
        300,
        static_cast<unsigned short>(base_units),
        static_cast<unsigned short>(base_units >> 16));

    if (g_titleThemeEnabled_004390ec != 0) {
        if (g_cdMediaMode_00439108 == 0) {
            OtOpenMidiAudioFileMaskClosed_0000cd60_RealCpp(
                dialog,
                g_willametteArrivalMidi_0040fee0);
            OtPlayMidiAudio_0000ced0_RealCpp(0);
        } else {
            OtOpenWaveAudioFile_0000d110_RealCpp(
                dialog,
                g_willametteArrivalWave_0040fee0);
            OtPlayWaveAudioDirectImport_0040d3e0_RealCpp();
        }
    }

    state = new WillametteValleyArrivalDialogState_0040fee0_Product;
    if (state == 0) {
        MessageBoxA(
            GetParent(dialog),
            g_willametteArrivalAllocationText_0040fee0,
            g_willametteArrivalAllocationCaption_0040fee0,
            0);
        PostQuitMessage(0);
        return;
    }

    state->continue_up.OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        g_applicationModule_00405a40_20260603,
        0x2826);
    state->continue_down.OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        g_applicationModule_00405a40_20260603,
        0x2827);
    state->arrival_background.
        OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
            g_applicationModule_00405a40_20260603,
            0x445c);
    OtResizeControl_RealCpp(
        dialog,
        300,
        state->continue_up.width,
        state->continue_up.height);
    SetWindowLongA(dialog, 8, reinterpret_cast<long>(state));
    SetFocus(GetDlgItem(dialog, 300));
    SendMessageA(dialog, 0x0401, 300, 0);
}

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" int __stdcall
OtWillametteValleyArrivalDialogProc_0000fee0_Wip(
    OtDialogHandle_Product dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam)
{
    WillametteValleyArrivalDialogState_0040fee0_Product* state =
        reinterpret_cast<WillametteValleyArrivalDialogState_0040fee0_Product*>(
            GetWindowLongA(dialog, 8));

    switch (message) {
    case 0x0002:
        if (state != 0) {
            delete state;
            SetWindowLongA(dialog, 8, 0);
        }
        if (g_titleThemeEnabled_004390ec != 0) {
            if (g_cdMediaMode_00439108 == 0) {
                OtCloseMidiAudioDeviceNoAsm_0040ccf0_RealCpp();
            } else {
                OtCloseWaveAudioDevice_0040d0a0_RealCpp();
            }
        }
        return 1;

    case 0x000f:
        OtSetDialogBusyCursor_Product();
        OtPaintDialogBackground_Product(
            dialog,
            state != 0 ? &state->arrival_background : 0,
            g_sharedDialogBackgroundBrush_004390c0);
        SetFocus(GetDlgItem(dialog, 300));
        SendMessageA(dialog, 0x0401, 300, 0);
        OtRestoreDialogArrowCursor_Product();
        return 1;

    case 0x0014:
        return 1;

    case 0x0020:
        return OtSelectDialogCursor_0040d530_RealCpp(
            g_appBusyCursorActive_Product_004034d0,
            reinterpret_cast<OtDialogHandle_Product>(wparam));

    case 0x002b:
        if (state != 0) {
            return OtDrawOwnedBitmapButton_Product(
                reinterpret_cast<OtDialogDrawItem_Product*>(lparam),
                &state->continue_up,
                &state->continue_down);
        }
        return 0;

    case 0x0110:
        OtSetDialogBusyCursor_Product();
        g_activeScreenDialogWindow_00404dd0 = dialog;
        OtInitWillametteArrivalDialog_0040fee0(dialog);
        return 0;

    case 0x0111:
        if ((wparam & 0xffff) == 300 ||
            (wparam & 0xffff) == 0x012c) {
            PostMessageA(GetParent(dialog), 0x047c, 0, 0);
            DestroyWindow(dialog);
            g_activeScreenDialogWindow_00404dd0 = 0;
            return 1;
        }
        return 0;

    case 0x0136:
        return OtPrepareDialogControlColor_Product(
            reinterpret_cast<OtDialogDeviceContext_Product>(wparam),
            g_optionMenuFont_004390d4_00405320,
            0);

    case 0x0465:
        if (g_cdMediaMode_00439108 == 0) {
            OtStopMidiAudioDirectImport_0040d010_RealCpp();
        } else {
            OtStopWaveAudioDirectImport_0040d480_RealCpp();
        }
        return 1;

    case 0x046b:
        if (g_cdMediaMode_00439108 == 0) {
            OtCloseMidiAudioDeviceNoAsm_0040ccf0_RealCpp();
        } else {
            OtCloseWaveAudioDevice_0040d0a0_RealCpp();
        }
        return 1;
    }

    return 0;
}

#pragma optimize("", on)
