#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_resourceModule_005f00_wip = 0;

extern "C" int (__stdcall *PTR_LoadStringA_00405f00_wip)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max) = 0;
extern "C" int (__stdcall *PTR_ShowWindow_00405f00_wip)(void* window, int command_show) = 0;
extern "C" int (__stdcall *PTR_SetWindowTextA_00405f00_wip)(void* window, const char* text) = 0;

extern "C" __declspec(dllimport) int __stdcall LoadStringA(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);
extern "C" __declspec(dllimport) int __stdcall ShowWindow(void* window, int command_show);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(void* window, const char* text);

#pragma comment(lib, "user32.lib")

#pragma pack(push, 1)
struct PositionedBitmapLoader_00405f00_Wip {
    void OtLoadIndexedBitmapFromResourceDependency_00405f00_Wip(
        void* module,
        unsigned int bitmap_resource_id,
        int x,
        int y,
        int width,
        int height);
};

struct LabeledBitmapDisplay_00405f00_Wip {
    PositionedBitmapLoader_00405f00_Wip* bitmap;
    void* label_window;

    void OtUpdateLabeledBitmapDisplayAlt1_00405f00_Wip(
        unsigned int bitmap_resource_id,
        unsigned int label_string_id,
        int preserve_label_visibility);
    void OtUpdateLabeledBitmapDisplayAlt2_00405f00_Wip(
        unsigned int bitmap_resource_id,
        volatile unsigned int label_string_id,
        void* preserve_label_visibility);
    void OtUpdateLabeledBitmapDisplayAlt3_00405f00_Wip(
        unsigned int bitmap_resource_id,
        volatile unsigned int label_string_id,
        void* preserve_label_visibility);
    void OtUpdateLabeledBitmapDisplayAlt4_00405f00_Wip(
        unsigned int bitmap_resource_id,
        volatile unsigned int label_string_id,
        void* preserve_label_visibility);
    void OtUpdateLabeledBitmapDisplayAlt5_00405f00_Wip(
        unsigned int bitmap_resource_id,
        unsigned int label_string_id,
        int preserve_label_visibility);
    void OtUpdateLabeledBitmapDisplayAlt6_00405f00_Wip(
        unsigned int bitmap_resource_id,
        unsigned int label_string_id,
        int preserve_label_visibility);
    void OtUpdateLabeledBitmapDisplayAlt7_00405f00_Wip(
        unsigned int bitmap_resource_id,
        unsigned int label_string_id,
        int preserve_label_visibility);
    void OtUpdateLabeledBitmapDisplayAlt8_00405f00_Wip(
        unsigned int bitmap_resource_id,
        unsigned int label_string_id,
        int preserve_label_visibility);
    void OtUpdateLabeledBitmapDisplayAlt9_00405f00_Wip(
        unsigned int bitmap_resource_id,
        unsigned int label_string_id,
        int preserve_label_visibility);
    void OtUpdateLabeledBitmapDisplayAlt15_00405f00_Wip(
        unsigned int bitmap_resource_id,
        unsigned int label_string_id,
        int preserve_label_visibility);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void PositionedBitmapLoader_00405f00_Wip::OtLoadIndexedBitmapFromResourceDependency_00405f00_Wip(
    void*,
    unsigned int,
    int,
    int,
    int,
    int)
{
}

void LabeledBitmapDisplay_00405f00_Wip::OtUpdateLabeledBitmapDisplayAlt1_00405f00_Wip(
    unsigned int bitmap_resource_id,
    unsigned int label_string_id,
    int preserve_label_visibility)
{
    char label_text[100];

    PTR_LoadStringA_00405f00_wip(g_resourceModule_005f00_wip, label_string_id, label_text, 99);
    if (preserve_label_visibility == 0) {
        PTR_ShowWindow_00405f00_wip(label_window, 0);
        PTR_SetWindowTextA_00405f00_wip(label_window, label_text);
    }

    bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_Wip(
        g_resourceModule_005f00_wip,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

void LabeledBitmapDisplay_00405f00_Wip::OtUpdateLabeledBitmapDisplayAlt2_00405f00_Wip(
    unsigned int bitmap_resource_id,
    volatile unsigned int label_string_id,
    void* preserve_label_visibility)
{
    char label_text[100];
    LabeledBitmapDisplay_00405f00_Wip* display = this;

    PTR_LoadStringA_00405f00_wip(
        g_resourceModule_005f00_wip,
        label_string_id,
        label_text,
        0x63);
    if (preserve_label_visibility == 0) {
        PTR_ShowWindow_00405f00_wip(display->label_window, 0);
        register char* text_arg = label_text;
        register void* label = display->label_window;
        PTR_SetWindowTextA_00405f00_wip(label, text_arg);
    }

    display->bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_Wip(
        g_resourceModule_005f00_wip,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

void LabeledBitmapDisplay_00405f00_Wip::OtUpdateLabeledBitmapDisplayAlt3_00405f00_Wip(
    unsigned int bitmap_resource_id,
    volatile unsigned int label_string_id,
    void* preserve_label_visibility)
{
    char label_text[100];
    LabeledBitmapDisplay_00405f00_Wip* display = this;

    PTR_LoadStringA_00405f00_wip(
        g_resourceModule_005f00_wip,
        label_string_id,
        label_text,
        0x63);
    if (preserve_label_visibility == 0) {
        PTR_ShowWindow_00405f00_wip(display->label_window, 0);
        register void* label = display->label_window;
        register char* text_arg = label_text;
        PTR_SetWindowTextA_00405f00_wip(label, text_arg);
    }

    display->bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_Wip(
        g_resourceModule_005f00_wip,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

void LabeledBitmapDisplay_00405f00_Wip::OtUpdateLabeledBitmapDisplayAlt4_00405f00_Wip(
    unsigned int bitmap_resource_id,
    volatile unsigned int label_string_id,
    void* preserve_label_visibility)
{
    char label_text[100];
    register LabeledBitmapDisplay_00405f00_Wip* display = this;

    PTR_LoadStringA_00405f00_wip(
        g_resourceModule_005f00_wip,
        label_string_id,
        label_text,
        0x63);
    if (preserve_label_visibility == 0) {
        PTR_ShowWindow_00405f00_wip(display->label_window, 0);
        register char* text_arg = label_text;
        register void* label = display->label_window;
        PTR_SetWindowTextA_00405f00_wip(label, text_arg);
    }

    display->bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_Wip(
        g_resourceModule_005f00_wip,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

void LabeledBitmapDisplay_00405f00_Wip::OtUpdateLabeledBitmapDisplayAlt5_00405f00_Wip(
    unsigned int bitmap_resource_id,
    unsigned int label_string_id,
    int preserve_label_visibility)
{
    char label_text[100];
    LabeledBitmapDisplay_00405f00_Wip* display = this;

    PTR_LoadStringA_00405f00_wip(g_resourceModule_005f00_wip, label_string_id, label_text, 99);
    if (preserve_label_visibility == 0) {
        PTR_ShowWindow_00405f00_wip(display->label_window, 0);
        volatile char* text = label_text;
        volatile void* label = display->label_window;
        PTR_SetWindowTextA_00405f00_wip((void*)label, (const char*)text);
    }

    display->bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_Wip(
        g_resourceModule_005f00_wip,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

void LabeledBitmapDisplay_00405f00_Wip::OtUpdateLabeledBitmapDisplayAlt6_00405f00_Wip(
    unsigned int bitmap_resource_id,
    unsigned int label_string_id,
    int preserve_label_visibility)
{
    char label_text[100];

    PTR_LoadStringA_00405f00_wip(g_resourceModule_005f00_wip, label_string_id, label_text, 99);
    if (preserve_label_visibility == 0) {
        PTR_ShowWindow_00405f00_wip(label_window, 0);
        char* text = &label_text[0];
        void* label = *(reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 4));
        PTR_SetWindowTextA_00405f00_wip(label, text);
    }

    bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_Wip(
        g_resourceModule_005f00_wip,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

void LabeledBitmapDisplay_00405f00_Wip::OtUpdateLabeledBitmapDisplayAlt7_00405f00_Wip(
    unsigned int bitmap_resource_id,
    unsigned int label_string_id,
    int preserve_label_visibility)
{
    char label_text[100];
    register LabeledBitmapDisplay_00405f00_Wip* display = this;
    register int (__stdcall *set_window_text)(void*, const char*) = PTR_SetWindowTextA_00405f00_wip;

    PTR_LoadStringA_00405f00_wip(g_resourceModule_005f00_wip, label_string_id, label_text, 99);
    if (preserve_label_visibility == 0) {
        PTR_ShowWindow_00405f00_wip(display->label_window, 0);
        set_window_text(display->label_window, label_text);
    }

    display->bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_Wip(
        g_resourceModule_005f00_wip,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

void LabeledBitmapDisplay_00405f00_Wip::OtUpdateLabeledBitmapDisplayAlt8_00405f00_Wip(
    unsigned int bitmap_resource_id,
    unsigned int label_string_id,
    int preserve_label_visibility)
{
    char label_text[100];

    PTR_LoadStringA_00405f00_wip(g_resourceModule_005f00_wip, label_string_id, label_text, 99);
    if (preserve_label_visibility == 0) {
        PTR_ShowWindow_00405f00_wip(label_window, 0);
        const char* text = static_cast<const char*>(label_text);
        PTR_SetWindowTextA_00405f00_wip(label_window, text);
    }

    bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_Wip(
        g_resourceModule_005f00_wip,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

void LabeledBitmapDisplay_00405f00_Wip::OtUpdateLabeledBitmapDisplayAlt9_00405f00_Wip(
    unsigned int bitmap_resource_id,
    unsigned int label_string_id,
    int preserve_label_visibility)
{
    char label_text[100];

    PTR_LoadStringA_00405f00_wip(g_resourceModule_005f00_wip, label_string_id, label_text, 99);
    if (preserve_label_visibility == 0) {
        PTR_ShowWindow_00405f00_wip(label_window, 0);
        const char* text = label_text + 0;
        void* label = this->label_window;
        PTR_SetWindowTextA_00405f00_wip(label, text);
    }

    bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_Wip(
        g_resourceModule_005f00_wip,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

void LabeledBitmapDisplay_00405f00_Wip::OtUpdateLabeledBitmapDisplayAlt15_00405f00_Wip(
    unsigned int bitmap_resource_id,
    unsigned int label_string_id,
    int preserve_label_visibility)
{
    char label_text[100];

    LoadStringA(g_resourceModule_005f00_wip, label_string_id, label_text, 99);
    if (preserve_label_visibility == 0) {
        ShowWindow(label_window, 0);
        SetWindowTextA(label_window, label_text);
    }

    bitmap->OtLoadIndexedBitmapFromResourceDependency_00405f00_Wip(
        g_resourceModule_005f00_wip,
        bitmap_resource_id,
        0,
        0,
        0,
        0);
}

#pragma optimize("", on)
