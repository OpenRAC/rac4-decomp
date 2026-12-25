/* cflags: -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

static __inline__ f32 atMost(f32 value, f32 limit) {
    return limit < value ? limit : value;
}

static __inline__ f32 atLeast(f32 value, f32 limit) {
    return limit > value ? limit : value;
}

/* Keeps a point inside a box: returns 2 when already inside, 0 when outside and not to be moved,
   1 after moving it along the line to the box center. */
s32 point_clamp_to_box(f32 *pos, s32 move, f32 x0, f32 y0, f32 x1, f32 y1) {
    f32 cx;
    f32 cy;
    f32 ratio;
    f32 slope;

    if (x0 <= pos[0] && pos[0] <= x1 && y0 <= pos[1] && pos[1] <= y1) {
        return 2;
    }
    if (move) {
        cx = (x1 + x0) * 0.5f;
        cy = (y1 + y0) * 0.5f;
        pos[0] -= cx;
        pos[1] -= cy;
        ratio = (y1 - y0) / (x1 - x0);
        slope = pos[1] / pos[0];
        if (ratio < fabs_asm(slope)) {
            pos[1] = atLeast(atMost(pos[1], y1 - cy), y0 - cy);
            pos[0] = pos[1] / slope;
        } else {
            pos[0] = atLeast(atMost(pos[0], x1 - cx), x0 - cx);
            pos[1] = slope * pos[0];
        }
        pos[0] += cx;
        pos[1] += cy;
        return 1;
    }
    return 0;
}
