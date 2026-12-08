/* cflags: @divpad */
#include "common.h"

extern s32 func_004AB930(f32 *pos, s32 arg1, f32 x0, f32 y0, f32 x1, f32 y1);

// Clamp pos into the box (x0, y0)-(x1, y1) with func_004AB930, then again in a frame rotated by 45 degrees
// (y scaled by 1/1.33333) shrunk by margin; returns the smaller result of the two clamps.
s32 func_004ABA58(f32 *pos, s32 arg1, f32 x0, f32 y0, f32 x1, f32 y1, f32 margin) {
    f32 v[2];
    f32 cx;
    f32 cy;
    f32 h;
    s32 r;
    s32 r2;

    r = func_004AB930(pos, arg1, x0, y0, x1, y1);
    if (r != 0) {
        cy = (y0 + y1) * 0.5f;
        cx = (x0 + x1) * 0.5f;
        v[0] = (pos[0] - cx) * 0.707107f;
        v[1] = (pos[1] - cy) / 1.33333f * 0.707107f;
        h = (((x1 - x0) + (y1 - y0) / 1.33333f) * 0.707107f - (margin + margin)) * 0.5f;
        pos[0] = v[0] + v[1];
        pos[1] = v[1] - v[0];
        r2 = func_004AB930(pos, arg1, -h, -h, h, h);
        if (r2 < r) {
            r = r2;
        }
        if (r != 0) {
            v[0] = pos[0] * 0.707107f;
            v[1] = pos[1] * 0.707107f;
            pos[0] = (v[0] - v[1]) + cx;
            pos[1] = (v[1] + v[0]) * 1.33333f + cy;
        }
    }
    return r;
}
