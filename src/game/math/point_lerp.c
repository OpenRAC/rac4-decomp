#include "common.h"
#include "names/game.h"

typedef struct { f32 x, y; } Point;

/* Writes the point t of the way from `from` to `to` into out. */
void point_lerp(Point *out, Point *from, Point *to, f32 t)
{
    f32 remaining = 1.0f - t;
    out->x = remaining * from->x + t * to->x;
    out->y = remaining * from->y + t * to->y;
}
