// Dedicated dialog/menu helper conversion batch.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int (__stdcall *PTR_DialogBoxParamA_00401530_38pct)(
    void*,
    const char*,
    void*,
    void*,
    long) = 0;
extern "C" int (__stdcall *PTR_UpdateWindow_00401530_38pct)(void*) = 0;
extern "C" void* (__stdcall *PTR_GetMenu_00405720_38pct)(void*) = 0;
extern "C" void* (__stdcall *PTR_GetSubMenu_00405720_38pct)(void*, int) = 0;
extern "C" unsigned int (__stdcall *PTR_GetMenuState_00405720_38pct)(
    void*,
    unsigned int,
    unsigned int) = 0;
extern "C" unsigned int (__stdcall *PTR_CheckMenuItem_00405720_38pct)(
    void*,
    unsigned int,
    unsigned int) = 0;
extern "C" int (__stdcall *PTR_DrawMenuBar_00405720_38pct)(void*) = 0;
extern "C" __declspec(dllimport) void* __stdcall GetMenu(void*);
extern "C" __declspec(dllimport) void* __stdcall GetSubMenu(void*, int);
extern "C" __declspec(dllimport) unsigned int __stdcall GetMenuState(
    void*,
    unsigned int,
    unsigned int);
extern "C" __declspec(dllimport) unsigned int __stdcall CheckMenuItem(
    void*,
    unsigned int,
    unsigned int);
extern "C" __declspec(dllimport) int __stdcall DrawMenuBar(void*);

#pragma comment(lib, "user32.lib")

#pragma pack(push, 1)
struct RuntimeWindowState_00405720_38pct {
    char reserved_00[4];
    void* main_window;

    void OtToggleMenuItemCheckStateAlt1_00405720_38pct(int unused, unsigned int menu_item_id);
    void OtToggleMenuItemCheckStateAlt2_00405720_38pct(int unused, unsigned int menu_item_id);
    void OtToggleMenuItemCheckStateAlt3_00405720_38pct(int unused, unsigned int menu_item_id);
    void OtToggleMenuItemCheckStateAlt4_00405720_38pct(int unused, unsigned int menu_item_id);
    void OtToggleMenuItemCheckStateAlt5_00405720_38pct(int unused, unsigned int menu_item_id);
    void OtToggleMenuItemCheckStateAlt6_00405720_38pct(int unused, unsigned int menu_item_id);
    void OtToggleMenuItemCheckStateAlt7_00405720_38pct(unsigned int menu_item_id, int unused);
    void OtToggleMenuItemCheckStateAlt8_00405720_38pct(unsigned int menu_item_id, int unused);
    void OtToggleMenuItemCheckStateAlt9_00405720_38pct(unsigned int menu_item_id, int unused);
    void OtToggleMenuItemCheckStateAlt10_00405720_38pct(unsigned int menu_item_id, int unused);
};
#pragma pack(pop)

void __fastcall OtToggleMenuItemCheckStateAlt11_00405720_38pct(
    RuntimeWindowState_00405720_38pct* state,
    void* unused_register_arg,
    unsigned int menu_item_id,
    int unused_stack_arg);
void __fastcall OtToggleMenuItemCheckStateAlt12_00405720_38pct(
    RuntimeWindowState_00405720_38pct* state,
    void* unused_register_arg,
    unsigned int menu_item_id,
    int unused_stack_arg);
void __fastcall OtToggleMenuItemCheckStateAlt13_00405720_38pct(
    RuntimeWindowState_00405720_38pct* state,
    void* unused_register_arg,
    unsigned int menu_item_id,
    int unused_stack_arg);
void __fastcall OtToggleMenuItemCheckStateAlt14_00405720_38pct(
    RuntimeWindowState_00405720_38pct* state,
    void* unused_register_arg,
    unsigned int menu_item_id,
    int unused_stack_arg);
void __fastcall OtToggleMenuItemCheckStateAlt15_00405720_38pct(
    RuntimeWindowState_00405720_38pct* state,
    void* unused_register_arg,
    unsigned int menu_item_id,
    int unused_stack_arg);
void __fastcall OtToggleMenuItemCheckStateAlt16_00405720_38pct(
    RuntimeWindowState_00405720_38pct* state,
    void* unused_register_arg,
    unsigned int menu_item_id,
    int unused_stack_arg);
