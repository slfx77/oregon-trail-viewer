// Product-tree shim for the mask-clean theft event probe.
//
// Keep this semantic body in a separate code segment so adding the promoted
// candidate does not perturb existing hardcoded .text RVA anchors.

#pragma code_seg(".otsem")
#define OTWIN_ENABLE_RUN_THEFT_EVENT_20260605_RECCMP_WIP 1
#include "../_recovery/trail/run_theft_event_20260605_reccmp_wip.cpp"
#pragma code_seg()
