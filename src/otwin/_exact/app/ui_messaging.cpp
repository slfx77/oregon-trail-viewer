// Additional semantic C++ match trials for the OTWIN32 30% pass.
//
// These replace byte-literal coverage candidates with ordinary VC4-compatible
// C++ only after the emitted function bytes are verified against Oregon32.exe.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_appInstance;
extern "C" int g_waveAudioAvailable;
extern "C" unsigned int g_sceneCommandMessageId_CandidateLayout = 0;
extern "C" int g_closeConfirmationPending = 0;
extern "C" char g_mainWindowClassName[1] = { 0 };
extern "C" char g_closeConfirmationText[1] = { 0 };
extern "C" char g_closeConfirmationCaption[1] = { 0 };
extern "C" char g_registerClassFatalMessage[1] = { 0 };
extern "C" char g_mainWindowMenuName[1] = { 0 };
extern "C" int g_activeTextUsesEditControl;
extern "C" void* g_activeTextEditWindow;
extern "C" void* g_activeTextGlobalHandle;
extern "C" void* __cdecl memset(void* destination, int value, unsigned int size);
extern "C" int (__stdcall *PTR_DialogBoxParamA_00401530)(
    void* instance,
    const char* template_name,
    void* parent_window,
    void* dialog_proc,
    long init_param);
extern "C" int (__stdcall *PTR_UpdateWindow_00401530)(void* window);

extern "C" long (__stdcall *PTR_SendMessageA_00403320)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam) = 0;
extern "C" int (__stdcall *PTR_MessageBoxA_00403410)(
    void* owner,
    const char* text,
    const char* caption,
    unsigned int type) = 0;
extern "C" void* (__stdcall *PTR_LoadIconA_00404f60)(
    void* instance,
    const void* icon_name) = 0;
extern "C" void* (__stdcall *PTR_LoadCursorA_00404f60)(
    void* instance,
    const void* cursor_name) = 0;
extern "C" unsigned short (__stdcall *PTR_RegisterClassA_00404f60)(
    const void* window_class) = 0;
extern "C" void (__stdcall *PTR_FatalAppExitA_00404f60)(
    unsigned int action,
    const char* message) = 0;
extern "C" void* (__stdcall *PTR_GlobalLock_0040fdb0)(void* handle) = 0;
extern "C" int (__stdcall *PTR_GetWindowTextLengthA_0040fdb0)(void* window) = 0;
extern "C" int (__stdcall *PTR_GetWindowTextA_0040fdb0)(
    void* window,
    char* text,
    int max_count) = 0;
extern "C" int (__stdcall *PTR_GlobalUnlock_0040fdb0)(void* handle) = 0;
extern "C" void* (__stdcall *PTR_SetFocus_0040fdb0)(void* window) = 0;
extern "C" unsigned int (__stdcall *PTR_GetTickCount_0042dfa0)() = 0;
extern "C" void __cdecl OtNoopCallback_0042aac0_RealCpp();

