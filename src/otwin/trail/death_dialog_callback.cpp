// Product-reachable semantic DLGPROC for OtDeathDialogProc @ 0x00410da0.

#include "../app/dialog_callback_runtime.h"

typedef int (__stdcall *OtDialogProc_Product)(
    OtDialogHandle_Product,
    unsigned int,
    unsigned int,
    long);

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
extern "C" __declspec(dllimport) OtDialogHandle_Product __stdcall GetDlgItem(
    OtDialogHandle_Product dialog,
    int control_id);
extern "C" __declspec(dllimport) int __stdcall ShowWindow(
    OtDialogHandle_Product window,
    int show_command);
extern "C" __declspec(dllimport) OtDialogHandle_Product __stdcall SetFocus(
    OtDialogHandle_Product window);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(
    OtDialogHandle_Product window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    OtDialogHandle_Product window,
    const char* text,
    const char* caption,
    unsigned int type);
extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(int exit_code);
extern "C" __declspec(dllimport) int __stdcall PostMessageA(
    OtDialogHandle_Product window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" __declspec(dllimport) int __stdcall EndDialog(
    OtDialogHandle_Product dialog,
    int result);
extern "C" __declspec(dllimport) int __stdcall DialogBoxParamA(
    void* instance,
    const void* template_name,
    OtDialogHandle_Product parent,
    OtDialogProc_Product dialog_proc,
    long init_param);
extern "C" __declspec(dllimport) void* __stdcall GetStockObject(int object_id);

extern "C" void* g_applicationModule_00405a40_20260603;
extern "C" int g_cdMediaMode_00439108;
extern "C" int g_titleThemeEnabled_004390ec;
extern "C" int g_graveSitesEnabled_004390f4;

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
struct DeathDialogState_00410da0_Product {
    PositionedBitmapDescriptorState_0040ba40 epitaph_up;
    PositionedBitmapDescriptorState_0040ba40 epitaph_down;
    PositionedBitmapDescriptorState_0040ba40 alternate_up;
    PositionedBitmapDescriptorState_0040ba40 alternate_down;
    PositionedBitmapDescriptorState_0040ba40 continue_up;
    PositionedBitmapDescriptorState_0040ba40 continue_down;
    PositionedBitmapDescriptorState_0040ba40 death_background;

    DeathDialogState_00410da0_Product();
};
#pragma pack(pop)

typedef char OtDeathStateSizeMustBe118[
    sizeof(DeathDialogState_00410da0_Product) == 0x118 ? 1 : -1];

static const char g_deathMidiPath_00410da0[] = "bury.mid";
static const char g_deathWavePath_00410da0[] = "deathsng.wav";
static const char g_deathAllocationText_00410da0[] =
    "Unable to allocate dialog information.";
static const char g_deathAllocationCaption_00410da0[] = "DeathDlgProc";

static int __stdcall OtDeathEpitaphDialogProc_ProductAdapter(
    OtDialogHandle_Product dialog,
    unsigned int message,
    unsigned int wparam,
    long)
{
    if (message == 0x0110) {
        SetFocus(GetDlgItem(dialog, 300));
        return 0;
    }
    if (message == 0x0111) {
        unsigned int control_id = wparam & 0xffff;
        if (control_id == 300 || control_id == 1 || control_id == 2) {
            EndDialog(dialog, control_id == 2 ? 0 : 1);
            return 1;
        }
    }
    if (message == 0x0138 || message == 0x0136) {
        return OtPrepareDialogControlColor_Product(
            reinterpret_cast<OtDialogDeviceContext_Product>(wparam),
            g_optionMenuFont_004390d4_00405320,
            0);
    }
    return 0;
}

