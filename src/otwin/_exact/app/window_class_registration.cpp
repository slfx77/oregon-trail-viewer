// Isolated semantic C++ match trials for the OTWIN32 30% pass.
//
// These live in a separate translation unit to keep VC4 register allocation
// stable for small wrapper/controller functions.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_applicationModule_00405a40_20260603;
extern "C" int g_cdMediaMode_00439108;
extern "C" int g_sharedMessageDialogResult;
extern "C" void* g_sharedMessageDialogCaption;
extern "C" void* g_sharedMessageDialogText;
extern "C" int g_sharedMessageDialogUseAlternateTemplate;
extern "C" char g_mainWindowClassName[];
extern "C" char g_registerClassFatalMessage[];
extern "C" char g_mainWindowMenuName[];

extern "C" __declspec(dllimport) int __stdcall DialogBoxParamA(
    void* instance,
    const char* template_name,
    void* parent_window,
    void* dialog_proc,
    long init_param);
extern "C" void* (__stdcall *PTR_LoadIconA_00404f60)(
    void* instance,
    const void* icon_name);
extern "C" void* (__stdcall *PTR_LoadCursorA_00404f60)(
    void* instance,
    const void* cursor_name);
extern "C" unsigned short (__stdcall *PTR_RegisterClassA_00404f60)(
    const void* window_class);
extern "C" void (__stdcall *PTR_FatalAppExitA_00404f60)(
    unsigned int action,
    const char* message);

extern "C" long __stdcall OtSharedMessageDialogProcDependency_00401570(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" long __stdcall OtMainWindowProcDependency_00404f60_Isolated(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

#pragma pack(push, 1)
struct WindowClassA_00404f60_Isolated {
    unsigned int style;
    void* window_proc;
    int class_extra;
    int window_extra;
    void* instance;
    void* icon;
    void* cursor;
    void* background_brush;
    const char* menu_name;
    const char* class_name;
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

// Candidate-only semantic representation of the callback's unhandled-message
// result. Keeping this tiny real behavior in the former callback slot preserves
// the legacy VC4 object contribution without owning the product callback name.
extern "C" long __stdcall
OtSharedMessageDialogUnhandledResult_CandidateLayout(
    void*,
    unsigned int,
    unsigned int,
    long)
{
    return 0;
}

extern "C" long __stdcall OtMainWindowProcDependency_00404f60_Isolated(
    void*,
    unsigned int,
    unsigned int,
    long)
{
    return 0;
}

// Candidate-only copy of the real launcher behavior. The canonical product
// symbol lives under src/otwin/app; this non-owning function keeps the original
// exact TU's contribution stable for older raw-RVA verifier rows.
extern "C" int __cdecl OtRunSharedMessageDialog_CandidateLayout(
    void* parent_window,
    void* message_text,
    void* caption_text,
    int use_alternate_template)
{
    g_sharedMessageDialogText = message_text;
    g_sharedMessageDialogCaption = caption_text;
    g_sharedMessageDialogUseAlternateTemplate = use_alternate_template;

    if (use_alternate_template == 0) {
        DialogBoxParamA(
            g_applicationModule_00405a40_20260603,
            reinterpret_cast<const char*>(0x0104),
            parent_window,
            reinterpret_cast<void*>(OtSharedMessageDialogProcDependency_00401570),
            0);
        return g_sharedMessageDialogResult;
    }

    DialogBoxParamA(
        g_applicationModule_00405a40_20260603,
        reinterpret_cast<const char*>(0x0105),
        parent_window,
        reinterpret_cast<void*>(OtSharedMessageDialogProcDependency_00401570),
        0);
    return g_sharedMessageDialogResult;
}

// 00404f60
//
// Registers the main window class, selecting the icon resource by runtime mode
// and invoking FatalAppExitA if the class registration fails.
extern "C" void __cdecl OtRegisterMainWindowClass_00404f60_Isolated_RealCpp()
{
    WindowClassA_00404f60_Isolated window_class;
    void* instance = g_applicationModule_00405a40_20260603;

    window_class.style = 0x2000;
    window_class.window_proc = OtMainWindowProcDependency_00404f60_Isolated;
    window_class.class_extra = 0;
    window_class.window_extra = 4;
    window_class.instance = instance;

    if (g_cdMediaMode_00439108 != 0) {
        window_class.icon =
            PTR_LoadIconA_00404f60(instance, reinterpret_cast<const void*>(0x03e8));
    } else {
        window_class.icon =
            PTR_LoadIconA_00404f60(instance, reinterpret_cast<const void*>(0x03e9));
    }

    window_class.cursor =
        PTR_LoadCursorA_00404f60(0, reinterpret_cast<const void*>(0x7f00));
    window_class.background_brush = 0;
    window_class.menu_name = g_mainWindowMenuName;
    window_class.class_name = g_mainWindowClassName;

    if (PTR_RegisterClassA_00404f60(&window_class) == 0) {
        PTR_FatalAppExitA_00404f60(0, g_registerClassFatalMessage);
    }
}

#pragma optimize("", on)
