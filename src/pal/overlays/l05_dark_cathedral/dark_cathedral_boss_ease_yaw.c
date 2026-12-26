/* cflags: -ffast-math */
#include "common.h"
#include "pal/moby_yaw.h"
#include "names/pal/levels.h"

/* Eases the moby's yaw towards the point stored at +0x518 of its private data. */
void dark_cathedral_boss_ease_yaw(u8 *obj)
{
    PAL_EASE_MOBY_YAW(obj, 0x518);
}
