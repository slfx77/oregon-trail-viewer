// Default-disabled no-ASM probes for OtRiver_BlitDialogClientArea at 0040fe00.
// Enable with /DOT_RIVER_BLIT_DIALOG_CLIENT_AREA_20260603_ENABLE=1 for local
// comparison builds.

#ifndef OT_RIVER_BLIT_DIALOG_CLIENT_AREA_20260603_ENABLE
#define OT_RIVER_BLIT_DIALOG_CLIENT_AREA_20260603_ENABLE 0
#endif

#if OT_RIVER_BLIT_DIALOG_CLIENT_AREA_20260603_ENABLE

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) void* __stdcall GlobalLock(void* handle);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* handle);
extern "C" __declspec(dllimport) int __stdcall GetWindowTextLengthA(
    void* window);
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

extern "C" void* g_trailJournalTextBufferHandle_0040fe00_wip;

struct EditCaretState_0040feb0_37pct {
    void OtMoveEditCaretToEndAlt19_0040feb0_37pct();
};

typedef long (__stdcall *SendMessageFn_0040fe00_20260603)(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

struct RBDCA_20260603_Wip {
    void* window;

    void Wip1(unsigned int deleted_count);
    void Wip2(unsigned int deleted_count);
    void Wip3(unsigned int deleted_count);
    void Wip4(unsigned int deleted_count);
};

#pragma optimize("s", off)
#pragma optimize("t", on)

#define OT_RIVER_BLIT_20260603_PREFIX()                                      \
    char* journal_text = static_cast<char*>(                                  \
        GlobalLock(g_trailJournalTextBufferHandle_0040fe00_wip));            \
    if (journal_text != 0) {                                                  \
        int text_length = GetWindowTextLengthA(window);                       \
        GetWindowTextA(window, journal_text, text_length);                    \
                                                                              \
        char* shifted_text = journal_text + deleted_count;                    \
        unsigned int retained_count = 0x7d00 - deleted_count;                 \
        memcpy(journal_text, shifted_text, retained_count);                   \
        memset(journal_text + 0x7d00 - deleted_count, 0, deleted_count);      \
                                                                              \
        SetWindowTextA(window, journal_text);

#define OT_RIVER_BLIT_20260603_CARET_AND_UNLOCK()                            \
        reinterpret_cast<EditCaretState_0040feb0_37pct*>(this)->              \
            OtMoveEditCaretToEndAlt19_0040feb0_37pct();                      \
        GlobalUnlock(g_trailJournalTextBufferHandle_0040fe00_wip);           \
    }

void RBDCA_20260603_Wip::Wip1(unsigned int deleted_count)
{
    OT_RIVER_BLIT_20260603_PREFIX()
        SendMessageA(window, 0x00c5, 0x7cff, 0);
    OT_RIVER_BLIT_20260603_CARET_AND_UNLOCK()
}

void RBDCA_20260603_Wip::Wip2(unsigned int deleted_count)
{
    OT_RIVER_BLIT_20260603_PREFIX()
        SendMessageFn_0040fe00_20260603 send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
    OT_RIVER_BLIT_20260603_CARET_AND_UNLOCK()
}

void RBDCA_20260603_Wip::Wip3(unsigned int deleted_count)
{
    OT_RIVER_BLIT_20260603_PREFIX()
        SendMessageFn_0040fe00_20260603 const send_message = SendMessageA;
        send_message(window, 0x00c5, 0x7cff, 0);
    OT_RIVER_BLIT_20260603_CARET_AND_UNLOCK()
}

void RBDCA_20260603_Wip::Wip4(unsigned int deleted_count)
{
    OT_RIVER_BLIT_20260603_PREFIX()
        {
            SendMessageFn_0040fe00_20260603 send_message = SendMessageA;
            send_message(window, 0x00c5, 0x7cff, 0);
        }
    OT_RIVER_BLIT_20260603_CARET_AND_UNLOCK()
}

#undef OT_RIVER_BLIT_20260603_CARET_AND_UNLOCK
#undef OT_RIVER_BLIT_20260603_PREFIX

#pragma optimize("", on)

#endif
