#include "pal/points.h"
#include "names/game.h"

/* Adds x and y to every point of a 2D point array. */
void points2d_translate(PalPoint2D *points, s32 count, f32 x, f32 y)
{
    s32 i;

    for (i = count - 1; i >= 0; i--) {
        points[i].x += x;
        points[i].y += y;
    }
}
