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
};

typedef int (__stdcall *SetWindowTextFn_0040fe00_Wip)(
    void* window,
    const char* text);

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

#pragma optimize("", on)
