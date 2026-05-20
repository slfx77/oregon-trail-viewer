// Semantic recovery for OtRenderTrailTravelScene @ 0x00406510.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* g_gamePalette;

extern "C" void* (__stdcall *PTR_SelectPalette_00406510)(
    void* dc,
    void* palette,
    int force_background) = 0;
extern "C" unsigned int (__stdcall *PTR_RealizePalette_00406510)(void* dc) = 0;
extern "C" int (__stdcall *PTR_FillRect_00406510)(
    void* dc,
    void* rect,
    unsigned long brush) = 0;
extern "C" int (__stdcall *PTR_DeleteObject_00406510)(unsigned long object) = 0;

#pragma pack(push, 1)
struct PositionedBitmap_00006510 {
    char reserved_000[0x2c];
    int source_x;
    char reserved_030[0x14];

    int OtBlitWrappedPositionedBitmapDependency_00006510(
        void* dc,
        int source_x,
        int source_y);
};

struct TrailTravelScene_00006510 {
    char reserved_000[0x0c];
    void* sky_fill_rect;
    void* ground_fill_rect;
    char reserved_014[0x14];
    PositionedBitmap_00006510 sky_strip;
    PositionedBitmap_00006510 ground_strip;

    void OtAnimateTrailViewportFillPaletteDependency_00006510(int overlay_phase);
    unsigned long OtCreateTrailGroundBrushDependency_00006510(void* dc);
    unsigned long OtCreateTrailSkyBrushDependency_00006510(void* dc);
    void OtRenderTrailTravelOverlayDependency_00006510(
        void* dc,
        void* owner,
        unsigned int travelled_distance,
        unsigned int total_distance,
        int overlay_phase,
        int caption_id);

    void OtRenderTrailTravelScene_00006510_RealCpp(
        void* dc,
        void* owner,
        unsigned int travelled_distance,
        unsigned int total_distance,
        int overlay_phase,
        int caption_id);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailTravelScene_00006510::
OtRenderTrailTravelScene_00006510_RealCpp(
    void* dc,
    void* owner,
    unsigned int travelled_distance,
    unsigned int total_distance,
    int overlay_phase,
    int caption_id)
{
    register TrailTravelScene_00006510* scene = this;
    register int phase = overlay_phase;

    PTR_SelectPalette_00406510(dc, g_gamePalette, 0);
    PTR_RealizePalette_00406510(dc);

    scene->OtAnimateTrailViewportFillPaletteDependency_00006510(phase);

    unsigned long brush = scene->OtCreateTrailSkyBrushDependency_00006510(dc);
    PTR_FillRect_00406510(dc, scene->sky_fill_rect, brush);
    PTR_DeleteObject_00406510(brush);

    brush = scene->OtCreateTrailGroundBrushDependency_00006510(dc);
    PTR_FillRect_00406510(dc, scene->ground_fill_rect, brush);
    PTR_DeleteObject_00406510(brush);

    scene->sky_strip.OtBlitWrappedPositionedBitmapDependency_00006510(
        dc,
        scene->sky_strip.source_x,
        0);

    int source_x = scene->ground_strip.source_x;
    int ground_source_x = 1;
    if (source_x != 0) {
        ground_source_x = source_x;
    }

    scene->ground_strip.OtBlitWrappedPositionedBitmapDependency_00006510(
        dc,
        ground_source_x,
        0);

    scene->OtRenderTrailTravelOverlayDependency_00006510(
        dc,
        owner,
        travelled_distance,
        total_distance,
        phase,
        caption_id);
}

void TrailTravelScene_00006510::
OtAnimateTrailViewportFillPaletteDependency_00006510(int)
{
}

unsigned long TrailTravelScene_00006510::
OtCreateTrailGroundBrushDependency_00006510(void*)
{
    return 0;
}

unsigned long TrailTravelScene_00006510::
OtCreateTrailSkyBrushDependency_00006510(void*)
{
    return 0;
}

void TrailTravelScene_00006510::
OtRenderTrailTravelOverlayDependency_00006510(
    void*,
    void*,
    unsigned int,
    unsigned int,
    int,
    int)
{
}

int PositionedBitmap_00006510::
OtBlitWrappedPositionedBitmapDependency_00006510(void*, int, int)
{
    return 0;
}

#pragma optimize("", on)
