// Isolated semantic recovery for FUN_00430350 / trail-game shutdown dialog.
//
// Disabled by default so the accepted scaffold row remains stable while the
// source shape is iterated against the original VC4 bytes.

#if defined(OTWIN_ENABLE_TRAIL_GAME_SHUTDOWN_SEQUENCE_20260605_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_00430350;
typedef void* HGDIOBJ_00430350;
typedef unsigned int UINT_00430350;
typedef unsigned int WPARAM_00430350;
typedef long LPARAM_00430350;
typedef long LRESULT_00430350;
typedef long LONG_00430350;

struct TrailLeaderboardProfileList_0042ff00 {
    int count;
    char entries[10][31];

    void OtSaveLeaderboardProfile_0042ff00_RealCpp();
};

struct TrailOverlayCaptionState_0042fe90_Wip {
    int line_count;
    char resource_text[310];

    int OtFormatTrailOverlayCaption_0042fe90_Wip4();
};

struct RiverRecordTable_0042fd20 {
    int count;

    void OtRemoveRiverRecordAt_0042fd20_RealCpp(int index);
};

extern "C" void __cdecl OtTrailGameMenuDispatch_00030000_Wip(
    HWND_00430350 window,
    LPARAM_00430350 draw_item);
extern "C" void __cdecl OtTrailGameModalTransition_00030180_Wip(
    HWND_00430350 window);
extern "C" void __cdecl OtSmallFn_00430730(void* block);

extern "C" __declspec(dllimport) LONG_00430350 __stdcall GetWindowLongA(
    HWND_00430350 window,
    int index);
extern "C" __declspec(dllimport) HWND_00430350 __stdcall GetParent(
    HWND_00430350 window);
extern "C" __declspec(dllimport) LRESULT_00430350 __stdcall SendMessageA(
    HWND_00430350 window,
    UINT_00430350 message,
    WPARAM_00430350 wparam,
    LPARAM_00430350 lparam);
extern "C" __declspec(dllimport) int __stdcall EndDialog(
    HWND_00430350 dialog,
    int result);
extern "C" __declspec(dllimport) HWND_00430350 __stdcall GetDlgItem(
    HWND_00430350 dialog,
    int control_id);
extern "C" __declspec(dllimport) HGDIOBJ_00430350 __stdcall GetStockObject(
    int object_id);
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" HGDIOBJ_00430350 __stdcall
OtTrailGameShutdownSequence_00030350_20260605_Wip(
    HWND_00430350 dialog,
    UINT_00430350 message,
    WPARAM_00430350 command,
    LPARAM_00430350 lparam)
{
    WPARAM_00430350 selected_items[10];

    if (message <= 0x110) {
        if (message != 0x110) {
            if (message != 0x2b) {
                return 0;
            }

            goto draw_item;
        }

        goto init_dialog;
    }

    if (message == 0x111) {
        register int* state;

        state = (int*)GetWindowLongA(dialog, 8);

        switch ((unsigned short)command) {
        case 0x12c:
            ((TrailLeaderboardProfileList_0042ff00*)state)->
                OtSaveLeaderboardProfile_0042ff00_RealCpp();
            OtSmallFn_00430730(state);
            SendMessageA(GetParent(dialog), 0x47f, 0, 0);
            EndDialog(dialog, 1);
            return (HGDIOBJ_00430350)1;

        case 0x12d:
            OtSmallFn_00430730(state);
            EndDialog(dialog, 1);
            return (HGDIOBJ_00430350)1;

        case 0x12f: {
            register int index;
            register HWND_00430350 listbox;

            ((TrailOverlayCaptionState_0042fe90_Wip*)state)->
                OtFormatTrailOverlayCaption_0042fe90_Wip4();
            listbox = GetDlgItem(dialog, 500);
            index = 0;
            SendMessageA(listbox, 0x184, 0, 0);

            if (*state > index) {
                do {
                    ++index;
                    SendMessageA(listbox, 0x180, 0, 0);
                } while (index < *state);
            }
            return (HGDIOBJ_00430350)1;
        }

        case 0x130: {
            register int index;
            register HWND_00430350 listbox;
            register int selected_count;

            listbox = GetDlgItem(dialog, 500);
            selected_count = (int)SendMessageA(
                listbox,
                0x191,
                10,
                (LPARAM_00430350)selected_items);
            index = 0;

            if (selected_count > 0) {
                do {
                    WPARAM_00430350* item;
                    int remaining;

                    SendMessageA(listbox, 0x182, selected_items[index], 0);
                    ++index;
                    ((RiverRecordTable_0042fd20*)state)->
                        OtRemoveRiverRecordAt_0042fd20_RealCpp(
                            selected_items[index - 1]);

                    if (selected_count <= index) {
                        return (HGDIOBJ_00430350)1;
                    }

                    item = selected_items + index;
                    remaining = selected_count - index;
                    do {
                        --*item;
                        ++item;
                        --remaining;
                    } while (remaining != 0);
                } while (index < selected_count);
            }
            return (HGDIOBJ_00430350)1;
        }

        default:
            return (HGDIOBJ_00430350)1;
        }
    }

    if (message == 0x136) {
        return GetStockObject(0);
    }

    return 0;

draw_item:
    OtTrailGameMenuDispatch_00030000_Wip(dialog, lparam);
    return (HGDIOBJ_00430350)1;

init_dialog:
    OtTrailGameModalTransition_00030180_Wip(dialog);
    return (HGDIOBJ_00430350)1;
}

#pragma optimize("", on)

#endif
