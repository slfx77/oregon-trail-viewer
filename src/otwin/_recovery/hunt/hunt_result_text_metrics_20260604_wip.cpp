// 2026-06-04 isolated semantic recovery probe for
// FUN_00402d50 / current OtHuntResultTextMetrics_00002d50_Wip.
//
// Default-disabled. Enable only for focused local diffs with:
//   /DOTWIN_ENABLE_HUNT_RESULT_TEXT_METRICS_20260604_WIP=1

#ifndef OTWIN_ENABLE_HUNT_RESULT_TEXT_METRICS_20260604_WIP
#define OTWIN_ENABLE_HUNT_RESULT_TEXT_METRICS_20260604_WIP 0
#endif

#if OTWIN_ENABLE_HUNT_RESULT_TEXT_METRICS_20260604_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

#pragma pack(push, 1)
struct OtRect_00002d50_20260604 {
    long left;
    long top;
    long right;
    long bottom;
};
#pragma pack(pop)

extern "C" __declspec(dllimport) int __stdcall GetWindowRect(
    void* window,
    OtRect_00002d50_20260604* rect);
extern "C" __declspec(dllimport) void* __stdcall GetDesktopWindow();
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(
    void* window,
    void* insert_after,
    int x,
    int y,
    int width,
    int height,
    unsigned int flags);
extern "C" __declspec(dllimport) void* __stdcall GetDlgItem(
    void* dialog,
    int control_id);
extern "C" __declspec(dllimport) void* __stdcall SetFocus(void* window);
extern "C" __declspec(dllimport) int __stdcall EndDialog(
    void* dialog,
    int result);
extern "C" __declspec(dllimport) void* __stdcall GetStockObject(int object_id);

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntWip(
    void* dialog,
    unsigned int message,
    unsigned int wParam,
    long lParam)
{
    OtRect_00002d50_20260604 dialog_rect;
    OtRect_00002d50_20260604 desktop_rect;
    int dialog_width;
    int dialog_height;
    int x;
    int y;
    unsigned int control_id;

    switch (message) {
    case 0x110:
        GetWindowRect(dialog, &dialog_rect);
        GetWindowRect(GetDesktopWindow(), &desktop_rect);

        dialog_width = (int)(dialog_rect.right - dialog_rect.left);
        dialog_height = (int)(dialog_rect.bottom - dialog_rect.top);
        x = (int)(desktop_rect.left +
            ((desktop_rect.right - desktop_rect.left - dialog_width) / 2));
        y = (int)(desktop_rect.top +
            ((desktop_rect.bottom - desktop_rect.top - dialog_height) / 2));

        SetWindowPos(dialog, 0, x, y, dialog_width, dialog_height, 4);
        SetFocus(GetDlgItem(dialog, 0x134));
        return 0;

    case 0x111:
        control_id = (unsigned short)wParam;
        if (control_id == 0x12d ||
            (control_id >= 0x134 && control_id <= 0x135)) {
            EndDialog(dialog, wParam);
            return 1;
        }
        return 0;

    case 0x136:
    case 0x138:
        return (int)GetStockObject(0);
    }

    return 0;
}

extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntAlt1(
    void* dialog,
    unsigned int message,
    unsigned int wParam,
    long lParam)
{
    OtRect_00002d50_20260604 dialog_rect;
    OtRect_00002d50_20260604 desktop_rect;
    unsigned int control_id;

    switch (message) {
    case 0x110:
        GetWindowRect(dialog, &dialog_rect);
        GetWindowRect(GetDesktopWindow(), &desktop_rect);
        SetWindowPos(
            dialog,
            0,
            desktop_rect.left +
                ((desktop_rect.right - desktop_rect.left -
                  (dialog_rect.right - dialog_rect.left)) / 2),
            desktop_rect.top +
                ((desktop_rect.bottom - desktop_rect.top -
                  (dialog_rect.bottom - dialog_rect.top)) / 2),
            dialog_rect.right - dialog_rect.left,
            dialog_rect.bottom - dialog_rect.top,
            4);
        SetFocus(GetDlgItem(dialog, 0x134));
        return 0;

    case 0x111:
        control_id = (unsigned short)wParam;
        if (control_id == 0x12d ||
            (control_id >= 0x134 && control_id <= 0x135)) {
            EndDialog(dialog, wParam);
            return 1;
        }
        return 0;

    case 0x136:
    case 0x138:
        return (int)GetStockObject(0);
    }

    return 0;
}

extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntAlt2(
    void* dialog,
    unsigned int message,
    unsigned int wParam,
    long lParam)
{
    OtRect_00002d50_20260604 dialog_rect;
    OtRect_00002d50_20260604 desktop_rect;
    int desktop_center_x;
    int desktop_center_y;
    int dialog_width;
    int dialog_height;
    unsigned int command;
    unsigned int control_id;

    switch (message) {
    case 0x110:
        GetWindowRect(dialog, &dialog_rect);
        GetWindowRect(GetDesktopWindow(), &desktop_rect);

        desktop_center_x =
            desktop_rect.left + ((desktop_rect.right - desktop_rect.left) / 2);
        desktop_center_y =
            desktop_rect.top + ((desktop_rect.bottom - desktop_rect.top) / 2);
        dialog_width = dialog_rect.right - dialog_rect.left;
        dialog_height = dialog_rect.bottom - dialog_rect.top;

        SetWindowPos(
            dialog,
            0,
            desktop_center_x - (dialog_width / 2),
            desktop_center_y - (dialog_height / 2),
            dialog_width,
            dialog_height,
            4);
        SetFocus(GetDlgItem(dialog, 0x134));
        return 0;

    case 0x111:
        command = wParam;
        control_id = (unsigned short)command;
        if (control_id == 0x12d) {
            EndDialog(dialog, command);
            return 1;
        }
        if (control_id >= 0x134 && control_id <= 0x135) {
            EndDialog(dialog, command);
            return 1;
        }
        return 0;

    case 0x136:
    case 0x138:
        return (int)GetStockObject(0);
    }

    return 0;
}

extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntAlt3(
    void* dialog,
    unsigned int message,
    unsigned int wParam,
    long lParam)
{
    OtRect_00002d50_20260604 dialog_rect;
    OtRect_00002d50_20260604 desktop_rect;
    register int desktop_center_x;
    register int desktop_center_y;
    unsigned int command;

    switch (message) {
    case 0x110:
        GetWindowRect(dialog, &dialog_rect);
        GetWindowRect(GetDesktopWindow(), &desktop_rect);

        desktop_center_x =
            desktop_rect.left + ((desktop_rect.right - desktop_rect.left) / 2);
        desktop_center_y =
            desktop_rect.top + ((desktop_rect.bottom - desktop_rect.top) / 2);

        SetWindowPos(
            dialog,
            0,
            desktop_center_x -
                ((dialog_rect.right - dialog_rect.left) / 2),
            desktop_center_y -
                ((dialog_rect.bottom - dialog_rect.top) / 2),
            dialog_rect.right - dialog_rect.left,
            dialog_rect.bottom - dialog_rect.top,
            4);
        SetFocus(GetDlgItem(dialog, 0x134));
        return 0;

    case 0x111:
        command = wParam;
        if ((unsigned short)command == 0x12d) {
            EndDialog(dialog, command);
            return 1;
        }
        if ((unsigned short)command >= 0x134 &&
            (unsigned short)command <= 0x135) {
            EndDialog(dialog, command);
            return 1;
        }
        return 0;

    case 0x136:
    case 0x138:
        return (int)GetStockObject(0);
    }

    return 0;
}

extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntAlt4(
    void* dialog,
    unsigned int message,
    unsigned int wParam,
    long lParam)
{
    OtRect_00002d50_20260604 dialog_rect;
    OtRect_00002d50_20260604 desktop_rect;
    register int desktop_center_x;
    register int desktop_center_y;
    unsigned int command;
    int control_id;

    switch (message) {
    case 0x110:
        GetWindowRect(dialog, &dialog_rect);
        GetWindowRect(GetDesktopWindow(), &desktop_rect);

        desktop_center_x =
            desktop_rect.left + ((desktop_rect.right - desktop_rect.left) / 2);
        desktop_center_y =
            desktop_rect.top + ((desktop_rect.bottom - desktop_rect.top) / 2);

        SetWindowPos(
            dialog,
            0,
            desktop_center_x -
                ((dialog_rect.right - dialog_rect.left) / 2),
            desktop_center_y -
                ((dialog_rect.bottom - dialog_rect.top) / 2),
            dialog_rect.right - dialog_rect.left,
            dialog_rect.bottom - dialog_rect.top,
            4);
        SetFocus(GetDlgItem(dialog, 0x134));
        return 0;

    case 0x111:
        command = wParam;
        control_id = (unsigned short)command;
        if (control_id != 0x12d) {
            if (control_id < 0x134 || control_id > 0x135) {
                return 0;
            }
            EndDialog(dialog, command);
            return 1;
        }
        EndDialog(dialog, command);
        return 1;

    case 0x136:
    case 0x138:
        return (int)GetStockObject(0);
    }

    return 0;
}

extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntAlt5(
    void* dialog,
    unsigned int message,
    unsigned int wParam,
    long lParam)
{
    OtRect_00002d50_20260604 dialog_rect;
    OtRect_00002d50_20260604 desktop_rect;
    register int desktop_center_x;
    register int desktop_center_y;
    int control_id;

    switch (message) {
    case 0x110:
        GetWindowRect(dialog, &dialog_rect);
        GetWindowRect(GetDesktopWindow(), &desktop_rect);

        desktop_center_x =
            desktop_rect.left + ((desktop_rect.right - desktop_rect.left) / 2);
        desktop_center_y =
            desktop_rect.top + ((desktop_rect.bottom - desktop_rect.top) / 2);

        SetWindowPos(
            dialog,
            0,
            desktop_center_x -
                ((dialog_rect.right - dialog_rect.left) / 2),
            desktop_center_y -
                ((dialog_rect.bottom - dialog_rect.top) / 2),
            dialog_rect.right - dialog_rect.left,
            dialog_rect.bottom - dialog_rect.top,
            4);
        SetFocus(GetDlgItem(dialog, 0x134));
        return 0;

    case 0x111:
        control_id = (unsigned short)wParam;
        if (control_id == 0x12d) {
            goto close_primary;
        }
        if (control_id < 0x134) {
            return 0;
        }
        if (control_id <= 0x135) {
            goto close_secondary;
        }
        return 0;

close_primary:
        EndDialog(dialog, wParam);
        return 1;

close_secondary:
        EndDialog(dialog, wParam);
        return 1;

    case 0x136:
    case 0x138:
        return (int)GetStockObject(0);
    }

    return 0;
}

extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntAlt6(
    void* dialog,
    unsigned int message,
    unsigned int wParam,
    long lParam)
{
    OtRect_00002d50_20260604 dialog_rect;
    OtRect_00002d50_20260604 desktop_rect;
    register int desktop_center_x;
    register int desktop_center_y;
    register unsigned int command;
    int control_id;

    switch (message) {
    case 0x110:
        GetWindowRect(dialog, &dialog_rect);
        GetWindowRect(GetDesktopWindow(), &desktop_rect);

        desktop_center_x =
            desktop_rect.left + ((desktop_rect.right - desktop_rect.left) / 2);
        desktop_center_y =
            desktop_rect.top + ((desktop_rect.bottom - desktop_rect.top) / 2);

        SetWindowPos(
            dialog,
            0,
            desktop_center_x -
                ((dialog_rect.right - dialog_rect.left) / 2),
            desktop_center_y -
                ((dialog_rect.bottom - dialog_rect.top) / 2),
            dialog_rect.right - dialog_rect.left,
            dialog_rect.bottom - dialog_rect.top,
            4);
        SetFocus(GetDlgItem(dialog, 0x134));
        return 0;

    case 0x111:
        command = wParam;
        control_id = (unsigned short)command;
        if (control_id != 0x12d) {
            if (control_id < 0x134) {
                return 0;
            }
            if (control_id <= 0x135) {
                goto close_secondary;
            }
            return 0;
        }
        EndDialog(dialog, command);
        return 1;

close_secondary:
        EndDialog(dialog, command);
        return 1;

    case 0x136:
    case 0x138:
        return (int)GetStockObject(0);
    }

    return 0;
}

extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntAlt7(
    void* dialog,
    unsigned int message,
    unsigned int wParam,
    long lParam)
{
    OtRect_00002d50_20260604 dialog_rect;
    OtRect_00002d50_20260604 desktop_rect;
    register int desktop_center_x;
    register int desktop_center_y;
    register unsigned int command;
    int control_id;

    switch (message) {
    case 0x110:
        GetWindowRect(dialog, &dialog_rect);
        GetWindowRect(GetDesktopWindow(), &desktop_rect);

        desktop_center_x =
            desktop_rect.left + ((desktop_rect.right - desktop_rect.left) / 2);
        desktop_center_y =
            desktop_rect.top + ((desktop_rect.bottom - desktop_rect.top) / 2);

        SetWindowPos(
            dialog,
            0,
            desktop_center_x -
                ((dialog_rect.right - dialog_rect.left) / 2),
            desktop_center_y -
                ((dialog_rect.bottom - dialog_rect.top) / 2),
            dialog_rect.right - dialog_rect.left,
            dialog_rect.bottom - dialog_rect.top,
            4);
        SetFocus(GetDlgItem(dialog, 0x134));
        return 0;

    case 0x111:
        command = wParam;
        control_id = (unsigned short)command;
        if (control_id == 0x12d) {
            goto close_primary;
        }
        if (control_id < 0x134) {
            goto reject_command;
        }
        if (control_id <= 0x135) {
            goto close_secondary;
        }

reject_command:
        return 0;

close_primary:
        EndDialog(dialog, command);
        return 1;

close_secondary:
        EndDialog(dialog, command);
        return 1;

    case 0x136:
    case 0x138:
        return (int)GetStockObject(0);
    }

    return 0;
}

extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntAlt8(
    void* dialog,
    unsigned int message,
    unsigned int wParam,
    long lParam)
{
    OtRect_00002d50_20260604 dialog_rect;
    OtRect_00002d50_20260604 desktop_rect;
    register int desktop_center_x;
    register int desktop_center_y;
    register unsigned int command;
    int control_id;

    switch (message) {
    case 0x110:
        GetWindowRect(dialog, &dialog_rect);
        GetWindowRect(GetDesktopWindow(), &desktop_rect);

        desktop_center_x =
            desktop_rect.left + ((desktop_rect.right - desktop_rect.left) / 2);
        desktop_center_y =
            desktop_rect.top + ((desktop_rect.bottom - desktop_rect.top) / 2);

        SetWindowPos(
            dialog,
            0,
            desktop_center_x -
                ((dialog_rect.right - dialog_rect.left) / 2),
            desktop_center_y -
                ((dialog_rect.bottom - dialog_rect.top) / 2),
            dialog_rect.right - dialog_rect.left,
            dialog_rect.bottom - dialog_rect.top,
            4);
        SetFocus(GetDlgItem(dialog, 0x134));
        return 0;

    case 0x111:
        command = wParam;
        control_id = (unsigned short)command;
        if (control_id != 0x12d) {
            if (control_id < 0x134) {
                goto reject_command;
            }
            if (control_id <= 0x135) {
                goto close_secondary;
            }
reject_command:
            return 0;
        }
        EndDialog(dialog, command);
        return 1;

close_secondary:
        EndDialog(dialog, command);
        return 1;

    case 0x136:
    case 0x138:
        return (int)GetStockObject(0);
    }

    return 0;
}

extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntAlt9(
    void* dialog,
    unsigned int message,
    unsigned int wParam,
    long lParam)
{
    OtRect_00002d50_20260604 dialog_rect;
    OtRect_00002d50_20260604 desktop_rect;
    register int desktop_center_x;
    register int desktop_center_y;
    register unsigned int command;
    register int control_id;

    switch (message) {
    case 0x110:
        GetWindowRect(dialog, &dialog_rect);
        GetWindowRect(GetDesktopWindow(), &desktop_rect);

        desktop_center_x =
            desktop_rect.left + ((desktop_rect.right - desktop_rect.left) / 2);
        desktop_center_y =
            desktop_rect.top + ((desktop_rect.bottom - desktop_rect.top) / 2);

        SetWindowPos(
            dialog,
            0,
            desktop_center_x -
                ((dialog_rect.right - dialog_rect.left) / 2),
            desktop_center_y -
                ((dialog_rect.bottom - dialog_rect.top) / 2),
            dialog_rect.right - dialog_rect.left,
            dialog_rect.bottom - dialog_rect.top,
            4);
        SetFocus(GetDlgItem(dialog, 0x134));
        return 0;

    case 0x111:
        command = wParam;
        control_id = (unsigned short)command;
        if (control_id != 0x12d) {
            if (control_id < 0x134) {
                goto reject_command;
            }
            if (control_id <= 0x135) {
                goto close_secondary;
            }
reject_command:
            return 0;
        }
        EndDialog(dialog, command);
        return 1;

close_secondary:
        EndDialog(dialog, command);
        return 1;

    case 0x136:
    case 0x138:
        return (int)GetStockObject(0);
    }

    return 0;
}

extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntAlt10(
    void* dialog,
    unsigned int message,
    unsigned int wParam,
    long lParam)
{
    OtRect_00002d50_20260604 dialog_rect;
    OtRect_00002d50_20260604 desktop_rect;
    register int desktop_center_x;
    register int desktop_center_y;
    register unsigned int command;
    int control_id;

    switch (message) {
    case 0x110:
        GetWindowRect(dialog, &dialog_rect);
        GetWindowRect(GetDesktopWindow(), &desktop_rect);

        desktop_center_x =
            desktop_rect.left + ((desktop_rect.right - desktop_rect.left) / 2);
        desktop_center_y =
            desktop_rect.top + ((desktop_rect.bottom - desktop_rect.top) / 2);

        SetWindowPos(
            dialog,
            0,
            desktop_center_x -
                ((dialog_rect.right - dialog_rect.left) / 2),
            desktop_center_y -
                ((dialog_rect.bottom - dialog_rect.top) / 2),
            dialog_rect.right - dialog_rect.left,
            dialog_rect.bottom - dialog_rect.top,
            4);
        SetFocus(GetDlgItem(dialog, 0x134));
        return 0;

    case 0x111:
        command = wParam;
        control_id = (unsigned short)command;
        if (control_id == 0x12d) {
            goto close_primary;
        }
        if (control_id < 0x134) {
            goto reject_command;
        }
        if (control_id > 0x135) {
            goto reject_command;
        }
        goto close_secondary;

reject_command:
        return 0;

close_primary:
        EndDialog(dialog, command);
        return 1;

close_secondary:
        EndDialog(dialog, command);
        return 1;

    case 0x136:
    case 0x138:
        return (int)GetStockObject(0);
    }

    return 0;
}

extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntAlt11(
    void* dialog,
    unsigned int message,
    unsigned int wParam,
    long lParam)
{
    OtRect_00002d50_20260604 dialog_rect;
    OtRect_00002d50_20260604 desktop_rect;
    register int desktop_center_x;
    register int desktop_center_y;
    register unsigned int command;
    int control_id;

    switch (message) {
    case 0x110:
        GetWindowRect(dialog, &dialog_rect);
        GetWindowRect(GetDesktopWindow(), &desktop_rect);

        desktop_center_x =
            desktop_rect.left + ((desktop_rect.right - desktop_rect.left) / 2);
        desktop_center_y =
            desktop_rect.top + ((desktop_rect.bottom - desktop_rect.top) / 2);

        SetWindowPos(
            dialog,
            0,
            desktop_center_x -
                ((dialog_rect.right - dialog_rect.left) / 2),
            desktop_center_y -
                ((dialog_rect.bottom - dialog_rect.top) / 2),
            dialog_rect.right - dialog_rect.left,
            dialog_rect.bottom - dialog_rect.top,
            4);
        SetFocus(GetDlgItem(dialog, 0x134));
        return 0;

    case 0x111:
        command = wParam;
        control_id = (unsigned short)command;
        if (control_id == 0x12d) {
            goto close_primary;
        }
        if (control_id < 0x134) {
            goto reject_command;
        }
        if (control_id <= 0x135) {
            goto close_secondary;
        }

reject_command:
        return 0;

close_primary:
        EndDialog(dialog, command);
        return 1;

close_secondary:
        EndDialog(dialog, command);
        return 1;

    case 0x136:
    case 0x138:
        return (int)GetStockObject(0);
    }

    return 0;
}

extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntAlt12(
    void* dialog,
    unsigned int message,
    unsigned int wParam,
    long lParam)
{
    OtRect_00002d50_20260604 dialog_rect;
    OtRect_00002d50_20260604 desktop_rect;
    register int desktop_center_x;
    register int desktop_center_y;
    register unsigned int command;
    int control_id;

    switch (message) {
    case 0x110:
        GetWindowRect(dialog, &dialog_rect);
        GetWindowRect(GetDesktopWindow(), &desktop_rect);

        desktop_center_x =
            desktop_rect.left + ((desktop_rect.right - desktop_rect.left) / 2);
        desktop_center_y =
            desktop_rect.top + ((desktop_rect.bottom - desktop_rect.top) / 2);

        SetWindowPos(
            dialog,
            0,
            desktop_center_x -
                ((dialog_rect.right - dialog_rect.left) / 2),
            desktop_center_y -
                ((dialog_rect.bottom - dialog_rect.top) / 2),
            dialog_rect.right - dialog_rect.left,
            dialog_rect.bottom - dialog_rect.top,
            4);
        SetFocus(GetDlgItem(dialog, 0x134));
        return 0;

    case 0x111:
        command = wParam;
        control_id = (unsigned short)command;
        if (control_id != 0x12d) {
            if (control_id < 0x134) {
                goto reject_command;
            }
            if (control_id > 0x135) {
                goto reject_command;
            }
            EndDialog(dialog, command);
            return 1;
reject_command:
            return 0;
        }
        EndDialog(dialog, command);
        return 1;

    case 0x136:
    case 0x138:
        return (int)GetStockObject(0);
    }

    return 0;
}

extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntAlt13(
    void* dialog,
    unsigned int message,
    unsigned int wParam,
    long lParam)
{
    OtRect_00002d50_20260604 dialog_rect;
    OtRect_00002d50_20260604 desktop_rect;
    register int desktop_center_x;
    register int desktop_center_y;
    register unsigned int command;

    switch (message) {
    case 0x110:
        GetWindowRect(dialog, &dialog_rect);
        GetWindowRect(GetDesktopWindow(), &desktop_rect);

        desktop_center_x =
            desktop_rect.left + ((desktop_rect.right - desktop_rect.left) / 2);
        desktop_center_y =
            desktop_rect.top + ((desktop_rect.bottom - desktop_rect.top) / 2);

        SetWindowPos(
            dialog,
            0,
            desktop_center_x -
                ((dialog_rect.right - dialog_rect.left) / 2),
            desktop_center_y -
                ((dialog_rect.bottom - dialog_rect.top) / 2),
            dialog_rect.right - dialog_rect.left,
            dialog_rect.bottom - dialog_rect.top,
            4);
        SetFocus(GetDlgItem(dialog, 0x134));
        return 0;

    case 0x111:
        command = wParam;
        switch ((unsigned short)command) {
        case 0x12d:
            EndDialog(dialog, command);
            return 1;

        case 0x134:
        case 0x135:
            EndDialog(dialog, command);
            return 1;
        }
        return 0;

    case 0x136:
    case 0x138:
        return (int)GetStockObject(0);
    }

    return 0;
}

