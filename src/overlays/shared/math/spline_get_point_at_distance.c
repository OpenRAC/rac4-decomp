/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    s32 pad[3];
    vu0_q points[1];
} Spline;

static __inline__ vu0_q *point_of(Spline *spline, s32 index) {
    return &spline->points[index];
}

/* Finds the point a given distance along a spline whose points are evenly spaced, writing the
   segment index, the distance into that segment and the position. Distances outside the spline
   clamp to the first or last point. */
void spline_get_point_at_distance(Spline *spline, s32 *segment, f32 *offset, vu0_q *point, f32 distance, f32 spacing) {
    s32 n;
    *segment = (s32)(distance / spacing);
    n = spline->count - 1;
    if (*segment >= n) {
        *segment = n;
    } else {
        if (*segment >= 0) {
            goto body;
        }
        *segment = 0;
    }
    *offset = 0.0f;
    *point = *point_of(spline, *segment);
    return;
body:
    *offset = distance - (f32)*segment * spacing;
    {
        vu0_q *p = &spline->points[*segment] - 1; /* p[1] and p[2]: the two ends of the segment */
        *point = vu0_sub_xyz(p[2], p[1]);
        *point = vu0_resize_at(point, *offset);
        *point = vu0_add_xyz(*point, *point_of(spline, *segment));
    }
}
