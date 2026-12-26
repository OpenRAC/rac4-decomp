#include "common.h"
#include "names/levels.h"

typedef struct TacticalShape {
    f32 x;
    f32 y;
    f32 radius;
    s32 fC[4];
    u8 shape_kind;
} TacticalShape;

/* Makes a tactical shape a circle at (x, y) with the given radius. Returns 1. */
s32 tactical_shape_set_circle(TacticalShape *shape, f32 x, f32 y, f32 radius) {
    s32 *p;
    s32 i;

    shape->x = x;
    i = 3;
    shape->y = y;
    p = shape->fC;
    shape->radius = radius;
    do {
        *p = 0;
        i -= 1;
        p += 1;
    } while (i >= 0);
    shape->shape_kind = 1;
    return 1;
}
