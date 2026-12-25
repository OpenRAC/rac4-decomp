/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
#include "vu0.h"
#include "names/levels.h"

extern u8 *moby_201c_spawn(vu0_q *, vu0_q *, s32, s32, s32, vu0_q *);

/* Passes the point 60 units along dir from pos to the underlying helper. */
u8 *moby_201c_spawn_ahead(vu0_q *position, vu0_q *direction, s32 arg2, s32 arg3, s32 arg4)
{
    vu0_q target;

    vu0_offset_xyz(&target, position, direction, 0x42700000); /* 60.0f */
    return moby_201c_spawn(position, direction, arg2, arg3, arg4, &target);
}
