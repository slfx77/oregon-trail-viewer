// WIP semantic candidates for OtRiver_BlitDialogClientArea at 0040fe00.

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

extern "C" void* g_trailJournalTextBufferHandle_0040fe00_wip = 0;
extern "C" int (__stdcall *PTR_SetWindowTextA_0040fe00_wip)(
    void* window,
    const char* text) = 0;

struct EditCaretState_0040feb0_37pct {
    void OtMoveEditCaretToEndAlt19_0040feb0_37pct();
};

struct RiverDialogClientAreaBlitter_0040fe00_Wip {
    void* window;

    void OtRiver_BlitDialogClientAreaWip(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip2(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip3(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip4(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip5(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip6(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip7(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip8(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip9(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip10(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip11(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip12(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip13(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip14(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip15(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip16(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip17(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip18(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip19(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip20(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip21(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip22(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip23(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip24(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip25(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip26(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip27(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip28(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip29(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip30(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip31(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip32(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip33(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip34(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip35(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip36(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip37(unsigned int deleted_count);
    void OtRiver_BlitDialogClientAreaWip38(unsigned int deleted_count);
};

typedef int (__stdcall *SetWindowTextFn_0040fe00_Wip)(
    void* window,
    const char* text);
typedef long (__stdcall *SendMessageFn_0040fe00_Wip)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);
typedef int (__stdcall *GlobalUnlockFn_0040fe00_Wip)(void* handle);

#pragma optimize("s", off)
#pragma optimize("t", on)

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, journal_text + deleted_count, retained_count);
        memset(journal_text + retained_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);
        SendMessageA(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();
        GlobalUnlock(g_trailJournalTextBufferHandle_0040fe00_wip);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip2(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextFn_0040fe00_Wip set_window_text = SetWindowTextA;
        set_window_text(window, journal_text);
        SendMessageA(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();
        GlobalUnlock(g_trailJournalTextBufferHandle_0040fe00_wip);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip3(unsigned int deleted_count)
{
    // Best current readable shape: exact through the compaction/clear block,
    // with remaining drift in SetWindowTextA/SendMessageA call scheduling.
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        void* set_text_window = window;
        register SetWindowTextFn_0040fe00_Wip set_window_text =
            PTR_SetWindowTextA_0040fe00_wip;
        set_window_text(set_text_window, journal_text);

        void* message_window = window;
        SendMessageA(message_window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();
        GlobalUnlock(g_trailJournalTextBufferHandle_0040fe00_wip);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip4(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, journal_text + deleted_count, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        void* set_text_window = window;
        register SetWindowTextFn_0040fe00_Wip set_window_text =
            SetWindowTextA;
        set_window_text(set_text_window, journal_text);

        SendMessageA(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();
        GlobalUnlock(g_trailJournalTextBufferHandle_0040fe00_wip);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip5(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextFn_0040fe00_Wip set_window_text = SetWindowTextA;
        set_window_text(window, journal_text);

        register void* message_window = window;
        SendMessageA(message_window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();
        GlobalUnlock(g_trailJournalTextBufferHandle_0040fe00_wip);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip6(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();
        GlobalUnlock(g_trailJournalTextBufferHandle_0040fe00_wip);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip7(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        register void* unlock_handle =
            g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock(unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip8(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        void* unlock_handle = g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock(unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip9(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        register void* unlock_handle;
        unlock_handle = g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock(unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip10(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);

        void* unlock_handle = g_trailJournalTextBufferHandle_0040fe00_wip;
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();
        GlobalUnlock(unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip11(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        GlobalUnlockFn_0040fe00_Wip unlock_global = GlobalUnlock;
        unlock_global(g_trailJournalTextBufferHandle_0040fe00_wip);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip12(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        register GlobalUnlockFn_0040fe00_Wip unlock_global =
            GlobalUnlock;
        unlock_global(g_trailJournalTextBufferHandle_0040fe00_wip);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip13(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        void* unlock_handle = g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlockFn_0040fe00_Wip unlock_global = GlobalUnlock;
        unlock_global(unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip14(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        GlobalUnlock(*(void* volatile *)&g_trailJournalTextBufferHandle_0040fe00_wip);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip15(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        unsigned long unlock_handle =
            (unsigned long)g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock((void*)unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip16(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        register unsigned long unlock_handle =
            (unsigned long)g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock((void*)unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip17(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        int unlock_handle =
            (int)g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock((void*)unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip18(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        register int unlock_handle =
            (int)g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock((void*)unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip19(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        register void* unlock_handle =
            g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock(unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip20(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        register unsigned long unlock_handle =
            (unsigned long)g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock((void*)unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip21(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        volatile void* unlock_handle =
            g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock((void*)unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip22(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        GlobalUnlockFn_0040fe00_Wip unlock_global = GlobalUnlock;
        register void* unlock_handle =
            g_trailJournalTextBufferHandle_0040fe00_wip;
        unlock_global(unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip23(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        register GlobalUnlockFn_0040fe00_Wip unlock_global =
            GlobalUnlock;
        void* unlock_handle =
            g_trailJournalTextBufferHandle_0040fe00_wip;
        unlock_global(unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip24(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        void** handle_slot = &g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock(*handle_slot);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip25(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        register void* unlock_handle =
            *(void**)&g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock(unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip26(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        void* volatile* handle_slot =
            &g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock(*handle_slot);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip27(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        void* const* handle_slot =
            &g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock(*handle_slot);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip28(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        GlobalUnlock((&g_trailJournalTextBufferHandle_0040fe00_wip)[0]);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip29(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        GlobalUnlockFn_0040fe00_Wip unlock_global = GlobalUnlock;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        unlock_global(g_trailJournalTextBufferHandle_0040fe00_wip);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip30(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        register SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        GlobalUnlock(g_trailJournalTextBufferHandle_0040fe00_wip);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip31(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);

        EditCaretState_0040feb0_37pct* caret_state =
            reinterpret_cast<EditCaretState_0040feb0_37pct*>(this);
        caret_state->OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        GlobalUnlock(g_trailJournalTextBufferHandle_0040fe00_wip);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip32(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);

        register EditCaretState_0040feb0_37pct* caret_state =
            reinterpret_cast<EditCaretState_0040feb0_37pct*>(this);
        caret_state->OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        GlobalUnlock(g_trailJournalTextBufferHandle_0040fe00_wip);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip33(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        register void* unlock_handle;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        unlock_handle = g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock(unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip34(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        register unsigned long unlock_handle;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        unlock_handle =
            (unsigned long)g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock((void*)unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip35(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        register int unlock_handle;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        unlock_handle = (int)g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock((void*)unlock_handle);
    }
}

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip36(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        void* unlock_handle;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        unlock_handle = g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock(unlock_handle);
    }
}

#pragma optimize("t", off)
#pragma optimize("s", on)

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip37(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();
        GlobalUnlock(g_trailJournalTextBufferHandle_0040fe00_wip);
    }
}

#pragma optimize("s", off)
#pragma optimize("t", on)

void RiverDialogClientAreaBlitter_0040fe00_Wip::
    OtRiver_BlitDialogClientAreaWip38(unsigned int deleted_count)
{
    char* journal_text = static_cast<char*>(
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));
    if (journal_text != 0) {
        int text_length = GetWindowTextLengthA(window);
        GetWindowTextA(window, journal_text, text_length);

        char* shifted_text = journal_text + deleted_count;
        unsigned int retained_count = 0x7d00 - deleted_count;
        memcpy(journal_text, shifted_text, retained_count);
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);

        SetWindowTextA(window, journal_text);

        SendMessageFn_0040fe00_Wip send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();

        register void* unlock_handle =
            g_trailJournalTextBufferHandle_0040fe00_wip;
        GlobalUnlock(unlock_handle);
    }
}

#pragma optimize("", on)
