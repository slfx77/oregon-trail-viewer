// Reconstructed OTWIN32 trail map and labeled-display helpers.
//
// Evidence:
// - tools/ghidra/otwin32/output/onehundredfiftythird_trail_map_display_decompile.c
// - tools/ghidra/otwin32/output/onehundredfiftythird_trail_map_display_neighborhood.txt
//
// Status:
// - Source notes only. This file is not part of the build.
// - This file focuses on the trail-map composite asset, red progress-line
//   drawing, and generic labeled route/location displays.

namespace otwin::reconstructed::trail {

// TrailMapComposite fields observed so far:
// - +0x00: PositionedBitmap* optional base bitmap.
// - +0x10: selected polyline variant id, 1..4.
// - +0x14: last drawn progress segment index.
// - +0x18/+0x1c/+0x20/+0x24: HGLOBAL handles for up to four type-0x7d9 aux blocks.
// - +0x28: active polyline point-list pointer.
// - +0x2c/+0x30/+0x34/+0x38: locked type-0x7d9 aux block pointers.
// - +0x3c: HPEN for the red route-progress line.
// - +0x40/+0x44/+0x48/+0x4c: composite bounds left/top/right/bottom.

// 00406010
//
// Loads a composite descriptor from resource type 0x7d6. The descriptor format
// recovered from use is:
//
//   int16_t x;
//   int16_t y;
//   int16_t width;
//   int16_t height;
//   int16_t bitmap_resource_id;
//   int16_t aux_resource_id[4];   // type 0x7d9
//
// The optional bitmap is loaded as RT_RCDATA indexed pixels using the descriptor
// rectangle. The four auxiliary resources are locked and later used as the
// alternate trail-map polyline point lists.
void OtLoadCompositeAssetSet(/* TrailMapComposite* map, HMODULE module, LPCSTR descriptor_id */)
{
    // if (descriptor_id == nullptr) PostQuitMessage(0);
    // HRSRC info = FindResourceA(module, descriptor_id, MAKEINTRESOURCEA(0x7d6));
    // HGLOBAL descriptor_handle = LoadResource(module, info);
    // if (descriptor_handle == nullptr) PostQuitMessage(0);
    //
    // const int16_t* words = static_cast<const int16_t*>(LockResource(descriptor_handle));
    // map->left = words[0];
    // map->top = words[1];
    // map->right = words[0] + words[2];
    // map->bottom = words[1] + words[3];
    //
    // if (words[4] != 0) {
    //     map->base_bitmap = allocate_positioned_bitmap();
    //     OtLoadIndexedBitmapFromResource(
    //         map->base_bitmap, module, words[4], words[0], words[1], words[2], words[3]);
    // }
    //
    // for each aux_resource_id in words[5..8]:
    //   handle = LoadResource(module, FindResourceA(module, id, MAKEINTRESOURCEA(0x7d9)));
    //   map->aux_points[i] = handle ? LockResource(handle) : nullptr;
    //
    // map->selected_polyline_variant = 1;
    // map->last_progress_segment = 0;
    // OtSelectTrailMapPolylineVariant(map);
    // map->progress_pen = CreatePen(PS_SOLID, 2, RGB(255, 0, 0));
    // FreeResource(descriptor_handle);
}

// 00406290
//
// Selects one of the four loaded type-0x7d9 point lists. The decision uses the
// route history copied from the journey state and the current route id:
// - marker 8 toggles the Fort Bridger branch state,
// - marker 0x0f toggles the Fort Walla Walla branch state.
void OtSelectTrailMapPolylineVariant(/* TrailMapComposite* map */)
{
    // bool has_not_seen_marker_8 = true;
    // bool has_not_seen_marker_0f = true;
    // Copy journey route-history block from DAT_00439d58 + 0x60.
    // Inspect entries after the first seven stored positions up to the current count.
    //
    // if current_route == 8: has_not_seen_marker_8 = false;
    // if current_route == 0x0f: has_not_seen_marker_0f = false;
    //
    // if (!has_not_seen_marker_8 && !has_not_seen_marker_0f) {
    //     map->active_points = map->aux_points[0];
    //     map->selected_polyline_variant = 1;
    // } else if (has_not_seen_marker_8 && !has_not_seen_marker_0f) {
    //     map->active_points = map->aux_points[1];
    //     map->selected_polyline_variant = 2;
    // } else if (!has_not_seen_marker_8 && has_not_seen_marker_0f) {
    //     map->active_points = map->aux_points[2];
    //     map->selected_polyline_variant = 3;
    // } else {
    //     map->active_points = map->aux_points[3];
    //     map->selected_polyline_variant = 4;
    // }
}

// 00405f70
//
// Clears the visible trail-map progress line by redrawing the base positioned
// bitmap, resets the last drawn segment index, then advances to the requested
// progress.
void OtResetTrailMapProgressLine(
    /* TrailMapComposite* map, HWND map_window, HDC dc, int travel_progress */)
{
    // if (map->base_bitmap != nullptr) {
    //     OtBlitWrappedPositionedBitmap(map->base_bitmap, dc, 0, 0);
    // }
    // map->last_progress_segment = 0;
    // OtAdvanceTrailMapProgressLine(map, map_window, travel_progress);
}

// 00405fb0
//
// Draws one progress-line segment between two points in the active polyline
// list. Each point is two signed 16-bit values: x, y. A destination point of
// `(0, 0)` suppresses the segment.
void OtDrawTrailMapProgressSegment(
    /* TrailMapComposite* map, HDC dc, int from_index, int to_index */)
{
    // const Point* points = map->active_points;
    // if (points[to_index].x != 0 && points[to_index].y != 0) {
    //     MoveToEx(dc, points[from_index].x, points[from_index].y, nullptr);
    //     LineTo(dc, points[to_index].x, points[to_index].y);
    // }
}

// 00406370
//
// Advances the red progress line incrementally. The caller passes a larger
// travel-progress value; this function divides it by 10, clamps to 0xcf, and
// draws only missing point-to-point segments since the previous call.
void OtAdvanceTrailMapProgressLine(/* TrailMapComposite* map, HWND map_window, int travel_progress */)
{
    // HDC dc = GetDC(map_window);
    // SelectPalette(dc, DAT_004390bc, false);
    // RealizePalette(dc);
    // SelectObject(dc, map->progress_pen);
    //
    // int target_segment = travel_progress / 10;
    // if (target_segment > 0xcf) target_segment = 0xcf;
    //
    // int current = map->last_progress_segment;
    // while (current + 1 < target_segment) {
    //     OtDrawTrailMapProgressSegment(map, dc, current, current + 1);
    //     ++current;
    // }
    // if (map->last_progress_segment < target_segment) {
    //     map->last_progress_segment = target_segment - 1;
    // }
    // ReleaseDC(map_window, dc);
}

// LabeledBitmapDisplay fields observed so far:
// - +0x00: PositionedBitmap* image.
// - +0x04: HWND label_window.
// - +0x10/+0x14/+0x18/+0x1c: image bounds.
// - +0x20/+0x24/+0x28/+0x2c: label bounds.

// 00405bd0
//
// Loads a route/location display descriptor from resource type 0x7d3. The
// descriptor stores image bounds, a bitmap resource id, label bounds, and a
// label string id. A child STATIC control is created for the label.
void OtInitLandmarkDisplay(
    /* LabeledBitmapDisplay* display, HMODULE module, HWND parent, LPCSTR descriptor_id */)
{
    // HRSRC info = FindResourceA(module, descriptor_id, MAKEINTRESOURCEA(0x7d3));
    // HGLOBAL handle = LoadResource(module, info);
    // if (handle == nullptr) {
    //     MessageBoxA(parent, "Can't load resource", "LandmarkDisplay constructor", 0);
    //     PostQuitMessage(0);
    //     return;
    // }
    //
    // const int16_t* words = static_cast<const int16_t*>(LockResource(handle));
    // image rect = words[0], words[1], words[2], words[3].
    // label rect = words[5], words[6], words[7], words[8].
    // display->image = allocate_positioned_bitmap();
    // OtLoadIndexedBitmapFromResource(display->image, DAT_004390ac,
    //                                 words[4], words[0], words[1], words[2], words[3]);
    // LoadStringA(DAT_004390ac, words[9], text, 99);
    // display->label_window = CreateWindowExA(
    //     0, "STATIC", text, WS_CHILD | SS_CENTER,
    //     label_x, label_y, label_w, label_h,
    //     parent, MAKEINTRESOURCEA(0x1f40), module, nullptr);
    // FreeResource(handle);
}

// 00405db0
//
// Blits the display image and shows the label window if hidden.
void OtShowTrailOverlayWindow(/* LabeledBitmapDisplay* display, HDC dc, int source_x */)
{
    // OtBlitWrappedPositionedBitmap(display->image, dc, source_x, 0);
    // if (!IsWindowVisible(display->label_window)) {
    //     ShowWindow(display->label_window, SW_SHOW);
    // }
}

// 00405df0
//
// Hides the label/static child window for the overlay/display.
void OtHideTrailOverlayWindow(/* LabeledBitmapDisplay* display */)
{
    // ShowWindow(display->label_window, SW_HIDE);
}

// 00405f00
//
// Updates the display's label text and image. Passing zero for the final flag
// hides the label before updating its text. The image reload path passes zero
// geometry, which preserves the descriptor geometry already stored in the
// positioned bitmap object.
void OtUpdateLabeledBitmapDisplay(
    /* LabeledBitmapDisplay* display, uint16_t bitmap_resource_id, UINT string_id, int keep_visible */)
{
    // LoadStringA(DAT_004390ac, string_id, text, 99);
    // if (keep_visible == 0) {
    //     ShowWindow(display->label_window, SW_HIDE);
    //     SetWindowTextA(display->label_window, text);
    // }
    // OtLoadIndexedBitmapFromResource(display->image, DAT_004390ac,
    //                                 bitmap_resource_id, 0, 0, 0, 0);
}

}  // namespace otwin::reconstructed::trail
