// Semantic river-view display register-shape trials.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int (__stdcall *PTR_ShowWindow_00427f00_43pct)(
    void* window,
    int command_show) = 0;

#pragma pack(push, 1)
struct RawIndexedBitmap_00427f00_43pct {
    void OtBlitRawIndexedBitmapDependency_00427f00_43pct(void* dc, int x, int y);
};

struct RiverCrossingView_00427f00_43pct {
    char reserved_00[0x40];
    void* child_window;
    char reserved_44[0x48];
    RawIndexedBitmap_00427f00_43pct* base_bitmap;

    void OtUpdateRiverCrossingOverlayDependency_00427f00_43pct(void* dc, void* owner);
    void OtShowRiverCrossingViewAlt1_00427f00_43pct(void* dc, void* owner);
    void OtShowRiverCrossingViewAlt2_00427f00_43pct(void* dc, void* owner);
};
#pragma pack(pop)

#pragma optimize("a", on)
#pragma optimize("s", off)
#pragma optimize("t", on)

void RawIndexedBitmap_00427f00_43pct::OtBlitRawIndexedBitmapDependency_00427f00_43pct(
    void*,
    int,
    int)
{
}

void RiverCrossingView_00427f00_43pct::OtUpdateRiverCrossingOverlayDependency_00427f00_43pct(
    void*,
    void*)
{
}

/**
 * Purpose: show the river-crossing child window, draw the base river bitmap,
 * and then draw the dynamic crossing overlay.
 *
 * Parameters:
 * - dc: destination device context used for both the base bitmap and overlay.
 * - owner: owner window passed through to the overlay refresh helper.
 */
void RiverCrossingView_00427f00_43pct::OtShowRiverCrossingViewAlt1_00427f00_43pct(
    void* dc,
    void* owner)
{
    register void* draw_dc = dc;
    register RiverCrossingView_00427f00_43pct* view = this;

    PTR_ShowWindow_00427f00_43pct(view->child_window, 5);
    view->base_bitmap->OtBlitRawIndexedBitmapDependency_00427f00_43pct(draw_dc, 0x3b, 1);
    view->OtUpdateRiverCrossingOverlayDependency_00427f00_43pct(draw_dc, owner);
}

/**
 * Purpose: show the river-crossing child window, draw the base river bitmap,
 * and then draw the dynamic crossing overlay.
 *
 * Parameters:
 * - dc: destination device context used for both the base bitmap and overlay.
 * - owner: owner window passed through to the overlay refresh helper.
 */
void RiverCrossingView_00427f00_43pct::OtShowRiverCrossingViewAlt2_00427f00_43pct(
    void* dc,
    void* owner)
{
    register void* draw_dc = dc;
    register RiverCrossingView_00427f00_43pct* view = this;
    void* overlay_owner = owner;

    PTR_ShowWindow_00427f00_43pct(view->child_window, 5);
    view->base_bitmap->OtBlitRawIndexedBitmapDependency_00427f00_43pct(draw_dc, 0x3b, 1);
    view->OtUpdateRiverCrossingOverlayDependency_00427f00_43pct(draw_dc, overlay_owner);
}