void __fastcall OtToggleMenuItemCheckStateAlt17_00405720_38pct(
    RuntimeWindowState_00405720_38pct* state,
    void* unused_register_arg,
    unsigned int menu_item_id,
    int unused_stack_arg);

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" int __cdecl OtRunModalDialogAndRefreshParentAlt1_00401530_38pct(
    void* instance,
    void* parent_window,
    void* dialog_proc,
    const char* template_name,
    long init_param)
{
    // Purpose: launch a shared modal dialog and refresh the owner window after it closes.
    // Parameters:
    // - instance: module instance that owns the dialog resource template.
    // - parent_window: owner window refreshed with UpdateWindow after the dialog returns.
    // - dialog_proc: dialog procedure callback.
    // - template_name: dialog template identifier passed to DialogBoxParamA.
    // - init_param: initialization LPARAM; the original normalizes -1 to 0.
    int result;

    if (init_param == -1) {
        result = PTR_DialogBoxParamA_00401530_38pct(
            instance,
            template_name,
            parent_window,
            dialog_proc,
            0);
    } else {
        result = PTR_DialogBoxParamA_00401530_38pct(
            instance,
            template_name,
            parent_window,
            dialog_proc,
            init_param);
    }

    PTR_UpdateWindow_00401530_38pct(parent_window);
    return result;
}

extern "C" int __cdecl OtRunModalDialogAndRefreshParentAlt2_00401530_38pct(
    void* instance,
    void* parent_window,
    void* dialog_proc,
    const char* template_name,
    long init_param)
{
    // Purpose: alternate VC4 source shaping for the same shared modal-dialog wrapper.
    // Parameters:
    // - instance: module instance that owns the dialog resource template.
    // - parent_window: owner window refreshed after dialog teardown.
    // - dialog_proc: dialog procedure callback.
    // - template_name: dialog template identifier passed through unchanged.
    // - init_param: initialization LPARAM with the original -1 -> 0 normalization.
    register void* parent = parent_window;
    int result;

    if (init_param == -1) {
        result = PTR_DialogBoxParamA_00401530_38pct(instance, template_name, parent, dialog_proc, 0);
    } else {
        result =
            PTR_DialogBoxParamA_00401530_38pct(instance, template_name, parent, dialog_proc, init_param);
    }

    PTR_UpdateWindow_00401530_38pct(parent);
    return result;
}

void RuntimeWindowState_00405720_38pct::OtToggleMenuItemCheckStateAlt1_00405720_38pct(
    int,
    unsigned int menu_item_id)
{
    register RuntimeWindowState_00405720_38pct* state = this;
    void* submenu = PTR_GetSubMenu_00405720_38pct(PTR_GetMenu_00405720_38pct(state->main_window), 2);
    unsigned int check = PTR_GetMenuState_00405720_38pct(submenu, menu_item_id, 0);

    if ((check & 8) == 0) {
        PTR_CheckMenuItem_00405720_38pct(submenu, menu_item_id, 8);
    } else {
        PTR_CheckMenuItem_00405720_38pct(submenu, menu_item_id, 0);
    }

    PTR_DrawMenuBar_00405720_38pct(state->main_window);
}

void RuntimeWindowState_00405720_38pct::OtToggleMenuItemCheckStateAlt2_00405720_38pct(
    int,
    unsigned int menu_item_id)
{
    register RuntimeWindowState_00405720_38pct* state = this;
    register void* menu = PTR_GetMenu_00405720_38pct(state->main_window);
    register void* submenu = PTR_GetSubMenu_00405720_38pct(menu, 2);
    unsigned int check = PTR_GetMenuState_00405720_38pct(submenu, menu_item_id, 0);

    if ((check & 8) == 0) {
        check = 8;
    } else {
        check = 0;
    }

    PTR_CheckMenuItem_00405720_38pct(submenu, menu_item_id, check);
    PTR_DrawMenuBar_00405720_38pct(state->main_window);
}

void RuntimeWindowState_00405720_38pct::OtToggleMenuItemCheckStateAlt3_00405720_38pct(
    int,
    unsigned int menu_item_id)
{
    register RuntimeWindowState_00405720_38pct* state = this;
    void* submenu = PTR_GetSubMenu_00405720_38pct(PTR_GetMenu_00405720_38pct(state->main_window), 2);
    register unsigned int item = menu_item_id;
    unsigned int check = PTR_GetMenuState_00405720_38pct(submenu, item, 0);

    if ((check & 8) == 0) {
        PTR_CheckMenuItem_00405720_38pct(submenu, item, 8);
    } else {
        PTR_CheckMenuItem_00405720_38pct(submenu, item, 0);
    }

    PTR_DrawMenuBar_00405720_38pct(state->main_window);
}

