#include "pal/points.h"
#include "names/game.h"

/* Multiplies the coordinates of every 2D point by x and y. */
void points2d_scale(PalPoint2D *points, s32 count, f32 x, f32 y)
{
    s32 i;

    for (i = count - 1; i >= 0; i--) {
        points[i].x *= x;
        points[i].y *= y;
    }
}
