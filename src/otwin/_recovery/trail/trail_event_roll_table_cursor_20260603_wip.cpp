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
extern "C" char g_te_vt_7110_1896d = 0;
extern "C" char g_te_vt_7120_1896d = 0;
extern "C" char g_te_vt_70c8_1896d = 0;
extern "C" char g_te_vt_7068_1896d = 0;
extern "C" char g_te_vt_7098_1896d = 0;
extern "C" char g_te_vt_7088_1896d = 0;
extern "C" char g_te_vt_7030_1896d = 0;
extern "C" char g_te_vt_7100_1896d = 0;
extern "C" char g_te_vt_70b8_1896d = 0;
extern "C" char g_te_vt_7058_1896d = 0;
extern "C" char g_te_vt_7078_1896d = 0;
extern "C" char g_te_vt_70d8_1896d = 0;
extern "C" char g_te_vt_7028_1896d = 0;
extern "C" char g_te_vt_70f0_1896d = 0;
extern "C" char g_te_vt_70a8_1896d = 0;
extern "C" char g_te_vt_7048_1896d = 0;
extern "C" char g_te_vt_70e8_1896d = 0;
extern "C" char g_te_vt_70a0_1896d = 0;
extern "C" char g_te_vt_7040_1896d = 0;
extern "C" char g_te_vt_70d0_1896d = 0;
extern "C" char g_te_vt_7070_1896d = 0;
extern "C" char g_te_vt_7018_1896d = 0;
extern "C" char g_te_vt_70e0_1896d = 0;
extern "C" char g_te_vt_7090_1896d = 0;
extern "C" char g_te_vt_7038_1896d = 0;
extern "C" char g_te_vt_7108_1896d = 0;
extern "C" char g_te_vt_70c0_1896d = 0;
extern "C" char g_te_vt_7060_1896d = 0;
extern "C" char g_te_vt_7118_1896d = 0;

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

struct TrailEventLargeBase_1896d : TrailEventCtorBase_1896d {
    unsigned long extra_dwords[5];

    TrailEventLargeBase_1896d(unsigned int resource_id)
        : TrailEventCtorBase_1896d(resource_id)
    {
    }
};

struct TrailEventSingleBase_1896d : TrailEventCtorBase_1896d {
    unsigned long extra_dword;

    TrailEventSingleBase_1896d(unsigned int resource_id)
        : TrailEventCtorBase_1896d(resource_id)
    {
    }
};

#define DEFINE_TRAIL_EVENT_COMPACT_1896D(class_name, resource_id, vtable_name) \
struct class_name : TrailEventCtorBase_1896d { \
    class_name() : TrailEventCtorBase_1896d(resource_id) \
    { \
        vtable = &vtable_name; \
    } \
}

#define DEFINE_TRAIL_EVENT_LARGE_ZERO_1896D(class_name, resource_id, vtable_name) \
struct class_name : TrailEventLargeBase_1896d { \
    class_name() : TrailEventLargeBase_1896d(resource_id) \
    { \
        vtable = &vtable_name; \
        extra_dwords[0] = 0; \
        extra_dwords[1] = 0; \
        extra_dwords[2] = 0; \
        extra_dwords[3] = 0; \
        extra_dwords[4] = 0; \
    } \
}

struct TrailEvent7068_1896d : TrailEventSingleBase_1896d {
    TrailEvent7068_1896d()
        : TrailEventSingleBase_1896d(0x04)
    {
        vtable = &g_te_vt_7068_1896d;
        extra_dword = 1;
    }
};

DEFINE_TRAIL_EVENT_LARGE_ZERO_1896D(TrailEvent7110_1896d, 0x01, g_te_vt_7110_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent7120_1896d, 0x02, g_te_vt_7120_1896d);
DEFINE_TRAIL_EVENT_LARGE_ZERO_1896D(TrailEvent70c8_1896d, 0x03, g_te_vt_70c8_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent7098_1896d, 0x05, g_te_vt_7098_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent7088_1896d, 0x06, g_te_vt_7088_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent7030_1896d, 0x07, g_te_vt_7030_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent7100_1896d, 0x08, g_te_vt_7100_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent70b8_1896d, 0x09, g_te_vt_70b8_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent7058_1896d, 0x0a, g_te_vt_7058_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent7078_1896d, 0x0c, g_te_vt_7078_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent70d8_1896d, 0x0b, g_te_vt_70d8_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent7028_1896d, 0x0d, g_te_vt_7028_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent70f0_1896d, 0x0e, g_te_vt_70f0_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent70a8_1896d, 0x0f, g_te_vt_70a8_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent7048_1896d, 0x10, g_te_vt_7048_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent70e8_1896d, 0x11, g_te_vt_70e8_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent70a0_1896d, 0x12, g_te_vt_70a0_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent7040_1896d, 0x13, g_te_vt_7040_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent70d0_1896d, 0x14, g_te_vt_70d0_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent7070_1896d, 0x15, g_te_vt_7070_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent7018_1896d, 0x16, g_te_vt_7018_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent70e0_1896d, 0x17, g_te_vt_70e0_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent7090_1896d, 0x18, g_te_vt_7090_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent7038_1896d, 0x19, g_te_vt_7038_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent7108_1896d, 0x1a, g_te_vt_7108_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent70c0_1896d, 0x1b, g_te_vt_70c0_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent7060_1896d, 0x1c, g_te_vt_7060_1896d);
DEFINE_TRAIL_EVENT_COMPACT_1896D(TrailEvent7118_1896d, 0x1d, g_te_vt_7118_1896d);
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

