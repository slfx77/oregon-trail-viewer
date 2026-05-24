// Semantic-hybrid candidate for FUN_00403390.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_appInstance;
extern "C" int g_stateTransitionConfirmationPending_00403390;

extern "C" int (__stdcall *PTR_DialogBoxParamA_00403390)(
    void* instance,
    const void* template_name,
    void* parent_window,
    void* dialog_proc,
    long init_param);

extern "C" int __stdcall OtStateTransitionConfirmDialogProcDependency_00403390(
    void*,
    unsigned int,
    unsigned int,
    long);

extern "C" void __cdecl OtStateTransitionAcceptedDependency_00403390(void*);

#pragma pack(push, 1)
struct ConfirmStateTransitionMsgBoxHybrid_00403390 {
    char reserved_00[4];
    void* parent_window;
    int mode;

    int OtConfirmStateTransitionMsgBoxHybrid_00403390();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma code_seg(".wip")

// Shows the state-transition confirmation dialog when mode 7 is pending.
// Response 0x134 accepts and runs the transition helper, response 0x135 only
// clears the pending flag, and any other dialog result rejects the transition.
int
ConfirmStateTransitionMsgBoxHybrid_00403390::OtConfirmStateTransitionMsgBoxHybrid_00403390()
{
    register ConfirmStateTransitionMsgBoxHybrid_00403390* state = this;
    int accepted = 1;

    if (state->mode == 7 &&
        g_stateTransitionConfirmationPending_00403390 != 0) {
        int response = PTR_DialogBoxParamA_00403390(
            g_appInstance,
            (const void*)0x00cc,
            state->parent_window,
            OtStateTransitionConfirmDialogProcDependency_00403390,
            0);

        if (response == 0x0134) {
            OtStateTransitionAcceptedDependency_00403390(state->parent_window);
            g_stateTransitionConfirmationPending_00403390 = 0;
        } else if (response == 0x0135) {
            g_stateTransitionConfirmationPending_00403390 = 0;
        } else {
            accepted = 0;
        }
    }

    return accepted;
}

#pragma code_seg()
