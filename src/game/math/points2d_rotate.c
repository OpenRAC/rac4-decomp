#include "pal/points.h"
#include "names/game.h"

extern f32 math_sin(f32 angle);
extern f32 math_cos(f32 angle);

/* Rotates every 2D point about the origin by an angle. */
void points2d_rotate(PalPoint2D *points, s32 count, f32 angle)
{
    f32 sine = math_sin(angle);
    s32 i = count - 1;
    f32 cosine = math_cos(angle);

    for (; i >= 0; i--) {
        f32 x = points[i].x;
        f32 y = points[i].y;

        points[i].x = x * cosine + y * sine;
        points[i].y = y * cosine - x * sine;
    }
}
