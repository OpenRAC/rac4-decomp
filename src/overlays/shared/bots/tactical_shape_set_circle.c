#include "common.h"
#include "names/levels.h"

typedef struct TacticalShape {
    f32 f0;
    f32 f4;
    f32 f8;
    s32 fC[4];
    u8 f1C;
} TacticalShape;

/* Makes a tactical shape a circle at (x, y) with the given radius. Returns 1. */
s32 tactical_shape_set_circle(TacticalShape *shape, f32 x, f32 y, f32 radius) {
    s32 *p;
    s32 i;

    shape->f0 = x;
    i = 3;
    shape->f4 = y;
    p = shape->fC;
    shape->f8 = radius;
    do {
        *p = 0;
        i -= 1;
        p += 1;
    } while (i >= 0);
    shape->f1C = 1;
    return 1;
}
