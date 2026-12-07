/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
#include "vu0.h"

extern u8 *func_L01_00434678(vu0_q *pos, vu0_q *dir, s32 arg2, s32 arg3, s32 arg4, vu0_q *arg5);

// Calls func_L01_00434678 with the point 50 units along dir from pos (x, y and z; w is pos's).
u8 *func_L01_004347C8(vu0_q *pos, vu0_q *dir, s32 arg2, s32 arg3, s32 arg4)
{
    vu0_q target;
    vu0_offset_xyz(&target, pos, dir, 0x42480000); /* 50.0f */
    return func_L01_00434678(pos, dir, arg2, arg3, arg4, &target);
}
