// Product-tree shim for the mask-clean menu command range dispatch probe.
//
// Keep this semantic body in a separate code segment so adding the promoted
// candidate does not perturb existing hardcoded .text RVA anchors.

#pragma code_seg(".otsem")
#define OTWIN_ENABLE_MENU_COMMAND_RANGE_DISPATCH_20260605_WIP 1
#include "../_recovery/app/menu_command_range_dispatch_20260605_wip.cpp"
#pragma code_seg()
