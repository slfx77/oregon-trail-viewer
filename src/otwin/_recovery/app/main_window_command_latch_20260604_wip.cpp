// Focused semantic recovery for FUN_00404950 @ 0x00404950.
//
// Default-disabled so normal match-candidate builds do not add another active
// WIP symbol. Enable only for focused comparison builds:
//   -ExtraCompileFlags /DOTWIN_ENABLE_MAIN_WINDOW_COMMAND_LATCH_20260604

#if defined(OTWIN_ENABLE_MAIN_WINDOW_COMMAND_LATCH_20260604)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#include <stdio.h>
#include <string.h>

extern "C" FILE* __cdecl _fsopen(
    const char* file_name,
    const char* mode,
    int share_flag);

extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(
    void* dc,
    unsigned long color);
extern "C" __declspec(dllimport) unsigned int __stdcall SetTextAlign(
    void* dc,
    unsigned int flags);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(
    void* dc,
    int mode);
extern "C" __declspec(dllimport) int __stdcall TextOutA(
    void* dc,
    int x,
    int y,
    const char* text,
    int text_length);
extern "C" __declspec(dllimport) void __stdcall FatalAppExitA(
    unsigned int action,
    const char* message);

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "kernel32.lib")

extern "C" unsigned int __cdecl strlen(const char* text);
#pragma intrinsic(strlen)

typedef void (__stdcall *FatalAppExitFn_00404950_20260604)(
    unsigned int action,
    const char* message);
typedef int (__stdcall *SetBkModeFn_00404950_20260604)(
    void* dc,
    int mode);
typedef int (__stdcall *TextOutAFn_00404950_20260604)(
    void* dc,
    int x,
    int y,
    const char* text,
    int text_length);

extern "C" FatalAppExitFn_00404950_20260604
    PTR_FatalAppExitA_Open_00404950_20260604 = 0;
extern "C" FatalAppExitFn_00404950_20260604
    PTR_FatalAppExitA_Common_00404950_20260604 = 0;
extern "C" SetBkModeFn_00404950_20260604 PTR_SetBkMode_00404950_20260604 = 0;
extern "C" TextOutAFn_00404950_20260604 PTR_TextOutA_00404950_20260604 = 0;

extern "C" const char g_productPfName_00404950_20260604[] = "product.pf";
extern "C" const char g_productPfMode_00404950_20260604[] = "rb";
extern "C" const char g_unableToOpenProductPf_00404950_20260604[] =
    "Unable to open PRODUCT.PF.";
extern "C" const char g_unableToReadProductPf_00404950_20260604[] =
    "Unable to read PRODUCT.PF.";
extern "C" const char g_productNeedsIdented_00404950_20260604[] =
    "This product needs to be idented with the MECC Copy/Label Utility.";
extern "C" const char g_licensedToPrefix_00404950_20260604[] = "Licensed to:";

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtMainWindowCommandLatch_00004950_ProductPf_20260604_Wip(
    void* dc)
{
    char product_record[0x15e];
    register FILE* product_file;
    register FatalAppExitFn_00404950_20260604 fatal_exit;
    char* licensed_name;
    register void* device_context;
    register SetBkModeFn_00404950_20260604 set_bk_mode;
    register TextOutAFn_00404950_20260604 text_out;

    product_file = _fsopen(
        g_productPfName_00404950_20260604,
        g_productPfMode_00404950_20260604,
        0x20);
    if (product_file == 0) {
        fatal_exit(
            (fatal_exit = PTR_FatalAppExitA_Open_00404950_20260604, 0),
            g_unableToOpenProductPf_00404950_20260604);
    } else {
        fatal_exit = PTR_FatalAppExitA_Common_00404950_20260604;
    }

    if (fread(product_record, 0x15e, 1, product_file) == 0) {
        fclose(product_file);
        fatal_exit(0, g_unableToReadProductPf_00404950_20260604);
    }

    fclose(product_file);

    if (*reinterpret_cast<short*>(product_record + 4) != 0) {
        licensed_name = product_record + 0xba;
        if (strlen(licensed_name) == 0) {
            fatal_exit(0, g_productNeedsIdented_00404950_20260604);
        }

        device_context = dc;
        SetTextColor(device_context, 0);
        SetTextAlign(device_context, 6);

        set_bk_mode(
            (set_bk_mode = PTR_SetBkMode_00404950_20260604, device_context),
            1);
        set_bk_mode(device_context, 0x00ffffff);

        text_out(
            device_context,
            0x140,
            0x13b,
            (text_out = PTR_TextOutA_00404950_20260604,
             g_licensedToPrefix_00404950_20260604),
            0x0c);

        text_out(
            device_context,
            0x140,
            0x154,
            licensed_name,
            strlen(licensed_name));
    }
}

#pragma optimize("", on)

#endif