static void OtInitDeathDialog_00410da0(
    OtDialogHandle_Product dialog,
    long init_param)
{
    OtDialogRect_Product parent_rect;
    unsigned int base_units;
    DeathDialogState_00410da0_Product* state;
    int show_epitaph;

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
        dialog, 0x4652,
        static_cast<unsigned short>(base_units),
        static_cast<unsigned short>(base_units >> 16));
    OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
        dialog, 0x4653,
        static_cast<unsigned short>(base_units),
        static_cast<unsigned short>(base_units >> 16));
    OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
        dialog, 18000,
        static_cast<unsigned short>(base_units),
        static_cast<unsigned short>(base_units >> 16));
    OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
        dialog, 0x0134,
        static_cast<unsigned short>(base_units),
        static_cast<unsigned short>(base_units >> 16));
    OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
        dialog, 0x0135,
        static_cast<unsigned short>(base_units),
        static_cast<unsigned short>(base_units >> 16));
    OtScaleDialogChildFromDialogUnits_00401290_DirectImport(
        dialog, 300,
        static_cast<unsigned short>(base_units),
        static_cast<unsigned short>(base_units >> 16));

    show_epitaph = init_param == 7 && g_graveSitesEnabled_004390f4 != 0;
    ShowWindow(GetDlgItem(dialog, 18000), show_epitaph ? 5 : 0);
    ShowWindow(GetDlgItem(dialog, 0x0134), show_epitaph ? 5 : 0);
    ShowWindow(GetDlgItem(dialog, 0x0135), show_epitaph ? 5 : 0);
    ShowWindow(GetDlgItem(dialog, 300), show_epitaph ? 0 : 5);
    if (!show_epitaph) {
        SetFocus(GetDlgItem(dialog, 300));
        SendMessageA(dialog, 0x0401, 300, 0);
    }

    if (g_titleThemeEnabled_004390ec != 0) {
        if (g_cdMediaMode_00439108 == 0) {
            OtOpenMidiAudioFileMaskClosed_0000cd60_RealCpp(
                dialog,
                g_deathMidiPath_00410da0);
            OtPlayMidiAudio_0000ced0_RealCpp(0);
        } else {
            OtOpenWaveAudioFile_0000d110_RealCpp(
                dialog,
                g_deathWavePath_00410da0);
            OtPlayWaveAudioDirectImport_0040d3e0_RealCpp();
        }
    }

    state = new DeathDialogState_00410da0_Product;
    if (state == 0) {
        MessageBoxA(
            GetParent(dialog),
            g_deathAllocationText_00410da0,
            g_deathAllocationCaption_00410da0,
            0);
        PostQuitMessage(0);
        return;
    }

    state->epitaph_up.OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        g_applicationModule_00405a40_20260603, 0x284d);
    state->epitaph_down.OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        g_applicationModule_00405a40_20260603, 0x284e);
    state->alternate_up.OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        g_applicationModule_00405a40_20260603, 0x284f);
    state->alternate_down.OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        g_applicationModule_00405a40_20260603, 0x2850);
    state->continue_up.OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        g_applicationModule_00405a40_20260603, 0x2851);
    state->continue_down.OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
        g_applicationModule_00405a40_20260603, 0x2852);
    state->death_background.
        OtLoadPositionedBitmapDescriptor_0040ba40_RealCpp(
            g_applicationModule_00405a40_20260603, 0x4651);
    state->death_background.
        OtLoadIndexedBitmapFromResource_0040b870_ProductWip(
            g_applicationModule_00405a40_20260603,
            static_cast<short>(0x3cd6),
            0, 0, 0, 0);

    OtResizeControl_RealCpp(
        dialog, 300, state->continue_up.width, state->continue_up.height);
    OtResizeControl_RealCpp(
        dialog, 0x0135, state->alternate_up.width, state->alternate_up.height);
    OtResizeControl_RealCpp(
        dialog, 0x0134, state->epitaph_up.width, state->epitaph_up.height);
    SetWindowLongA(dialog, 8, reinterpret_cast<long>(state));
}

