// Tail-focused no-ASM candidates for OtRiver_BlitDialogClientArea at 0040fe00.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) void* __stdcall GlobalLock(void* handle);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* handle);
extern "C" __declspec(dllimport) int __stdcall GetWindowTextLengthA(void* window);
extern "C" __declspec(dllimport) int __stdcall GetWindowTextA(
    void* window,
    char* text,
    int max_count);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    void* window,
    const char* text);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "user32.lib")

extern "C" void* __cdecl memcpy(
    void* destination,
    const void* source,
    unsigned int count);
extern "C" void* __cdecl memset(
    void* destination,
    int value,
    unsigned int count);
#pragma intrinsic(memcpy)
#pragma intrinsic(memset)

extern "C" volatile void* g_trailJournalTextBufferHandle_0040fe00_wip;

struct EditCaretState_0040feb0_37pct {
    void OtMoveEditCaretToEndAlt19_0040feb0_37pct();
};

typedef long (__stdcall *SendMessageFn_0040fe00_TailWip)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
typedef int (__stdcall *GlobalUnlockFn_0040fe00_TailWip)(void* handle);
typedef int (__stdcall *GlobalUnlockUIntFn_0040fe00_TailWip)(
    unsigned int handle);

struct RiverDialogClientAreaBlitter_0040fe00_TailWip {
    void* window;

    void OtRiver_BlitDialogClientAreaTailWip1(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip2(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip3(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip4(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip5(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip6(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip7(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip8(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip9(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip10(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip11(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip12(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip13(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip14(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip15(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip16(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip17(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip18(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaTailWip19(unsigned int deleted_count);
};

#pragma optimize("s", off)
#pragma optimize("t", on)

#define OT_RIVER_BLIT_TAIL_WIP_PREFIX()                                      \
    char* journal_text = static_cast<char*>(                                  \
        GlobalLock((void*)g_trailJournalTextBufferHandle_0040fe00_wip));      \
    if (journal_text != 0) {                                                  \
        int text_length = GetWindowTextLengthA(window);                       \
        GetWindowTextA(window, journal_text, text_length);                    \
                                                                              \
        char* shifted_text = journal_text + deleted_count;                    \
        unsigned int retained_count = 0x7d00 - deleted_count;                 \
        memcpy(journal_text, shifted_text, retained_count);                   \
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);      \
                                                                              \
        SetWindowTextA(window, journal_text);                                 \
                                                                              \
        SendMessageFn_0040fe00_TailWip send_message = SendMessageA;           \
        send_message(window, 0x00c5, 0x7cff, 0);                              \
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->              \
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

#define OT_RIVER_BLIT_TAIL_WIP_SUFFIX()                                      \
    }

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip1(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        GlobalUnlock((void*)g_trailJournalTextBufferHandle_0040fe00_wip);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip2(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        void* unlock_handle =
            (void*)g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock(unlock_handle);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip3(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        register void* unlock_handle =
            (void*)g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock(unlock_handle);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip4(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        void** handle_slot =
            (void**)&g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock(*handle_slot);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip5(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        void* volatile *handle_slot =
            (void**)&g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock(*handle_slot);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip6(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        void* const volatile *handle_slot =
            (void**)&g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock(*handle_slot);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip7(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        GlobalUnlockFn_0040fe00_TailWip unlock_global = GlobalUnlock;
        unlock_global((void*)g_trailJournalTextBufferHandle_0040fe00_wip);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip8(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        register GlobalUnlockFn_0040fe00_TailWip unlock_global =
            GlobalUnlock;
        unlock_global((void*)g_trailJournalTextBufferHandle_0040fe00_wip);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip9(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        GlobalUnlockFn_0040fe00_TailWip unlock_global = GlobalUnlock;
        void* unlock_handle =
            (void*)g_trailJournalTextBufferHandle_0040fe00_wip;
        unlock_global(unlock_handle);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip10(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        register GlobalUnlockFn_0040fe00_TailWip unlock_global =
            GlobalUnlock;
        register void* unlock_handle =
            (void*)g_trailJournalTextBufferHandle_0040fe00_wip;
        unlock_global(unlock_handle);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip11(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        unsigned int unlock_handle =
            (unsigned int)(void*)g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock((void*)unlock_handle);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip12(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        register unsigned int unlock_handle =
            (unsigned int)(void*)g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock((void*)unlock_handle);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip13(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        ((GlobalUnlockUIntFn_0040fe00_TailWip)GlobalUnlock)(
            (unsigned int)(void*)g_trailJournalTextBufferHandle_0040fe00_wip);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip14(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        GlobalUnlockUIntFn_0040fe00_TailWip unlock_global =
            (GlobalUnlockUIntFn_0040fe00_TailWip)GlobalUnlock;
        unlock_global(
            (unsigned int)(void*)g_trailJournalTextBufferHandle_0040fe00_wip);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip15(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        register GlobalUnlockUIntFn_0040fe00_TailWip unlock_global =
            (GlobalUnlockUIntFn_0040fe00_TailWip)GlobalUnlock;
        unlock_global(
            (unsigned int)(void*)g_trailJournalTextBufferHandle_0040fe00_wip);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip16(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        register GlobalUnlockUIntFn_0040fe00_TailWip unlock_global =
            (GlobalUnlockUIntFn_0040fe00_TailWip)GlobalUnlock;
        register unsigned int unlock_handle =
            (unsigned int)(void*)g_trailJournalTextBufferHandle_0040fe00_wip;
        unlock_global(unlock_handle);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip17(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        void* unlock_handle =
            *(void* volatile *)&g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock(unlock_handle);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip18(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        const void* unlock_handle =
            (const void*)g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock((void*)unlock_handle);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}

#pragma optimize("a", on)
void RiverDialogClientAreaBlitter_0040fe00_TailWip::
    OtRiver_BlitDialogClientAreaTailWip19(unsigned int deleted_count)
{
    OT_RIVER_BLIT_TAIL_WIP_PREFIX()
        GlobalUnlock((void*)g_trailJournalTextBufferHandle_0040fe00_wip);
    OT_RIVER_BLIT_TAIL_WIP_SUFFIX()
}
#pragma optimize("a", off)

#undef OT_RIVER_BLIT_TAIL_WIP_SUFFIX
#undef OT_RIVER_BLIT_TAIL_WIP_PREFIX

#pragma optimize("", on)
