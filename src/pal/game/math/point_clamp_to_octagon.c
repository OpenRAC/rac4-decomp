/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"

extern s32 point_clamp_to_box(f32 *pos, s32 arg1, f32 x0, f32 y0, f32 x1, f32 y1);

/* Clamps a point into a box and then into the same box's 45-degree rotation, giving an
   eight-sided bound. Returns the lower of the two clamp results. */
s32 point_clamp_to_octagon(f32 *point, s32 move, f32 x0, f32 y0, f32 x1, f32 y1, f32 margin) {
    f32 v[2];
    f32 cx;
    f32 cy;
    f32 h;
    s32 result;
    s32 r2;

    result = point_clamp_to_box(point, move, x0, y0, x1, y1);
    if (result != 0) {
        cy = (y0 + y1) * 0.5f;
        cx = (x0 + x1) * 0.5f;
        v[0] = (point[0] - cx) * 0.707107f;
        v[1] = (point[1] - cy) / 1.33333f * 0.707107f;
        h = (((x1 - x0) + (y1 - y0) / 1.33333f) * 0.707107f - (margin + margin)) * 0.5f;
        point[0] = v[0] + v[1];
        point[1] = v[1] - v[0];
        r2 = point_clamp_to_box(point, move, -h, -h, h, h);
        if (r2 < result) {
            result = r2;
        }
        if (result != 0) {
            v[0] = point[0] * 0.707107f;
            v[1] = point[1] * 0.707107f;
            point[0] = (v[0] - v[1]) + cx;
            point[1] = (v[1] + v[0]) * 1.33333f + cy;
        }
    }
    return result;
}
