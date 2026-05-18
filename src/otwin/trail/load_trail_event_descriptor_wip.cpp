#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_resourceModule;
extern "C" void* __cdecl memcpy(void* destination, const void* source, unsigned int count);

extern "C" void* (__stdcall *PTR_FindResourceA_00416320)(
    void* module,
    const void* name,
    const void* type);
extern "C" void* (__stdcall *PTR_LoadResource_00416320)(void* module, void* resource_info);
extern "C" void* (__stdcall *PTR_LockResource_00416320)(void* resource_data);
extern "C" int (__stdcall *PTR_FreeResource_00416320)(void* resource_data);
extern "C" char PTR_OtSetTrailEventPendingState_00437010;

extern "C" __declspec(dllimport) void* __stdcall FindResourceA(
    void* module,
    const void* name,
    const void* type);
extern "C" __declspec(dllimport) void* __stdcall LoadResource(void* module, void* resource_info);
extern "C" __declspec(dllimport) void* __stdcall LockResource(void* resource_data);
extern "C" __declspec(dllimport) int __stdcall FreeResource(void* resource_data);

typedef void* (__stdcall *FindResourceA_Fn_00416320)(void*, const void*, const void*);
typedef void* (__stdcall *LoadResource_Fn_00416320)(void*, void*);
typedef void* (__stdcall *LockResource_Fn_00416320)(void*);
typedef int (__stdcall *FreeResource_Fn_00416320)(void*);

#pragma intrinsic(memcpy)

#pragma pack(push, 1)
struct TrailEventDescriptor_00416320_Wip {
    void* vtable;
    unsigned long descriptor_dwords[9];
    unsigned short descriptor_tail;

