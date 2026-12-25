/* cflags: -ffast-math */
#include "common.h"
#include "moby_yaw.h"


/* Eases the moby's yaw towards the point stored at +0x518 of its private data. */
void func_L05_004DBAF8(u8 *obj)
{
    EASE_MOBY_YAW(obj, 0x518);
}
