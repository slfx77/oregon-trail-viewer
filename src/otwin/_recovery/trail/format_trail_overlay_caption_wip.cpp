#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_appInstance;

extern "C" void* (__stdcall *PTR_FindResourceA_0042fe90)(
    void* instance,
    const void* resource_name,
    const void* resource_type);
extern "C" void* (__stdcall *PTR_LoadResource_0042fe90)(
    void* instance,
    void* resource_info);
extern "C" void* (__stdcall *PTR_LockResource_0042fe90)(void* resource);
extern "C" int (__stdcall *PTR_FreeResource_0042fe90)(void* resource);

extern "C" __declspec(dllimport) void* __stdcall FindResourceA(
    void* instance,
    const void* resource_name,
    const void* resource_type);
extern "C" __declspec(dllimport) void* __stdcall LoadResource(
    void* instance,
    void* resource_info);
extern "C" __declspec(dllimport) void* __stdcall LockResource(void* resource);
extern "C" __declspec(dllimport) int __stdcall FreeResource(void* resource);
#pragma comment(lib, "kernel32.lib")

#pragma optimize("s", off)
#pragma optimize("t", on)

typedef void* (__stdcall *FindResourceFn_0042fe90_Wip)(
    void* instance,
    const void* resource_name,
    const void* resource_type);
typedef void* (__stdcall *LoadResourceFn_0042fe90_Wip)(
    void* instance,
    void* resource_info);

#pragma pack(push, 1)
struct TrailOverlayCaptionResource_0042fe90_Wip {
    unsigned int dwords[0x4d];
    unsigned short tail;
};

struct TrailOverlayCaptionState_0042fe90_Wip {
    int line_count;
    TrailOverlayCaptionResource_0042fe90_Wip resource_text;

    int OtFormatTrailOverlayCaption_0042fe90_Wip1();
    int OtFormatTrailOverlayCaption_0042fe90_Wip2();
    int OtFormatTrailOverlayCaption_0042fe90_Wip4();
};
#pragma pack(pop)

int TrailOverlayCaptionState_0042fe90_Wip::
    OtFormatTrailOverlayCaption_0042fe90_Wip1()
{
    register TrailOverlayCaptionState_0042fe90_Wip* caption = this;
    register FindResourceFn_0042fe90_Wip find_resource =
        PTR_FindResourceA_0042fe90;
    void* resource_info = find_resource(
        g_appInstance,
        (const void*)0x0457,
        (const void*)0x07d4);
    register LoadResourceFn_0042fe90_Wip load_resource =
        PTR_LoadResource_0042fe90;
    void* resource_handle = load_resource(g_appInstance, resource_info);

    if (resource_info != 0 && resource_handle != 0) {
        caption->resource_text =
            *(TrailOverlayCaptionResource_0042fe90_Wip*)
                PTR_LockResource_0042fe90(resource_handle);
        caption->line_count = 10;
        PTR_FreeResource_0042fe90(resource_handle);
        return 1;
    }

    return 0;
}

int TrailOverlayCaptionState_0042fe90_Wip::
    OtFormatTrailOverlayCaption_0042fe90_Wip2()
{
    register TrailOverlayCaptionState_0042fe90_Wip* caption = this;
    register void* find_resource = (void*)PTR_FindResourceA_0042fe90;
    void* resource_info = ((FindResourceFn_0042fe90_Wip)find_resource)(
        g_appInstance,
        (const void*)0x0457,
        (const void*)0x07d4);
    register void* load_resource = (void*)PTR_LoadResource_0042fe90;
    void* resource_handle =
        ((LoadResourceFn_0042fe90_Wip)load_resource)(g_appInstance, resource_info);

    if (resource_info != 0 && resource_handle != 0) {
        caption->resource_text =
            *(TrailOverlayCaptionResource_0042fe90_Wip*)
                PTR_LockResource_0042fe90(resource_handle);
        caption->line_count = 10;
        PTR_FreeResource_0042fe90(resource_handle);
        return 1;
    }

    return 0;
}

int TrailOverlayCaptionState_0042fe90_Wip::
    OtFormatTrailOverlayCaption_0042fe90_Wip4()
{
    void* resource_info = FindResourceA(
        g_appInstance,
        (const void*)0x0457,
        (const void*)0x07d4);
    void* resource_handle = LoadResource(g_appInstance, resource_info);

    if (resource_info != 0 && resource_handle != 0) {
        resource_text =
            *(TrailOverlayCaptionResource_0042fe90_Wip*)
                LockResource(resource_handle);
        line_count = 10;
        FreeResource(resource_handle);
        return 1;
    }

    return 0;
}