void RuntimeWindowState_00405720_38pct::OtToggleMenuItemCheckStateAlt4_00405720_38pct(
    int,
    unsigned int menu_item_id)
{
    register unsigned int item = menu_item_id;
    register RuntimeWindowState_00405720_38pct* state = this;
    void* submenu = PTR_GetSubMenu_00405720_38pct(PTR_GetMenu_00405720_38pct(state->main_window), 2);
    unsigned int check = PTR_GetMenuState_00405720_38pct(submenu, item, 0);

    if ((check & 8) == 0) {
        PTR_CheckMenuItem_00405720_38pct(submenu, item, 8);
    } else {
        PTR_CheckMenuItem_00405720_38pct(submenu, item, 0);
    }

    PTR_DrawMenuBar_00405720_38pct(state->main_window);
}

void RuntimeWindowState_00405720_38pct::OtToggleMenuItemCheckStateAlt5_00405720_38pct(
    int,
    unsigned int menu_item_id)
{
    void* main_window = this->main_window;
    register RuntimeWindowState_00405720_38pct* state = this;
    void* submenu = PTR_GetSubMenu_00405720_38pct(PTR_GetMenu_00405720_38pct(main_window), 2);
    register unsigned int item = menu_item_id;
    unsigned int check = PTR_GetMenuState_00405720_38pct(submenu, item, 0);

    if ((check & 8) != 0) {
        PTR_CheckMenuItem_00405720_38pct(submenu, item, 0);
    } else {
        PTR_CheckMenuItem_00405720_38pct(submenu, item, 8);
    }

    PTR_DrawMenuBar_00405720_38pct(state->main_window);
}

void RuntimeWindowState_00405720_38pct::OtToggleMenuItemCheckStateAlt6_00405720_38pct(
    int,
    unsigned int menu_item_id)
{
    RuntimeWindowState_00405720_38pct& state = *this;
    void* main_window = state.main_window;
    register unsigned int item = menu_item_id;
    void* submenu = PTR_GetSubMenu_00405720_38pct(PTR_GetMenu_00405720_38pct(main_window), 2);
    unsigned int check = PTR_GetMenuState_00405720_38pct(submenu, item, 0);

    if ((check & 8) != 0) {
        PTR_CheckMenuItem_00405720_38pct(submenu, item, 0);
    } else {
        PTR_CheckMenuItem_00405720_38pct(submenu, item, 8);
    }

    PTR_DrawMenuBar_00405720_38pct(state.main_window);
}

void RuntimeWindowState_00405720_38pct::OtToggleMenuItemCheckStateAlt7_00405720_38pct(
    unsigned int menu_item_id,
    int)
{
    void* submenu = PTR_GetSubMenu_00405720_38pct(PTR_GetMenu_00405720_38pct(main_window), 2);
    unsigned int check = PTR_GetMenuState_00405720_38pct(submenu, menu_item_id, 0);

    if ((check & 8) == 0) {
        check = 8;
    } else {
        check = 0;
    }

    PTR_CheckMenuItem_00405720_38pct(submenu, menu_item_id, check);
    PTR_DrawMenuBar_00405720_38pct(main_window);
}

void RuntimeWindowState_00405720_38pct::OtToggleMenuItemCheckStateAlt8_00405720_38pct(
    unsigned int menu_item_id,
    int)
{
    void* submenu = PTR_GetSubMenu_00405720_38pct(PTR_GetMenu_00405720_38pct(main_window), 2);
    unsigned int check = PTR_GetMenuState_00405720_38pct(submenu, menu_item_id, 0);

    if ((check & 8) != 0) {
        PTR_CheckMenuItem_00405720_38pct(submenu, menu_item_id, 0);
    } else {
        PTR_CheckMenuItem_00405720_38pct(submenu, menu_item_id, 8);
    }

    PTR_DrawMenuBar_00405720_38pct(main_window);
}

void RuntimeWindowState_00405720_38pct::OtToggleMenuItemCheckStateAlt9_00405720_38pct(
    unsigned int menu_item_id,
    int)
{
    register RuntimeWindowState_00405720_38pct* state = this;
    register unsigned int item = menu_item_id;
    void* submenu = PTR_GetSubMenu_00405720_38pct(PTR_GetMenu_00405720_38pct(state->main_window), 2);
    unsigned int check = PTR_GetMenuState_00405720_38pct(submenu, item, 0);

    if ((check & 8) == 0) {
        PTR_CheckMenuItem_00405720_38pct(submenu, item, 8);
    } else {
        PTR_CheckMenuItem_00405720_38pct(submenu, item, 0);
    }

    PTR_DrawMenuBar_00405720_38pct(state->main_window);
}

