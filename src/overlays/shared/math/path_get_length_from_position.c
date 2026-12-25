#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    s32 pad[3];
    vu0_q points[1]; /* w is the length of the segment behind the point */
} Path_5D6400;

static __inline__ f32 weight_of(const vu0_q *point) {
    return vu0_lane_w(*point);
}

/* Returns the length of a spline from a fractional point position to its end (dir above 0) or back to its start, capped at limit; a negative position counts as part of a lead-in segment before the first point. */
f32 path_get_length_from_position(Path_5D6400 *spline, s32 dir, f32 lead_length, f32 spline_position, f32 limit)
{
    f32 length = 0.0f;
    f32 fraction;
    s32 i;

    if (dir > 0) {
        if (spline_position < 0.0f) {
            if (0.0f < lead_length) {
                fraction = -spline_position;
                length = lead_length * fraction + length;
                if (limit <= length) {
                    return limit;
                }
            }
            i = (s32)spline_position;
        } else {
            i = (s32)spline_position;
            if (0.0f < weight_of(&spline->points[i])) {
                fraction = spline_position - (f32)i;
                if (1.0f <= fraction) {
                    fraction -= 1.0f;
                    i++;
                }
                fraction = 1.0f - fraction;
                length = weight_of(&spline->points[i]) * fraction + length;
                if (limit <= length) {
                    return limit;
                }
            }
        }
        while (++i < spline->count) {
            if (0.0f < weight_of(&spline->points[i])) {
                length += weight_of(&spline->points[i]);
                if (limit <= length) {
                    return limit;
                }
            }
        }
    } else if (spline_position < 0.0f) {
        if (0.0f < lead_length) {
            fraction = -spline_position;
            length = lead_length * (1.0f - fraction) + length;
            if (limit <= length) {
                return limit;
            }
        }
    } else {
        i = (s32)spline_position;
        if (0.0f < weight_of(&spline->points[i])) {
            fraction = spline_position - (f32)i;
            if (1.0f <= fraction) {
                fraction -= 1.0f;
                i++;
            }
            length = weight_of(&spline->points[i]) * fraction + length;
            if (limit <= length) {
                return limit;
            }
        }
        while (--i >= 0) {
            if (0.0f < weight_of(&spline->points[i])) {
                length += weight_of(&spline->points[i]);
                if (limit <= length) {
                    return limit;
                }
            }
        }
        if (0.0f < lead_length) {
            length += lead_length;
            if (limit <= length) {
                return limit;
            }
        }
    }
    return length;
}
