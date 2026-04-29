// Semantic trail-overlay state-machine trials.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void __cdecl OtStartTrailOverlayDependency_0042dc20_46pct(
    void* owner,
    int first_phase);

#pragma pack(push, 1)
struct TrailOverlayState_0042dc20_46pct {
    char reserved_000[0x0a30];
    unsigned int elapsed_ticks;
    unsigned int phase_interval;
    char reserved_a38[0x1c];
    int overlay_phase;

    void OtAdvanceTrailOverlayCompletionPhaseDependency_0042dc20_46pct(void* owner);
    int OtAdvanceTrailOverlayStartPhaseAlt1_0042dc20_46pct(void* owner);
    int OtAdvanceTrailOverlayStartPhaseAlt2_0042dc20_46pct(void* owner);
    int OtAdvanceTrailOverlayStartPhaseAlt3_0042dc20_46pct(void* owner);
    int OtAdvanceTrailOverlayStartPhaseAlt4_0042dc20_46pct(void* owner);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtStartTrailOverlayDependency_0042dc20_46pct(
    void*,
    int)
{
}

void TrailOverlayState_0042dc20_46pct::
    OtAdvanceTrailOverlayCompletionPhaseDependency_0042dc20_46pct(void*)
{
}

/**
 * Purpose: advance the trail-overlay startup phase on interval boundaries and
 * dispatch the first-frame setup or follow-up completion phase.
 *
 * Parameters:
 * - owner: window or scene owner forwarded to the overlay phase helper.
 */
int TrailOverlayState_0042dc20_46pct::OtAdvanceTrailOverlayStartPhaseAlt1_0042dc20_46pct(
    void* owner)
{
    register TrailOverlayState_0042dc20_46pct* state = this;

    if ((state->elapsed_ticks % state->phase_interval) == 0) {
        int phase = state->overlay_phase + 1;
        state->overlay_phase = phase;
        if (phase == 1) {
            OtStartTrailOverlayDependency_0042dc20_46pct(owner, phase);
            state->elapsed_ticks = 1;
        } else {
            state->OtAdvanceTrailOverlayCompletionPhaseDependency_0042dc20_46pct(owner);
        }
    }

    return 0;
}

/**
 * Purpose: advance the trail-overlay startup phase on interval boundaries and
 * dispatch the first-frame setup or follow-up completion phase.
 *
 * Parameters:
 * - owner: window or scene owner forwarded to the overlay phase helper.
 */
int TrailOverlayState_0042dc20_46pct::OtAdvanceTrailOverlayStartPhaseAlt2_0042dc20_46pct(
    void* owner)
{
    register TrailOverlayState_0042dc20_46pct* state = this;
    unsigned int remainder = state->elapsed_ticks % state->phase_interval;

    if (remainder == 0) {
        int phase = state->overlay_phase;
        ++phase;
        state->overlay_phase = phase;
        if (phase == 1) {
            OtStartTrailOverlayDependency_0042dc20_46pct(owner, phase);
            state->elapsed_ticks = phase;
        } else {
            state->OtAdvanceTrailOverlayCompletionPhaseDependency_0042dc20_46pct(owner);
        }
    }

    return 0;
}

/**
 * Purpose: advance the trail-overlay startup phase on interval boundaries and
 * dispatch the first-frame setup or follow-up completion phase.
 *
 * Parameters:
 * - owner: window or scene owner forwarded to the overlay phase helper.
 */
int TrailOverlayState_0042dc20_46pct::OtAdvanceTrailOverlayStartPhaseAlt3_0042dc20_46pct(
    void* owner)
{
    register void* overlay_owner = owner;
    register TrailOverlayState_0042dc20_46pct* state = this;

    if ((state->elapsed_ticks % state->phase_interval) == 0) {
        int phase = state->overlay_phase + 1;
        state->overlay_phase = phase;
        if (phase == 1) {
            OtStartTrailOverlayDependency_0042dc20_46pct(overlay_owner, phase);
            state->elapsed_ticks = 1;
        } else {
            state->OtAdvanceTrailOverlayCompletionPhaseDependency_0042dc20_46pct(overlay_owner);
        }
    }

    return 0;
}

#pragma optimize("", on)

/**
 * Purpose: advance the trail-overlay startup phase on interval boundaries and
 * dispatch the first-frame setup or follow-up completion phase.
 *
 * Parameters:
 * - owner: window or scene owner forwarded to the overlay phase helper.
 */
int TrailOverlayState_0042dc20_46pct::OtAdvanceTrailOverlayStartPhaseAlt4_0042dc20_46pct(
    void* owner)
{
    TrailOverlayState_0042dc20_46pct* state = this;

    if ((state->elapsed_ticks % state->phase_interval) == 0) {
        int phase = state->overlay_phase + 1;
        state->overlay_phase = phase;
        if (phase == 1) {
            OtStartTrailOverlayDependency_0042dc20_46pct(owner, phase);
            state->elapsed_ticks = 1;
        } else {
            state->OtAdvanceTrailOverlayCompletionPhaseDependency_0042dc20_46pct(owner);
        }
    }

    return 0;
}

#pragma optimize("s", off)
#pragma optimize("t", on)
