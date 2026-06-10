// Product-tree shim for the mask-clean main-window command latch probe.
//
// Keep this semantic body in a separate code segment so adding the promoted
// candidate does not perturb existing hardcoded .text RVA anchors.

#pragma code_seg(".otsem")
#define OTWIN_ENABLE_MAIN_WINDOW_COMMAND_LATCH_20260605_RECCMP 1
#include "../_recovery/app/main_window_command_latch_20260605_reccmp_wip.cpp"
#pragma code_seg()
