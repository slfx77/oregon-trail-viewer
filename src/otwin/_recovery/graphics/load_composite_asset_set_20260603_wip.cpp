// Isolated source-only WIP for OtLoadCompositeAssetSet @ 0x00406010.
//
// Default-disabled while source shaping is in progress. Build with
// /DOTWIN_ENABLE_LOAD_COMPOSITE_ASSET_SET_20260603_WIP=1 and /GX for focused
// object-level comparison; the accepted manifest row still points at the
// current root WIP symbol.

#ifndef OTWIN_ENABLE_LOAD_COMPOSITE_ASSET_SET_20260603_WIP
#define OTWIN_ENABLE_LOAD_COMPOSITE_ASSET_SET_20260603_WIP 0
#endif

#if OTWIN_ENABLE_LOAD_COMPOSITE_ASSET_SET_20260603_WIP

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HGLOBAL_00406010;
typedef void* HMODULE_00406010;
typedef void* HRSRC_00406010;
typedef void* HPEN_00406010;
typedef const char* LPCSTR_00406010;

extern "C" __declspec(dllimport) HRSRC_00406010 __stdcall FindResourceA(
    HMODULE_00406010 module,
    LPCSTR_00406010 resource_name,
    LPCSTR_00406010 resource_type);
extern "C" __declspec(dllimport) HGLOBAL_00406010 __stdcall LoadResource(
    HMODULE_00406010 module,
    HRSRC_00406010 resource_info);
extern "C" __declspec(dllimport) void* __stdcall LockResource(
    HGLOBAL_00406010 resource);
extern "C" __declspec(dllimport) int __stdcall FreeResource(
    HGLOBAL_00406010 resource);
extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(
    int exit_code);
extern "C" __declspec(dllimport) HPEN_00406010 __stdcall CreatePen(
    int style,
    int width,
    unsigned long color);

#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

extern "C" void* __cdecl OtAllocateNewBlock_00406010_20260603(
    unsigned int volatile bytes);

enum {
    kResourceTypeCompositeAssetSet_00406010 = 0x07d6,
    kResourceTypeTrailPolyline_00406010 = 0x07d9,
    kTrailMapProgressPenStyle_00406010 = 0,
    kTrailMapProgressPenWidth_00406010 = 2,
    kTrailMapProgressPenColor_00406010 = 0x000000ff
};

#pragma pack(push, 1)
struct PositionedBitmap_00406010_20260603 {
    void* bitmap_info_handle;
    void* indexed_pixels_handle;
    void* bitmap_info;
    void* indexed_pixels;
    short x;
    short y;
    short width;
    short height;
    int x_mirror;
    int y_mirror;
    int right;
    int bottom;

    static void* __cdecl operator new(unsigned int bytes);

    PositionedBitmap_00406010_20260603(
        HMODULE_00406010 module,
        void* descriptor_id);
    PositionedBitmap_00406010_20260603*
        OtInitAndLoadPositionedBitmapDependency_00406010_20260603(
            HMODULE_00406010 module,
            void* descriptor_id);
    int OtLoadIndexedBitmapFromResourceDependency_00406010_20260603(
        HMODULE_00406010 module,
        unsigned short bitmap_resource_id,
        short x,
        short y,
        unsigned short width,
        unsigned short height);
};

struct TrailMapComposite_00406010_20260603 {
    PositionedBitmap_00406010_20260603* base_bitmap;
    int reserved_04[3];
    int selected_polyline_variant;
    int last_progress_segment;
    HGLOBAL_00406010 polyline_handles[4];
    void* active_points;
    void* aux_points[4];
    HPEN_00406010 progress_pen;
    int left;
    int top;
    int right;
    int bottom;

