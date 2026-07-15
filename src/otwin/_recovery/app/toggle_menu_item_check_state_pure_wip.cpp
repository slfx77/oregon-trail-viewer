// Pure C++ recovery candidate for the Options-menu check-state toggle.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* (__stdcall *PTR_GetMenu_00405720_PureWip)(void*) = 0;
extern "C" void* (__stdcall *PTR_GetSubMenu_00405720_PureWip)(void*, int) = 0;
extern "C" unsigned int (__stdcall *PTR_GetMenuState_00405720_PureWip)(
    void*,
    unsigned int,
    unsigned int) = 0;
extern "C" unsigned int (__stdcall *PTR_CheckMenuItem_00405720_PureWip)(
    void*,
    unsigned int,
    unsigned int) = 0;
extern "C" int (__stdcall *PTR_DrawMenuBar_00405720_PureWip)(void*) = 0;

#pragma pack(push, 1)
struct RuntimeWindowState_00405720_PureWip {
    char reserved_00[4];
    void* main_window;

    void OtToggleMenuItemCheckState_00405720_PureWip(
        volatile unsigned int menu_item_id,
        int unused);
};
#pragma pack(pop)

#pragma optimize("a", on)
#pragma optimize("s", off)
#pragma optimize("t", on)

/**
 * Purpose: toggle one Options-submenu item's checkmark and redraw the main
 * application menu bar.
 *
 * Parameters:
 * - menu_item_id: command ID of the submenu item whose check state is flipped.
 * - unused: preserved trailing argument from the original call footprint.
 */
void RuntimeWindowState_00405720_PureWip::
    OtToggleMenuItemCheckState_00405720_PureWip(
        volatile unsigned int menu_item_id,
        int)
{
    register RuntimeWindowState_00405720_PureWip* state = this;
    void* submenu = PTR_GetSubMenu_00405720_PureWip(
        PTR_GetMenu_00405720_PureWip(state->main_window),
        2);
    register volatile unsigned int* item_slot = &menu_item_id;
    register unsigned int item = *item_slot;
    unsigned int check = PTR_GetMenuState_00405720_PureWip(submenu, item, 0);

    if ((check & 8) != 0) {
        PTR_CheckMenuItem_00405720_PureWip(submenu, item, 0);
    } else {
        PTR_CheckMenuItem_00405720_PureWip(submenu, item, 8);
    }

    PTR_DrawMenuBar_00405720_PureWip(state->main_window);
}

#pragma optimize("", on)
