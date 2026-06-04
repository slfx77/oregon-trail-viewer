// Isolated semantic WIP for FUN_0041896d / the tail of
// OtInitTrailEventTable @ 0x00418230.
//
// Default-disabled so the accepted manifest row remains owned by
// src/otwin/_recovery/root/scaffold_drain_to_0_wip.cpp until this closes.
// Focused probes need /GX because the original slice carries VC4 EH state
// updates for object construction.

#ifndef OTWIN_ENABLE_TRAIL_EVENT_ROLL_TABLE_CURSOR_20260603_WIP
#define OTWIN_ENABLE_TRAIL_EVENT_ROLL_TABLE_CURSOR_20260603_WIP 0
#endif

#if OTWIN_ENABLE_TRAIL_EVENT_ROLL_TABLE_CURSOR_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* __cdecl OtAllocateNewBlock_RealCpp(
    unsigned int volatile bytes);

extern "C" char g_te_vt_7080_1896d = 0;
extern "C" char g_te_vt_7020_1896d = 0;
extern "C" char g_te_vt_70f8_1896d = 0;
extern "C" char g_te_vt_70b0_1896d = 0;
extern "C" char g_te_vt_7050_1896d = 0;

#pragma pack(push, 1)
struct TER_1896d {
    void* vtable;
    unsigned long descriptor_dwords[9];
    unsigned short descriptor_tail;

    static void* __cdecl operator new(unsigned int bytes);
    void Load(unsigned int resource_id);
};
#pragma pack(pop)

#pragma pack(push, 1)
struct TrailEventCtorBase_1896d {
    void* vtable;
    unsigned long descriptor_dwords[9];
    unsigned short descriptor_tail;

    static void* __cdecl operator new(unsigned int bytes);
    TrailEventCtorBase_1896d(unsigned int resource_id);
    void Load(unsigned int resource_id);
};

struct TrailEvent7080_1896d : TrailEventCtorBase_1896d {
    TrailEvent7080_1896d(unsigned int resource_id)
        : TrailEventCtorBase_1896d(resource_id)
    {
        vtable = &g_te_vt_7080_1896d;
    }
};

struct TrailEvent7020_1896d : TrailEventCtorBase_1896d {
    TrailEvent7020_1896d()
        : TrailEventCtorBase_1896d(0x1f)
    {
        vtable = &g_te_vt_7020_1896d;
    }
};

struct TrailEvent70f8_1896d : TrailEventCtorBase_1896d {
    TrailEvent70f8_1896d()
        : TrailEventCtorBase_1896d(0x22)
    {
        vtable = &g_te_vt_70f8_1896d;
    }
};

struct TrailEvent70b0_1896d : TrailEventCtorBase_1896d {
    TrailEvent70b0_1896d()
        : TrailEventCtorBase_1896d(0x21)
    {
        vtable = &g_te_vt_70b0_1896d;
    }
};

struct TrailEvent7050_1896d : TrailEventCtorBase_1896d {
    TrailEvent7050_1896d()
        : TrailEventCtorBase_1896d(0x20)
    {
        vtable = &g_te_vt_7050_1896d;
    }
};
#pragma pack(pop)

extern "C" TER_1896d* g_trailEventTable[];

void* __cdecl TER_1896d::operator new(unsigned int bytes)
{
    return OtAllocateNewBlock_RealCpp(bytes);
}

void TER_1896d::Load(unsigned int)
{
}

void* __cdecl TrailEventCtorBase_1896d::operator new(unsigned int bytes)
{
    return OtAllocateNewBlock_RealCpp(bytes);
}

TrailEventCtorBase_1896d::TrailEventCtorBase_1896d(unsigned int resource_id)
{
    Load(resource_id);
}

void TrailEventCtorBase_1896d::Load(unsigned int)
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

// Installs the final roll-table entries produced by OtInitTrailEventTable.
// The first object has already been allocated and descriptor-loaded by the
// previous basic block in the original function.
extern "C" void __cdecl OtTrailEventRollTableCursor_0001896d_TrailWip(
    TER_1896d* prior_event)
{
    TER_1896d* event_1e;
    TER_1896d* event_21;
    TER_1896d* event_20;
    TER_1896d* event_1f;

    prior_event->vtable = &g_te_vt_7080_1896d;
    g_trailEventTable[0x1d] = prior_event;

    event_1e = new TER_1896d;
    if (event_1e != 0) {
        event_1e->Load(0x1f);
        event_1e->vtable = &g_te_vt_7020_1896d;
    }
    g_trailEventTable[0x1e] = event_1e;

    event_21 = new TER_1896d;
    if (event_21 != 0) {
        event_21->Load(0x22);
        event_21->vtable = &g_te_vt_70f8_1896d;
    }
    g_trailEventTable[0x21] = event_21;

    event_20 = new TER_1896d;
    if (event_20 != 0) {
        event_20->Load(0x21);
        event_20->vtable = &g_te_vt_70b0_1896d;
    }
    g_trailEventTable[0x20] = event_20;

    event_1f = new TER_1896d;
    if (event_1f != 0) {
        event_1f->Load(0x20);
        event_1f->vtable = &g_te_vt_7050_1896d;
    }
    g_trailEventTable[0x1f] = event_1f;
}

// Ctor-shaped probe: the original byte stream looks like VC4's `new Derived`
// expansion inside OtInitTrailEventTable, including EH state changes around
// allocation and base construction.
extern "C" void __cdecl OtTrailEventRollTableCursor_0001896d_CtorShapeWip(
    TrailEvent7080_1896d* prior_event)
{
    prior_event->vtable = &g_te_vt_7080_1896d;
    g_trailEventTable[0x1d] = (TER_1896d*)prior_event;
    g_trailEventTable[0x1e] = (TER_1896d*)new TrailEvent7020_1896d;
    g_trailEventTable[0x21] = (TER_1896d*)new TrailEvent70f8_1896d;
    g_trailEventTable[0x20] = (TER_1896d*)new TrailEvent70b0_1896d;
    g_trailEventTable[0x1f] = (TER_1896d*)new TrailEvent7050_1896d;
}

#pragma optimize("", on)

#endif
