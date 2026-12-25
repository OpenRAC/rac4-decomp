/* cflags: -mvu0-use-vf0-vf2 -fno-schedule-insns2 */
#include "vu0.h"
#include "names/pal/levels.h"

extern u8 D_L01_00221AD0[];
u8 *D_L01_00221AE0 = D_L01_00221AD0;

vu0_q point_offset_along_axis(vu0_q point, f32 distance) {
    return vu0_add_xyz(point, vu0_scale_f(*(vu0_q *)(D_L01_00221AE0), distance));
}