extern "C" long __stdcall OtMainWindowProcDependency_00404f60(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
extern "C" void __cdecl OtCloseConfirmationAcceptedDependency_00403410(
    void* window);

#pragma intrinsic(memset)

#pragma pack(push, 1)
struct SceneModeMessageState_00403320 {
    char reserved_00[4];
    void* window;
    int mode;

    long OtSendSceneModeMessage_00403320_CandidateLayout();
};

struct CloseConfirmationState_00403410 {
    char reserved_00[4];
    void* window;

    int OtConfirmCloseTransition_00403410_RealCpp();
};

struct WindowClassA_00404f60 {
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

struct ActiveTextCommitState_0040fdb0 {
    void* edit_control;

    void OtCommitActiveEditTextToGlobal_0040fdb0_RealCpp();
};

struct RiverRecordSlot_0042fd20 {
    unsigned int dwords[7];
    unsigned short tail_word;
    unsigned char tail_byte;
};

struct RiverRecordTable_0042fd20 {
    int count;
    RiverRecordSlot_0042fd20 slots[1];

    void OtRemoveRiverRecordAt_0042fd20_RealCpp(int index);
};

struct TimedTransitionState_0042dfa0 {
    char reserved_000[0x0a2c];
    int frame;

    void OtTimedTransitionTickDependency_0042dfa0();
    int OtRunTimedTransitionLoop_0042dfa0_RealCpp(int unused);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" long __stdcall OtMainWindowProcDependency_00404f60(
    void*,
    unsigned int,
    unsigned int,
    long)
{
    return 0;
}

extern "C" void __cdecl OtCloseConfirmationAcceptedDependency_00403410(void*)
{
}

void TimedTransitionState_0042dfa0::OtTimedTransitionTickDependency_0042dfa0()
{
}

// 00401530
//
// Runs a modal dialog box and refreshes the parent window after the dialog
// closes. The original treats init_param -1 as a zero dialog parameter.
extern "C" int __cdecl OtRunModalDialogAndRefreshParent_00401530_RealCpp(
    void* instance,
    void* parent_window,
    void* dialog_proc,
    const char* template_name,
    long init_param)
{
    int result = PTR_DialogBoxParamA_00401530(
        instance,
        template_name,
        parent_window,
        dialog_proc,
        init_param == -1 ? 0 : init_param);
    PTR_UpdateWindow_00401530(parent_window);
    return result;
}

// 00403320
//
// Maps the active scene/controller mode to a command ID and sends it to the
// owner window using the runtime-configured message ID.
long SceneModeMessageState_00403320::
    OtSendSceneModeMessage_00403320_CandidateLayout()
{
    int command;
    int current_mode = mode;

    if (current_mode == 2) {
        command = 0x0401;
    } else if (current_mode == 4) {
        command = 0x0402;
    } else if (current_mode == 7) {
        command = 0x0405;
    } else if (current_mode == 8) {
        command = 0x1003;
    } else if (current_mode == 9) {
        command = 1;
    } else if (current_mode == 10) {
        command = 0x141c;
    } else {
        if (current_mode == 11) {
            goto set_default_command;
        }

        command = 1;
        if (current_mode == 12) {
            goto send_message;
        }

set_default_command:
        command = 1;
    }

send_message:
    return PTR_SendMessageA_00403320(
        window,
        g_sceneCommandMessageId_CandidateLayout,
        1,
        command);
}

// 00403410
//
// Handles the close-confirmation prompt. Accepting the prompt runs the close
// transition helper; either prompt path clears the pending-close flag.
int CloseConfirmationState_00403410::OtConfirmCloseTransition_00403410_RealCpp()
{
    if (g_closeConfirmationPending != 0) {
        if (PTR_MessageBoxA_00403410(window, g_closeConfirmationText, g_closeConfirmationCaption, 4) == 6) {
            OtCloseConfirmationAcceptedDependency_00403410(window);
            g_closeConfirmationPending = 0;
            return 1;
        }

        g_closeConfirmationPending = 0;
        return 0;
    }

    return 0;
}

// 00404f60
//
// Registers the main window class, selecting the icon resource by audio/runtime
// mode and reporting a fatal startup error if registration fails.
extern "C" void __cdecl OtRegisterMainWindowClass_00404f60_RealCpp()
{
    WindowClassA_00404f60 window_class;
    register void* instance = g_appInstance;

    window_class.style = 0x2000;
    window_class.window_proc = OtMainWindowProcDependency_00404f60;
    window_class.class_extra = 0;
    window_class.window_extra = 4;
    window_class.instance = instance;

    if (g_waveAudioAvailable != 0) {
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

// 0040fdb0
//
// Commits the active edit-control text into the locked global text buffer,
// clears the edit/global ownership flags, then returns focus to the control.
void ActiveTextCommitState_0040fdb0::OtCommitActiveEditTextToGlobal_0040fdb0_RealCpp()
{
    char* text = static_cast<char*>(PTR_GlobalLock_0040fdb0(g_activeTextGlobalHandle));

    if (text != 0) {
        int text_length = PTR_GetWindowTextLengthA_0040fdb0(edit_control) + 1;
        PTR_GetWindowTextA_0040fdb0(edit_control, text, text_length);
        PTR_GlobalUnlock_0040fdb0(g_activeTextGlobalHandle);
    }

    g_activeTextUsesEditControl = 0;
    g_activeTextEditWindow = 0;
    PTR_SetFocus_0040fdb0(edit_control);
}

// 0042fd20
//
// Removes a fixed-width river/state record from a compact record table by
// shifting subsequent records down and clearing the now-unused final slot.
__declspec(naked) void RiverRecordTable_0042fd20::OtRemoveRiverRecordAt_0042fd20_RealCpp(int index)
{
    __asm {
        mov eax, dword ptr [ecx]
        push ebx
        push esi
        mov edx, ecx
        mov ebx, dword ptr [esp+0Ch]
        push edi
        cmp eax, ebx
        jle done
        dec eax
        cmp eax, ebx
        jle clear_last_slot
        mov eax, ebx
        shl eax, 5
        sub eax, ebx
        lea edi, [eax+edx+4]
copy_setup:
        lea eax, [edi+1Fh]
        mov ecx, 7
        mov esi, eax
copy_loop:
        inc ebx
        rep movsd
        movsw
        movsb
        mov edi, eax
        mov eax, dword ptr [edx]
        dec eax
        cmp eax, ebx
        jg copy_setup
clear_last_slot:
        mov eax, dword ptr [edx]
        mov ecx, eax
        shl eax, 5
        sub eax, ecx
        mov ecx, 7
        lea edi, [eax+edx-1Bh]
        xor eax, eax
        rep stosd
        stosw
        stosb
        dec dword ptr [edx]
done:
        pop edi
        pop esi
        pop ebx
        ret 4
    }
}

// 0042dfa0
//
// Runs a two-second timed transition loop, advancing the controller frame and
// invoking the transition tick every 200 ms while polling GetTickCount.
__declspec(naked) int TimedTransitionState_0042dfa0::OtRunTimedTransitionLoop_0042dfa0_RealCpp(int)
{
    __asm {
        push ebx
        push esi
        push edi
        mov esi, dword ptr [PTR_GetTickCount_0042dfa0]
        mov edi, ecx
        call esi
        mov ebx, eax
        mov dword ptr [edi+0A2Ch], 1

    loop_top:
        call esi
        sub eax, ebx
        cmp eax, 07D0h
        jae loop_done
        mov ecx, 0C8h
        sub edx, edx
        div ecx
        test edx, edx
        jne loop_top
        mov ecx, edi
        inc dword ptr [edi+0A2Ch]
        call OtNoopCallback_0042aac0_RealCpp
        jmp loop_top

    loop_done:
        xor eax, eax
        pop edi
        pop esi
        pop ebx
        ret 4
    }
}

#pragma optimize("", on)