static void OtLeaveDeathDialog_00410da0(OtDialogHandle_Product dialog)
{
    PostMessageA(GetParent(dialog), 0x046d, 0, 0);
    EndDialog(dialog, 0);
    g_activeScreenDialogWindow_00404dd0 = 0;
}

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" int __stdcall OtDeathDialogProc_00010da0_Wip(
    OtDialogHandle_Product dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam)
{
    DeathDialogState_00410da0_Product* state =
        reinterpret_cast<DeathDialogState_00410da0_Product*>(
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
            state != 0 ? &state->death_background : 0,
            GetStockObject(4));
        OtRestoreDialogArrowCursor_Product();
        return 1;

    case 0x0014:
        return 1;

    case 0x0020:
        return OtSelectDialogCursor_0040d530_RealCpp(
            g_appBusyCursorActive_Product_004034d0,
            reinterpret_cast<OtDialogHandle_Product>(wparam));

    case 0x002b:
        if (state == 0) {
            return 0;
        }
        switch (wparam & 0xffff) {
        case 0x0134:
            return OtDrawOwnedBitmapButton_Product(
                reinterpret_cast<OtDialogDrawItem_Product*>(lparam),
                &state->epitaph_up,
                &state->epitaph_down);
        case 0x0135:
            return OtDrawOwnedBitmapButton_Product(
                reinterpret_cast<OtDialogDrawItem_Product*>(lparam),
                &state->alternate_up,
                &state->alternate_down);
        case 0x012c:
            return OtDrawOwnedBitmapButton_Product(
                reinterpret_cast<OtDialogDrawItem_Product*>(lparam),
                &state->continue_up,
                &state->continue_down);
        }
        return 1;

    case 0x0110:
        OtSetDialogBusyCursor_Product();
        g_activeScreenDialogWindow_00404dd0 = dialog;
        OtInitDeathDialog_00410da0(dialog, lparam);
        return 0;

    case 0x0111:
        switch (wparam & 0xffff) {
        case 0x0134:
            if (g_titleThemeEnabled_004390ec != 0) {
                if (g_cdMediaMode_00439108 == 0) {
                    OtCloseMidiAudioDeviceNoAsm_0040ccf0_RealCpp();
                } else {
                    OtCloseWaveAudioDevice_0040d0a0_RealCpp();
                }
            }
            DialogBoxParamA(
                g_applicationModule_00405a40_20260603,
                reinterpret_cast<const void*>(0x00de),
                dialog,
                OtDeathEpitaphDialogProc_ProductAdapter,
                0);
            OtLeaveDeathDialog_00410da0(dialog);
            return 1;
        case 0x0135:
        case 300:
            OtLeaveDeathDialog_00410da0(dialog);
            return 1;
        }
        return 1;

    case 0x0136:
        OtSelectDialogPalette_Product(
            reinterpret_cast<OtDialogDeviceContext_Product>(wparam));
        return reinterpret_cast<int>(GetStockObject(4));

    case 0x0138:
        OtSelectDialogPalette_Product(
            reinterpret_cast<OtDialogDeviceContext_Product>(wparam));
        SelectObject(
            reinterpret_cast<OtDialogDeviceContext_Product>(wparam),
            g_optionMenuFont_004390d4_00405320);
        SetBkMode(
            reinterpret_cast<OtDialogDeviceContext_Product>(wparam),
            1);
        SetTextColor(
            reinterpret_cast<OtDialogDeviceContext_Product>(wparam),
            0x00ffffff);
        return reinterpret_cast<int>(GetStockObject(4));

    case 0x0465:
        if (g_titleThemeEnabled_004390ec != 0) {
            if (g_cdMediaMode_00439108 == 0) {
                OtStopMidiAudioDirectImport_0040d010_RealCpp();
            } else {
                OtStopWaveAudioDirectImport_0040d480_RealCpp();
            }
        }
        return 1;
    }

    return 0;
}

#pragma optimize("", on)