void RuntimeWindowState_00405720_38pct::OtToggleMenuItemCheckStateAlt10_00405720_38pct(
    unsigned int menu_item_id,
    int)
{
    // Purpose: toggle the checked state for one Options-submenu item and redraw the menu bar.
    // Parameters:
    // - menu_item_id: command ID of the submenu item whose MF_CHECKED state is flipped.
    // - unused: preserved trailing stack argument from the original call footprint.
    register RuntimeWindowState_00405720_38pct* state = this;
    register unsigned int item = menu_item_id;
    void* submenu = PTR_GetSubMenu_00405720_38pct(PTR_GetMenu_00405720_38pct(state->main_window), 2);
    unsigned int check = PTR_GetMenuState_00405720_38pct(submenu, item, 0);

    if ((check & 8) != 0) {
        check = 0;
    } else {
        check = 8;
    }

    PTR_CheckMenuItem_00405720_38pct(submenu, item, check);
    PTR_DrawMenuBar_00405720_38pct(state->main_window);
}

void __fastcall OtToggleMenuItemCheckStateAlt11_00405720_38pct(
    RuntimeWindowState_00405720_38pct* state,
    void*,
    unsigned int menu_item_id,
    int)
{
    // Purpose: fastcall-shaped semantic trial for the Options-submenu check toggle.
    // Parameters:
    // - state: runtime UI state whose main_window owns the top-level application menu.
    // - unused_register_arg: dummy edx placeholder used only to reproduce the original stack layout.
    // - menu_item_id: command ID of the Options submenu item to toggle.
    // - unused_stack_arg: preserved extra stack argument matching the original two-argument call frame.
    void* submenu = GetSubMenu(GetMenu(state->main_window), 2);
    unsigned int check = GetMenuState(submenu, menu_item_id, 0);

    if ((check & 8) != 0) {
        CheckMenuItem(submenu, menu_item_id, 0);
    } else {
        CheckMenuItem(submenu, menu_item_id, 8);
    }

    DrawMenuBar(state->main_window);
}

void __fastcall OtToggleMenuItemCheckStateAlt12_00405720_38pct(
    RuntimeWindowState_00405720_38pct* state,
    void*,
    unsigned int menu_item_id,
    int)
{
    // Purpose: fastcall-shaped trial that biases VC4 toward preserving the runtime state in a nonvolatile register.
    // Parameters:
    // - state: runtime UI state whose main_window owns the menu being updated.
    // - unused_register_arg: dummy edx placeholder with no semantic meaning.
    // - menu_item_id: command ID of the submenu item to toggle.
    // - unused_stack_arg: preserved extra stack slot from the original call footprint.
    register RuntimeWindowState_00405720_38pct* runtime = state;
    register unsigned int item = menu_item_id;
    void* submenu = GetSubMenu(GetMenu(runtime->main_window), 2);
    unsigned int check = GetMenuState(submenu, item, 0);

    if ((check & 8) != 0) {
        CheckMenuItem(submenu, item, 0);
    } else {
        CheckMenuItem(submenu, item, 8);
    }

    DrawMenuBar(runtime->main_window);
}

void __fastcall OtToggleMenuItemCheckStateAlt13_00405720_38pct(
    RuntimeWindowState_00405720_38pct* state,
    void*,
    unsigned int menu_item_id,
    int)
{
    // Purpose: fastcall-shaped trial that leaves main_window uncached so VC4 may reload it late like the original.
    // Parameters:
    // - state: runtime UI state whose main_window supplies both the source menu and redraw target.
    // - unused_register_arg: dummy edx placeholder.
    // - menu_item_id: command ID of the submenu item whose checkmark should be flipped.
    // - unused_stack_arg: preserved extra stack slot from the original two-argument layout.
    register unsigned int item = menu_item_id;
    void* submenu = GetSubMenu(GetMenu(state->main_window), 2);
    unsigned int check = GetMenuState(submenu, item, 0);

    if ((check & 8) != 0) {
        CheckMenuItem(submenu, item, 0);
    } else {
        CheckMenuItem(submenu, item, 8);
    }

    DrawMenuBar(state->main_window);
}

