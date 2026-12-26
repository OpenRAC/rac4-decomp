/* cflags: -ffast-math */
#include "common.h"
#include "pal/moby_yaw.h"
#include "names/pal/levels.h"

void cannon_boss_smooth_aim_angle(u8 *obj)
{
    PAL_EASE_MOBY_YAW(obj, 0x508);
}
