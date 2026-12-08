/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
#include "vu0.h"

extern u8 *func_L01_00433840(vu0_q *, vu0_q *, s32, s32, s32, vu0_q *);

/* Passes the point 60 units along dir from pos to the underlying helper. */
u8 *func_L01_00433990(vu0_q *pos, vu0_q *dir, s32 arg2, s32 arg3, s32 arg4)
{
    vu0_q target;

    vu0_offset_xyz(&target, pos, dir, 0x42700000); /* 60.0f */
    return func_L01_00433840(pos, dir, arg2, arg3, arg4, &target);
}
