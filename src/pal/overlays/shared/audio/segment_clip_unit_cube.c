/* cflags: @divpad */
#include "common.h"
#include "names/pal/levels.h"

/* Clip a segment to the unit cube. Return the entry fraction, or -1 on a miss. */
f32 segment_clip_unit_cube(const f32 *first, const f32 *second)
{
    f32 exit = 1.0f;
    s32 axis = 0;
    f32 entry = 0.0f;
    f32 lower = -1.0f;
    f32 upper = exit;

    do {
        f32 a = *first;
        f32 b = *second;
        f32 far;
        f32 near;
        f32 difference;

        if (a < b) {
            if (a > upper || b < -1.0f) {
reject:
                return -1.0f;
            }
            difference = b - a;
            if (a < -1.0f)
                near = (-1.0f - a) / difference;
            else
                near = 0.0f;
            far = 1.0f;
            if (!(b > 1.0f))
                goto update_interval;
            goto correct_far;
        } else {
            if (b > 1.0f || a < lower)
                goto reject;
            difference = b - a;
            if (a > 1.0f)
                near = (1.0f - a) / difference;
            else
                near = 0.0f;
            far = -1.0f;
            if (b < -1.0f) {
correct_far:
                far = (far - a) / difference;
                goto update_interval;
            }
            far = 1.0f;
        }
update_interval:
        if (entry < near)
            entry = near;
        if (far < exit)
            exit = far;
        if (exit < entry)
            goto reject;
        axis++;
        second++;
        first++;
    } while (axis < 3);
    return entry;
}
