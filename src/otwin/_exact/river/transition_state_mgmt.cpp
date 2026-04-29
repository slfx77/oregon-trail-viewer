// Isolated semantic C++ match trials for additional 30%+ coverage helpers.
//
// These are split into their own translation unit to give VC4 a different
// register-allocation environment than the broader semantic files.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* __cdecl memset(void* destination, int value, unsigned int size);
extern "C" unsigned int (__stdcall *PTR_GetTickCount_0042dfa0)();

#pragma intrinsic(memset)

#pragma pack(push, 1)
struct RiverRecordSlot_0042fd20_Isolated {
    unsigned int dwords[7];
    unsigned short tail_word;
    unsigned char tail_byte;
};

struct RiverRecordTable_0042fd20_Isolated {
    int count;
    RiverRecordSlot_0042fd20_Isolated slots[1];

    void OtRemoveRiverRecordAt_0042fd20_Isolated_RealCpp(int index);
    void OtRemoveRiverRecordAt_0042fd20_Isolated2_RealCpp(int index);
};

struct TimedTransitionState_0042dfa0_Isolated {
    char reserved_000[0x0a2c];
    int frame;

    void OtTimedTransitionTickDependency_0042dfa0_Isolated();
    int OtRunTimedTransitionLoop_0042dfa0_Isolated_RealCpp(int unused);
    int OtRunTimedTransitionLoop_0042dfa0_Isolated2_RealCpp(int unused);
    int OtRunTimedTransitionLoop_0042dfa0_Isolated3_RealCpp(int unused);
    int OtRunTimedTransitionLoop_0042dfa0_Isolated4_RealCpp(int unused);
    int OtRunTimedTransitionLoop_0042dfa0_Isolated5_RealCpp(int unused);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void TimedTransitionState_0042dfa0_Isolated::OtTimedTransitionTickDependency_0042dfa0_Isolated()
{
}

// 0042fd20 alternate isolated form.
void RiverRecordTable_0042fd20_Isolated::OtRemoveRiverRecordAt_0042fd20_Isolated_RealCpp(
    int index)
{
    int current_count = count;

    if (index < current_count) {
        --current_count;
        if (index < current_count) {
            do {
                slots[index] = slots[index + 1];
                ++index;
            } while (count - 1 > index);
        }

        memset(&slots[count - 1], 0, sizeof(RiverRecordSlot_0042fd20_Isolated));
        --count;
    }
}

// 0042fd20 alternate isolated form with early-return guards.
void RiverRecordTable_0042fd20_Isolated::OtRemoveRiverRecordAt_0042fd20_Isolated2_RealCpp(
    int index)
{
    int current_count = count;

    if (!(current_count > index)) {
        return;
    }

    --current_count;
    if (!(current_count > index)) {
        goto clear_last_slot;
    }

    do {
        slots[index] = slots[index + 1];
        ++index;
    } while (count - 1 > index);

clear_last_slot:
    memset(&slots[count - 1], 0, sizeof(RiverRecordSlot_0042fd20_Isolated));
    --count;
}

// 0042dfa0 alternate isolated form with explicit state local.
int TimedTransitionState_0042dfa0_Isolated::OtRunTimedTransitionLoop_0042dfa0_Isolated_RealCpp(
    int)
{
    register TimedTransitionState_0042dfa0_Isolated* state = this;
    register unsigned int (__stdcall *get_tick)() = PTR_GetTickCount_0042dfa0;
    unsigned int start_tick = get_tick();

    state->frame = 1;
    for (;;) {
        unsigned int elapsed = get_tick() - start_tick;
        if (elapsed >= 0x07d0) {
            break;
        }

        if (elapsed % 0x00c8 == 0) {
            ++state->frame;
            state->OtTimedTransitionTickDependency_0042dfa0_Isolated();
        }
    }

    return 0;
}

// 0042dfa0 alternate isolated form with the imported tick function declared first.
int TimedTransitionState_0042dfa0_Isolated::OtRunTimedTransitionLoop_0042dfa0_Isolated2_RealCpp(
    int)
{
    register unsigned int (__stdcall *get_tick)() = PTR_GetTickCount_0042dfa0;
    register TimedTransitionState_0042dfa0_Isolated* state = this;
    unsigned int start_tick = get_tick();

    state->frame = 1;
    while (1) {
        unsigned int elapsed = get_tick() - start_tick;
        if (elapsed >= 0x07d0) {
            return 0;
        }

        if (elapsed % 0x00c8 == 0) {
            ++state->frame;
            state->OtTimedTransitionTickDependency_0042dfa0_Isolated();
        }
    }
}

// 0042dfa0 alternate isolated form with start_tick declared first.
int TimedTransitionState_0042dfa0_Isolated::OtRunTimedTransitionLoop_0042dfa0_Isolated3_RealCpp(
    int)
{
    register unsigned int start_tick;
    register unsigned int (__stdcall *get_tick)() = PTR_GetTickCount_0042dfa0;
    register TimedTransitionState_0042dfa0_Isolated* state = this;

    start_tick = get_tick();
    state->frame = 1;
    for (;;) {
        unsigned int elapsed = get_tick() - start_tick;
        if (elapsed >= 0x07d0) {
            break;
        }

        if (elapsed % 0x00c8 == 0) {
            ++state->frame;
            state->OtTimedTransitionTickDependency_0042dfa0_Isolated();
        }
    }

    return 0;
}

// 0042dfa0 alternate isolated form with post-assignment of state and timer proc.
int TimedTransitionState_0042dfa0_Isolated::OtRunTimedTransitionLoop_0042dfa0_Isolated4_RealCpp(
    int)
{
    register TimedTransitionState_0042dfa0_Isolated* state;
    register unsigned int (__stdcall *get_tick)();
    unsigned int start_tick;

    state = this;
    get_tick = PTR_GetTickCount_0042dfa0;
    start_tick = get_tick();

    state->frame = 1;
    for (;;) {
        unsigned int elapsed = get_tick() - start_tick;
        if (elapsed >= 0x07d0) {
            return 0;
        }

        if (elapsed % 0x00c8 == 0) {
            ++state->frame;
            state->OtTimedTransitionTickDependency_0042dfa0_Isolated();
        }
    }
}

// 0042dfa0 alternate isolated form with the first tick sampled before caching the proc.
int TimedTransitionState_0042dfa0_Isolated::OtRunTimedTransitionLoop_0042dfa0_Isolated5_RealCpp(
    int)
{
    register TimedTransitionState_0042dfa0_Isolated* state = this;
    unsigned int start_tick = PTR_GetTickCount_0042dfa0();
    register unsigned int (__stdcall *get_tick)() = PTR_GetTickCount_0042dfa0;

    state->frame = 1;
    for (;;) {
        unsigned int elapsed = get_tick() - start_tick;
        if (elapsed >= 0x07d0) {
            return 0;
        }

        if (elapsed % 0x00c8 == 0) {
            ++state->frame;
            state->OtTimedTransitionTickDependency_0042dfa0_Isolated();
        }
    }
}

#pragma optimize("", on)
