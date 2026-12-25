/* Not matching yet: BYTES 23/352 (10 words differ) (tools/try_func.py func_L01_0048B648 --diff). Not part of the build. */
/* cflags: @divpad -fno-opt-stack */
#include "common.h"

static inline f32 positive(f32 x) {
    if (x <= 0.0f) {
        x = 1.0f;
    }
    return x;
}

/* Advance a position along a path of timed points by a distance, keeping the segment index; returns the new position. */
f32 func_L01_0048B648(u8 *pvars, s32 *points, s32 *segment, f32 position, f32 distance) {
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
            step = distance / positive(((f32 *)points)[i * 4 + 7]) * remaining;
            d = position + step - (f32)i;
            if (d >= 1.0f && i < points[0] - 1) {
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