// Whole-function probe: this gives VC4 enough earlier `new Derived` sites to
// number the tail EH states 0x1d..0x21 naturally. It is still default-disabled
// by the file-level WIP guard and is not a standalone candidate for the
// manifest tail row unless the row can be re-anchored to this function's tail.
extern "C" void __cdecl OtInitTrailEventTable_00018230_FullCtorProbe()
{
    g_trailEventTable[0x00] = (TER_1896d*)new TrailEvent7110_1896d;
    g_trailEventTable[0x01] = (TER_1896d*)new TrailEvent7120_1896d;
    g_trailEventTable[0x02] = (TER_1896d*)new TrailEvent70c8_1896d;
    g_trailEventTable[0x03] = (TER_1896d*)new TrailEvent7068_1896d;
    g_trailEventTable[0x04] = (TER_1896d*)new TrailEvent7098_1896d;
    g_trailEventTable[0x05] = (TER_1896d*)new TrailEvent7088_1896d;
    g_trailEventTable[0x06] = (TER_1896d*)new TrailEvent7030_1896d;
    g_trailEventTable[0x07] = (TER_1896d*)new TrailEvent7100_1896d;
    g_trailEventTable[0x08] = (TER_1896d*)new TrailEvent70b8_1896d;
    g_trailEventTable[0x09] = (TER_1896d*)new TrailEvent7058_1896d;
    g_trailEventTable[0x0b] = (TER_1896d*)new TrailEvent7078_1896d;
    g_trailEventTable[0x0a] = (TER_1896d*)new TrailEvent70d8_1896d;
    g_trailEventTable[0x0c] = (TER_1896d*)new TrailEvent7028_1896d;
    g_trailEventTable[0x0d] = (TER_1896d*)new TrailEvent70f0_1896d;
    g_trailEventTable[0x0e] = (TER_1896d*)new TrailEvent70a8_1896d;
    g_trailEventTable[0x0f] = (TER_1896d*)new TrailEvent7048_1896d;
    g_trailEventTable[0x10] = (TER_1896d*)new TrailEvent70e8_1896d;
    g_trailEventTable[0x11] = (TER_1896d*)new TrailEvent70a0_1896d;
    g_trailEventTable[0x12] = (TER_1896d*)new TrailEvent7040_1896d;
    g_trailEventTable[0x13] = (TER_1896d*)new TrailEvent70d0_1896d;
    g_trailEventTable[0x14] = (TER_1896d*)new TrailEvent7070_1896d;
    g_trailEventTable[0x15] = (TER_1896d*)new TrailEvent7018_1896d;
    g_trailEventTable[0x16] = (TER_1896d*)new TrailEvent70e0_1896d;
    g_trailEventTable[0x17] = (TER_1896d*)new TrailEvent7090_1896d;
    g_trailEventTable[0x18] = (TER_1896d*)new TrailEvent7038_1896d;
    g_trailEventTable[0x19] = (TER_1896d*)new TrailEvent7108_1896d;
    g_trailEventTable[0x1a] = (TER_1896d*)new TrailEvent70c0_1896d;
    g_trailEventTable[0x1b] = (TER_1896d*)new TrailEvent7060_1896d;
    g_trailEventTable[0x1c] = (TER_1896d*)new TrailEvent7118_1896d;
    g_trailEventTable[0x1d] = (TER_1896d*)new TrailEvent7080_1896d(0x1e);
    g_trailEventTable[0x1e] = (TER_1896d*)new TrailEvent7020_1896d;
    g_trailEventTable[0x21] = (TER_1896d*)new TrailEvent70f8_1896d;
    g_trailEventTable[0x20] = (TER_1896d*)new TrailEvent70b0_1896d;
    g_trailEventTable[0x1f] = (TER_1896d*)new TrailEvent7050_1896d;
}

#pragma optimize("", on)

#endif
