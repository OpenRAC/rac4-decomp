#include "common.h"
#include "names/game.h"
/* Returns which of count equal sectors an angle in degrees falls in. */
s32 angle_to_sector(f32 angle, s32 count)
{
    if (angle < 0.001f && angle > -0.001f)
        angle = 0;
    if (angle < 0)
        angle += 360.0f;
    else if (angle >= 360.0f)
        angle -= 360.0f;
    angle /= (360.0f / count);
    return (s32)angle;
}