    TrailMapComposite_00406010_20260603*
        OtLoadCompositeAssetSet_20260603_Wip(
            HMODULE_00406010 module,
            LPCSTR_00406010 descriptor_id);
    void OtSelectTrailMapPolylineVariantDependency_00406010_20260603();
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void* __cdecl PositionedBitmap_00406010_20260603::operator new(
    unsigned int bytes)
{
    return OtAllocateNewBlock_00406010_20260603(bytes);
}

PositionedBitmap_00406010_20260603::PositionedBitmap_00406010_20260603(
    HMODULE_00406010 module,
    void* descriptor_id)
{
    OtInitAndLoadPositionedBitmapDependency_00406010_20260603(
        module,
        descriptor_id);
}

PositionedBitmap_00406010_20260603*
PositionedBitmap_00406010_20260603::
    OtInitAndLoadPositionedBitmapDependency_00406010_20260603(
        HMODULE_00406010,
        void*)
{
    return this;
}

int PositionedBitmap_00406010_20260603::
    OtLoadIndexedBitmapFromResourceDependency_00406010_20260603(
        HMODULE_00406010,
        unsigned short,
        short,
        short,
        unsigned short,
        unsigned short)
{
    return 0;
}

void TrailMapComposite_00406010_20260603::
    OtSelectTrailMapPolylineVariantDependency_00406010_20260603()
{
}

TrailMapComposite_00406010_20260603*
TrailMapComposite_00406010_20260603::OtLoadCompositeAssetSet_20260603_Wip(
    HMODULE_00406010 module,
    LPCSTR_00406010 descriptor_id)
{
    register TrailMapComposite_00406010_20260603* map = this;
    register int load_failed = 0;
    HGLOBAL_00406010 descriptor_handle = 0;

    if (descriptor_id == 0) {
        load_failed = 1;
    } else {
        HRSRC_00406010 descriptor_resource = FindResourceA(
            module,
            descriptor_id,
            (LPCSTR_00406010)kResourceTypeCompositeAssetSet_00406010);
        descriptor_handle = LoadResource(module, descriptor_resource);
        if (descriptor_handle == 0) {
            load_failed = 1;
        }
    }

    if (load_failed != 0) {
        PostQuitMessage(0);
    } else {
        register short* descriptor_words =
            (short*)LockResource(descriptor_handle);

        map->left = descriptor_words[0];
        map->top = descriptor_words[1];
        map->right = descriptor_words[0] + descriptor_words[2];
        map->bottom = descriptor_words[1] + descriptor_words[3];

        if (descriptor_words[4] != 0) {
            PositionedBitmap_00406010_20260603* bitmap =
                new PositionedBitmap_00406010_20260603(module, 0);
            map->base_bitmap = bitmap;
            bitmap->OtLoadIndexedBitmapFromResourceDependency_00406010_20260603(
                module,
                descriptor_words[4],
                descriptor_words[0],
                descriptor_words[1],
                descriptor_words[2],
                descriptor_words[3]);
        }

        HRSRC_00406010 resource_info = FindResourceA(
            module,
            (LPCSTR_00406010)(unsigned int)(unsigned short)descriptor_words[5],
            (LPCSTR_00406010)kResourceTypeTrailPolyline_00406010);
        map->polyline_handles[0] = LoadResource(module, resource_info);
        if (map->polyline_handles[0] == 0) {
            map->aux_points[0] = 0;
        } else {
            map->aux_points[0] = LockResource(map->polyline_handles[0]);
        }

        resource_info = FindResourceA(
            module,
            (LPCSTR_00406010)(unsigned int)(unsigned short)descriptor_words[6],
            (LPCSTR_00406010)kResourceTypeTrailPolyline_00406010);
        map->polyline_handles[1] = LoadResource(module, resource_info);
        if (map->polyline_handles[1] == 0) {
            map->aux_points[1] = 0;
        } else {
            map->aux_points[1] = LockResource(map->polyline_handles[1]);
        }

        resource_info = FindResourceA(
            module,
            (LPCSTR_00406010)(unsigned int)(unsigned short)descriptor_words[7],
            (LPCSTR_00406010)kResourceTypeTrailPolyline_00406010);
        map->polyline_handles[2] = LoadResource(module, resource_info);
        if (map->polyline_handles[2] == 0) {
            map->aux_points[2] = 0;
        } else {
            map->aux_points[2] = LockResource(map->polyline_handles[2]);
        }

        resource_info = FindResourceA(
            module,
            (LPCSTR_00406010)(unsigned int)(unsigned short)descriptor_words[8],
            (LPCSTR_00406010)kResourceTypeTrailPolyline_00406010);
        map->polyline_handles[3] = LoadResource(module, resource_info);
        if (map->polyline_handles[3] == 0) {
            map->aux_points[3] = 0;
        } else {
            map->aux_points[3] = LockResource(map->polyline_handles[3]);
        }

        map->selected_polyline_variant = 1;
        map->last_progress_segment = 0;
        map->OtSelectTrailMapPolylineVariantDependency_00406010_20260603();
        map->progress_pen = CreatePen(
            kTrailMapProgressPenStyle_00406010,
            kTrailMapProgressPenWidth_00406010,
            kTrailMapProgressPenColor_00406010);
        FreeResource(descriptor_handle);
    }

    return map;
}

#pragma optimize("", on)

#endif