void __fastcall OtToggleMenuItemCheckStateAlt14_00405720_38pct(
    RuntimeWindowState_00405720_38pct* state,
    void*,
    unsigned int menu_item_id,
    int)
{
    // Purpose: fastcall-shaped trial that tries to keep submenu in edi and the command ID in ebx.
    // Parameters:
    // - state: runtime UI state whose main_window owns the application menu.
    // - unused_register_arg: dummy edx placeholder.
    // - menu_item_id: command ID of the submenu item to toggle.
    // - unused_stack_arg: preserved extra stack argument from the original frame.
    register unsigned int item = menu_item_id;
    register void* submenu = GetSubMenu(GetMenu(state->main_window), 2);
    unsigned int check = GetMenuState(submenu, item, 0);

    if ((check & 8) != 0) {
        CheckMenuItem(submenu, item, 0);
    } else {
        CheckMenuItem(submenu, item, 8);
    }

    DrawMenuBar(state->main_window);
}

void __fastcall OtToggleMenuItemCheckStateAlt15_00405720_38pct(
    RuntimeWindowState_00405720_38pct* state,
    void*,
    unsigned int menu_item_id,
    int)
{
    // Purpose: fastcall-shaped trial that preserves the runtime state in esi while explicitly naming both live values.
    // Parameters:
    // - state: runtime UI state whose main_window owns the menu being updated.
    // - unused_register_arg: dummy edx placeholder.
    // - menu_item_id: command ID of the submenu item whose checkmark is flipped.
    // - unused_stack_arg: preserved extra stack slot matching the original two-argument frame.
    register RuntimeWindowState_00405720_38pct* runtime = state;
    register unsigned int item = menu_item_id;
    register void* submenu = GetSubMenu(GetMenu(runtime->main_window), 2);
    unsigned int check = GetMenuState(submenu, item, 0);

    if ((check & 8) != 0) {
        CheckMenuItem(submenu, item, 0);
    } else {
        CheckMenuItem(submenu, item, 8);
    }

    DrawMenuBar(runtime->main_window);
}

void __fastcall OtToggleMenuItemCheckStateAlt16_00405720_38pct(
    RuntimeWindowState_00405720_38pct* state,
    void*,
    unsigned int menu_item_id,
    int)
{
    // Purpose: fastcall-shaped trial that keeps the improved prologue but routes calls through the pointer globals.
    // Parameters:
    // - state: runtime UI state whose main_window owns the Options submenu.
    // - unused_register_arg: dummy edx placeholder.
    // - menu_item_id: command ID of the submenu item whose checkmark is toggled.
    // - unused_stack_arg: preserved extra stack slot from the original call frame.
    void* submenu = PTR_GetSubMenu_00405720_38pct(PTR_GetMenu_00405720_38pct(state->main_window), 2);
    unsigned int check = PTR_GetMenuState_00405720_38pct(submenu, menu_item_id, 0);

    if ((check & 8) != 0) {
        PTR_CheckMenuItem_00405720_38pct(submenu, menu_item_id, 0);
    } else {
        PTR_CheckMenuItem_00405720_38pct(submenu, menu_item_id, 8);
    }

    PTR_DrawMenuBar_00405720_38pct(state->main_window);
}

void __fastcall OtToggleMenuItemCheckStateAlt17_00405720_38pct(
    RuntimeWindowState_00405720_38pct* state,
    void*,
    unsigned int menu_item_id,
    int)
{
    // Purpose: pointer-global fastcall trial that explicitly names both live values to encourage the original register roles.
    // Parameters:
    // - state: runtime UI state whose main_window owns the menu being updated.
    // - unused_register_arg: dummy edx placeholder.
    // - menu_item_id: command ID of the submenu item whose checked state is flipped.
    // - unused_stack_arg: preserved extra stack argument matching the original two-argument layout.
    register RuntimeWindowState_00405720_38pct* runtime = state;
    register unsigned int item = menu_item_id;
    void* submenu = PTR_GetSubMenu_00405720_38pct(PTR_GetMenu_00405720_38pct(runtime->main_window), 2);
    unsigned int check = PTR_GetMenuState_00405720_38pct(submenu, item, 0);

    if ((check & 8) != 0) {
        PTR_CheckMenuItem_00405720_38pct(submenu, item, 0);
    } else {
        PTR_CheckMenuItem_00405720_38pct(submenu, item, 8);
    }

    PTR_DrawMenuBar_00405720_38pct(runtime->main_window);
}

#pragma optimize("", on)
