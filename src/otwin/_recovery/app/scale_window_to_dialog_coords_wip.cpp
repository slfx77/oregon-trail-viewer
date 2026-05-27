// Readable no-ASM candidate for FUN_00401370_00001370.
//
// The target scales an existing child/window rectangle from pixels into the
// caller's 10x20 dialog-coordinate grid and moves the child with SetWindowPos.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HWND_00401370;
typedef long* LPRECT_00401370;
typedef long* LPPOINT_00401370;

extern "C" __declspec(dllimport) int __stdcall IsWindow(HWND_00401370 window);
extern "C" __declspec(dllimport) int __stdcall GetWindowRect(
    HWND_00401370 window,
    LPRECT_00401370 rect);
extern "C" __declspec(dllimport) int __stdcall ScreenToClient(
    HWND_00401370 window,
    LPPOINT_00401370 point);
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(
    HWND_00401370 window,
    HWND_00401370 insert_after,
    int x,
    int y,
    int cx,
    int cy,
    unsigned int flags);

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtScaleWindowToDialogCoords_00001370_Wip(
    HWND_00401370 parent,
    HWND_00401370 child,
    int width_scale,
    int height_scale)
{
    long rect[4];

    if (IsWindow(parent) != 0) {
        if (IsWindow(child) != 0) {
            GetWindowRect(child, rect);
            ScreenToClient(parent, rect);
            ScreenToClient(parent, rect + 2);

            rect[0] = (rect[0] * 10) / width_scale;
            rect[2] = (rect[2] * 10) / width_scale;
            rect[1] = (rect[1] * 20) / height_scale;
            rect[3] = (rect[3] * 20) / height_scale;

            SetWindowPos(
                child,
                0,
                rect[0],
                rect[1],
                rect[2] - rect[0],
                rect[3] - rect[1],
                4);
        }
    }
}

#pragma optimize("", on)
