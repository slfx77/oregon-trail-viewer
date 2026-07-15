// Canonical product storage and cleanup for the startup trail-event table.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product source must be compiled with 32-bit MSVC."
#endif

extern "C" void* OtTrailEventObjectPointers_00418c50[34] = {0};
extern "C" void* g_resourceModule;

extern "C" __declspec(dllimport) void* __stdcall FindResourceA(
    void* module,
    const void* name,
    const void* type);
extern "C" __declspec(dllimport) void* __stdcall LoadResource(
    void* module,
    void* resource_info);
extern "C" __declspec(dllimport) void* __stdcall LockResource(
    void* resource_handle);
extern "C" __declspec(dllimport) int __stdcall FreeResource(
    void* resource_handle);

extern "C" void* __cdecl memcpy(
    void* destination,
    const void* source,
    unsigned int count);

#pragma intrinsic(memcpy)
#pragma comment(lib, "kernel32.lib")

void* __cdecl operator new(unsigned int bytes);
void __cdecl operator delete(void* block);

#pragma pack(push, 1)
class TrailEventRuntimeObject_00418230_ProductWip {
public:
    virtual void OtSetPendingState_00418230_ProductWip(int pending);

    unsigned char descriptor[0x26];
    int party_followup_pending[5];

    TrailEventRuntimeObject_00418230_ProductWip(unsigned short event_id);
};
#pragma pack(pop)

#pragma code_seg(".otsem")

void TrailEventRuntimeObject_00418230_ProductWip::
    OtSetPendingState_00418230_ProductWip(int pending)
{
    *reinterpret_cast<short*>(&descriptor[4]) =
        static_cast<short>(pending);
}

TrailEventRuntimeObject_00418230_ProductWip::
    TrailEventRuntimeObject_00418230_ProductWip(unsigned short event_id)
{
    void* resource_info = FindResourceA(
        g_resourceModule,
        reinterpret_cast<const void*>(static_cast<unsigned int>(event_id)),
        reinterpret_cast<const void*>(0x3e8));
    void* resource_handle = LoadResource(g_resourceModule, resource_info);
    const void* source = LockResource(resource_handle);
    if (source != 0) {
        memcpy(descriptor, source, sizeof(descriptor));
    }
    FreeResource(resource_handle);

    for (int member = 0; member < 5; ++member) {
        party_followup_pending[member] = 0;
    }
}

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl OtDeleteTrailEventObjectTable_RealCpp()
{
    void** event_object = OtTrailEventObjectPointers_00418c50;

    do {
        void* object = *event_object;
        ++event_object;
        ::operator delete(object);
    } while (event_object <= &OtTrailEventObjectPointers_00418c50[33]);
}

// The original creates 34 descriptor-backed polymorphic event objects. This
// product WIP retains that ownership and resource-loading behavior while the
// individual event subclasses are promoted into their final VC4 source shape.
extern "C" void __cdecl OtInitTrailEventTable_00018230_ProductWip()
{
    for (unsigned short event_id = 1; event_id <= 34; ++event_id) {
        OtTrailEventObjectPointers_00418c50[event_id - 1] =
            new TrailEventRuntimeObject_00418230_ProductWip(event_id);
    }
}

#pragma optimize("", on)
#pragma code_seg()
