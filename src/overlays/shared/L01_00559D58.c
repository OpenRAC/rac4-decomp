/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"

extern u8 *D_L01_00222B10;

void func_L01_00559D58(s32 arg0, s32 arg1, vu0_q arg2, vu0_q arg3) {
    *(vu0_q *)(((u8 *)((vu0_q *)(D_L01_00222B10) + arg1))) = vu0_add_xyz(arg2, arg3);
    *(vu0_q *)(((u8 *)((vu0_q *)(D_L01_00222B10) + arg1)) + 0x10) = vu0_sub_xyz(arg2, arg3);
}
