// Canonical product implementation of the scene/controller command helper at
// Oregon32.exe RVA 0x00003320.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
#endif

extern "C" __declspec(dllimport) long __stdcall SendMessageA(
    void* window,
    unsigned int message,
    unsigned int wparam,
    long lparam);

#pragma comment(lib, "user32.lib")

#pragma pack(push, 1)
struct SceneModeMessageState_00403320 {
    char reserved_00[4];
    void* window;
    int mode;

    long OtSendSceneModeMessage_00403320_RealCpp();
};
#pragma pack(pop)

#pragma data_seg(".otdat")
extern "C" unsigned int g_sceneCommandMessageId = 0;
#pragma data_seg()

#pragma optimize("s", off)
#pragma optimize("t", on)
#pragma code_seg(".otsem")

long SceneModeMessageState_00403320::
    OtSendSceneModeMessage_00403320_RealCpp()
{
    int command;
    int current_mode = mode;

    if (current_mode == 2) {
        command = 0x0401;
    } else if (current_mode == 4) {
        command = 0x0402;
    } else if (current_mode == 7) {
        command = 0x0405;
    } else if (current_mode == 8) {
        command = 0x1003;
    } else if (current_mode == 9) {
        command = 1;
    } else if (current_mode == 10) {
        command = 0x141c;
    } else {
        if (current_mode == 11) {
            goto set_default_command;
        }

        command = 1;
        if (current_mode == 12) {
            goto send_message;
        }

set_default_command:
        command = 1;
    }

send_message:
    return SendMessageA(window, g_sceneCommandMessageId, 1, command);
}

#pragma code_seg()
#pragma optimize("", on)
