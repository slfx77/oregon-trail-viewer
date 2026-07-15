// Product semantic implementation of the trail/river timed transition loop.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
extern "C" void __cdecl OtNoopCallback_0042aac0_RealCpp();

#pragma pack(push, 1)
struct TimedTransitionState_0042dfa0_ProductWip {
    char reserved_000[0xa2c];
    int frame;

    int OtRunTimedTransitionLoop_0042dfa0_ProductWip(int unused);
};
#pragma pack(pop)

#pragma comment(lib, "kernel32.lib")

#pragma code_seg(".otsem")
#pragma optimize("s", off)
#pragma optimize("t", on)

int TimedTransitionState_0042dfa0_ProductWip::
    OtRunTimedTransitionLoop_0042dfa0_ProductWip(int)
{
    register TimedTransitionState_0042dfa0_ProductWip* state = this;
    register unsigned long (__stdcall *get_tick)() = GetTickCount;
    unsigned long start_tick = get_tick();

    state->frame = 1;
    for (;;) {
        unsigned long elapsed = get_tick() - start_tick;
        if (elapsed >= 2000) {
            break;
        }

        if (elapsed % 200 == 0) {
            ++state->frame;
            OtNoopCallback_0042aac0_RealCpp();
        }
    }

    return 0;
}

#pragma optimize("", on)
#pragma code_seg()
