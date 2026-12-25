/* cflags: @divpad -ffast-math */
/* PAL near miss. SIZE ours 292 / disc 276.
 * Check: python3 tools/check_func.py --version pal func_004AB930 nonmatching/pal/game/func_004AB930.c --diff */
#include "common.h"
#include "vu0.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* Tests a point against a rectangle: 2 = inside. Outside, the point can be moved to the edge, on the line to the center. */
s32 func_004AB930(f32 *p, s32 project, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (x0 <= p[0] && p[0] <= x1 && y0 <= p[1] && p[1] <= y1) {
        return 2;
    }
    if (project) {
        f32 cx, cy, slope, dir;

        cx = (x1 + x0) * 0.5f;
        cy = (y1 + y0) * 0.5f;
        slope = (y1 - y0) / (x1 - x0);
        p[0] -= cx;
        p[1] -= cy;
        dir = p[1] / p[0];
        if (slope < fabs_asm(dir)) {
            f32 v = MAX(y0 - cy, MIN(y1 - cy, p[1]));

            p[1] = v;
            p[0] = v / dir;
        } else {
            f32 v = MAX(x0 - cx, MIN(x1 - cx, p[0]));

            p[0] = v;
            p[1] = dir * v;
        }
        p[0] += cx;
        p[1] += cy;
        return 1;
    }
    return 0;
}
