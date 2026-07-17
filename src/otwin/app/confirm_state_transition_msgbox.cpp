// Semantic candidate for OtConfirmStateTransitionMsgBox (0x00403390).

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_appInstance;
extern "C" int g_generalStorePurchaseCommitted_004390f8;

typedef int (__stdcall *DialogProc_00403390)(
    void* dialog,
    unsigned int message,
    unsigned int wparam,
    long lparam);

extern "C" __declspec(dllimport) int __stdcall DialogBoxParamA(
    void* instance,
    const void* template_name,
    void* parent_window,
    DialogProc_00403390 dialog_proc,
    long init_param);

extern "C" int __stdcall
OtHuntResultDialogProc_00002d50_20260604_HuntAlt14(
    void*,
    unsigned int,
    unsigned int,
    long);

extern "C" int __cdecl OtSaveGamePathDialogHelper_0000c880_20260605_Wip(
    void* owner_window);

#pragma comment(lib, "user32.lib")

#pragma pack(push, 1)
struct StateTransitionConfirmation_00003390 {
    char reserved_00[4];
    void* parent_window;
    int mode;

    int OtConfirmStateTransitionMsgBox_00003390_RealCpp();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

// Shows the confirmation dialog for a pending state transition. Confirm and
// cancel both clear the pending flag; closing the dialog rejects the transition.
int StateTransitionConfirmation_00003390::
    OtConfirmStateTransitionMsgBox_00003390_RealCpp()
{
    register StateTransitionConfirmation_00003390* state = this;
    int accepted = 1;

    if (state->mode == 7 &&
        g_generalStorePurchaseCommitted_004390f8 != 0) {
        int response = DialogBoxParamA(
            g_appInstance,
            (const void*)0x00cc,
            state->parent_window,
            OtHuntResultDialogProc_00002d50_20260604_HuntAlt14,
            0);

        if (response == 0x0134) {
            OtSaveGamePathDialogHelper_0000c880_20260605_Wip(
                state->parent_window);
            g_generalStorePurchaseCommitted_004390f8 = 0;
        } else if (response == 0x0135) {
            g_generalStorePurchaseCommitted_004390f8 = 0;
        } else {
            accepted = 0;
        }
    }

    return accepted;
}

#pragma optimize("", on)