// Mask-clean source-shape candidate as of 2026-06-04.
extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntAlt14(
    void* dialog,
    unsigned int message,
    unsigned int wParam,
    long lParam)
{
    OtRect_00002d50_20260604 dialog_rect;
    OtRect_00002d50_20260604 desktop_rect;
    register int desktop_center_x;
    register int desktop_center_y;
    register unsigned int command;
    int control_id;

    switch (message) {
    case 0x110:
        GetWindowRect(dialog, &dialog_rect);
        GetWindowRect(GetDesktopWindow(), &desktop_rect);

        desktop_center_x =
            desktop_rect.left + ((desktop_rect.right - desktop_rect.left) / 2);
        desktop_center_y =
            desktop_rect.top + ((desktop_rect.bottom - desktop_rect.top) / 2);

        SetWindowPos(
            dialog,
            0,
            desktop_center_x -
                ((dialog_rect.right - dialog_rect.left) / 2),
            desktop_center_y -
                ((dialog_rect.bottom - dialog_rect.top) / 2),
            dialog_rect.right - dialog_rect.left,
            dialog_rect.bottom - dialog_rect.top,
            4);
        SetFocus(GetDlgItem(dialog, 0x134));
        return 0;

    case 0x111:
        command = wParam;
        control_id = (unsigned short)command;
        switch (control_id) {
        case 0x12d:
            EndDialog(dialog, command);
            return 1;

        case 0x134:
        case 0x135:
            EndDialog(dialog, command);
            return 1;
        }
        return 0;

    case 0x136:
    case 0x138:
        return (int)GetStockObject(0);
    }

    return 0;
}

extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntAlt15(
    void* dialog,
    unsigned int message,
    unsigned int wParam,
    long lParam)
{
    OtRect_00002d50_20260604 dialog_rect;
    OtRect_00002d50_20260604 desktop_rect;
    register int desktop_center_x;
    register int desktop_center_y;
    register unsigned int command;
    int control_id;

    switch (message) {
    case 0x110:
        GetWindowRect(dialog, &dialog_rect);
        GetWindowRect(GetDesktopWindow(), &desktop_rect);

        desktop_center_x =
            desktop_rect.left + ((desktop_rect.right - desktop_rect.left) / 2);
        desktop_center_y =
            desktop_rect.top + ((desktop_rect.bottom - desktop_rect.top) / 2);

        SetWindowPos(
            dialog,
            0,
            desktop_center_x -
                ((dialog_rect.right - dialog_rect.left) / 2),
            desktop_center_y -
                ((dialog_rect.bottom - dialog_rect.top) / 2),
            dialog_rect.right - dialog_rect.left,
            dialog_rect.bottom - dialog_rect.top,
            4);
        SetFocus(GetDlgItem(dialog, 0x134));
        return 0;

    case 0x111:
        command = wParam;
        control_id = (unsigned short)command;
        if (control_id != 0x12d) {
            if (control_id >= 0x134 && control_id <= 0x135) {
                EndDialog(dialog, command);
                return 1;
            }
            return 0;
        }
        EndDialog(dialog, command);
        return 1;

    case 0x136:
    case 0x138:
        return (int)GetStockObject(0);
    }

    return 0;
}

extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntAlt16(
    void* dialog,
    unsigned int message,
    unsigned int wParam,
    long lParam)
{
    OtRect_00002d50_20260604 dialog_rect;
    OtRect_00002d50_20260604 desktop_rect;
    register int desktop_center_x;
    register int desktop_center_y;
    register unsigned int command;
    int control_id;

    switch (message) {
    case 0x110:
        GetWindowRect(dialog, &dialog_rect);
        GetWindowRect(GetDesktopWindow(), &desktop_rect);

        desktop_center_x =
            desktop_rect.left + ((desktop_rect.right - desktop_rect.left) / 2);
        desktop_center_y =
            desktop_rect.top + ((desktop_rect.bottom - desktop_rect.top) / 2);

        SetWindowPos(
            dialog,
            0,
            desktop_center_x -
                ((dialog_rect.right - dialog_rect.left) / 2),
            desktop_center_y -
                ((dialog_rect.bottom - dialog_rect.top) / 2),
            dialog_rect.right - dialog_rect.left,
            dialog_rect.bottom - dialog_rect.top,
            4);
        SetFocus(GetDlgItem(dialog, 0x134));
        return 0;

    case 0x111:
        command = wParam;
        control_id = (unsigned short)command;
        if (control_id != 0x12d) {
            if (control_id < 0x134 || control_id > 0x135) {
                goto reject_command;
            }
            goto close_secondary;
        }
        EndDialog(dialog, command);
        return 1;

reject_command:
        return 0;

close_secondary:
        EndDialog(dialog, command);
        return 1;

    case 0x136:
    case 0x138:
        return (int)GetStockObject(0);
    }

    return 0;
}

#pragma optimize("", on)

#endif
