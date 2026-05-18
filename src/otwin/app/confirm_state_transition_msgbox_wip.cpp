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
__declspec(naked) int
ConfirmStateTransitionMsgBoxHybrid_00403390::OtConfirmStateTransitionMsgBoxHybrid_00403390()
{
    __asm {
        push esi
        push edi
        cmp dword ptr [ecx+8], 7
        mov edi, ecx
        mov esi, 1
        jne done
        cmp dword ptr [g_stateTransitionConfirmationPending_00403390], 0
        je done

        push 0
        mov eax, dword ptr [edi+4]
        push offset OtStateTransitionConfirmDialogProcDependency_00403390
        mov ecx, dword ptr [g_appInstance]
        push eax
        push 0CCh
        push ecx
        call dword ptr [PTR_DialogBoxParamA_00403390]

        cmp eax, 134h
        jne check_cancel
        mov eax, dword ptr [edi+4]
        push eax
        call OtStateTransitionAcceptedDependency_00403390
        add esp, 4
        mov eax, esi
        mov dword ptr [g_stateTransitionConfirmationPending_00403390], 0
        pop edi
        pop esi
        ret

    check_cancel:
        cmp eax, 135h
        jne reject
        mov eax, esi
        pop edi
        mov dword ptr [g_stateTransitionConfirmationPending_00403390], 0
        pop esi
        ret

    reject:
        xor esi, esi

    done:
        mov eax, esi
        pop edi
        pop esi
        ret
    }
}

#pragma code_seg()