    TrailEventDescriptor_00416320_Wip* OtLoadTrailEventDescriptorAlt1_00416320_RealCpp(
        unsigned int resource_id);
    TrailEventDescriptor_00416320_Wip* OtLoadTrailEventDescriptorAlt2_00416320_RealCpp(
        unsigned int resource_id);
    TrailEventDescriptor_00416320_Wip* OtLoadTrailEventDescriptorAlt3_00416320_RealCpp(
        unsigned int resource_id);
    TrailEventDescriptor_00416320_Wip* OtLoadTrailEventDescriptorAlt4_00416320_RealCpp(
        unsigned int resource_id);
    TrailEventDescriptor_00416320_Wip* OtLoadTrailEventDescriptorAlt5_00416320_RealCpp(
        unsigned int resource_id);
    TrailEventDescriptor_00416320_Wip* OtLoadTrailEventDescriptorAlt6_00416320_RealCpp(
        unsigned int resource_id);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

TrailEventDescriptor_00416320_Wip*
TrailEventDescriptor_00416320_Wip::OtLoadTrailEventDescriptorAlt1_00416320_RealCpp(
    unsigned int resource_id)
{
    register TrailEventDescriptor_00416320_Wip* descriptor = this;
    register void* module = g_resourceModule;
    register void* (__stdcall *find_resource)(void*, const void*, const void*) =
        PTR_FindResourceA_00416320;

    descriptor->vtable = &PTR_OtSetTrailEventPendingState_00437010;

    void* resource_info =
        find_resource(module, reinterpret_cast<const void*>(resource_id & 0xffff), reinterpret_cast<const void*>(0x3e8));
    void* resource_data = PTR_LoadResource_00416320(module, resource_info);
    void* source = PTR_LockResource_00416320(resource_data);

    memcpy(descriptor->descriptor_dwords, source, sizeof(descriptor->descriptor_dwords) + sizeof(descriptor->descriptor_tail));
    PTR_FreeResource_00416320(resource_data);
    return descriptor;
}

TrailEventDescriptor_00416320_Wip*
TrailEventDescriptor_00416320_Wip::OtLoadTrailEventDescriptorAlt2_00416320_RealCpp(
    unsigned int resource_id)
{
    vtable = &PTR_OtSetTrailEventPendingState_00437010;

    void* (__stdcall * volatile find_resource)(void*, const void*, const void*) =
        PTR_FindResourceA_00416320;
    void* resource_info = find_resource(
        g_resourceModule,
        reinterpret_cast<const void*>(resource_id & 0xffff),
        reinterpret_cast<const void*>(0x3e8));
    void* resource_data = PTR_LoadResource_00416320(g_resourceModule, resource_info);
    void* source = PTR_LockResource_00416320(resource_data);

    memcpy(descriptor_dwords, source, sizeof(descriptor_dwords) + sizeof(descriptor_tail));
    PTR_FreeResource_00416320(resource_data);
    return this;
}

TrailEventDescriptor_00416320_Wip*
TrailEventDescriptor_00416320_Wip::OtLoadTrailEventDescriptorAlt3_00416320_RealCpp(
    unsigned int resource_id)
{
    void* module;
    void* (__stdcall *find_resource)(void*, const void*, const void*);

    vtable = &PTR_OtSetTrailEventPendingState_00437010;
    module = g_resourceModule;
    find_resource = PTR_FindResourceA_00416320;

    void* resource_info = find_resource(
        module,
        reinterpret_cast<const void*>(resource_id & 0xffff),
        reinterpret_cast<const void*>(0x3e8));
    void* resource_data = PTR_LoadResource_00416320(module, resource_info);
    void* source = PTR_LockResource_00416320(resource_data);

    memcpy(descriptor_dwords, source, sizeof(descriptor_dwords) + sizeof(descriptor_tail));
    PTR_FreeResource_00416320(resource_data);
    return this;
}

TrailEventDescriptor_00416320_Wip*
TrailEventDescriptor_00416320_Wip::OtLoadTrailEventDescriptorAlt4_00416320_RealCpp(
    unsigned int resource_id)
{
    vtable = &PTR_OtSetTrailEventPendingState_00437010;

    void* resource_info = FindResourceA(
        g_resourceModule,
        reinterpret_cast<const void*>(resource_id & 0xffff),
        reinterpret_cast<const void*>(0x3e8));
    void* resource_data = LoadResource(g_resourceModule, resource_info);
    void* source = LockResource(resource_data);

    memcpy(descriptor_dwords, source, sizeof(descriptor_dwords) + sizeof(descriptor_tail));
    FreeResource(resource_data);
    return this;
}

TrailEventDescriptor_00416320_Wip*
TrailEventDescriptor_00416320_Wip::OtLoadTrailEventDescriptorAlt5_00416320_RealCpp(
    unsigned int resource_id)
{
    void* module;
    FindResourceA_Fn_00416320 find_resource;

    vtable = &PTR_OtSetTrailEventPendingState_00437010;
    module = g_resourceModule;
    find_resource = FindResourceA;

    void* resource_info = find_resource(
        module,
        reinterpret_cast<const void*>(resource_id & 0xffff),
        reinterpret_cast<const void*>(0x3e8));
    void* resource_data = LoadResource(module, resource_info);
    void* source = LockResource(resource_data);

    memcpy(descriptor_dwords, source, sizeof(descriptor_dwords) + sizeof(descriptor_tail));
    FreeResource(resource_data);
    return this;
}

TrailEventDescriptor_00416320_Wip*
TrailEventDescriptor_00416320_Wip::OtLoadTrailEventDescriptorAlt6_00416320_RealCpp(
    unsigned int resource_id)
{
    void* module;
    FindResourceA_Fn_00416320 find_resource;
    LoadResource_Fn_00416320 load_resource;
    LockResource_Fn_00416320 lock_resource;
    FreeResource_Fn_00416320 free_resource;

    vtable = &PTR_OtSetTrailEventPendingState_00437010;
    module = g_resourceModule;
    find_resource = FindResourceA;
    load_resource = LoadResource;
    lock_resource = LockResource;
    free_resource = FreeResource;

    void* resource_info = find_resource(
        module,
        reinterpret_cast<const void*>(resource_id & 0xffff),
        reinterpret_cast<const void*>(0x3e8));
    void* resource_data = load_resource(module, resource_info);
    void* source = lock_resource(resource_data);

    memcpy(descriptor_dwords, source, sizeof(descriptor_dwords) + sizeof(descriptor_tail));
    free_resource(resource_data);
    return this;
}

#pragma optimize("", on)
