// Readable probes for FUN_00403390 / OtConfirmStateTransitionMsgBox.
//
// These are intentionally not promoted. They exist only to measure whether
// VC4 can be coaxed toward the original register allocation without using a
// full naked-asm body.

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

typedef int (__stdcall *DialogBoxParamFn_00403390)(
    void*,
    const void*,
    void*,
    void*,
    long);

#pragma pack(push, 1)
struct ConfirmStateTransitionMsgBoxProbe_00403390 {
    char reserved_00[4];
    void* parent_window;
    int mode;

    int OtConfirmStateTransitionMsgBoxProbeA_00403390();
    int OtConfirmStateTransitionMsgBoxProbeB_00403390();
    int OtConfirmStateTransitionMsgBoxProbeC_00403390();
    int OtConfirmStateTransitionMsgBoxProbeD_00403390();
    int OtConfirmStateTransitionMsgBoxProbeE_00403390();
    int OtConfirmStateTransitionMsgBoxProbeF_00403390();
    int OtConfirmStateTransitionMsgBoxProbeG_00403390();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma code_seg(".wip")

int
ConfirmStateTransitionMsgBoxProbe_00403390::
    OtConfirmStateTransitionMsgBoxProbeA_00403390()
{
    register ConfirmStateTransitionMsgBoxProbe_00403390* state = this;
    register int accepted = 1;

    if (state->mode == 7 && g_stateTransitionConfirmationPending_00403390 != 0) {
        int response = PTR_DialogBoxParamA_00403390(
            g_appInstance,
            (const void*)0x00cc,
            state->parent_window,
            OtStateTransitionConfirmDialogProcDependency_00403390,
            0);

        if (response == 0x0134) {
            OtStateTransitionAcceptedDependency_00403390(state->parent_window);
            g_stateTransitionConfirmationPending_00403390 = 0;
            return accepted;
        }

        if (response == 0x0135) {
            g_stateTransitionConfirmationPending_00403390 = 0;
            return accepted;
        }

        accepted = 0;
    }

    return accepted;
}

int
ConfirmStateTransitionMsgBoxProbe_00403390::
    OtConfirmStateTransitionMsgBoxProbeB_00403390()
{
    register int accepted = 1;
    register ConfirmStateTransitionMsgBoxProbe_00403390* state = this;

    if (state->mode != 7) {
        return accepted;
    }

    if (g_stateTransitionConfirmationPending_00403390 == 0) {
        return accepted;
    }

    int response = PTR_DialogBoxParamA_00403390(
        g_appInstance,
        (const void*)0x00cc,
        state->parent_window,
        OtStateTransitionConfirmDialogProcDependency_00403390,
        0);

    if (response == 0x0134) {
        OtStateTransitionAcceptedDependency_00403390(state->parent_window);
        g_stateTransitionConfirmationPending_00403390 = 0;
        return accepted;
    }

    if (response == 0x0135) {
        g_stateTransitionConfirmationPending_00403390 = 0;
        return accepted;
    }

    return 0;
}

int
ConfirmStateTransitionMsgBoxProbe_00403390::
    OtConfirmStateTransitionMsgBoxProbeC_00403390()
{
    register ConfirmStateTransitionMsgBoxProbe_00403390* state = this;
    register DialogBoxParamFn_00403390 dialog_box = PTR_DialogBoxParamA_00403390;
    int accepted = 1;

    if (state->mode == 7 && g_stateTransitionConfirmationPending_00403390 != 0) {
        int response = dialog_box(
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

int
ConfirmStateTransitionMsgBoxProbe_00403390::
    OtConfirmStateTransitionMsgBoxProbeD_00403390()
{
    register int accepted = 1;
    register ConfirmStateTransitionMsgBoxProbe_00403390* state = this;

    __asm {
    }

    if (state->mode == 7 && g_stateTransitionConfirmationPending_00403390 != 0) {
        int response = PTR_DialogBoxParamA_00403390(
            g_appInstance,
            (const void*)0x00cc,
            state->parent_window,
            OtStateTransitionConfirmDialogProcDependency_00403390,
            0);

        if (response == 0x0134) {
            OtStateTransitionAcceptedDependency_00403390(state->parent_window);
            g_stateTransitionConfirmationPending_00403390 = 0;
            return accepted;
        }

        if (response == 0x0135) {
            g_stateTransitionConfirmationPending_00403390 = 0;
            return accepted;
        }

        accepted = 0;
    }

    __asm {
    }

    return accepted;
}

int
ConfirmStateTransitionMsgBoxProbe_00403390::
    OtConfirmStateTransitionMsgBoxProbeE_00403390()
{
    register ConfirmStateTransitionMsgBoxProbe_00403390* state = this;
    int accepted = 1;

    if (state->mode == 7 && g_stateTransitionConfirmationPending_00403390 != 0) {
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

int
ConfirmStateTransitionMsgBoxProbe_00403390::
    OtConfirmStateTransitionMsgBoxProbeF_00403390()
{
    register int accepted = 1;
    register ConfirmStateTransitionMsgBoxProbe_00403390* state;

    if (mode == 7) {
        state = this;
        if (g_stateTransitionConfirmationPending_00403390 != 0) {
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
    }

    return accepted;
}

int
ConfirmStateTransitionMsgBoxProbe_00403390::
    OtConfirmStateTransitionMsgBoxProbeG_00403390()
{
    register ConfirmStateTransitionMsgBoxProbe_00403390* state = this;
    register int accepted = 1;

    if (mode != 7) {
        goto Done;
    }

    if (g_stateTransitionConfirmationPending_00403390 == 0) {
        goto Done;
    }

    {
        int response = PTR_DialogBoxParamA_00403390(
            g_appInstance,
            (const void*)0x00cc,
            state->parent_window,
            OtStateTransitionConfirmDialogProcDependency_00403390,
            0);

        if (response == 0x0134) {
            OtStateTransitionAcceptedDependency_00403390(state->parent_window);
            g_stateTransitionConfirmationPending_00403390 = 0;
            goto Done;
        }

        if (response == 0x0135) {
            g_stateTransitionConfirmationPending_00403390 = 0;
            goto Done;
        }
    }

    accepted = 0;

Done:
    return accepted;
}

#pragma code_seg()
