/* cflags: -mvu0-use-vf0-vf2 -fno-schedule-insns2 */
#include "vu0.h"

extern u8 D_L01_00221AD0[];
u8 *D_L01_00221A30 = D_L01_00221AD0;

vu0_q func_L01_0047B140(vu0_q arg0, f32 f0) {
    return vu0_add_xyz(arg0, vu0_scale_f(*(vu0_q *)(D_L01_00221A30), f0));
}
