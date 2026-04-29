// Semantic trail-map segment drawing register-shape trials.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" int (__stdcall *PTR_MoveToEx_00405fb0_44pct)(
    void* dc,
    int x,
    int y,
    void* previous_point) = 0;
extern "C" int (__stdcall *PTR_LineTo_00405fb0_44pct)(void* dc, int x, int y) = 0;

#pragma pack(push, 1)
struct TrailMapPoint_00405fb0_44pct {
    short x;
    short y;
};

struct TrailMapDisplay_00405fb0_44pct {
    char reserved_00[0x28];
    TrailMapPoint_00405fb0_44pct* progress_points;

    void OtDrawTrailMapProgressSegmentAlt1_00405fb0_44pct(
        void* dc,
        int previous_index,
        int current_index);
    void OtDrawTrailMapProgressSegmentAlt2_00405fb0_44pct(
        void* dc,
        int previous_index,
        int current_index);
    void OtDrawTrailMapProgressSegmentAlt3_00405fb0_44pct(
        void* dc,
        int previous_index,
        int current_index);
    void OtDrawTrailMapProgressSegmentAlt4_00405fb0_44pct(
        void* dc,
        int previous_index,
        int current_index);
    void OtDrawTrailMapProgressSegmentAlt5_00405fb0_44pct(
        void* dc,
        int previous_index,
        int current_index);
    void OtDrawTrailMapProgressSegmentAlt6_00405fb0_44pct(
        void* dc,
        int previous_index,
        int current_index);
    void OtDrawTrailMapProgressSegmentAlt7_00405fb0_44pct(
        void* dc,
        int previous_index,
        int current_index);
    void OtDrawTrailMapProgressSegmentAlt8_00405fb0_44pct(
        void* dc,
        int previous_index,
        int current_index);
    void OtDrawTrailMapProgressSegmentAlt9_00405fb0_44pct(
        void* dc,
        int previous_index,
        int current_index);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

/**
 * Purpose: draw a visible trail-map progress segment between two route points.
 *
 * Parameters:
 * - dc: destination device context that receives MoveToEx and LineTo calls.
 * - previous_index: route-point index used as the line start.
 * - current_index: route-point index used as the line end; zeroed points are skipped.
 */
void TrailMapDisplay_00405fb0_44pct::OtDrawTrailMapProgressSegmentAlt1_00405fb0_44pct(
    void* dc,
    int previous_index,
    int current_index)
{
    register TrailMapDisplay_00405fb0_44pct* view = this;
    register int index = current_index;
    TrailMapPoint_00405fb0_44pct* current_point = view->progress_points + index;

    if (current_point->x != 0 && current_point->y != 0) {
        TrailMapPoint_00405fb0_44pct* previous_point = view->progress_points + previous_index;
        PTR_MoveToEx_00405fb0_44pct(dc, previous_point->x, previous_point->y, 0);

        TrailMapPoint_00405fb0_44pct* points = view->progress_points;
        int y = points[index].y;
        int x = points[index].x;
        PTR_LineTo_00405fb0_44pct(dc, x, y);
    }
}

/**
 * Purpose: draw a visible trail-map progress segment between two route points.
 *
 * Parameters:
 * - dc: destination device context that receives MoveToEx and LineTo calls.
 * - previous_index: route-point index used as the line start.
 * - current_index: route-point index used as the line end; zeroed points are skipped.
 */
void TrailMapDisplay_00405fb0_44pct::OtDrawTrailMapProgressSegmentAlt2_00405fb0_44pct(
    void* dc,
    int previous_index,
    int current_index)
{
    register TrailMapDisplay_00405fb0_44pct* view = this;
    register int index = current_index;
    TrailMapPoint_00405fb0_44pct* current_point = view->progress_points + index;

    if (current_point->x != 0 && current_point->y != 0) {
        TrailMapPoint_00405fb0_44pct* previous_point = view->progress_points + previous_index;
        PTR_MoveToEx_00405fb0_44pct(dc, previous_point->x, previous_point->y, 0);

        short* point_words = reinterpret_cast<short*>(view->progress_points + index);
        int y = point_words[1];
        int x = point_words[0];
        PTR_LineTo_00405fb0_44pct(dc, x, y);
    }
}

/**
 * Purpose: draw a visible trail-map progress segment between two route points.
 *
 * Parameters:
 * - dc: destination device context that receives MoveToEx and LineTo calls.
 * - previous_index: route-point index used as the line start.
 * - current_index: route-point index used as the line end; zeroed points are skipped.
 */
void TrailMapDisplay_00405fb0_44pct::OtDrawTrailMapProgressSegmentAlt3_00405fb0_44pct(
    void* dc,
    int previous_index,
    int current_index)
{
    register TrailMapDisplay_00405fb0_44pct* view = this;
    register int index = current_index;
    TrailMapPoint_00405fb0_44pct* current_point = view->progress_points + index;

    if (current_point->x != 0 && current_point->y != 0) {
        TrailMapPoint_00405fb0_44pct* previous_point = view->progress_points + previous_index;
        PTR_MoveToEx_00405fb0_44pct(dc, previous_point->x, previous_point->y, 0);

        register int y = current_point->y;
        register int x = current_point->x;
        PTR_LineTo_00405fb0_44pct(dc, x, y);
    }
}

/**
 * Purpose: draw a visible trail-map progress segment between two route points.
 *
 * Parameters:
 * - dc: destination device context that receives MoveToEx and LineTo calls.
 * - previous_index: route-point index used as the line start.
 * - current_index: route-point index used as the line end; zeroed points are skipped.
 */
void TrailMapDisplay_00405fb0_44pct::OtDrawTrailMapProgressSegmentAlt4_00405fb0_44pct(
    void* dc,
    int previous_index,
    int current_index)
{
    register TrailMapDisplay_00405fb0_44pct* view = this;
    register int index = current_index;
    TrailMapPoint_00405fb0_44pct* current_point = view->progress_points + index;

    if (current_point->x != 0 && current_point->y != 0) {
        TrailMapPoint_00405fb0_44pct* previous_point = view->progress_points + previous_index;
        PTR_MoveToEx_00405fb0_44pct(dc, previous_point->x, previous_point->y, 0);

        TrailMapPoint_00405fb0_44pct* points = view->progress_points;
        int x = points[index].x;
        int y = points[index].y;
        PTR_LineTo_00405fb0_44pct(dc, x, y);
    }
}

/**
 * Purpose: draw a visible trail-map progress segment between two route points.
 *
 * Parameters:
 * - dc: destination device context that receives MoveToEx and LineTo calls.
 * - previous_index: route-point index used as the line start.
 * - current_index: route-point index used as the line end; zeroed points are skipped.
 */
void TrailMapDisplay_00405fb0_44pct::OtDrawTrailMapProgressSegmentAlt5_00405fb0_44pct(
    void* dc,
    int previous_index,
    int current_index)
{
    register TrailMapDisplay_00405fb0_44pct* view = this;
    register int index = current_index;
    TrailMapPoint_00405fb0_44pct* current_point = view->progress_points + index;

    if (current_point->x != 0 && current_point->y != 0) {
        TrailMapPoint_00405fb0_44pct* previous_point = view->progress_points + previous_index;
        PTR_MoveToEx_00405fb0_44pct(dc, previous_point->x, previous_point->y, 0);

        register int x = current_point->x;
        register int y = current_point->y;
        PTR_LineTo_00405fb0_44pct(dc, x, y);
    }
}

/**
 * Purpose: draw a visible trail-map progress segment between two route points.
 *
 * Parameters:
 * - dc: destination device context that receives MoveToEx and LineTo calls.
 * - previous_index: route-point index used as the line start.
 * - current_index: route-point index used as the line end; zeroed points are skipped.
 */
void TrailMapDisplay_00405fb0_44pct::OtDrawTrailMapProgressSegmentAlt6_00405fb0_44pct(
    void* dc,
    int previous_index,
    int current_index)
{
    register TrailMapDisplay_00405fb0_44pct* view = this;
    register void* draw_dc = dc;
    short* point = reinterpret_cast<short*>(view->progress_points + current_index);

    if (point[0] != 0 && point[1] != 0) {
        point = reinterpret_cast<short*>(view->progress_points + previous_index);
        PTR_MoveToEx_00405fb0_44pct(draw_dc, point[0], point[1], 0);

        point = reinterpret_cast<short*>(view->progress_points + current_index);
        register int y = point[1];
        register int x = point[0];
        PTR_LineTo_00405fb0_44pct(draw_dc, x, y);
    }
}

/**
 * Purpose: draw a visible trail-map progress segment between two route points.
 *
 * Parameters:
 * - dc: destination device context that receives MoveToEx and LineTo calls.
 * - previous_index: route-point index used as the line start.
 * - current_index: route-point index used as the line end; zeroed points are skipped.
 */
void TrailMapDisplay_00405fb0_44pct::OtDrawTrailMapProgressSegmentAlt7_00405fb0_44pct(
    void* dc,
    int previous_index,
    int current_index)
{
    register TrailMapDisplay_00405fb0_44pct* view = this;
    register void* draw_dc = dc;
    short* point = reinterpret_cast<short*>(view->progress_points + current_index);

    if (point[0] != 0 && point[1] != 0) {
        point = reinterpret_cast<short*>(view->progress_points + previous_index);
        PTR_MoveToEx_00405fb0_44pct(draw_dc, point[0], point[1], 0);

        point = reinterpret_cast<short*>(view->progress_points + current_index);
        register int x = point[0];
        register int y = point[1];
        PTR_LineTo_00405fb0_44pct(draw_dc, x, y);
    }
}

/**
 * Purpose: draw a visible trail-map progress segment between two route points.
 *
 * Parameters:
 * - dc: destination device context that receives MoveToEx and LineTo calls.
 * - previous_index: route-point index used as the line start.
 * - current_index: route-point index used as the line end; zeroed points are skipped.
 */
void TrailMapDisplay_00405fb0_44pct::OtDrawTrailMapProgressSegmentAlt8_00405fb0_44pct(
    void* dc,
    int previous_index,
    int current_index)
{
    register TrailMapDisplay_00405fb0_44pct* view = this;
    register void* draw_dc = dc;
    short* point = reinterpret_cast<short*>(view->progress_points + current_index);

    if (point[0] != 0 && point[1] != 0) {
        point = reinterpret_cast<short*>(view->progress_points + previous_index);
        PTR_MoveToEx_00405fb0_44pct(draw_dc, point[0], point[1], 0);

        point = reinterpret_cast<short*>(view->progress_points + current_index);
        register int x;
        register int y;
        y = point[1];
        x = point[0];
        PTR_LineTo_00405fb0_44pct(draw_dc, x, y);
    }
}

/**
 * Purpose: draw a visible trail-map progress segment between two route points.
 *
 * Parameters:
 * - dc: destination device context that receives MoveToEx and LineTo calls.
 * - previous_index: route-point index used as the line start.
 * - current_index: route-point index used as the line end; zeroed points are skipped.
 */
void TrailMapDisplay_00405fb0_44pct::OtDrawTrailMapProgressSegmentAlt9_00405fb0_44pct(
    void* dc,
    int previous_index,
    int current_index)
{
    register TrailMapDisplay_00405fb0_44pct* view = this;
    register void* draw_dc = dc;
    short* point = reinterpret_cast<short*>(view->progress_points + current_index);

    if (point[0] != 0 && point[1] != 0) {
        point = reinterpret_cast<short*>(view->progress_points + previous_index);
        PTR_MoveToEx_00405fb0_44pct(draw_dc, point[0], point[1], 0);

        point = reinterpret_cast<short*>(view->progress_points + current_index);
        register int y;
        register int x;
        x = point[0];
        y = point[1];
        PTR_LineTo_00405fb0_44pct(draw_dc, x, y);
    }
}
