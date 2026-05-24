// Reconstructed OTWIN32 trail map and labeled-display helpers.
//
// Evidence:
// - tools/ghidra/otwin32/output/onehundredfiftythird_trail_map_display_decompile.c
// - tools/ghidra/otwin32/output/onehundredfiftythird_trail_map_display_neighborhood.txt
//
// Status:
// - Real semantic C++ reconstruction for the trail map composite asset, red
//   progress-line drawing, and generic labeled route/location displays.
// - Allocation and global-state dependencies are explicit parameters here so
//   the recovered control flow remains readable without hiding unresolved
//   runtime ownership behind fake globals.

#include "../graphics/indexed_bitmap_primitives.h"

namespace otwin::reconstructed::trail {

using otwin::reconstructed::graphics::BOOL;
using otwin::reconstructed::graphics::DWORD;
using otwin::reconstructed::graphics::HMODULE;
using otwin::reconstructed::graphics::HRSRC;
using otwin::reconstructed::graphics::HGLOBAL;
using otwin::reconstructed::graphics::HDC;
using otwin::reconstructed::graphics::LPCSTR;
using otwin::reconstructed::graphics::PositionedBitmap;
using otwin::reconstructed::graphics::UINT;
using otwin::reconstructed::graphics::WORD;
using otwin::reconstructed::graphics::OtInitPositionedBitmap;
using otwin::reconstructed::graphics::OtLoadIndexedBitmapFromResource;
using otwin::reconstructed::graphics::OtBlitWrappedPositionedBitmap;
using otwin::reconstructed::graphics::OtMakeIntResource;
using otwin::reconstructed::graphics::FindResourceA;
using otwin::reconstructed::graphics::LoadResource;
using otwin::reconstructed::graphics::LockResource;
using otwin::reconstructed::graphics::FreeResource;

using HWND = void*;
using HMENU = void*;
using HPALETTE = void*;
using HPEN = void*;
using HGDIOBJ = void*;
using COLORREF = unsigned long;

constexpr WORD kResourceTypeLandmarkDisplay = 0x07d3;
constexpr WORD kResourceTypeCompositeAssetSet = 0x07d6;
constexpr WORD kResourceTypeTrailPolyline = 0x07d9;
constexpr int kShowWindowHide = 0;
constexpr int kShowWindowShow = 5;
constexpr DWORD kStaticCenteredChildStyle = 0x40000001ul;
constexpr int kCreatePenSolid = 0;
constexpr int kTrailProgressPenWidth = 2;
constexpr COLORREF kTrailProgressPenColor = 0x000000fful;
constexpr int kTrailProgressScale = 10;
constexpr int kTrailProgressSegmentClamp = 0xcf;
constexpr int kLandmarkLabelStringCapacity = 99;
constexpr int kLandmarkLabelControlId = 0x1f40;
constexpr BOOL kFalse = 0;

#ifndef OTWIN_RECONSTRUCTED_WINAPI
#if defined(_MSC_VER)
#define OTWIN_RECONSTRUCTED_WINAPI __stdcall
#else
#define OTWIN_RECONSTRUCTED_WINAPI
#endif
#endif

extern "C" {
void OTWIN_RECONSTRUCTED_WINAPI PostQuitMessage(int exit_code);
int OTWIN_RECONSTRUCTED_WINAPI MessageBoxA(HWND window, const char* text, const char* caption, unsigned int type);
int OTWIN_RECONSTRUCTED_WINAPI LoadStringA(HMODULE instance, UINT string_id, char* buffer, int max_chars);
HWND OTWIN_RECONSTRUCTED_WINAPI CreateWindowExA(unsigned long ex_style,
                                                const char* class_name,
                                                const char* window_name,
                                                unsigned long style,
                                                int x,
                                                int y,
                                                int width,
                                                int height,
                                                HWND parent,
                                                HMENU menu,
                                                HMODULE instance,
                                                void* parameter);
BOOL OTWIN_RECONSTRUCTED_WINAPI IsWindowVisible(HWND window);
BOOL OTWIN_RECONSTRUCTED_WINAPI ShowWindow(HWND window, int command);
BOOL OTWIN_RECONSTRUCTED_WINAPI SetWindowTextA(HWND window, const char* text);
HDC OTWIN_RECONSTRUCTED_WINAPI GetDC(HWND window);
int OTWIN_RECONSTRUCTED_WINAPI ReleaseDC(HWND window, HDC dc);
HPALETTE OTWIN_RECONSTRUCTED_WINAPI SelectPalette(HDC dc, HPALETTE palette, BOOL force_background);
unsigned int OTWIN_RECONSTRUCTED_WINAPI RealizePalette(HDC dc);
HGDIOBJ OTWIN_RECONSTRUCTED_WINAPI SelectObject(HDC dc, HGDIOBJ object);
HPEN OTWIN_RECONSTRUCTED_WINAPI CreatePen(int style, int width, COLORREF color);
BOOL OTWIN_RECONSTRUCTED_WINAPI MoveToEx(HDC dc, int x, int y, void* previous_point);
BOOL OTWIN_RECONSTRUCTED_WINAPI LineTo(HDC dc, int x, int y);
}

struct TrailMapPoint {
    short x;
    short y;
};

struct TrailMapComposite {
    PositionedBitmap* base_bitmap; // +0x00
    int reserved_04[3];            // +0x04..+0x0c
    int selected_polyline_variant; // +0x10
    int last_progress_segment;     // +0x14
    HGLOBAL polyline_handles[4];   // +0x18..+0x24
    const TrailMapPoint* active_points; // +0x28
    const TrailMapPoint* aux_points[4]; // +0x2c..+0x38
    HPEN progress_pen;                  // +0x3c
    int left;                           // +0x40
    int top;                            // +0x44
    int right;                          // +0x48
    int bottom;                         // +0x4c
};

struct LabeledBitmapDisplay {
    PositionedBitmap* image; // +0x00
    HWND label_window;       // +0x04
    int reserved_08[2];      // +0x08..+0x0c
    int image_left;          // +0x10
    int image_top;           // +0x14
    int image_right;         // +0x18
    int image_bottom;        // +0x1c
    int label_left;          // +0x20
    int label_top;           // +0x24
    int label_right;         // +0x28
    int label_bottom;        // +0x2c
};

#pragma pack(push, 1)
struct TrailJourneyPathState {
    char reserved_00[0x5e];
    short route_history_count;   // +0x5e
    short route_history[13];     // +0x60
    char reserved_7a[0x14];
    short current_route;         // +0x8e
};
#pragma pack(pop)

using AllocatePositionedBitmapFn = PositionedBitmap* (*)();

namespace {

constexpr const char kStaticClassName[] = "STATIC";
constexpr const char kLandmarkLoadErrorText[] = "Can't load resource";
constexpr const char kLandmarkLoadErrorCaption[] = "LandmarkDisplay constructor";

void OtLoadTrailPolylineResource(HMODULE module,
                                 unsigned short resource_id,
                                 HGLOBAL* out_handle,
                                 const TrailMapPoint** out_points)
{
    *out_handle = nullptr;
    *out_points = nullptr;

    if (resource_id == 0) {
        return;
    }

    HRSRC resource_info =
        FindResourceA(module, OtMakeIntResource(resource_id), OtMakeIntResource(kResourceTypeTrailPolyline));
    HGLOBAL resource_handle = LoadResource(module, resource_info);
    *out_handle = resource_handle;
    if (resource_handle != nullptr) {
        *out_points = static_cast<const TrailMapPoint*>(LockResource(resource_handle));
    }
}

int OtClampTrailProgressSegment(int travel_progress)
{
    int segment = travel_progress / kTrailProgressScale;
    if (segment > kTrailProgressSegmentClamp) {
        segment = kTrailProgressSegmentClamp;
    }

    return segment;
}

}  // namespace

void OtSelectTrailMapPolylineVariant(TrailMapComposite* map, const TrailJourneyPathState* journey);
void OtAdvanceTrailMapProgressLine(TrailMapComposite* map, HWND map_window, int travel_progress, HPALETTE palette);

// 00406010
//
// Loads a composite descriptor from resource type 0x7d6. The descriptor format
// is:
//
//   int16_t x;
//   int16_t y;
//   int16_t width;
//   int16_t height;
//   int16_t bitmap_resource_id;
//   int16_t aux_resource_id[4];   // type 0x7d9
TrailMapComposite* OtLoadCompositeAssetSet(TrailMapComposite* map,
                                           HMODULE module,
                                           LPCSTR descriptor_id,
                                           const TrailJourneyPathState* journey,
                                           AllocatePositionedBitmapFn allocate_positioned_bitmap)
{
    if (map == nullptr) {
        return nullptr;
    }

    HGLOBAL descriptor_handle = nullptr;
    if (descriptor_id != nullptr) {
        HRSRC resource_info =
            FindResourceA(module, descriptor_id, OtMakeIntResource(kResourceTypeCompositeAssetSet));
        descriptor_handle = LoadResource(module, resource_info);
    }

    if (descriptor_handle == nullptr) {
        PostQuitMessage(0);
        return map;
    }

    const short* descriptor_words = static_cast<const short*>(LockResource(descriptor_handle));
    if (descriptor_words == nullptr) {
        FreeResource(descriptor_handle);
        PostQuitMessage(0);
        return map;
    }

    map->left = descriptor_words[0];
    map->top = descriptor_words[1];
    map->right = descriptor_words[0] + descriptor_words[2];
    map->bottom = descriptor_words[1] + descriptor_words[3];

    map->base_bitmap = nullptr;
    if (descriptor_words[4] != 0 && allocate_positioned_bitmap != nullptr) {
        map->base_bitmap = allocate_positioned_bitmap();
        if (map->base_bitmap != nullptr) {
            OtInitPositionedBitmap(map->base_bitmap);
            OtLoadIndexedBitmapFromResource(map->base_bitmap,
                                            module,
                                            static_cast<unsigned short>(descriptor_words[4]),
                                            descriptor_words[0],
                                            descriptor_words[1],
                                            static_cast<unsigned short>(descriptor_words[2]),
                                            static_cast<unsigned short>(descriptor_words[3]));
        }
    }

    for (int index = 0; index < 4; ++index) {
        OtLoadTrailPolylineResource(module,
                                    static_cast<unsigned short>(descriptor_words[5 + index]),
                                    &map->polyline_handles[index],
                                    &map->aux_points[index]);
    }

    map->selected_polyline_variant = 1;
    map->last_progress_segment = 0;
    OtSelectTrailMapPolylineVariant(map, journey);
    map->progress_pen = CreatePen(kCreatePenSolid, kTrailProgressPenWidth, kTrailProgressPenColor);
    FreeResource(descriptor_handle);
    return map;
}

// 00406290
//
// Selects one of the four loaded type-0x7d9 point lists. The decision uses the
// current route plus the stored route-history tail to determine whether the
// party has passed through Fort Bridger (8) and Fort Walla Walla (0x0f).
void OtSelectTrailMapPolylineVariant(TrailMapComposite* map, const TrailJourneyPathState* journey)
{
    if (map == nullptr) {
        return;
    }

    bool has_not_seen_marker_8 = true;
    bool has_not_seen_marker_0f = true;

    if (journey != nullptr && journey->route_history_count > 7) {
        const int history_entries_to_scan = journey->route_history_count - 7;
        for (int index = 0; index < history_entries_to_scan && index < 13; ++index) {
            if (journey->route_history[index] == 8) {
                has_not_seen_marker_8 = false;
            } else if (journey->route_history[index] == 0x0f) {
                has_not_seen_marker_0f = false;
            }
        }

        if (journey->current_route == 8) {
            has_not_seen_marker_8 = false;
        } else if (journey->current_route == 0x0f) {
            has_not_seen_marker_0f = false;
        }
    }

    if (has_not_seen_marker_8) {
        if (has_not_seen_marker_0f) {
            map->active_points = map->aux_points[3];
            map->selected_polyline_variant = 4;
            return;
        }

        map->active_points = map->aux_points[1];
        map->selected_polyline_variant = 2;
        return;
    }

    if (has_not_seen_marker_0f) {
        map->active_points = map->aux_points[2];
        map->selected_polyline_variant = 3;
        return;
    }

    map->active_points = map->aux_points[0];
    map->selected_polyline_variant = 1;
}

// 00405f70
//
// Clears the visible trail-map progress line by redrawing the base positioned
// bitmap, resets the last drawn segment index, then advances to the requested
// progress.
void OtResetTrailMapProgressLine(TrailMapComposite* map,
                                 HWND map_window,
                                 HDC dc,
                                 int travel_progress,
                                 HPALETTE palette)
{
    if (map == nullptr) {
        return;
    }

    if (map->base_bitmap != nullptr) {
        OtBlitWrappedPositionedBitmap(map->base_bitmap, dc, 0, 0);
    }

    map->last_progress_segment = 0;
    OtAdvanceTrailMapProgressLine(map, map_window, travel_progress, palette);
}

// 00405fb0
//
// Draws one progress-line segment between two points in the active polyline
// list. A destination point of (0, 0) suppresses the segment.
void OtDrawTrailMapProgressSegment(const TrailMapComposite* map, HDC dc, int from_index, int to_index)
{
    if (map == nullptr || map->active_points == nullptr) {
        return;
    }

    const TrailMapPoint destination = map->active_points[to_index];
    if (destination.x != 0 && destination.y != 0) {
        const TrailMapPoint origin = map->active_points[from_index];
        MoveToEx(dc, origin.x, origin.y, nullptr);
        LineTo(dc, destination.x, destination.y);
    }
}

// 00406370
//
// Advances the red progress line incrementally. The caller passes a larger
// travel-progress value; this function divides it by 10, clamps to 0xcf, and
// draws only the missing point-to-point segments since the previous call.
void OtAdvanceTrailMapProgressLine(TrailMapComposite* map, HWND map_window, int travel_progress, HPALETTE palette)
{
    if (map == nullptr) {
        return;
    }

    HDC dc = GetDC(map_window);
    SelectPalette(dc, palette, kFalse);
    RealizePalette(dc);
    SelectObject(dc, map->progress_pen);

    const int target_segment = OtClampTrailProgressSegment(travel_progress);
    int current_segment = map->last_progress_segment;
    if (current_segment < target_segment) {
        while (current_segment + 1 < target_segment) {
            OtDrawTrailMapProgressSegment(map, dc, current_segment, current_segment + 1);
            ++current_segment;
        }

        map->last_progress_segment = target_segment - 1;
    }

    ReleaseDC(map_window, dc);
}

// 00405bd0
//
// Loads a route/location display descriptor from resource type 0x7d3. The
// descriptor stores image bounds, a bitmap resource id, label bounds, and a
// label string id. A child STATIC control is created for the label.
LabeledBitmapDisplay* OtInitLandmarkDisplay(LabeledBitmapDisplay* display,
                                            HMODULE module,
                                            HWND parent,
                                            LPCSTR descriptor_id,
                                            AllocatePositionedBitmapFn allocate_positioned_bitmap)
{
    if (display == nullptr) {
        return nullptr;
    }

    HGLOBAL descriptor_handle = nullptr;
    if (descriptor_id != nullptr) {
        HRSRC resource_info =
            FindResourceA(module, descriptor_id, OtMakeIntResource(kResourceTypeLandmarkDisplay));
        descriptor_handle = LoadResource(module, resource_info);
    }

    if (descriptor_handle == nullptr) {
        MessageBoxA(parent, kLandmarkLoadErrorText, kLandmarkLoadErrorCaption, 0);
        PostQuitMessage(0);
        return display;
    }

    const short* descriptor_words = static_cast<const short*>(LockResource(descriptor_handle));
    if (descriptor_words == nullptr) {
        FreeResource(descriptor_handle);
        MessageBoxA(parent, kLandmarkLoadErrorText, kLandmarkLoadErrorCaption, 0);
        PostQuitMessage(0);
        return display;
    }

    display->image_left = descriptor_words[0];
    display->image_top = descriptor_words[1];
    display->image_right = descriptor_words[0] + descriptor_words[2];
    display->image_bottom = descriptor_words[1] + descriptor_words[3];
    display->label_left = descriptor_words[5];
    display->label_top = descriptor_words[6];
    display->label_right = descriptor_words[5] + descriptor_words[7];
    display->label_bottom = descriptor_words[6] + descriptor_words[8];

    display->image = nullptr;
    if (allocate_positioned_bitmap != nullptr) {
        display->image = allocate_positioned_bitmap();
        if (display->image != nullptr) {
            OtInitPositionedBitmap(display->image);
            OtLoadIndexedBitmapFromResource(display->image,
                                            module,
                                            static_cast<unsigned short>(descriptor_words[4]),
                                            descriptor_words[0],
                                            descriptor_words[1],
                                            static_cast<unsigned short>(descriptor_words[2]),
                                            static_cast<unsigned short>(descriptor_words[3]));
        }
    }

    char label_text[100] = {};
    LoadStringA(module, static_cast<unsigned short>(descriptor_words[9]), label_text, kLandmarkLabelStringCapacity);

    display->label_window = CreateWindowExA(0,
                                            kStaticClassName,
                                            label_text,
                                            kStaticCenteredChildStyle,
                                            display->label_left,
                                            display->label_top,
                                            display->label_right - display->label_left,
                                            display->label_bottom - display->label_top,
                                            parent,
                                            reinterpret_cast<HMENU>(static_cast<unsigned long long>(kLandmarkLabelControlId)),
                                            module,
                                            nullptr);

    FreeResource(descriptor_handle);
    return display;
}

// 00405db0
//
// Blits the display image and shows the label window if hidden.
void OtShowTrailOverlayWindow(LabeledBitmapDisplay* display, HDC dc, int source_x)
{
    if (display == nullptr || display->image == nullptr) {
        return;
    }

    OtBlitWrappedPositionedBitmap(display->image, dc, source_x, 0);
    if (IsWindowVisible(display->label_window) == kFalse) {
        ShowWindow(display->label_window, kShowWindowShow);
    }
}

// 00405df0
//
// Hides the label/static child window for the overlay/display.
void OtHideTrailOverlayWindow(LabeledBitmapDisplay* display)
{
    if (display != nullptr) {
        ShowWindow(display->label_window, kShowWindowHide);
    }
}

// 00405f00
//
// Updates the display's label text and image. Passing zero for the final flag
// hides the label before updating its text. The image reload path passes zero
// geometry, which preserves the descriptor geometry already stored in the
// positioned bitmap object.
void OtUpdateLabeledBitmapDisplay(LabeledBitmapDisplay* display,
                                  HMODULE module,
                                  unsigned short bitmap_resource_id,
                                  UINT string_id,
                                  int keep_visible)
{
    if (display == nullptr || display->image == nullptr) {
        return;
    }

    char label_text[100] = {};
    LoadStringA(module, string_id, label_text, kLandmarkLabelStringCapacity);
    if (keep_visible == 0) {
        ShowWindow(display->label_window, kShowWindowHide);
        SetWindowTextA(display->label_window, label_text);
    }

    OtLoadIndexedBitmapFromResource(display->image, module, bitmap_resource_id, 0, 0, 0, 0);
}

}  // namespace otwin::reconstructed::trail
