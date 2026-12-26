/* cflags: @divpad -fno-opt-stack */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    u8 pad4[0xC];
    vu0_q points[1];
} Path;

/* x, or 1 where x is not above 0. */
static inline f32 positive(f32 x) {
    if (x <= 0.0f) {
        x = 1.0f;
    }
    return x;
}

/* Point i of a path: x, y, z and the time to the next one. */
static inline vu0_q *point_at(Path *path, s32 i) {
    return &path->points[i];
}

/* Moves a position (segment and fraction) along a path of timed points by a distance and keeps the segment;
   below 0 it is on the lead-in, whose length is at pvars + 0xDAC. Returns the new position. */
f32 carrier_advance_along_path(u8 *pvars, Path *path, s32 *segment, f32 position, f32 distance) {
    f32 remaining = 1.0f;
    f32 step;
    f32 d;
    f32 used;
    s32 i;

    while (remaining > 0.0f) {
        if (position < 0.0f) {
            *segment = -1;
            step = distance / positive(*(f32 *)(pvars + 0xDAC)) * remaining;
            if (position + step >= 0.0f) {
                used = (0.0f - position) / step;
                *segment = 0;
                position = 0.0f;
                remaining -= used * remaining;
            } else {
                position += step;
                remaining = 0.0f;
            }
        } else {
            i = position;
            *segment = i;
            step = distance / positive(vu0_lane_w(*point_at(path, i))) * remaining;
            d = position + step - (f32)i;
            if (d >= 1.0f && i < path->count - 1) {
                used = (step - (d - 1.0f)) / step;
                position += step * used;
                remaining -= used * remaining;
                *segment = position;
            } else {
                position += step;
                remaining = 0.0f;
            }
        }
    }
    return position;
}
